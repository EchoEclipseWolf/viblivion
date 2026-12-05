#include "Catalog.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <chrono>
#include <fstream>
#include <future>
#include <set>
#include <stdexcept>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

namespace ModCatalog {
namespace fs = std::filesystem;
using Json = nlohmann::json;
namespace {
constexpr char catalogUrl[] = "https://echoeclipsewolf.github.io/viblivion-mods/catalog.json";
constexpr size_t metadataLimit = 2 * 1024 * 1024;
constexpr size_t archiveLimit = 128 * 1024 * 1024;
fs::path root;
Fetch get;
View view;
std::map<std::string, fs::path> pendingInstalls;
std::map<std::string, Receipt> previousReceipts;
std::future<View> job;
std::string installingId;
std::future<void> artworkJob;
std::vector<std::pair<std::string, fs::path>> artworkQueue;
std::set<std::string> artworkRequested;
Bytes savedState;
bool brokenState = false;
std::atomic<bool> stopping{false};

void need(bool yes, const char *msg) {
    if (!yes)
        throw std::runtime_error(msg);
}
bool token(const std::string &s, const char *extra, size_t limit) {
    if (s.empty() || s.size() > limit || s == "." || s == "..")
        return false;
    return s.find_first_not_of(std::string("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789") +
                               extra) == s.npos;
}
bool idOk(const std::string &s) {
    return token(s, "._-", 96) && s.find_first_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ") == s.npos;
}
bool digestOk(const std::string &s) {
    return s.size() == 64 && s.find_first_not_of("0123456789abcdef") == s.npos;
}
bool safeRoute(const std::string &s) {
    if (s.empty() || s.size() > 512 || s.back() == '/')
        return false;
    for (size_t pos = 0; pos < s.size();) {
        auto end = s.find('/', pos);
        if (!token(s.substr(pos, end - pos), "-_.", 128))
            return false;
        if (end == s.npos)
            break;
        pos = end + 1;
    }
    return true;
}
std::string raw(const std::string &source) {
    auto split = source.find('#');
    return "https://raw.githubusercontent.com/" + source.substr(0, split) + "/" + source.substr(split + 1) +
           "/";
}
std::string uniqueSuffix() {
    static std::atomic<unsigned long> counter{};
#ifdef _WIN32
    auto pid = GetCurrentProcessId();
#else
    auto pid = getpid();
#endif
    return std::to_string(pid) + "-" +
           std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + "-" +
           std::to_string(++counter);
}
struct StateLock {
#ifdef _WIN32
    HANDLE handle;
    explicit StateLock(const fs::path &p)
        : handle(
              CreateFileW(p.c_str(), GENERIC_WRITE, 0, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr)) {
        need(handle != INVALID_HANDLE_VALUE, "Catalog settings are busy or read-only");
    }
    ~StateLock() { CloseHandle(handle); }
#else
    int fd;
    explicit StateLock(const fs::path &p) : fd(open(p.c_str(), O_CREAT | O_WRONLY | O_CLOEXEC, 0600)) {
        need(fd >= 0, "Catalog settings are read-only");
        if (flock(fd, LOCK_EX | LOCK_NB) != 0) {
            close(fd);
            throw std::runtime_error("Catalog settings are busy");
        }
    }
    ~StateLock() { close(fd); }
#endif
};
void write(const fs::path &path, const Bytes &bytes) {
    fs::create_directories(path.parent_path());
    auto temp = path;
    temp += "." + uniqueSuffix() + ".tmp";
    struct Cleanup {
        fs::path path;
        ~Cleanup() {
            std::error_code ec;
            fs::remove(path, ec);
        }
    } cleanup{temp};
    std::ofstream out(temp, std::ios::binary | std::ios::trunc);
    out.write(reinterpret_cast<const char *>(bytes.data()), bytes.size());
    out.close();
    need(bool(out), "Could not save to disk");
#ifdef _WIN32
    need(MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0,
         "Could not replace saved file");
#else
    fs::rename(temp, path);
#endif
}
Bytes read(const fs::path &p, size_t limit) {
    std::ifstream in(p, std::ios::binary | std::ios::ate);
    auto length = in.tellg();
    need(length >= 0 && uint64_t(length) <= limit, "Missing or oversized cache file");
    Bytes b(static_cast<size_t>(length));
    in.seekg(0);
    need(bool(in.read(reinterpret_cast<char *>(b.data()), length)), "Could not read cache");
    return b;
}
std::string keyFor(const std::string &s) { return Hash(Bytes(s.begin(), s.end())); }
std::string folderBase(const std::string &id) {
    std::string name = id.substr(id.find_last_of('.') + 1, 28);
    // Avoid Windows device names, including numbered COM and LPT ports.
    if (name.empty() || name == "con" || name == "nul" || name == "prn" || name == "aux" ||
        (name.size() == 4 && (name.compare(0, 3, "com") == 0 || name.compare(0, 3, "lpt") == 0) &&
         name.back() >= '0' && name.back() <= '9'))
        name = "mod-" + name;
    return name;
}
void saveLocked(const View &v) {
    const auto path = root / "state.json";
    auto current = fs::exists(path) ? read(path, metadataLimit) : Bytes{};
    need(current == savedState, "Catalog settings changed in another instance. Restart to use its changes.");
    Json packages = Json::object();
    for (const auto &[id, p] : v.installed)
        packages[id] = {{"source", p.source}, {"version", p.version}, {"sha256", p.digest}, {"folder", p.folder}};
    auto s =
        Json{{"schema", 1}, {"community", v.community}, {"sources", v.sources}, {"installed", packages}}.dump(
            2);
    Bytes next(s.begin(), s.end());
    write(path, next);
    savedState = std::move(next);
}
void save(const View &v) {
    need(!root.empty() && !brokenState, "Catalog settings are unavailable");
    fs::create_directories(root);
    StateLock lock(root / "state.lock");
    saveLocked(v);
}
std::string field(const Json &j, const char *key, size_t limit = 256) {
    auto s = j.value(key, std::string());
    need(s.size() <= limit, "Catalog text exceeds field limit");
    return s;
}
std::string platform() {
#if defined(_WIN32) && (defined(_M_X64) || defined(__x86_64__))
    return "windows-x64";
#elif defined(__APPLE__) && (defined(__arm64__) || defined(__aarch64__))
    return "macos-arm64";
#elif defined(__APPLE__) && defined(__x86_64__)
    return "macos-x64";
#elif defined(__linux__) && defined(__x86_64__)
    return "linux-x64";
#elif defined(__linux__) && defined(__aarch64__)
    return "linux-arm64";
#else
    return "unknown";
#endif
}
Listing parse(const Json &j, const std::string &src) {
    Listing e;
    e.source = src;
    e.id = field(j, "id", 96);
    e.version = field(j, "version", 11);
    e.name = field(j, "name");
    auto sep = e.version.find('.');
    auto number = [](std::string n) {
        return !n.empty() && n.size() <= 5 && n.find_first_not_of("0123456789") == n.npos &&
               std::stoul(n) <= 65535;
    };
    need(idOk(e.id) && !e.name.empty() && sep != e.version.npos && number(e.version.substr(0, sep)) &&
             number(e.version.substr(sep + 1)),
         "Invalid mod identity");
    e.author = field(j, "author");
    e.category = j.value("category", std::string("Utility"));
    e.summary = field(j, "summary", 1024);
    e.description = field(j, "description", 32768);
    e.downloadsKnown = j.contains("downloads");
    e.updated = field(j, "updated", 10);
    e.published = field(j, "published", 10);
    e.downloads = j.value("downloads", uint64_t(0));
    e.icon = field(j, "icon");
    e.banner = field(j, "banner");
    for (const auto *image : {&e.icon, &e.banner})
        need(image->empty() || safeRoute(*image), "Invalid artwork path");
    auto &files = j.at("files");
    need(files.is_object(), "Invalid package files");
    auto file = files.find(platform());
    if (file == files.end())
        file = files.find("any");
    if (file != files.end()) {
        auto asset = field(*file, "asset", 240), tag = field(*file, "tag", 128);
        need(token(asset, "._-", 240) && token(tag, "._-", 128), "Invalid GitHub release asset");
        e.url = RepositoryUrl(src) + "/releases/download/" + tag + "/" + asset;
        e.digest = field(*file, "sha256", 64);
        e.bytes = file->at("bytes").get<uint64_t>();
        need(digestOk(e.digest) && e.bytes && e.bytes <= archiveLimit, "Invalid release size or SHA-256");
    }
    return e;
}
template <class Decode>
auto metadata(const std::string &url, const char *collection, size_t limit, std::string &warning,
              Decode parseRows) {
    auto p = root / "cache" / (keyFor(url) + ".json");
    auto decode = [&](const Bytes &bytes) {
        auto j = Json::parse(bytes);
        need(j.value("schema", 0) == 1 && j.at(collection).is_array() && j.at(collection).size() <= limit,
             "Unsupported or oversized catalog");
        return parseRows(j.at(collection));
    };
    try {
        auto bytes = get(url, metadataLimit);
        auto j = decode(bytes);
        write(p, bytes);
        return j;
    } catch (const std::exception &ex) {
        warning = ex.what();
        auto cached = decode(read(p, metadataLimit));
        warning += " (showing saved catalog)";
        return cached;
    }
}
View refresh(View v) {
    struct Feed {
        std::string source;
        std::set<std::string> ids;
        bool all = false;
    };
    std::vector<Feed> feeds;
    std::vector<std::string> errors;
    auto add = [&](const std::string &source) -> Feed & {
        auto it = std::find_if(feeds.begin(), feeds.end(), [&](const Feed &f) { return f.source == source; });
        if (it != feeds.end())
            return *it;
        feeds.push_back({source, {}});
        return feeds.back();
    };
    v.mods.clear();
    if (v.community) {
        std::string why;
        try {
            auto index = metadata(catalogUrl, "sources", 256, why, [](const Json &rows) {
                std::vector<Feed> parsed;
                for (const auto &row : rows) {
                    Feed f{NormalizeSource(row.at("repo").get<std::string>() + "#" +
                                           row.value("ref", std::string("HEAD"))),
                           {}};
                    auto &ids = row.at("ids");
                    need(ids.is_array() && ids.size() <= 512, "Invalid community IDs");
                    for (const auto &value : ids) {
                        auto id = value.get<std::string>();
                        need(idOk(id), "Invalid community mod ID");
                        f.ids.insert(id);
                    }
                    parsed.push_back(std::move(f));
                }
                return parsed;
            });
            for (auto &row : index)
                add(row.source).ids.insert(row.ids.begin(), row.ids.end());
        } catch (const std::exception &ex) {
            if (why.empty())
                why = ex.what();
        }
        if (!why.empty())
            errors.push_back("Community: " + why);
    }
    for (const auto &src : v.sources)
        add(src).all = true;
    for (const auto &f : feeds) {
        if (stopping.load())
            break;
        std::string why;
        try {
            auto accepted =
                metadata(raw(f.source) + "mod-source.json", "mods", 512, why, [&](const Json &rows) {
                    std::set<std::string> seen;
                    std::vector<Listing> found;
                    for (const auto &row : rows) {
                        auto e = parse(row, f.source);
                        need(seen.insert(e.id).second, "Duplicate mod ID in source");
                        if (f.all || f.ids.count(e.id))
                            found.push_back(std::move(e));
                    }
                    return found;
                });
            v.mods.insert(v.mods.end(), accepted.begin(), accepted.end());
        } catch (const std::exception &ex) {
            if (why.empty())
                why = ex.what();
        }
        if (!why.empty())
            errors.push_back(f.source + ": " + why);
    }
    v.status = errors.empty()
                   ? ""
                   : errors.front() +
                         (errors.size() > 1 ? " (and " + std::to_string(errors.size() - 1) + " more)" : "");
    return v;
}
void launch(std::string status, std::function<View(View)> task) {
    if (view.busy)
        return;
    auto initial = view;
    job = std::async(std::launch::async, [task = std::move(task), initial = std::move(initial)]() mutable {
        return task(std::move(initial));
    });
    view.busy = true;
    view.status = std::move(status);
    ++view.generation;
}
bool change(View next) {
    try {
        save(next);
        view = std::move(next);
        Refresh();
        return true;
    } catch (const std::exception &ex) {
        view.status = ex.what();
        ++view.generation;
        return false;
    }
}
} // namespace

std::string NormalizeSource(std::string s) {
    const auto first = s.find_first_not_of(" \t\r\n");
    need(first != s.npos, "Enter a GitHub repository");
    s = s.substr(first, s.find_last_not_of(" \t\r\n") - first + 1);
    if (s.rfind("https://github.com/", 0) == 0)
        s.erase(0, 19);
    auto tree = s.find("/tree/");
    if (tree != s.npos)
        s.replace(tree, 6, "#");
    auto sep = s.find('#');
    auto repo = s.substr(0, sep), ref = sep == s.npos ? "HEAD" : s.substr(sep + 1);
    if (!repo.empty() && repo.back() == '/')
        repo.pop_back();
    auto slash = repo.find('/');
    need(slash != repo.npos && token(repo.substr(0, slash), "-", 39) &&
             token(repo.substr(slash + 1), "._-", 100) && safeRoute(ref),
         "Enter owner/repo or owner/repo#branch");
    std::transform(repo.begin(), repo.end(), repo.begin(),
                   [](unsigned char c) { return char(std::tolower(c)); });
    return repo + "#" + ref;
}
std::string RepositoryUrl(const std::string &src) {
    return "https://github.com/" + src.substr(0, src.find('#'));
}
void Initialize(const fs::path &dir, Fetch fetch) {
    static const int onExit = std::atexit([] { stopping = true; });
    (void)onExit;
    if (job.valid())
        job.wait();
    if (artworkJob.valid())
        artworkJob.wait();
    job = {};
    installingId.clear();
    artworkJob = {};
    artworkQueue.clear();
    artworkRequested.clear();
    root = dir;
    get = fetch ? std::move(fetch) : Fetch(Get);
    view = {};
    pendingInstalls.clear();
    previousReceipts.clear();
    brokenState = false;
    savedState.clear();
    try {
        if (!fs::exists(root / "state.json"))
            return;
        savedState = read(root / "state.json", metadataLimit);
        auto j = Json::parse(savedState);
        need(j.at("schema") == 1, "Unknown catalog settings version");
        View v;
        v.community = j.at("community").get<bool>();
        for (const auto &s : j.at("sources")) {
            need(v.sources.size() < 64, "Too many repositories");
            v.sources.push_back(NormalizeSource(s.get<std::string>()));
        }
        for (auto &[id, p] : j.at("installed").items()) {
            auto digest = field(p, "sha256");
            need(idOk(id) && digestOk(digest), "Invalid installed package");
            auto folder = p.value("folder", digest);
            const auto base = folderBase(id);
            const bool numbered = folder.size() > base.size() + 1 && folder.size() <= 40 &&
                folder.compare(0, base.size() + 1, base + "-") == 0 &&
                folder.find_first_not_of("0123456789", base.size() + 1) == std::string::npos;
            need(folder == digest || folder == base || numbered, "Invalid installed folder");
            v.installed[id] = {NormalizeSource(field(p, "source")), field(p, "version"), digest, folder};
        }
        view = std::move(v);
    } catch (const std::exception &ex) {
        brokenState = true;
        view.status = ex.what();
    }
}
const View &State() { return view; }
void Refresh() {
    if (root.empty() || brokenState || view.busy)
        return;
    if (!artworkJob.valid() && artworkQueue.empty())
        artworkRequested.clear();
    launch("Refreshing catalog...", refresh);
}
bool AddSource(const std::string &input) {
    if (view.busy)
        return false;
    try {
        auto src = NormalizeSource(input);
        auto v = view;
        if (std::find(v.sources.begin(), v.sources.end(), src) == v.sources.end()) {
            need(v.sources.size() < 64, "Repository limit reached");
            v.sources.push_back(src);
        }
        return change(std::move(v));
    } catch (const std::exception &ex) {
        view.status = ex.what();
        ++view.generation;
        return false;
    }
}
void RemoveSource(const std::string &src) {
    if (view.busy)
        return;
    auto v = view;
    v.sources.erase(std::remove(v.sources.begin(), v.sources.end(), src), v.sources.end());
    change(std::move(v));
}
void Community(bool enabled) {
    if (view.busy)
        return;
    auto v = view;
    v.community = enabled;
    change(std::move(v));
}
void Install(const Listing &entry) {
    if (entry.url.empty() || brokenState || view.busy)
        return;
    installingId = entry.id;
    launch("Downloading " + entry.name + "...", [e = entry](View v) {
        auto zip = get(e.url, e.bytes);
        need(zip.size() == e.bytes && Hash(zip) == e.digest,
             "Size or SHA-256 mismatch; previous installation kept");
        auto parent = root / "packages";
        fs::create_directories(parent);
        auto stage = parent / ("stage-" + uniqueSuffix());
        need(fs::create_directory(stage), "Could not stage package");
        struct Cleanup {
            fs::path path;
            ~Cleanup() {
                std::error_code ec;
                fs::remove_all(path, ec);
            }
        } cleanup{stage};
        Unpack(zip, stage, e);
        StateLock lock(root / "state.lock");
        auto existing = v.installed.find(e.id);
        const auto base = folderBase(e.id);
        std::string folder = base;
        const bool reuse = existing != v.installed.end() && existing->second.digest == e.digest &&
            fs::is_directory(parent / existing->second.folder);
        if (reuse) folder = existing->second.folder;
        else {
            for (unsigned n = 2; fs::symlink_status(parent / folder).type() != fs::file_type::not_found; ++n)
                folder = base + "-" + std::to_string(n);
            fs::rename(stage, parent / folder);
            cleanup.path = parent / folder; // Remove only this new copy if committing its receipt fails.
        }
        v.installed[e.id] = {e.source, e.version, e.digest, folder};
        saveLocked(v);
        if (!reuse) cleanup.path = stage;
        v.status = e.name + " installed. Close F11 to apply.";
        return v;
    });
}
std::map<fs::path, std::string> InstalledPaths() {
    std::map<fs::path, std::string> paths;
    for (const auto &[id, p] : view.installed)
        paths[root / "packages" / p.folder] = id;
    return paths;
}
fs::path Artwork(const Listing &e, bool banner) {
    auto &file = banner ? e.banner : e.icon;
    if (file.empty())
        return {};
    auto url = raw(e.source) + file;
    auto key = keyFor(url + "@" + e.version + "@" + e.updated);
    auto dest = root / "art" / (key + ".png");
    std::error_code ec;
    if (fs::is_regular_file(dest, ec))
        return dest;
    if (artworkRequested.insert(key).second)
        artworkQueue.emplace_back(url, dest);
    return {};
}
void Poll() {
    using namespace std::chrono_literals;
    if (job.valid() && job.wait_for(0s) == std::future_status::ready) {
        unsigned gen = view.generation;
        try {
            auto next = job.get();
            if (!installingId.empty()) {
                const auto old = view.installed.find(installingId);
                if (!pendingInstalls.count(installingId) && old != view.installed.end())
                    previousReceipts.emplace(installingId, old->second);
                pendingInstalls[installingId] = root / "packages" / next.installed.at(installingId).folder;
            }
            view = std::move(next);
        } catch (const std::exception &ex) {
            view.status = ex.what();
        }
        view.busy = false;
        installingId.clear();
        view.generation = gen + 1;
    }
    if (artworkJob.valid() && artworkJob.wait_for(0s) == std::future_status::ready) {
        try {
            artworkJob.get();
            ++view.generation;
        } catch (const std::exception &) {
        }
    }
    if (!artworkJob.valid() && !artworkQueue.empty()) {
        auto request = std::move(artworkQueue.front());
        artworkQueue.erase(artworkQueue.begin());
        artworkJob = std::async(std::launch::async,
                                [request] { write(request.second, get(request.first, 4 * 1024 * 1024)); });
    }
}
unsigned ApplyPending(ApplyInstalls apply) {
    if (view.busy || pendingInstalls.empty()) return 0;
    unsigned refresh = 0;
    std::set<std::string> failed;
    view.status = apply(pendingInstalls, refresh, failed);
    if (!failed.empty()) {
        auto restored = view;
        for (const auto& id : failed) {
            auto old = previousReceipts.find(id);
            if (old == previousReceipts.end()) restored.installed.erase(id);
            else restored.installed[id] = old->second;
        }
        try {
            save(restored);
            view.installed.swap(restored.installed);
        } catch (const std::exception& ex) {
            view.status += std::string("\nCould not restore the previous selection on disk: ") + ex.what();
        }
    }
    pendingInstalls.clear();
    previousReceipts.clear();
    ++view.generation;
    return refresh;
}
} // namespace ModCatalog

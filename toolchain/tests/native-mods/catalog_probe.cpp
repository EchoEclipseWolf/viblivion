#include "NativeMods/Catalog/Catalog.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <thread>
using namespace ModCatalog;
namespace fs = std::filesystem;

static void check(bool ok, const std::string &msg) {
    if (!ok)
        throw std::runtime_error(msg + " (" + State().status + ")");
}
static void settle() {
    auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(15);
    do {
        Poll();
        if (!State().busy)
            return;
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    } while (std::chrono::steady_clock::now() < deadline);
    check(false, "Catalog worker timed out");
}
static Listing entry(const char *id, const char *branch) {
    for (auto &e : State().mods)
        if (e.id == id && e.source == "echoeclipsewolf/viblivion-mods#" + std::string(branch))
            return e;
    throw std::runtime_error("Missing listing " + std::string(id) + " " + State().status);
}
int main(int argc, char **argv) try {
    if (argc == 2 && std::string(argv[1]) == "--https") {
        auto b = Get("https://raw.githubusercontent.com/nlohmann/json/v3.11.3/LICENSE.MIT", 65536);
        check(!b.empty(), "GitHub HTTPS transport");
        const auto release = Get("https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp", 2*1024*1024);
        check(Hash(release)=="9bea4c8066ef4a1c206b2be5a36302f8926f7fdc6087af5d20b417d0cf103ea6",
              "GitHub release differs from the pinned source archive");
        std::cout << "GitHub raw content and redirected release download verified\n";
        return 0;
    }
    check(argc == 3, "Expected fixture and profile directories");
    fs::path fixture = argv[1], profile = argv[2];
    bool offline = false, corrupt = false, malformed = false;
    Fetch fetch = [&](const std::string &url, size_t limit) {
        if (offline)
            throw std::runtime_error("Offline");
        fs::path path;
        if (url == "https://echoeclipsewolf.github.io/viblivion-mods/catalog.json")
            path = fixture / "main/catalog.json";
        for (auto branch : {"main", "dev"}) {
            auto prefix =
                "https://raw.githubusercontent.com/echoeclipsewolf/viblivion-mods/" + std::string(branch) + "/";
            if (url.rfind(prefix, 0) == 0)
                path = fixture / branch / url.substr(prefix.size());
        }
        std::string releases = "https://github.com/echoeclipsewolf/viblivion-mods/releases/download/";
        if (url.rfind(releases, 0) == 0)
            path = fixture / "releases" / url.substr(releases.size());
        if (url == "https://raw.githubusercontent.com/author/development/feature/test/mod-source.json")
            path = fixture / "dev/mod-source.json";
        std::string forkRelease = "https://github.com/author/development/releases/download/";
        if (url.rfind(forkRelease, 0) == 0)
            path = fixture / "releases" / url.substr(forkRelease.size());
        if (malformed && url.find("/dev/mod-source.json") != std::string::npos) {
            std::string text = R"({"schema":1,"mods":[{"name":"Incomplete"}]})";
            return Bytes(text.begin(), text.end());
        }
        std::ifstream in(path, std::ios::binary);
        check(bool(in), "Unexpected fetch " + url);
        Bytes b{std::istreambuf_iterator<char>(in), {}};
        check(b.size() <= limit, "Fetch limit");
        if (corrupt && url.rfind(releases, 0) == 0)
            b.front() ^= 1;
        return b;
    };
    Initialize(profile, fetch);
    check(State().mods.empty(), "Startup must be offline");
    Refresh();
    settle();
    check(State().status.empty() && State().mods.size() == 9, "Curated list");
    check(entry("weather.world-snow", "main").version == "1.2" &&
              entry("weather.world-snow-blizzard", "main").version == "2.1" &&
              entry("weather.world-rain", "main").version == "1.1" &&
              entry("weather.fire-meteors", "main").version == "1.1",
          "Installable weather mods");
    const char *strength = "example.strength-capacity";
    auto stable = entry(strength, "main");
    Install(stable);
    settle();
    check(State().installed.at(strength).digest == stable.digest, "Install stable");
    AddSource("https://github.com/EchoEclipseWolf/viblivion-mods/tree/dev");
    settle();
    check(State().mods.size() == 11 && State().installed.at(strength).source == stable.source,
          "Extend list without a silent override");
    auto preview = entry(strength, "dev");
    check(preview.version == "0.9", "Lower-version development build");
    malformed = true;
    Refresh();
    settle();
    check(entry(strength, "dev").version == "0.9" && !State().status.empty(),
          "Invalid feed keeps last validated entries");
    malformed = false;
    corrupt = true;
    Install(preview);
    settle();
    check(State().installed.at(strength).digest == stable.digest &&
              State().status.find("SHA-256") != std::string::npos,
          "Rollback bad checksum");
    corrupt = false;
    Install(preview);
    settle();
    check(State().installed.at(strength).digest == preview.digest, "Explicit override");
    Community(false);
    settle();
    check(State().mods.size() == 2, "Replace list");
    offline = true;
    Refresh();
    settle();
    check(State().mods.size() == 2 && State().status.find("Offline") != std::string::npos, "Offline cache");
    offline = false;
    RemoveSource(preview.source);
    settle();
    check(State().mods.empty() && State().installed.size() == 1, "Remove feed preserves package");
    Initialize(profile, fetch);
    check(!State().community && State().sources.empty() &&
              State().installed.at(strength).source == preview.source,
          "Persistent override");
    Community(true);
    settle();
    Install(entry(strength, "main"));
    settle();
    check(State().installed.at(strength).digest == stable.digest, "Return to stable");
    AddSource("author/development#feature/test");
    settle();
    auto fromFork = std::find_if(State().mods.begin(), State().mods.end(), [](const Listing &e) {
        return e.id == "example.strength-capacity" && e.source == "author/development#feature/test";
    });
    check(fromFork != State().mods.end(), "Separate author repository");
    Install(*fromFork);
    settle();
    check(State().installed.at(strength).source == "author/development#feature/test",
          "External fork can supply the same ID");
    Install(entry(strength, "main"));
    settle();
    for (auto &file : fs::directory_iterator(fixture / "bad-zips")) {
        std::ifstream in(file.path(), std::ios::binary);
        Bytes zip{std::istreambuf_iterator<char>(in), {}};
        auto stage = profile / ("test-" + file.path().stem().string());
        fs::create_directory(stage);
        bool failed = false;
        try {
            Unpack(zip, stage, stable);
        } catch (const std::exception &) {
            failed = true;
        }
        check(failed, "Rejected " + file.path().filename().string());
    }
    check(!fs::exists(profile / "escaped.txt"), "Extraction stayed in staging");
    std::cout << "Community, extra repository, replacement, override, restart, offline, recovery and archive "
                 "checks passed\n";
    return 0;
} catch (const std::exception &ex) {
    std::cerr << ex.what() << '\n';
    return 1;
}

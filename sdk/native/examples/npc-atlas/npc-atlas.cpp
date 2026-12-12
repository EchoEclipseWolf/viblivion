#include "geography.h"
#include "server.h"
#include "viblivion_actor_details.h"
#include "viblivion_settings.h"
#include <charconv>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <sstream>
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace atlas {
namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;

static const VibHost* host;
static const VibActorService11* actors;
static const VibActorDetailsService11* details;
static const VibGeographyService11* geo;
static const VibSettingsService* settings;
static int port = 8765;
static bool loopback = false;

struct Row {
    VibActiveActor ref;
    VibActorProfile profile;
    Position pos;
};

struct Sample {
    int interval;
    VibWorldInfo map{};
    std::vector<Row> rows;
    std::unordered_set<uint32_t> ids;
};

// Only copies cross the thread boundary. Never hold this mutex during a host
// call, JSON serialization, filesystem read or network I/O.
static Server server;
static std::mutex mutex;
static std::shared_ptr<const Sample> latest;
static Bytes texture;
static std::unordered_set<uint32_t> requested;
static std::unordered_map<uint32_t, Bytes> inspections;
static std::atomic<bool> viewed{false}, wantTexture{false};

static PlayerTracker tracker;
static PlayerMarker player{};

static std::string playerEvent() {
    PlayerMarker p;
    {
        std::lock_guard<std::mutex> lock(mutex);
        p = player;
    }
    if (!p.valid) return "data: null\n\n";
    std::ostringstream json;
    json.imbue(std::locale::classic());
    json.precision(9);
    json << "data: {\"x\":" << p.x << ",\"y\":" << p.y << ",\"heading\":" << p.heading << "}\n\n";
    return json.str();
}

// Encode the game's Windows-1252 strings as ASCII JSON, including smart quotes.
static std::string quote(const char* s) {
    static constexpr uint16_t cp[] = {
        8364,65533,8218,402,8222,8230,8224,8225,710,8240,352,8249,338,65533,381,65533,
        65533,8216,8217,8220,8221,8226,8211,8212,732,8482,353,8250,339,65533,382,376};
    std::string text = "\"";
    while (*s) {
        unsigned char c = *s++;
        if (c >= 32 && c < 127) {
            if (c == '"' || c == '\\') text += '\\';
            text += char(c);
        } else {
            char escaped[7];
            std::snprintf(escaped, sizeof(escaped), "\\u%04x", unsigned(c >= 128 && c < 160 ? cp[c - 128] : c));
            text += escaped;
        }
    }
    return text + '"';
}

static long value(float f) {
    return std::isfinite(f) ? std::lround(f) : 0;
}

static Bytes serialize(const Sample& s) {
    const auto& m = s.map;
    std::ostringstream json;
    json.imbue(std::locale::classic());
    json << "{\"interval\":" << s.interval << ",\"map\":[" << m.nw_x * 4096 << ','
         << (m.nw_y + 1) * 4096 << ',' << (m.se_x + 1) * 4096 << ',' << m.se_y * 4096
         << ',' << m.width << ',' << m.height << "],\"npcs\":[";
    bool first = true;
    for (const auto& row : s.rows) {
        const auto& a = row.ref;
        const auto& p = row.profile;
        const auto& pos = row.pos;
        if (!first) json << ',';
        first = false;
        json << "{\"id\":" << a.id << ",\"base\":" << a.base_id << ",\"cell\":" << a.cell_id
             << ",\"name\":" << quote(*p.name ? p.name : "Unnamed NPC") << ",\"role\":" << quote(p.class_name)
             << ",\"level\":" << p.level << ",\"services\":" << p.services << ",\"guard\":" << int(p.guard)
             << ",\"essential\":" << int(p.essential) << ",\"dead\":" << int(p.dead)
             << ",\"tier\":" << a.process_level << ",\"place\":" << quote(pos.place.c_str())
             << ",\"kind\":" << pos.kind << ",\"x\":" << value(pos.x) << ",\"y\":" << value(pos.y) << '}';
    }
    json << "]}";
    return std::make_shared<std::string>(json.str());
}

static Bytes inspect(uint32_t id) {
    VibActorDetails info{};
    float skills[21]{};
    if (!details->v1.inspect(id, &info) || !details->skills(id, skills)) return {};
    std::ostringstream json;
    json.imbue(std::locale::classic());
    json << "{\"id\":" << id << ",\"packageId\":" << info.package_id
         << ",\"package\":" << quote(info.package_name) << ",\"type\":" << quote(info.package_type)
         << ",\"vitals\":[" << value(info.actor.health) << ',' << value(info.magicka) << ',' << value(info.fatigue)
         << "],\"attributes\":[";
    for (unsigned i = 0; i < 8; ++i) json << (i ? "," : "") << value(info.attributes[i]);
    json << "],\"skills\":[";
    for (unsigned i = 0; i < 21; ++i) json << (i ? "," : "") << value(skills[i]);
    json << "]}";
    return std::make_shared<std::string>(json.str());
}

static fs::path resources() {
#ifdef _WIN32
    HMODULE module;
    wchar_t name[32768];
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&server), &module) ||
        !GetModuleFileNameW(module, name, 32768)) return {};
    return fs::path(name).parent_path() / "web";
#else
    Dl_info info{};
    if (!dladdr(&server, &info)) return {};
    return fs::path(info.dli_fname).parent_path() / "web";
#endif
}

// The worker exposes this allowlist only. A detail request is queued by ID
// and answered from a game-thread copy on the next browser retry.
static Response serve(const std::string& path) {
    const Response pending{nullptr, "application/json", 202};
    if (path == "/player") return {nullptr, "text/event-stream", 200, playerEvent};
    if (path == "/npcs.json") {
        viewed = true;
        std::shared_ptr<const Sample> sample;
        {
            std::lock_guard<std::mutex> lock(mutex);
            sample = latest;
        }
        if (!sample) return pending;
        static std::weak_ptr<const Sample> previous;
        static Bytes json;
        if (previous.lock() != sample) {
            previous = sample;
            json = serialize(*sample);
        }
        return {json};
    }
    if (path == "/map.dds") {
        std::lock_guard<std::mutex> lock(mutex);
        if (!texture) {
            wantTexture = true;
            return pending;
        }
        return texture->empty() ? Response{} : Response{texture, "application/octet-stream"};
    }
    if (path.compare(0, 5, "/npc/") == 0) {
        uint32_t id;
        auto end = path.data() + path.size();
        auto parsed = std::from_chars(path.data() + 5, end, id);
        if (parsed.ec != std::errc{} || parsed.ptr != end) return {};
        std::lock_guard<std::mutex> lock(mutex);
        if (!latest || !latest->ids.count(id)) return {};
        auto known = inspections.find(id);
        if (known != inspections.end()) return {known->second};
        if (requested.size() < 16) requested.insert(id);
        return pending;
    }
    static const std::unordered_map<std::string, const char*> files{
        {"/index.html", "text/html; charset=utf-8"}, {"/style.css", "text/css"},
        {"/compass.svg", "image/svg+xml"},
        {"/app.js", "text/javascript"}, {"/map.js", "text/javascript"}, {"/layout.js", "text/javascript"},
        {"/three.module.min.js", "text/javascript"}, {"/three.core.min.js", "text/javascript"},
        {"/cinzel-latin-600-normal.woff2", "font/woff2"}
    };
    auto file = files.find(path == "/" ? "/index.html" : path);
    if (file == files.end()) return {};
    const auto dir = resources();
    if (dir.empty()) return {};
    std::ifstream stream(dir / file->first.substr(1), std::ios::binary);
    if (!stream) return {};
    std::ostringstream content;
    content << stream.rdbuf();
    return {std::make_shared<std::string>(content.str()), file->second};
}

static void sample(int interval) {
    const VibActorQuery query{VIB_PROCESS_LOW, VIB_ACTOR_NPC, 0, 0};
    VibActorView view{};
    if (!actors->query(&query, &view)) return;
    auto s = std::make_shared<Sample>();
    s->interval = interval;
    geo->v1.world(tamriel, &s->map);
    Geography world(geo->v1);
    s->rows.reserve(view.count);
    for (uint32_t i = 0; i < view.count; ++i) {
        auto a = view.rows[i];
        if (!s->ids.insert(a.id).second) continue;
        VibActorProfile profile{};
        details->profile(a.id, &profile);
        if (!a.cell_id) a.cell_id = profile.save_cell_id;
        s->rows.push_back({a, profile, world.locate(a.cell_id, a.x, a.y)});
    }
    std::lock_guard<std::mutex> lock(mutex);
    latest = std::move(s);
    inspections.clear();
}

static bool started = false;
static Clock::time_point due{}, idle{};
static int period = 1000;

static void VIB_MOD_CALL suspend() {
    server.stop();
    started = viewed = wantTexture = false;
    due = idle = {};
    player = {};
    tracker = {};
    latest.reset();
    texture.reset();
    requested.clear();
    inspections.clear();
}

static void VIB_MOD_CALL event(const VibEvent* e) {
    if (e->kind == VIB_EVENT_GAME_LOADED || e->kind == VIB_EVENT_NEW_GAME) suspend();
}

static void VIB_MOD_CALL frame() {
    const auto now = Clock::now();
    if (!started) {
        if (now < due) return;
        if (!server.start(port, loopback, serve)) {
            host->log(host->context, "NPC Atlas could not listen. Check config.ini port. Retrying in 10 seconds.");
            due = now + std::chrono::seconds(10);
            return;
        }
        started = true;
        auto message = "Open http://127.0.0.1:" + std::to_string(port) + "/";
        host->log(host->context, message.c_str());
        if (!loopback) for (const auto& ip : Server::addresses()) {
            auto url = "LAN http://" + ip + ":" + std::to_string(port) + "/";
            host->log(host->context, url.c_str());
        }
    }
    if (server.hasSubscribers()) {
        const auto pose = tracker.sample(*geo, now);
        std::lock_guard<std::mutex> lock(mutex);
        player = pose;
    } else if (player.valid) {
        tracker = {};
        std::lock_guard<std::mutex> lock(mutex);
        player = {};
    }
    if (wantTexture.exchange(false)) {
        auto bytes = std::make_shared<std::string>();
        const auto size = geo->v1.map_texture(tamriel, nullptr, 0);
        if (size && size <= 128u * 1024 * 1024) {
            bytes->resize(size);
            if (geo->v1.map_texture(tamriel, reinterpret_cast<uint8_t*>(bytes->data()), size) != size)
                bytes->clear();
        }
        if (bytes->empty()) host->log(host->context, "Unable to read Tamriel's world map texture.");
        std::lock_guard<std::mutex> lock(mutex);
        texture = bytes;
    }
    if (viewed.exchange(false)) {
        int32_t ms = period;
        settings->get(host->context, "interval", &ms);
        if (period != ms || now >= idle) due = now;
        period = ms;
        idle = now + std::chrono::milliseconds(period * 3);
    }
    if (now < idle && now >= due) {
        sample(period);
        due += std::chrono::milliseconds(period);
        if (due <= now) due = now + std::chrono::milliseconds(period);
    }
    std::unordered_set<uint32_t> ids;
    {
        std::lock_guard<std::mutex> lock(mutex);
        ids.swap(requested);
    }
    for (auto id : ids) {
        if (!latest || !latest->ids.count(id)) continue;
        auto data = inspect(id);
        std::lock_guard<std::mutex> lock(mutex);
        inspections[id] = data;
    }
}

template<class T> static const T* service(const char* name, uint32_t minor) {
    return static_cast<const T*>(host->import_service(host->context, name, 1, minor, sizeof(T)));
}
} // namespace atlas

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* game, VibCallbacks* callbacks) {
    using namespace atlas;
    if (game->abi != VIB_MOD_ABI || game->size < sizeof(VibHost) || callbacks->size < sizeof(VibCallbacks)) return 0;
    host = game;
    actors = service<VibActorService11>(VIB_ACTORS_SERVICE_ID, 1);
    details = service<VibActorDetailsService11>(VIB_ACTOR_DETAILS_SERVICE_ID, 1);
    geo = service<VibGeographyService11>(VIB_GEOGRAPHY_SERVICE_ID, 1);
    settings = service<VibSettingsService>(VIB_SETTINGS_SERVICE_ID, 0);
    if (!actors || !details || !geo || !settings) return 0;
    if (auto text = game->get_config(game->context, "server", "port")) {
        char* end;
        long number = std::strtol(text, &end, 10);
        if (*end || number < 1024 || number > 65535) return 0;
        port = int(number);
    }
    auto local = game->get_config(game->context, "server", "loopback");
    loopback = local && std::string(local) == "1";
    const VibSettingOption interval{"interval", "NPC update interval", " ms", 250, 10000, 250, 1000};
    if (!settings->add(game->context, &interval)) return 0;
    callbacks->on_event = event;
    callbacks->on_frame = frame;
    callbacks->on_suspend = suspend;
    callbacks->on_unload = suspend;
    return 1;
}

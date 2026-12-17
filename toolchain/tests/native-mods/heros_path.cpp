#include "NativeMods/ModSettings.h"
#include "NativeMods/NativeMods.h"
#include "Port/SettingsUI/MapPolyline.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace
{
using namespace NativeMods;
constexpr auto id = "gameplay.heros-path";
constexpr unsigned cyrodiil = 0x3c, bruma = 0x1c318;
VibMapFrame player{};
unsigned command;
float scrub;
VibMapPlayback playback{};
bool controls;
bool visible, marked;
float markerX, markerY, progress, opacity, width;

std::vector<VibMapPoint> path;
std::vector<uint8_t> bytes;
unsigned savedSchema, travel;
std::vector<VibMapIcon> current, replayed;
bool historical;
float phase = -1, pulseX, pulseY;

void check(bool ok, const char* message)
{
    if (!ok)
        throw std::runtime_error(message);
}

int VIB_MOD_CALL lookup(const char* file, uint32_t local, VibForm* form)
{
    if (!std::strcmp(file, "Optional City.esp") && local == 0x1234)
    {
        *form = {0x05001234, 0};
        return 1;
    }
    if (std::strcmp(file, "Oblivion.esm"))
        return 0;
    *form = {local, 0};
    return 1;
}

bool draw(const VibMapLayer& layer)
{
    check(!visible && layer.map_id == cyrodiil && layer.units == 8, "unexpected map submission");
    visible = true;
    marked = layer.marker != 0;
    markerX = layer.marker_x;
    markerY = layer.marker_y;
    progress = layer.progress;
    opacity = layer.opacity;
    width = layer.width;
    check(!layer.title && !layer.hint_count, "hotkey strip still present");
    path.resize(layer.count);
    if (layer.count)
        std::memcpy(path.data(), layer.points, layer.count * sizeof(VibMapPoint));
    return true;
}

void frame(float dt = .05f, unsigned action = 0, unsigned buttons = 0)
{
    ++player.frame;
    player.seconds = dt;
    player.buttons = buttons;
    command = action;
    PollShortcuts();
    Frame(true);
}

void walk(int n, float dx, float dy, float dt = .05f)
{
    for (int i = 0; i < n; ++i)
    {
        player.x += dx;
        player.y += dy;
        frame(dt);
    }
}

void map(bool open)
{
    player.paused = open;
    player.map_id = open ? cyrodiil : 0;
    frame();
}

void setting(const char* key, int value)
{
    auto rows = MenuPackages();
    for (auto& row : rows)
        if (row.id == id)
        {
            for (auto& option : row.options)
                if (option.key == key)
                {
                    option.value = value;
                    ApplyMenu(rows);
                    frame();
                    return;
                }
        }
    throw std::runtime_error("missing F11 option");
}

std::vector<uint8_t> saved()
{
    bytes.clear();
    WriteRecords([](const char* owner, uint32_t schema, const uint8_t* data, uint32_t n) {
        if (!std::strcmp(owner, id))
        {
            bytes.assign(data, data + n);
            savedSchema = schema;
        }
    });
    return bytes;
}

void load(const std::vector<uint8_t>& payload = {}, unsigned schema = 1)
{
    ClearPendingRecords();
    if (!payload.empty())
    {
        std::vector<uint8_t> record{uint8_t(std::strlen(id))};
        record.insert(record.end(), id, id + std::strlen(id));
        record.insert(record.end(), payload.begin(), payload.end());
        check(StageRecord(schema, record.data(), uint32_t(record.size())), "could not stage co-save");
    }
    FinishLoad(true);
    Dispatch({sizeof(VibEvent), uint32_t(payload.empty() ? VIB_EVENT_NEW_GAME : VIB_EVENT_GAME_LOADED)});
}

void checkProjection()
{
    // A long dense curve should take few calls to draw, independently of
    // direction or axis. Verify the error against every original sample.
    std::vector<VibMapPoint> curve;
    for (int i = 0; i < 10000; ++i)
    {
        const double a = i * .002;
        curve.push_back({int16_t(4000 * std::sin(a)), int16_t(1700 * std::cos(a)), unsigned(i)});
    }
    unsigned first = 0, calls = 0;
    settingsui::MapSegments(curve.data(), unsigned(curve.size()), .09f, -.07f, [&](unsigned a, unsigned b) {
        check(a == first && b > a, "visual gap in continuous path");
        first = b;
        ++calls;
        const double dx = (curve[b].x - curve[a].x) * .09, dy = (curve[b].y - curve[a].y) * -.07;
        const double len = dx * dx + dy * dy;
        for (unsigned i = a + 1; i < b; ++i)
        {
            const double x = (curve[i].x - curve[a].x) * .09, y = (curve[i].y - curve[a].y) * -.07;
            const double t = std::clamp((x * dx + y * dy) / len, 0., 1.);
            check(std::hypot(x - t * dx, y - t * dy) <= .301, "oversimplified a bend");
        }
    });
    check(first + 1 == curve.size() && calls < curve.size() / 10, "dense curve not condensed");
    const VibMapPoint turns[] = {{0, 0, VIB_MAP_MOVE},     {5, 0, 1},     {20, 0, 2},   {5, 0, 3},
                                 {100, 200, VIB_MAP_MOVE}, {100, 200, 4}, {100, 220, 5}};
    std::vector<std::pair<unsigned, unsigned>> spans;
    settingsui::MapSegments(turns, 7, 1, -1, [&](unsigned a, unsigned b) { spans.emplace_back(a, b); });
    check(spans == std::vector<std::pair<unsigned, unsigned>>{{0, 2}, {2, 3}, {4, 6}}, "merged a U-turn or a pen lift");
}

void checkHistory(const std::vector<uint8_t>& legacy)
{
    const VibMapIcon known{120, 180, 2, 1}, found{120, 180, 2, 2}, town{500, 330, 3, 2};
    const VibMapIcon first{200, 40, VIB_MAP_QUEST, 1}, door{-180, 400, VIB_MAP_QUEST, 2};
    auto has = [](VibMapIcon icon) {
        return std::any_of(replayed.begin(), replayed.end(),
                           [&](auto row) { return !std::memcmp(&row, &icon, sizeof(icon)); });
    };
    auto seek = [](float fraction) {
        scrub = fraction;
        frame(0, VIB_MAP_SEEK);
        check(phase < 0, "seek replayed an arrival");
    };
    load();
    player.world_id = cyrodiil;
    player.parent_id = 0;
    player.x = player.y = 0;
    current = {first};
    map(false);
    walk(10, 8, 0);
    current = {first, known, door};
    frame();
    walk(10, 8, 0);
    current = {found, door};
    frame();
    walk(10, 8, 0);
    current = {town};
    frame();
    walk(10, 8, 0);
    const auto record = saved();
    check(savedSchema == 2, "missing icon history");
    load(record, 2);
    map(true);
    check(!historical && !marked, "full route overrode live icons");
    seek(0);
    check(historical && replayed.size() == 1 && has(first), "future marker or quest leaked");
    seek(.25f);
    check(replayed.size() == 3 && has(first) && has(known) && has(door), "known location or multiple targets");
    seek(.5f);
    check(replayed.size() == 2 && has(found) && has(door), "discovery or changed target");
    seek(.9f);
    check(replayed.size() == 1 && has(town), "removed location or cleared targets");
    seek(.3f);
    check(has(known) && !has(found) && has(first) && !has(town), "seeking back kept future state");
    frame(0, VIB_MAP_TOGGLE);
    check(!historical && !visible, "hide left historical icons active");
    frame(0, VIB_MAP_TOGGLE);
    seek(.3f);
    map(false);
    check(!historical && saved() == record, "closing map changed history");

    // Different doors of an interior can be farther apart than a teleport.
    player.world_id = 0;
    frame();
    player.x = -60000;
    player.world_id = cyrodiil;
    frame();
    walk(10, 8, 0);
    map(true);
    seek(.79f);
    frame(.1f, VIB_MAP_PLAY);
    check(marked && markerX < -59000 && phase < 0, "cave exit emitted magic");
    // A real travel event survives the intervening paused frames and load.
    ++travel;
    player.x = 32000;
    player.y = -8000;
    map(false);
    const auto arrived = saved();
    load(arrived, 2);
    map(true);
    check(playback.duration_ms == 3150 && path.back().x == 4000, "stationary arrival missing");
    seek(.78f);
    frame(.1f, VIB_MAP_PLAY);
    check(phase == 0 && pulseX == 32000 && pulseY == -8000 && markerX == pulseX, "missed teleport");
    frame(.1f);
    check(phase > 0 && phase < 1, "arrival did not animate");
    seek(.9f);
    seek(.78f);
    frame(.1f, VIB_MAP_PLAY);
    check(phase == 0, "rewound travel did not fire again");
    walk(8, 0, 0, .1f);
    check(!marked && !historical && phase < 0, "end left replay active");
    load(legacy);
    map(false);
    walk(10, 8, 0);
    map(true);
    seek(.5f);
    check(historical && replayed.empty(), "invented icons on legacy route");
    seek(.95f);
    check(has(town), "missing migration baseline");
    auto corrupt = record;
    corrupt[14] = 5;
    load(corrupt, 2);
    map(false);
    walk(5, 8, 0);
    map(true);
    check(path.empty() && saved() == corrupt, "invalid event overwritten");
    // Stress icon rollover on a single compressed straight line. Retain
    // the original place and the right target set at the new time origin.
    load();
    current = {town};
    map(false);
    for (short i = 1; i <= 20; ++i)
    {
        current.resize(1);
        for (short x = 0; x < 512; ++x)
            current.push_back({x, i, VIB_MAP_QUEST, 1});
        walk(1, 8, 0);
    }
    const auto rolled = saved();
    check(savedSchema == 2 && rolled.size() <= VIB_MOD_MAX_SAVE_BYTES, "oversized event record");
    load(rolled, 2);
    map(true);
    check(path.size() >= 2 && playback.duration_ms > 0 && playback.duration_ms < 1000 &&
              path.back().x * 8 == int(player.x) && (path.back().x - path.front().x) * 50 == playback.duration_ms,
          "event rollover broke route");
    seek(0);
    check(has(town) && replayed.size() == 513 && !has({10, 20, VIB_MAP_QUEST, 1}), "lost rollover baseline");
    seek(.98f);
    check(has(town) && has({10, 19, VIB_MAP_QUEST, 1}), "lost retained targets");
    current.clear();
}

void run()
{
    checkProjection();
    DisplayHooks hooks{};
    hooks.clear = [] { visible = controls = false; };
    hooks.pressed = [](unsigned) { return false; };
    hooks.mapPlayback = [](const VibMapPlayback& state, float& fraction) {
        check(!controls && !std::strcmp(state.title, "Hero's Path"), "invalid journal controls");
        controls = true;
        playback = state;
        playback.title = nullptr;
        fraction = scrub;
        return int(command);
    };
    hooks.mapFrame = [](VibMapFrame& f) {
        f = player;
        return true;
    };
    hooks.mapDraw = draw;
    hooks.mapSnapshot = [](VibMapIcon* out) {
        std::copy(current.begin(), current.end(), out);
        return int(current.size());
    };
    hooks.mapTravel = [] { return travel; };
    hooks.mapReplay = [](const VibMapReplay* state) {
        historical = state != nullptr;
        replayed.clear();
        phase = -1;
        if (state)
        {
            if (state->count)
                replayed.assign(state->icons, state->icons + state->count);
            phase = state->pulse_phase;
            pulseX = state->pulse_x;
            pulseY = state->pulse_y;
        }
        return true;
    };
    Start([](const char* line) { std::puts(line); }, lookup, nullptr, nullptr, nullptr, nullptr, &hooks);
    load();
    player.world_id = cyrodiil;
    walk(80, 0, 0);
    check(!visible && saved().empty(), "recorded an idle player");
    // Same distance at three different speeds, with a long idle interval.
    walk(20, 16, 0);
    walk(40, 0, 0);
    walk(10, 32, 0);
    walk(40, 0, 8);
    map(true);
    check(visible && path.size() == 4 && path.back().flags == 3500 && controls && playback.expanded &&
              playback.position_ms == 3500,
          "pace or idle time");
    check(path[0].flags == VIB_MAP_MOVE && path[1].x == 40 && path[2].x == 80 && path[3].y == 40,
          "lost starting point, speed change or corner");
    const auto original = saved();
    check(original.size() == 32, "wrong record size");
    frame(0, VIB_MAP_PLAY);
    walk(10, 0, 0);
    check(marked && std::abs(markerX - 160) < .1f && markerY == 0, "walk interpolation");
    walk(15, 0, 0);
    check(std::abs(markerX - 480) < .1f && markerY == 0, "faster travel interpolation");
    walk(25, 0, 0);
    check(markerX == 640 && std::abs(markerY - 160) < .1f, "slower travel interpolation");
    frame(0, VIB_MAP_PLAY);
    const float paused = progress;
    walk(8, 0, 0);
    check(progress == paused && !playback.playing, "pause");
    scrub = 0;
    frame(0, VIB_MAP_SEEK);
    check(marked && !progress && !markerX, "seek to start");
    scrub = .5f;
    frame(0, VIB_MAP_SEEK);
    check(progress == .5f && markerX == 640 && markerY == 40, "seek by time");
    frame(0, VIB_MAP_PLAY);
    scrub = .75f;
    frame(.1f, VIB_MAP_SEEK);
    frame();
    check(!playback.playing && progress == .75f, "scrubbing while playing");
    scrub = 1;
    frame(0, VIB_MAP_SEEK);
    check(!marked && progress == 1 && saved() == original, "return to full route");
    frame(0, VIB_MAP_FASTER);
    frame(.1f, VIB_MAP_PLAY);
    check(std::abs(markerX - 64) < .1f, "double speed");
    frame(0, VIB_MAP_SLOWER);
    frame(0, VIB_MAP_TOGGLE);
    check(!visible, "hide");
    map(false);
    walk(4, 8, 0);
    map(true);
    check(!visible && saved() != original, "hiding must keep recording");
    player.gamepad = true;
    frame(.05f, 0, VIB_MAP_LEFT_STICK);
    frame();
    check(visible && controls, "controller toggle");
    frame(.05f, 0, VIB_MAP_FACE_Y);
    check(marked, "controller play");
    frame(.05f, 0, VIB_MAP_LEFT_STICK | VIB_MAP_UP);
    frame();
    check(visible && playback.speed == 2, "controller chord toggled visibility");
    player.gamepad = VIB_MAP_PAD_TRIANGLE;
    frame(.05f, 0, VIB_MAP_LEFT_STICK | VIB_MAP_DOWN);
    frame();
    check(visible && playback.speed == 1, "PlayStation speed");
    player.gamepad = VIB_MAP_PAD_X;
    frame(.05f, 0, VIB_MAP_LEFT_STICK | VIB_MAP_FACE_Y);
    frame();
    check(visible && !marked, "controller reset");
    player.gamepad = false;
    setting("width", 4);
    setting("opacity", 65);
    check(visible && !path.empty() && controls && width == 4 && std::abs(opacity - .65f) < .01f, "journal appearance");
    frame(0, VIB_MAP_TOGGLE);
    frame();
    check(!visible && controls && !playback.expanded, "missing expand button");
    frame(0, VIB_MAP_TOGGLE);
    frame();
    check(visible && controls && playback.expanded, "expand button failed");
    player.map_id = 0x9f18;
    frame();
    check(!visible && !controls, "drew on another world map");
    load(original);
    map(true);
    check(path.size() == 4 && saved() == original && !marked, "restored wrong save");

    // Visit a city, a building, an unrelated Tamriel child, a different
    // exterior and the original city. A teleport in that city also lifts the pen.
    player.world_id = bruma;
    player.parent_id = cyrodiil;
    player.x = -16384;
    map(false);
    walk(10, 0, 8);
    player.world_id = 0;
    walk(40, 32, -16);
    const auto inTown = saved();
    player.world_id = 0x568f;
    walk(80, -16, 16);
    player.world_id = 0x1804d;
    player.parent_id = 0;
    walk(40, 32, 0);
    player.world_id = bruma;
    walk(40, 0, 32); // known name with the wrong parent
    check(saved() == inTown, "interior or unrelated world recorded");
    player.parent_id = cyrodiil;
    frame();
    walk(10, 16, 0);
    player.x += 50000;
    frame();
    walk(10, -16, 0);
    map(true);
    check(path.size() == 10 && path.back().flags == 5000 && path[4].x * 8 == -16384, "city coordinates or duration");
    for (int i : {4, 6, 8})
        check(path[i].flags == (VIB_MAP_MOVE | path[i - 1].flags), "false connector");
    const auto travelled = saved();
    frame(0, VIB_MAP_PLAY);
    for (int i = 0; i < 14; ++i)
        frame(.25f);
    check(marked && path.size() == 5 && markerX == -16384 && markerY == 320, "replay linked separate worldspaces");
    frame(.25f);
    check(std::abs(markerY - 360) < .01f && markerX == -16384, "wrong town replay speed");
    unsigned refresh = 0;
    check(SetLiveEnabled(id, false, refresh), "disable failed");
    map(false);
    walk(100, 8, 8);
    map(true);
    check(!visible && saved() == travelled, "recording while disabled");
    load(original);
    check(SetLiveEnabled(id, true, refresh), "enable failed");
    frame();
    check(visible && path.size() == 4 && saved() == original, "live enable did not read current save");

    // All rendering rates see the same timed physics samples, including
    // duplicated positions on the frames between physics updates.
    load();
    player.world_id = 0x05001234;
    player.parent_id = cyrodiil;
    player.x = player.y = 0;
    map(false);
    for (int i = 0; i < 60; ++i)
    {
        frame(1.f / 120);
        walk(1, 8, 0, 1.f / 120);
    }
    auto quick = saved();
    check(quick.size() == 16, "modded town or high frame rate");
    VibMapPoint end{};
    std::memcpy(&end, quick.data() + 8, 8);
    check(end.x == 60 && end.flags == 1000, "mid-stride quicksave missed endpoint or time");
    walk(600, 0, 0, 1.f / 120);
    check(saved() == quick, "idle frames changed the save");
    ++player.frame;
    player.x += 40;
    frame();
    walk(4, -8, 0);
    map(true);
    check(path.size() == 4 && path[2].flags == (VIB_MAP_MOVE | 1000) && path[3].flags == 1200, "skipped frame joined");

    load();
    map(false);
    walk(500, 8, 0, .1f);
    map(true);
    check(path.size() == 5 && path.back().flags == 50000, "long straight stretch lost duration");
    for (unsigned i = 1; i < path.size(); ++i)
        check(path[i].flags - (path[i - 1].flags & ~VIB_MAP_MOVE) <= 16000, "unbounded time delta");
    load(saved());
    frame();
    check(path.size() == 5, "long recording rejected on reload");

    for (unsigned schema : {1u, 2u})
    {
        auto invalid = original;
        if (schema == 1)
            invalid.pop_back();
        load(invalid, schema);
        map(false);
        walk(20, 24, 0);
        map(true);
        check(visible && path.empty() && saved() == invalid, "overwrote damaged or newer record");
    }
    auto invalid = original;
    const uint32_t impossibleTime = 0x7fffffffu;
    std::memcpy(invalid.data() + invalid.size() - 4, &impossibleTime, 4);
    load(invalid);
    map(false);
    walk(10, 8, 0);
    map(true);
    check(visible && path.empty() && saved() == invalid, "overwrote an out-of-range timestamp");
    load();
    map(true);
    check(visible && path.empty() && saved().empty(), "new game leaked history");
    std::vector<VibMapPoint> full(VIB_MAP_MAX_POINTS);
    for (unsigned i = 0; i < full.size(); ++i)
        full[i] = {int16_t(i % 200), 0, i ? i * 100 : VIB_MAP_MOVE};
    std::vector<uint8_t> packed(VIB_MOD_MAX_SAVE_BYTES);
    std::memcpy(packed.data(), full.data(), packed.size());
    load(packed);
    frame();
    check(visible && path.size() == full.size(), "could not load a full record");
    map(false);
    walk(10, 16, 0);
    map(true);
    check(visible && path.size() > 120000 && path.size() < full.size() && path.front().flags == VIB_MAP_MOVE &&
              path.back().x * 8 == int(player.x),
          "bounded history rollover");
    load(saved());
    frame();
    check(visible && path.size() > 120000 && playback.duration_ms > 0, "invalid rollover record");
    checkHistory(original);
}
} // namespace

int herosPath()
{
    try
    {
        run();
        std::puts("Hero's Path recording, playback, controls and co-saves passed");
        return 0;
    }
    catch (const std::exception& e)
    {
        std::fprintf(stderr, "Hero's Path: %s\n", e.what());
        return 1;
    }
}

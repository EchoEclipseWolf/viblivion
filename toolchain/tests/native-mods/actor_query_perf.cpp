#include "NativeMods/ActorQueries.h"
#include "NativeMods/NearbyQueries.h"
#include <limits>
#include <set>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using Clock = std::chrono::steady_clock;
static unsigned scans;
static unsigned tierVisits[4];
void scanFixture(void* ctx, NativeMods::ActorSink emit, uint32_t first, uint32_t last)
{
    ++scans;
    for (unsigned level = first; level <= last; ++level) {
        ++tierVisits[level];
        for (unsigned i = 0; i < 8192; ++i)
            emit(ctx, {1 + level * 8192 + i, 10 + i % 16, 20 + i % 3, level,
                       1 + i % 2, float(i), float(level), 0});
    }
}

static unsigned worldScans, enemyCalls;
static constexpr uint32_t weapon = VIB_RECORD('W','E','A','P');
void scanWorldFixture(void* ctx, NativeMods::ActorSink emit)
{
    ++worldScans;
    // Cross a hash-square and a cell boundary. Radius 11 includes an exact boundary
    // and rejects the NPC 12 units above us. Emit a duplicate persistent reference.
    emit(ctx, {20,7,20,0,1,-1,0,0,0});
    emit(ctx, {2,10,21,0,1,10,0,0,0});
    emit(ctx, {3,11,20,1,2,-5,0,0,0});
    emit(ctx, {4,12,20,4,0,0,0,0,weapon});
    emit(ctx, {4,12,20,4,0,0,0,0,weapon});
    emit(ctx, {5,10,20,2,1,-1,0,12,0});
    for (unsigned i = 0; i < 32768; ++i)
        emit(ctx, {100+i, 12, 20, 4, 0, float(i%256)*16+512, float(i/256)*16, 0, weapon});
}
bool enemyFixture(uint32_t id, uint32_t center) { ++enemyCalls; return id==3 && center==20; }

static double micros(Clock::time_point start) {
    return std::chrono::duration<double, std::micro>(Clock::now() - start).count();
}

static double p95(std::vector<double>& times) {
    std::sort(times.begin(), times.end());
    return times[times.size() * 95 / 100];
}

// A direct scan provides an independent reference for the spatial hash, its key and
// its frame invalidation. Deliberately move references and change hostility each frame.
static std::vector<VibActiveActor> referenceWorld;
static unsigned referenceFrame;
static void scanReference(void* context, NativeMods::ActorSink emit)
{
    for (const auto& row : referenceWorld) emit(context, row);
}
static bool isHostile(uint32_t id, uint32_t center)
{
    return (id + center + referenceFrame) % 3 == 0;
}

static int checkReferenceQueries()
{
    NativeMods::NearbyQueries cache;
    uint32_t seed = 294871;
    auto random = [&seed](unsigned limit) {
        seed = seed * 1664525u + 1013904223u;
        return (seed >> 8) % limit;
    };
    for (referenceFrame = 1; referenceFrame <= 8; ++referenceFrame) {
        referenceWorld.clear();
        for (unsigned i = 0; i < 900; ++i) {
            unsigned kind = i ? random(3) : VIB_ACTOR_NPC;
            referenceWorld.push_back({20+i, 7+random(3), 3, kind ? random(4) : 4, kind,
                float(int(random(2048))-1024), float(int(random(2048))-1024), float(int(random(128))-64),
                kind ? 0u : weapon});
        }
        for (unsigned i = 0; i < 180; ++i) {
            const auto& center = referenceWorld[random(referenceWorld.size())];
            VibNearbyQuery query{center.id, float(random(1700)), random(5), random(5),
                                 i%4 ? 0u : weapon, i%7 ? 0u : 8u};
            if (!center.kind && query.kind == VIB_NEARBY_ENEMY) continue;
            std::vector<uint32_t> expected, actual;
            for (const auto& row : referenceWorld) {
                if (row.id == center.id || (query.base_id && query.base_id != row.base_id) ||
                    (query.record_type && query.record_type != row.record_type) ||
                    row.process_level > query.min_process) continue;
                switch (query.kind) {
                    case VIB_NEARBY_NPC: if (row.kind != VIB_ACTOR_NPC) continue; break;
                    case VIB_NEARBY_CREATURE: if (row.kind != VIB_ACTOR_CREATURE) continue; break;
                    case VIB_NEARBY_ACTOR: if (!row.kind) continue; break;
                    case VIB_NEARBY_ENEMY: if (!row.kind || !isHostile(row.id, center.id)) continue; break;
                }
                if (std::hypot(double(row.x-center.x), double(row.y-center.y), double(row.z-center.z)) <= query.radius)
                    expected.push_back(row.id);
            }
            VibActorView view{};
            if (!cache.query(scanReference, isHostile, referenceFrame, query, view)) return 31;
            for (uint32_t j = 0; j < view.count; ++j) actual.push_back(view.rows[j].id);
            std::sort(actual.begin(), actual.end());
            if (actual != expected) return 32;
        }
    }
    // Zero distance includes a different colocated reference. A missing center is
    // distinct from a successful empty result, and becomes resolvable next frame.
    referenceWorld = {{20, 1, 1, 0, VIB_ACTOR_NPC}, {21, 2, 1, 4, 0}};
    VibNearbyQuery atPlayer{0, 0, VIB_NEARBY_ANY, VIB_PROCESS_ANY};
    VibActorView close{};
    if (!cache.query(scanReference, isHostile, ++referenceFrame, atPlayer, close) ||
        close.count != 1 || close.rows[0].id != 21) return 35;
    atPlayer.center_id = 22;
    if (cache.query(scanReference, isHostile, referenceFrame, atPlayer, close)) return 36;
    referenceWorld.push_back({22, 3, 1, 4, 0, 100, 0, 0});
    if (!cache.query(scanReference, isHostile, ++referenceFrame, atPlayer, close) || close.count) return 37;
    atPlayer.radius = -1;
    if (cache.query(scanReference, isHostile, referenceFrame, atPlayer, close)) return 38;

    NativeMods::ActorQueries actors;
    auto scan = [](void* ctx, NativeMods::ActorSink emit, uint32_t first, uint32_t last) {
        for (uint32_t tier = first; tier <= last; ++tier) {
            emit(ctx, {tier + 1, 0, 0, tier, VIB_ACTOR_NPC});
            if (tier == VIB_PROCESS_LOW) emit(ctx, {1, 0, 0, tier, VIB_ACTOR_NPC});
        }
    };
    VibActorView high{}, low{}, same{};
    if (!actors.query(scan, {VIB_PROCESS_HIGH}, high) || !actors.query(scan, {VIB_PROCESS_LOW}, low) ||
        !actors.query(scan, {VIB_PROCESS_HIGH}, same)) return 33;
    if (high.count != 1 || high.rows != same.rows || high.rows[0].id != 1 ||
        low.count != 4 || low.rows[0].process_level != VIB_PROCESS_HIGH) return 34;
    actors.invalidate();
    return high.generation != actors.current() ? 0 : 39;
}

int runActorLoad(const char* mode)
{
    if (std::string(mode) == "query-reference") return checkReferenceQueries();
    constexpr int frames = 240;
    if (std::string(mode) == "query-spatial") {
        NativeMods::NearbyQueries cache;
        std::vector<double> cold, warm, distinct;
        for (int frame = 1; frame <= frames; ++frame) {
            VibNearbyQuery q{0, 11, VIB_NEARBY_ANY, VIB_PROCESS_ANY, 0, 0};
            VibActorView v{}, repeated{};
            auto get = [&](VibActorView& out) { return cache.query(scanWorldFixture, enemyFixture, frame, q, out); };
            auto start = Clock::now();
            if (!get(v) || v.count != 3) return 10;
            cold.push_back(micros(start));
            start = Clock::now();
            for (unsigned i=0; i<100; ++i)
                if (!get(repeated) || repeated.rows != v.rows || v.count != repeated.count) return 11;
            warm.push_back(micros(start));
            q.kind=VIB_NEARBY_NPC;
            if (!get(v) || v.count!=1 || v.rows[0].id!=2) return 12;
            q.kind=VIB_NEARBY_ENEMY;
            if (!get(v) || v.count!=1 || v.rows[0].id!=3) return 13;
            q.radius=12;
            if (!get(v) || v.count!=1 || v.rows[0].id!=3) return 14;
            q.kind=VIB_NEARBY_ANY; q.radius=11; q.record_type=weapon;
            if (!get(v) || v.count!=1 || v.rows[0].id!=4) return 15;
            q.min_process=VIB_PROCESS_MIDDLE_HIGH;
            if (!get(v) || v.count) return 16;
            q.min_process=VIB_PROCESS_ANY; q.base_id=12;
            start = Clock::now();
            for (unsigned i=0; i<100; ++i) {
                q.center_id=100+i*7;
                if (!get(v) || v.count) return 17; // nearest other grid sample is 16 units away
            }
            distinct.push_back(micros(start));
            q.radius=std::numeric_limits<float>::max();
            if (!get(v) || v.count!=32768) return 18;
            q.radius=std::numeric_limits<float>::quiet_NaN();
            if (get(v)) return 19;
        }
        const auto c=p95(cold), w=p95(warm), d=p95(distinct);
        std::printf("32773 objects p95: cold spatial index %.2f us, 100 shared %.2f us, 100 distinct centers %.2f us; %u scans, %u hostility evaluations\n", c,w,d,worldScans,enemyCalls);
        if (worldScans != frames || enemyCalls != 3*frames) return 20;
#ifdef NDEBUG
        if (c > 10000 || w > 100 || d > 2000) return 21;
#endif
        return 0;
    }
    if (std::string(mode) == "query-packages") {
        NativeMods::Frame(false);
        if (scans) return 1;
        std::vector<double> times;
        for (int i = 0; i < frames; ++i) {
            auto start = Clock::now();
            NativeMods::Frame(true);
            times.push_back(micros(start));
        }
        const double elapsed95 = p95(times);
        std::printf("100 package frame callbacks including cold scan p95: %.2f us; scans %u\n", elapsed95, scans);
#ifdef NDEBUG
        if (elapsed95 > 5000) return 22;
#endif
        return scans == frames + 1 && tierVisits[0] == frames && tierVisits[3] == 1 && worldScans == frames && enemyCalls == 2*frames ? 0 : 2;
    }
    // Time separately what scales with world size and what scales with package count.
    NativeMods::ActorQueries cache;
    VibActorView first{}, other{};
    std::vector<double> cold, warm;
    VibActorQuery q{VIB_PROCESS_MIDDLE_HIGH, VIB_ACTOR_NPC, 0, 21};
    for (int frame = 0; frame < frames; ++frame) {
        cache.invalidate();
        auto start = Clock::now();
        if (!cache.query(scanFixture, q, first)) return 3;
        cold.push_back(micros(start));
        start = Clock::now();
        for (int i = 0; i < 100; ++i) {
            if (!cache.query(scanFixture, q, other) || first.rows != other.rows ||
                other.count != first.count || other.generation != first.generation) return 4;
        }
        warm.push_back(micros(start));
        VibActorQuery different{VIB_PROCESS_LOW, VIB_ACTOR_CREATURE, 13, 0};
        if (!cache.query(scanFixture, different, other) || !other.count || other.rows == first.rows) return 5;
        for (uint32_t i = 0; i < other.count; ++i)
            if (other.rows[i].base_id != 13 || other.rows[i].kind != VIB_ACTOR_CREATURE) return 6;
    }
    const double cold95 = p95(cold), hot95 = p95(warm);
    std::printf("32768 actors, p95 cold scan + filter %.2f us; 100 cached queries %.2f us; scans %u\n", cold95, hot95, scans);
    if (scans != frames * 2 || tierVisits[0] != frames || tierVisits[3] != frames) return 7;
#ifdef NDEBUG
    // 0.10 ms for the whole burst. The scan count and pointer identity gates also run in Debug.
    if (hot95 > 100 || cold95 > 5000) return 8;
#endif
    return 0;
}

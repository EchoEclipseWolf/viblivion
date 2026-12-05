#include "viblivion_world.h"
#include <algorithm>
#include <chrono>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <thread>

static const VibActorService11* actors;
static const VibHost* host;
static int frames;
static const VibWorldService* world;
static bool realWorld;
using Clock = std::chrono::steady_clock;
static double elapsed(Clock::time_point start) {
    return std::chrono::duration<double,std::micro>(Clock::now()-start).count();
}
static VibActorView previous{};

static void require(bool condition) { if (!condition) std::abort(); }

static void VIB_MOD_CALL frame()
{
    VibActorQuery q{VIB_PROCESS_MIDDLE_HIGH, VIB_ACTOR_NPC, 0, 21};
    VibActorView first{}, second{};
    static std::vector<double> actorCold, spatialCold, spatialWarm;
    if (realWorld) { q.kind = VIB_ACTOR_ANY; q.cell_id = 0; }
    auto start = Clock::now();
    require(actors->query(&q, &first));
    const double firstActorTime = elapsed(start);
    require(actors->query(&q, &second));
    if (!realWorld) {
        VibNearbyQuery enemies{0, 11, VIB_NEARBY_ENEMY, VIB_PROCESS_ANY, 0, 0};
        VibActorView hostile{};
        require(world && world->nearby(&enemies, &hostile) && hostile.count == 1 && hostile.rows[0].id == 3);
        static float lastActorZ, lastEnemyZ;
        require(first.count && first.rows[0].z > lastActorZ && hostile.rows[0].z != lastEnemyZ);
        lastActorZ = first.rows[0].z;
        lastEnemyZ = hostile.rows[0].z;
    }
    if (realWorld && world) {
        if (frames < 180) actorCold.push_back(firstActorTime);
        VibNearbyQuery near{0,11,VIB_NEARBY_ANY,VIB_PROCESS_ANY,0,0};
        VibActorView local{}, cached{};
        start = Clock::now();
        require(world->nearby(&near, &local));
        if (frames < 180) spatialCold.push_back(elapsed(start));
        start = Clock::now();
        for (int i=0; i<100; ++i)
            require(world->nearby(&near, &cached) && cached.rows==local.rows && cached.count==local.count);
        if (frames < 180) spatialWarm.push_back(elapsed(start));
        if (frames == 179) {
            for (auto* times : {&actorCold,&spatialCold,&spatialWarm}) std::sort(times->begin(),times->end());
            char line[220];
            std::snprintf(line,sizeof(line),"world p95 us: actors %.2f spatial %.2f cached100 %.2f; MiddleHigh+ %u",
                          actorCold[171],spatialCold[171],spatialWarm[171],first.count);
            host->log(host->context,line);
        }
    }
    require(first.rows == second.rows && first.generation == actors->current_generation());
    require(first.generation != previous.generation);
    if (!frames) {
        if (host->get_config(host->context, "test", "fixture")) {
            require(first.count > 0);
            for (uint32_t i = 0; i < first.count; ++i)
                require(first.rows[i].kind == VIB_ACTOR_NPC && first.rows[i].cell_id == 21 &&
                        first.rows[i].process_level <= VIB_PROCESS_MIDDLE_HIGH);
            VibActorQuery all{VIB_PROCESS_LOW, 0, 0, 0};
            require(actors->query(&all, &second) && second.count == 32768);
            all.min_process = VIB_PROCESS_HIGH;
            require(actors->query(&all, &second) && second.count == 8192);
            all.min_process = 99;
            require(!actors->query(&all, &second) && !second.rows && !second.generation);
        } else {
            VibActorQuery all{VIB_PROCESS_LOW, 0, 0, 0};
            require(actors->query(&all, &second));
            char message[128];
            std::snprintf(message, sizeof(message), "world actor count %u", second.count);
            host->log(host->context, message);
        }
    }
    if (++frames == 240) host->log(host->context, "native frame verified");
    previous = first;
}

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* h, VibCallbacks* callbacks)
{
    if (callbacks->size < sizeof(*callbacks)) return 0;
    host = h;
    actors = static_cast<const VibActorService11*>(h->import_service(h->context, VIB_ACTORS_SERVICE_ID, 1, 1, sizeof(*actors)));
    if (!actors || actors->current_generation()) return 0;
    VibActorQuery q{};
    VibActorView out{};
    if (actors->query(&q, &out)) return 0;
    realWorld = !h->get_config(h->context, "test", "fixture");
    world = static_cast<const VibWorldService*>(h->import_service(h->context,VIB_WORLD_SERVICE_ID,1,0,sizeof(VibWorldService)));
    callbacks->on_frame = frame;
    return 1;
}

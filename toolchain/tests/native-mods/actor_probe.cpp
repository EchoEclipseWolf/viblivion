#include "viblivion_actors.h"
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <thread>

static_assert(offsetof(VibActorSnapshot, name) == 12 && sizeof(VibActorSnapshot) == 140,
              "Actor service major 1 must preserve the caller's snapshot layout");

static const VibHost* game;
static const VibActorService* actors;
static VibActorSnapshot previous;
static uint32_t lastNonPlayer;

static bool unavailable(uint32_t id)
{
    VibActorSnapshot result;
    std::memset(&result, 0x55, sizeof(result));
    const VibActorSnapshot empty{};
    return !actors->read(id, &result) && !std::memcmp(&result, &empty, sizeof(result));
}

static void VIB_MOD_CALL check(const VibEvent* event)
{
    if (event->kind == VIB_EVENT_HEALTH_DAMAGE) {
        if (event->actor_id != 0x14) lastNonPlayer = event->actor_id;
        return;
    }
    if (event->kind != VIB_EVENT_NEW_GAME && event->kind != VIB_EVENT_GAME_LOADED) return;
    bool workerDenied = false;
    std::thread worker([&] { workerDenied = unavailable(0x14); });
    worker.join();
    VibActorSnapshot player{};
    if (!workerDenied || !unavailable(0) || !unavailable(7) || !unavailable(0xfffffffe) ||
        actors->read(0x14, nullptr) || !actors->read(0x14, &player) ||
        player.base_id != 7 || player.name[sizeof(player.name) - 1] != '\0') {
        game->log(game->context, "actor access checks failed");
        return;
    }
    if (previous.base_id) {
        char line[200];
        std::snprintf(line, sizeof(line), "previous snapshot name=%s cell=%08X health=%.2f",
                      previous.name, previous.cell_id, previous.health);
        game->log(game->context, line);
    }
    previous = player;
    if (lastNonPlayer) {
        game->log(game->context, unavailable(lastNonPlayer) ? "old actor unavailable" : "old actor still present");
        lastNonPlayer = 0;
    }
    game->log(game->context, "actor access checks passed");
}

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks* callbacks)
{
    if (host->abi != VIB_MOD_ABI || host->size < sizeof(VibHost) || callbacks->size < sizeof(VibCallbacks)) return 0;
    game = host;
    actors = static_cast<const VibActorService*>(
        host->import_service(host->context, VIB_ACTORS_SERVICE_ID, 1, 0, sizeof(VibActorService)));
    if (!actors || !unavailable(0x14) ||
        host->import_service(host->context, VIB_ACTORS_SERVICE_ID, 1, 0, sizeof(VibActorService11) + 1) ||
        host->import_service(host->context, VIB_ACTORS_SERVICE_ID, 1, 2, sizeof(VibActorService)) ||
        host->import_service(host->context, VIB_ACTORS_SERVICE_ID, 2, 0, sizeof(VibActorService))) return 0;
    callbacks->on_event = check;
    return 1;
}

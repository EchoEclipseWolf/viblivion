#include "world_service.h"
#include <cstdio>

static const VibHost* game;
static const ExampleWorldService* world;

static void VIB_MOD_CALL observe(const VibEvent* event)
{
    char text[160];
    if (event->kind == VIB_EVENT_GAME_LOADED || event->kind == VIB_EVENT_NEW_GAME) {
        VibForm player{};
        if (!world->player_reference(&player)) { game->log(game->context, "player reference unavailable"); return; }
        std::snprintf(text, sizeof(text), "world entry %u, player %08X, form type %u",
                      world->world_entries(), player.id, player.type);
    } else if (event->kind == VIB_EVENT_HEALTH_DAMAGE) {
        std::snprintf(text, sizeof(text), "health damage actor=%08X attacker=%08X amount=%.2f",
                      event->actor_id, event->attacker_id, event->damage);
    } else return;
    game->log(game->context, text);
}

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks* callbacks)
{
    if (host->abi != VIB_MOD_ABI || host->size < sizeof(VibHost) || callbacks->size < sizeof(VibCallbacks)) return 0;
    game = host;
    world = static_cast<const ExampleWorldService*>(
        host->find_service(host->context, "example.world-framework", "world", 1, 1, sizeof(ExampleWorldService)));
    if (!world) { host->log(host->context, "requires the world service 1.1"); return 0; }
    callbacks->on_event = observe;
    return 1;
}

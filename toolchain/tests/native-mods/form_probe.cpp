#include "viblivion_mod.h"
#include <cstdio>

static const VibHost* game;

static void VIB_MOD_CALL checkForms(const VibEvent* event)
{
    if (event->kind != VIB_EVENT_GAME_LOADED) return;
    VibForm horse{}, orrery{};
    if (!game->lookup_form("DLCHorseArmor.esp", 0x5235, &horse) ||
        !game->lookup_form("DLCOrrery.esp", 0x11c3d2, &orrery)) {
        game->log(game->context, "test forms missing");
        return;
    }
    char message[128];
    std::snprintf(message, sizeof(message), "Horse Armor %08X type %u, Orrery %08X type %u",
                  horse.id, horse.type, orrery.id, orrery.type);
    game->log(game->context, message);
}

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks* callbacks)
{
    if (host->abi != VIB_MOD_ABI || host->size < sizeof(VibHost) || callbacks->size < sizeof(VibCallbacks)) return 0;
    game = host;
    callbacks->on_event = checkForms;
    return 1;
}

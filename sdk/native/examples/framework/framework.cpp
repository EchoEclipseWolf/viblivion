#include "world_service.h"
#include <cstddef>

static const VibHost* game;
static uint32_t entries;

static uint32_t VIB_MOD_CALL worldEntries() { return entries; }

static int VIB_MOD_CALL playerReference(VibForm* out)
{
    return game->lookup_form("Oblivion.esm", 0x14, out);
}

static void VIB_MOD_CALL observe(const VibEvent* event)
{
    if (event->kind == VIB_EVENT_GAME_LOADED || event->kind == VIB_EVENT_NEW_GAME) ++entries;
}

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks* callbacks)
{
    if (host->abi != VIB_MOD_ABI || host->size < offsetof(VibHost, get_config) || callbacks->size < sizeof(VibCallbacks)) return 0;
    game = host;
    static const ExampleWorldService world{worldEntries, playerReference};
    callbacks->on_event = observe;
    // Keep the original package-qualified name available to already shipped journals.
    return host->publish(host->context, "world", 1, 1, &world, sizeof(world)) &&
           host->publish(host->context, EXAMPLE_WORLD_SERVICE_ID, 1, 1, &world, sizeof(world));
}

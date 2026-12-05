#include "world_service.h"
#include "viblivion_luau_bindings.h"
#include <cstddef>

static const VibHost* game;
static uint32_t entries;

static uint32_t VIB_MOD_CALL worldEntries() { return entries; }

static int VIB_MOD_CALL playerReference(VibForm* out)
{
    return game->lookup_form("Oblivion.esm", 0x14, out);
}

static int VIB_MOD_CALL snapshot(void*, const VibLuauValue*, uint32_t argc, VibLuauReturn emit, void* output)
{
    if (argc) return 0;
    VibForm player{};
    const bool loaded = playerReference(&player) != 0;
    const VibLuauValue fields[] = {
        {VIB_LUAU_STRING, 7, 0, "entries"}, {VIB_LUAU_NUMBER, 0, double(entries)},
        {VIB_LUAU_STRING, 8, 0, "playerId"}, {uint32_t(loaded ? VIB_LUAU_NUMBER : VIB_LUAU_NIL), 0, double(player.id)}
    };
    const VibLuauValue record{VIB_LUAU_RECORD, 4, 0, nullptr, fields};
    return emit(output, &record);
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
    if (host->size >= sizeof(VibHost)) {
        const auto* bindings = static_cast<const VibLuauBindingsService*>(host->import_service(host->context,
            VIB_LUAU_BINDINGS_SERVICE_ID, 1, 0, sizeof(VibLuauBindingsService)));
        if (bindings && !bindings->add(host->context, EXAMPLE_WORLD_SERVICE_ID, 1, "snapshot", snapshot, nullptr)) return 0;
    }
    // Keep the original package-qualified name available to already shipped journals.
    return host->publish(host->context, "world", 1, 1, &world, sizeof(world)) &&
           host->publish(host->context, EXAMPLE_WORLD_SERVICE_ID, 1, 1, &world, sizeof(world));
}

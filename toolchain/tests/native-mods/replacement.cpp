#include "world_service.h"

static const VibHost* game;

// Distinct values make it observable which implementation the unmodified consumer called.
static uint32_t VIB_MOD_CALL entries() { return 101; }
static uint32_t VIB_MOD_CALL entriesV2() { return 202; }
static int VIB_MOD_CALL player(VibForm* out) { return game->lookup_form("Oblivion.esm", 0x14, out); }

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks*)
{
    game = host;
    static const ExampleWorldService v1{entries, player}, v2{entriesV2, player};
    return host->publish(host->context, EXAMPLE_WORLD_SERVICE_ID, 1, 2, &v1, sizeof(v1)) &&
           host->publish(host->context, EXAMPLE_WORLD_SERVICE_ID, 2, 0, &v2, sizeof(v2));
}

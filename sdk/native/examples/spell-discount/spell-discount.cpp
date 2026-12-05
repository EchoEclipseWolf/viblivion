#include "viblivion_gameplay.h"

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks*)
{
    if (host->abi != VIB_MOD_ABI || host->size < sizeof(VibHost)) return 0;
    const auto* gameplay = static_cast<const VibGameplayService*>(host->import_service(
        host->context, VIB_GAMEPLAY_SERVICE_ID, 1, 0, sizeof(VibGameplayService)));
    // A discount of 0% charges the normal cost. At 100% casting is free.
    const VibScaleOption discount{"Magicka discount", "%", 0, 100, 5, 50, 1.f, 0.f};
    return gameplay && gameplay->add_scale(host->context, VIB_PLAYER_SPELL_COST, &discount);
}

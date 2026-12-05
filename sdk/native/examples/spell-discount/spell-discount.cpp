#include "viblivion_actions.h"
#include "viblivion_settings.h"

namespace {
const VibSettingsService* settings;
int VIB_MOD_CALL discount(void* owner, const VibAction* cast, VibActionResult* result)
{
    // Oblivion spell type zero is a regular spell.
    if (cast->self_is_player && cast->spell_type == 0) {
        int32_t percent = 0;
        if (!settings->get(owner, "spell-cost", &percent)) return 0;
        result->amount *= (100 - percent) / 100.0;
    }
    return 1;
}
}

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks*)
{
    if (host->abi != VIB_MOD_ABI || host->size < sizeof(VibHost)) return 0;
    settings = static_cast<const VibSettingsService*>(host->import_service(host->context,
        VIB_SETTINGS_SERVICE_ID, 1, 0, sizeof(*settings)));
    const auto* actions = static_cast<const VibActionsService*>(host->import_service(host->context,
        VIB_ACTIONS_SERVICE_ID, 1, 0, sizeof(VibActionsService)));
    const VibSettingOption option{"spell-cost", "Magicka discount", "%", 0, 100, 5, 50};
    return settings && actions && settings->add(host->context, &option) &&
        actions->subscribe(host->context, VIB_ON_SPELL_COST_CALCULATION, discount, host->context);
}

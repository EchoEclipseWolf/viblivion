#include "viblivion_actions.h"
#include "viblivion_records.h"

static int VIB_MOD_CALL twice(void*, const VibAction*, VibActionResult* result)
{
    result->amount *= 2;
    return 1;
}

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks*)
{
    auto* a = static_cast<const VibActionsService*>(host->import_service(host->context, VIB_ACTIONS_SERVICE_ID, 1, 1, sizeof(VibActionsService)));
    auto* r = static_cast<const VibRecordsService*>(host->import_service(host->context, VIB_RECORDS_SERVICE_ID, 1, 0, sizeof(VibRecordsService)));
    return a && r && a->subscribe(host->context, VIB_ON_CARRY_CAPACITY, twice, nullptr) &&
        r->set(host->context, 42, VIB_RECORD_WEIGHT, 11) && r->set(host->context, 42, VIB_RECORD_VALUE, 20);
}

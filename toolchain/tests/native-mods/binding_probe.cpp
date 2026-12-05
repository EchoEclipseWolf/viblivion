#include "viblivion_luau_bindings.h"

static int VIB_MOD_CALL echo(void*, const VibLuauValue* args, uint32_t count, VibLuauReturn emit, void* out)
{
    for (uint32_t i = 0; i < count; ++i) if (!emit(out, &args[i])) return 0;
    return 1;
}

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks*)
{
    static const int table = 1;
    auto* service = static_cast<const VibLuauBindingsService*>(host->import_service(host->context,
        VIB_LUAU_BINDINGS_SERVICE_ID, 1, 0, sizeof(VibLuauBindingsService)));
    void* p = host->context;
    return service && host->publish(p, "fixture.values", 2, 3, &table, sizeof(table)) &&
        !service->add(p, "other.owner", 2, "echo", echo, nullptr) &&
        service->add(p, "fixture.values", 2, "echo", echo, nullptr) &&
        !service->add(p, "fixture.values", 2, "echo", echo, nullptr);
}

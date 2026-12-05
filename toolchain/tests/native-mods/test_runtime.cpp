#include "viblivion_runtime.h"

static void* VIB_MOD_CALL create(const VibHost* subject, const char*)
{
    subject->log(subject->context, subject->get_config(subject->context, "probe", "label"));
    return const_cast<VibHost*>(subject);
}

static int VIB_MOD_CALL event(void* instance, const VibEvent*)
{
    auto* subject = static_cast<const VibHost*>(instance);
    subject->log(subject->context, "external runtime event");
    return subject->get_config(subject->context, "probe", "keep_alive") != nullptr;
}

static void VIB_MOD_CALL destroy(void* instance)
{
    auto* subject = static_cast<const VibHost*>(instance);
    subject->log(subject->context, "external runtime instance released");
}

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks*)
{
    static const VibRuntimeService runtime{create, event, destroy};
    return host->publish(host->context, "test.runtime", 1, 2, &runtime, sizeof(runtime));
}

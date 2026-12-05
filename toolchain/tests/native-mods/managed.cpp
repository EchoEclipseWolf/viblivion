#include "viblivion_mod.h"
#include <cstdio>
#include <cstdlib>
static const VibHost* game;
struct Service { int (VIB_MOD_CALL *version)(); };
static const Service* dependency;
#ifndef REVISION
#define REVISION 1
#endif
static int VIB_MOD_CALL version() { return REVISION; }
static const Service service{version};
static void report(const char* phase) {
    char msg[100];
    std::snprintf(msg,sizeof(msg),"%s revision %d",phase,dependency ? dependency->version() : version());
    game->log(game->context,msg);
}
static void VIB_MOD_CALL stop() { report("retire"); }
static void VIB_MOD_CALL frame() { report("frame"); }
extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host,VibCallbacks* out)
{
    if (out->size < sizeof(*out)) return 0;
    game=host;
    out->on_unload=stop;
    out->on_frame=frame;
#ifdef CONSUMER
    dependency=static_cast<const Service*>(host->import_service(host->context,"fixture.framework",1,0,sizeof(Service)));
    if (!dependency) return 0;
    return !host->get_config(host->context,"test","fail");
#else
    return host->publish(host->context,"fixture.framework",1,0,&service,sizeof(service));
#endif
}

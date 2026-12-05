#include "viblivion_actor_details.h"
#include "viblivion_overlay.h"
#include "viblivion_settings.h"
#include "viblivion_world.h"
#include <limits>
#include <cstdio>
#include <cstring>

namespace
{
const VibWorldService* world;
const VibActorDetailsService* actors;
const VibShortcutService* keys;
const VibSettingsService12* settings;
const VibOverlayService* overlay;
void* owner;
int32_t visible;

void showActor(uint32_t id, bool attributes)
{
    float x, y, z, sx, sy;
    if (!actors->anchor(id, &x, &y, &z) || !overlay->project(x, y, z, &sx, &sy)) return;
    VibActorDetails details{};
    if (!actors->inspect(id, &details)) return;
    char title[160], resources[96], package[176];
    const char* name = details.actor.name[0] ? details.actor.name : "Unnamed";
    std::snprintf(title, sizeof(title), "Lv %u  %s", details.level, name);
    std::snprintf(resources, sizeof(resources), "HP %.0f   MP %.0f   Fatigue %.0f", details.actor.health,
                  details.magicka, details.fatigue);
    if (details.package_name[0])
        std::snprintf(package, sizeof(package), "%s / %s", details.package_type, details.package_name);
    else if (details.package_type[0])
        std::snprintf(package, sizeof(package), "%s", details.package_type);
    else if (details.package_id)
        std::snprintf(package, sizeof(package), "Package %08X", details.package_id);
    else
        std::snprintf(package, sizeof(package), "No active package");
    char mind[80], body[80];
    VibPanelLine lines[3];
    unsigned count = 0;
    if (attributes) {
        const float* a = details.attributes;
        std::snprintf(body, sizeof(body), "STR %.0f   END %.0f   AGI %.0f   SPD %.0f", a[0], a[5], a[3], a[4]);
        std::snprintf(mind, sizeof(mind), "INT %.0f   WIL %.0f   PER %.0f   LCK %.0f", a[1], a[2], a[6], a[7]);
        lines[count++] = {body, nullptr, -1};
        lines[count++] = {mind, nullptr, -1};
    }
    lines[count++] = {package, nullptr, -1};
    VibPanel panel{id, VIB_PANEL_ABOVE_POINT, sx, sy, title, resources, count, lines};
    overlay->panel(owner, &panel);
}

void VIB_MOD_CALL frame()
{
    if (keys->pressed(owner, "display")) settings->base.toggle(owner, "active");
    if (!visible) return;
    int32_t attributes = 0;
    settings->base.base.get(owner, "stats", &attributes);
    VibNearbyQuery query{0, std::numeric_limits<float>::max(), VIB_NEARBY_ACTOR, VIB_PROCESS_ANY, 0, 0};
    VibActorView view{};
    if (world->nearby(&query, &view))
        for (uint32_t i = 0; i < view.count; ++i)
            showActor(view.rows[i].id, attributes != 0);
}
void VIB_MOD_CALL stop() {}
} // namespace

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks* callbacks)
{
    if (callbacks->size < sizeof(*callbacks)) return 0;
    owner = host->context;
    const char* initial = host->get_config(owner, "defaults", "show");
    const VibSettingOption show{"active", "Show", "", 0, 1, 1, initial && std::strcmp(initial, "1") == 0};
    const VibSettingOption option{"stats", "Show attributes", "", 0, 1, 1, 0};
    world = static_cast<const VibWorldService*>(
        host->import_service(owner, VIB_WORLD_SERVICE_ID, 1, 0, sizeof(*world)));
    actors = static_cast<const VibActorDetailsService*>(
        host->import_service(owner, VIB_ACTOR_DETAILS_SERVICE_ID, 1, 0, sizeof(*actors)));
    overlay = static_cast<const VibOverlayService*>(
        host->import_service(owner, VIB_OVERLAY_SERVICE_ID, 1, 0, sizeof(*overlay)));
    keys = static_cast<const VibShortcutService*>(
        host->import_service(owner, VIB_SHORTCUTS_SERVICE_ID, 1, 0, sizeof(*keys)));
    if (!world || !actors || !overlay || !keys ||
        !keys->add(owner, "display", "Show or hide actor labels", VIB_ALT | VIB_F10))
        return 0;
    settings = static_cast<const VibSettingsService12*>(
        host->import_service(owner, VIB_SETTINGS_SERVICE_ID, 1, 2, sizeof(*settings)));
    if (!settings || !settings->base.base.add(owner, &show) || !settings->bind(owner, "active", vib_setting_integer, &visible) ||
        !settings->base.base.add(owner, &option)) return 0;
    callbacks->on_frame = frame;
    callbacks->on_unload = stop;
    return 1;
}

#include "viblivion_activity.h"
#include "viblivion_overlay.h"
#include "viblivion_settings.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <vector>

namespace
{
const VibActivityService* activity;
const VibShortcutService* keys;
const VibSettingsService12* settings;
const VibOverlayService* overlay;
void* owner;
bool byCalls, wasVisible;
int32_t visible;
int32_t includeNative;
uint64_t sequence;
size_t page;
constexpr size_t pageSize = 10;
std::vector<VibActivityRow> ranked;
char caption[112], values[pageSize][32];
VibPanelLine bars[pageSize];
VibPanel panel{1, VIB_PANEL_TOP_LEFT, .018f, .055f, "Script activity", caption, 0, bars};

uint64_t metric(const VibActivityRow& a) { return byCalls ? a.calls : a.self_ns; }

void rank(const VibActivitySample& sample)
{
    sequence = sample.sequence;
    ranked.clear();
    for (uint32_t i = 0; i < sample.count; ++i)
        if (includeNative || sample.rows[i].kind != VIB_ACTIVITY_NATIVE) ranked.push_back(sample.rows[i]);
    std::sort(ranked.begin(), ranked.end(), [](const VibActivityRow& a, const VibActivityRow& b) {
        if (metric(a) != metric(b)) return metric(a) > metric(b);
        const int cmp = std::strcmp(a.name, b.name);
        return cmp ? cmp < 0 : a.form_id < b.form_id;
    });
}

void populate(double seconds)
{
    panel.count = 0;
    if (ranked.empty()) {
        std::snprintf(caption, sizeof(caption), "%s",
                      seconds ? "No calls in this window" : "Sampling first second...");
        page = 0;
        return;
    }
    if (page * pageSize >= ranked.size()) page = 0;
    size_t first = page * pageSize, last = std::min(first + pageSize, ranked.size());
    std::snprintf(caption, sizeof(caption), "%s   /   %zu-%zu of %zu",
                  byCalls ? "Calls per second" : "Self time per second", first + 1, last, ranked.size());
    const double peak = double(metric(ranked.front()));
    for (size_t i = first; i < last; ++i) {
        const size_t n = i - first;
        const double value = double(metric(ranked[i]));
        if (byCalls)
            std::snprintf(values[n], sizeof(values[n]), "%.1f/s", value / seconds);
        else
            std::snprintf(values[n], sizeof(values[n]), "%.3f ms/s", value / seconds / 1e6);
        bars[n] = {ranked[i].name, values[n], peak ? float(value / peak) : 0.f};
    }
    panel.count = uint32_t(last - first);
}

void VIB_MOD_CALL frame()
{
    if (keys->pressed(owner, "display")) settings->base.toggle(owner, "active");
    const bool toggle = bool(visible) != wasVisible;
    wasVisible = visible != 0;
    if (toggle) page = 0;
    if (!visible) return;
    bool sort = keys->pressed(owner, "sort");
    bool next = keys->pressed(owner, "page");
    if (sort) {
        byCalls = !byCalls;
        page = 0;
    }
    if (next) ++page;
    VibActivitySample sample{};
    if (!activity->sample(&sample)) return;
    int32_t previous = includeNative;
    settings->base.base.get(owner, "native", &includeNative);
    if (previous != includeNative) page = 0;
    bool changed = previous != includeNative || toggle || sort || sequence != sample.sequence;
    if (changed) rank(sample);
    if (changed || next) populate(sample.seconds);
    overlay->panel(owner, &panel);
}

void VIB_MOD_CALL stop() { ranked.clear(); }
} // namespace

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks* callbacks)
{
    if (callbacks->size < sizeof(*callbacks)) return 0;
    owner = host->context;
    const char* initial = host->get_config(owner, "defaults", "show");
    const VibSettingOption show{"active", "Show", "", 0, 1, 1, initial && std::strcmp(initial, "1") == 0};
    const VibSettingOption option{"native", "Include C++ mod callbacks", "", 0, 1, 1, 0};
    activity = static_cast<const VibActivityService*>(
        host->import_service(owner, VIB_ACTIVITY_SERVICE_ID, 1, 0, sizeof(*activity)));
    keys = static_cast<const VibShortcutService*>(
        host->import_service(owner, VIB_SHORTCUTS_SERVICE_ID, 1, 0, sizeof(*keys)));
    overlay = static_cast<const VibOverlayService*>(
        host->import_service(owner, VIB_OVERLAY_SERVICE_ID, 1, 0, sizeof(*overlay)));
    if (!activity || !overlay || !keys || !keys->add(owner, "display", "Show or hide profiler", VIB_F10) ||
        !keys->add(owner, "sort", "Change ranking", VIB_CTRL | VIB_F10) ||
        !keys->add(owner, "page", "Next page", VIB_SHIFT | VIB_F10))
        return 0;
    settings = static_cast<const VibSettingsService12*>(
        host->import_service(owner, VIB_SETTINGS_SERVICE_ID, 1, 2, sizeof(*settings)));
    if (!settings || !settings->base.base.add(owner, &show) || !settings->bind(owner, "active", vib_setting_integer, &visible) ||
        !settings->base.base.add(owner, &option)) return 0;
    callbacks->on_frame = frame;
    callbacks->on_unload = stop;
    return 1;
}

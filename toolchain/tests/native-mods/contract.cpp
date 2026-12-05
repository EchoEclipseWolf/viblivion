#include "viblivion_mod.h"
#include <cstring>

static const VibHost* host;

static void VIB_MOD_CALL checkSaveContract(const VibEvent* e)
{
    if (e->kind != VIB_EVENT_GAME_LOADED) return;
    VibSaveData saved{};
    const char bytes[] = "payload";
    void* ctx = host->context;
    if (host->get_save_data(ctx, &saved) || !host->set_save_data(ctx, 4, bytes, sizeof(bytes))) return;
    if (host->set_save_data(ctx, 0, bytes, sizeof(bytes)) || host->set_save_data(ctx, 5, nullptr, 1) ||
        host->set_save_data(ctx, 5, bytes, VIB_MOD_MAX_SAVE_BYTES + 1)) return;
    if (!host->get_save_data(ctx, &saved) || saved.schema != 4 || saved.size != sizeof(bytes) ||
        std::memcmp(saved.data, bytes, sizeof(bytes))) return;
    if (!host->set_save_data(ctx, 5, saved.data, saved.size) || !host->get_save_data(ctx, &saved) ||
        saved.schema != 5 || std::memcmp(saved.data, bytes, sizeof(bytes))) return;
    if (host->set_save_data(ctx, 0, nullptr, 0) && !host->get_save_data(ctx, &saved))
        host->log(ctx, "save contract passed");
}

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* h, VibCallbacks* cb)
{
    auto find = [h](const char* provider, uint32_t major, uint32_t minor, uint32_t size) {
        return h->find_service(h->context, provider, "world", major, minor, size);
    };
    auto service = [h](const char* id, uint32_t major, uint32_t minor, uint32_t bytes) {
        return h->import_service(h->context, id, major, minor, bytes);
    };
    VibForm form{};
    VibSaveData saved{};
    host = h;
    cb->on_event = checkSaveContract;
    return find("example.world-framework", 1, 1, sizeof(void*) * 2)
        && !find("example.world-framework", 2, 0, 1)
        && !find("example.world-framework", 1, 2, 1)
        && !find("example.world-framework", 1, 0, 4096)
        && !find("another-provider", 1, 0, 1)
        && service("example.world", 1, 1, sizeof(void*) * 2)
        && !service("world", 1, 0, 1) // private package-qualified table
        && !service("example.world", 2, 0, 1) && !service("example.world", 1, 2, 1)
        && !service("example.world", 1, 0, 4096)
        && !h->lookup_form("Oblivion.esm", 0x14, &form)
        && !h->get_save_data(h->context, &saved) && !h->set_save_data(h->context, 0, nullptr, 0);
}

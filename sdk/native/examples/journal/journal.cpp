#include "world_service.h"
#include "viblivion_actors.h"
#include "viblivion_settings.h"
#include <cstdio>
#include <cstring>

static const VibHost* game;
static const ExampleWorldService* world;
static const VibActorService* actors;
static const VibSettingsService* settings;
static int32_t logDamage = 1;

// Schema 1 stored a one-byte count. Schema 2 stores a little-endian uint32.
static void recordVisit()
{
    VibSaveData record{};
    uint32_t visits = 0;
    if (game->get_save_data(game->context, &record)) {
        if (record.schema == 1 && record.size == 1) visits = record.data[0];
        else if (record.schema == 2 && record.size == 4) {
            for (unsigned i = 0; i < 4; ++i) visits |= uint32_t(record.data[i]) << (8 * i);
        } else {
            game->log(game->context, "preserving unreadable visit record");
            return;
        }
    }
    if (visits < UINT32_MAX) ++visits;
    uint8_t bytes[4];
    for (unsigned i = 0; i < 4; ++i) bytes[i] = static_cast<uint8_t>(visits >> (8 * i));
    if (game->set_save_data(game->context, 2, bytes, sizeof(bytes))) {
        char message[64];
        std::snprintf(message, sizeof(message), "visits in this save: %u", visits);
        game->log(game->context, message);
    }
}

static void VIB_MOD_CALL observe(const VibEvent* event)
{
    char text[384];
    uint32_t subject;
    if (event->kind == VIB_EVENT_GAME_LOADED || event->kind == VIB_EVENT_NEW_GAME) {
        recordVisit();
        VibForm player{};
        if (!world->player_reference(&player)) { game->log(game->context, "player reference unavailable"); return; }
        subject = player.id;
        std::snprintf(text, sizeof(text), "world entry %u, player %08X, form type %u",
                      world->world_entries(), player.id, player.type);
    } else if (event->kind == VIB_EVENT_HEALTH_DAMAGE) {
        if (settings) settings->get(game->context, "log-damage", &logDamage);
        if (!logDamage) return;
        subject = event->actor_id;
        std::snprintf(text, sizeof(text), "health damage actor=%08X attacker=%08X amount=%.2f",
                      event->actor_id, event->attacker_id, event->damage);
    } else return;
    VibActorSnapshot snapshot{};
    if (actors && actors->read(subject, &snapshot)) {
        const size_t used = std::strlen(text);
        std::snprintf(text + used, sizeof(text) - used, " name=\"%s\" base=%08X cell=%08X health=%.2f",
                      snapshot.name, snapshot.base_id, snapshot.cell_id, snapshot.health);
    }
    game->log(game->context, text);
}

extern "C" VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks* callbacks)
{
    if (host->abi != VIB_MOD_ABI || host->size < sizeof(VibHost) || callbacks->size < sizeof(VibCallbacks)) return 0;
    game = host;
    const char* setting = host->get_config(host->context, "events", "log_health_damage");
    if (setting && std::strcmp(setting, "true") && std::strcmp(setting, "false")) {
        host->log(host->context, "events.log_health_damage must be true or false");
        return 0;
    }
    logDamage = !setting || !std::strcmp(setting, "true");
    settings = static_cast<const VibSettingsService*>(host->import_service(host->context,
        VIB_SETTINGS_SERVICE_ID, 1, 0, sizeof(VibSettingsService)));
    const VibSettingOption damage{"log-damage", "Log health damage", "", 0, 1, 1, logDamage};
    if (settings && !settings->add(host->context, &damage)) return 0;
    world = static_cast<const ExampleWorldService*>(
        host->import_service(host->context, EXAMPLE_WORLD_SERVICE_ID, 1, 1, sizeof(ExampleWorldService)));
    if (!world) { host->log(host->context, "requires the world service 1.1"); return 0; }
    actors = static_cast<const VibActorService*>(
        host->import_service(host->context, VIB_ACTORS_SERVICE_ID, 1, 0, sizeof(VibActorService)));
    callbacks->on_event = observe;
    return 1;
}

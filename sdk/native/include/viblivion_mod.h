#ifndef VIBLIVION_MOD_H
#define VIBLIVION_MOD_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
#define VIB_MOD_EXPORT __declspec(dllexport)
#define VIB_MOD_CALL __cdecl
#else
#define VIB_MOD_EXPORT __attribute__((visibility("default")))
#define VIB_MOD_CALL
#endif

#define VIB_MOD_ABI 1u
#define VIB_MOD_MAX_SAVE_BYTES (1024u * 1024u)

typedef struct VibSaveData {
    uint32_t schema;
    uint32_t size;
    const uint8_t* data;
} VibSaveData;

typedef struct VibForm {
    uint32_t id;
    uint32_t type;
} VibForm;

enum {
    VIB_EVENT_GAME_LOADED = 1,
    VIB_EVENT_NEW_GAME = 2,
    VIB_EVENT_HEALTH_DAMAGE = 3
};

/* Records are borrowed for the duration of a main-thread callback. Damage is observational. */
typedef struct VibEvent {
    uint32_t size;
    uint32_t kind;
    uint32_t actor_id;
    uint32_t attacker_id; /* zero when there is no attacker */
    float damage;         /* signed value delivered by Actor::HandleHealthDamage */
} VibEvent;

typedef struct VibHost {
    uint32_t size;
    uint32_t abi;
    void* context;
    void (VIB_MOD_CALL *log)(void* context, const char* message);
    /* Initialization only. The provider owns the immutable table for the session. */
    int (VIB_MOD_CALL *publish)(void* context, const char* name, uint32_t major, uint32_t minor,
                               const void* table, uint32_t bytes);
    /* ABI 1 package-qualified lookup. Use import_service for service-based dependencies. */
    const void* (VIB_MOD_CALL *find_service)(void* context, const char* provider, const char* name,
                                            uint32_t major, uint32_t minor, uint32_t bytes);
    /* Events and frames. local_id is the low 24 bits of a record from an active ESM or ESP. */
    int (VIB_MOD_CALL *lookup_form)(const char* filename, uint32_t local_id, VibForm* result);
    /* Returns a session-lifetime string from this package's config.ini, or NULL if absent. */
    const char* (VIB_MOD_CALL *get_config)(void* context, const char* section, const char* key);
    /* Events and frames. Borrowed until this package writes again or the world changes. */
    int (VIB_MOD_CALL *get_save_data)(void* context, VibSaveData* result);
    /* Copies 1..VIB_MOD_MAX_SAVE_BYTES with a nonzero schema. (0, NULL, 0) clears the record. */
    int (VIB_MOD_CALL *set_save_data)(void* context, uint32_t schema, const void* data, uint32_t size);
    /* Resolve a declared service import by ID, exact major, minimum minor and table size. */
    const void* (VIB_MOD_CALL *import_service)(void* context, const char* id, uint32_t major,
                                              uint32_t min_minor, uint32_t min_bytes);
    /* Optional. Same as set_save_data for a complete buffer with an unchanged
       prefix. Only bytes [unchanged, size) are copied. Check size on older hosts. */
    int(VIB_MOD_CALL* set_save_buffer)(void* context, uint32_t schema, const void* data, uint32_t size,
                                       uint32_t unchanged);
} VibHost;

typedef struct VibCallbacks {
    uint32_t size;
    void (VIB_MOD_CALL *on_event)(const VibEvent* event);
    /* Optional. Once per game frame while a world is available, including paused menus. */
    void (VIB_MOD_CALL *on_frame)(void);
    /* Required for live=framework. End all work owned by this image before returning.
       Called consumer-first, outside event dispatch. Cached providers remain callable here. */
    void (VIB_MOD_CALL *on_unload)(void);
    /* Optional. Once when frame delivery stops on world exit or live disable.
       Release transient work here. No game queries until the next callback.
       Check size before assigning this field on older hosts. */
    void (VIB_MOD_CALL *on_suspend)(void);
} VibCallbacks;

/* Each module exports this symbol. Return nonzero once initialization succeeds. */
typedef int (VIB_MOD_CALL *VibModInit)(const VibHost*, VibCallbacks*);
#ifdef VIB_MOD_BUILD
VIB_MOD_EXPORT int VIB_MOD_CALL viblivion_mod_init_v1(const VibHost* host, VibCallbacks* callbacks);
#endif

#ifdef __cplusplus
}
#endif
#endif

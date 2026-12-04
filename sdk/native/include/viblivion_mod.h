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
    /* The provider must be a declared requirement. Major must match, minor and size are minima. */
    const void* (VIB_MOD_CALL *find_service)(void* context, const char* provider, const char* name,
                                            uint32_t major, uint32_t minor, uint32_t bytes);
    /* Use in an event callback. local_id is the low 24 bits of a record from an active ESM or ESP. */
    int (VIB_MOD_CALL *lookup_form)(const char* filename, uint32_t local_id, VibForm* result);
} VibHost;

typedef struct VibCallbacks {
    uint32_t size;
    void (VIB_MOD_CALL *on_event)(const VibEvent* event);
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

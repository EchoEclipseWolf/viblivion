#ifndef VIBLIVION_WORLD_H
#define VIBLIVION_WORLD_H
#include "viblivion_actors.h"

#define VIB_WORLD_SERVICE_ID "viblivion.world"
#define VIB_RECORD(a,b,c,d) ((uint32_t)(a) | ((uint32_t)(b)<<8) | ((uint32_t)(c)<<16) | ((uint32_t)(d)<<24))
enum VibNearbyKind { VIB_NEARBY_ANY, VIB_NEARBY_NPC, VIB_NEARBY_CREATURE, VIB_NEARBY_ENEMY, VIB_NEARBY_ACTOR };
enum { VIB_PROCESS_ANY = 4 }; /* Also matches objects without actor AI. */
typedef struct VibNearbyQuery {
    uint32_t center_id; /* 0 = player. The center itself is excluded. */
    float radius; /* inclusive 3D distance in game units */
    uint32_t kind, min_process, record_type, base_id; /* 0 = any record type/base */
} VibNearbyQuery;
typedef struct VibWorldService {
    int (VIB_MOD_CALL *nearby)(const VibNearbyQuery*, VibActorView*);
    uint64_t (VIB_MOD_CALL *current_generation)(void);
} VibWorldService;
/* world@1.1. Mutations run only during a frame callback, outside action hooks. */
typedef struct VibWorldService11
{
    VibWorldService base;
    /* Activate a live reference as the player. A nonzero expected_base_id must match. */
    int(VIB_MOD_CALL* activate)(uint32_t reference_id, uint32_t expected_base_id);
    /* Post a HUD notice through the ordinary message filters. */
    int(VIB_MOD_CALL* notify)(const char* text, float seconds);
    /* Start a timed EFSH visual on a loaded reference. */
    int(VIB_MOD_CALL* play_shader)(uint32_t reference_id, uint32_t shader_id, float seconds);
} VibWorldService11;
#endif

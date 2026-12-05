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
#endif

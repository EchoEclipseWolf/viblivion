#pragma once
#include "viblivion_mod.h"

#define VIB_GEOGRAPHY_SERVICE_ID "viblivion.geography"

typedef struct VibCellInfo {
    uint32_t world_id; /* zero for interiors */
    uint32_t interior;
    char name[128];
} VibCellInfo;

typedef struct VibWorldInfo {
    uint32_t parent_id;
    int32_t nw_x, nw_y, se_x, se_y; /* inclusive map cell coordinates */
    uint32_t width, height; /* usable texture dimensions */
    char name[128];
} VibWorldInfo;

typedef struct VibDoorLink {
    uint32_t id, target_id, target_cell_id;
    float x, y, z; /* position of the linked door in its cell */
} VibDoorLink;

/* Main-thread callbacks only. Strings use the game's encoding.
   Variable-length reads return the required count. Pass NULL to measure.
   doors copies up to capacity links. map_texture copies only if it fits. */
typedef struct VibGeographyService {
    int (VIB_MOD_CALL *cell)(uint32_t id, VibCellInfo* out);
    int (VIB_MOD_CALL *world)(uint32_t id, VibWorldInfo* out);
    uint32_t (VIB_MOD_CALL *doors)(uint32_t cell_id, VibDoorLink* out, uint32_t capacity);
    uint32_t (VIB_MOD_CALL *map_texture)(uint32_t world_id, uint8_t* dds, uint32_t bytes);
} VibGeographyService;

typedef struct VibActorPose {
    uint32_t id, cell_id;
    float x, y, z;
    float heading, north_rotation; /* radians. Add for clockwise bearing from map north. */
} VibActorPose;

/* ABI 1.1. Read a single actor without scanning process lists. ID 0 selects
   the player. Returns zero if no current or saved parent cell is available. */
typedef struct VibGeographyService11 {
    VibGeographyService v1;
    int (VIB_MOD_CALL *actor_pose)(uint32_t id, VibActorPose* out);
} VibGeographyService11;

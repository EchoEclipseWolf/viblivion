#pragma once
#include "viblivion_mod.h"

#define VIB_NAVIGATION_SERVICE_ID "viblivion.navigation"

/* Read-only, main-thread frame views. All IDs and coordinates belong to the
   loaded world. Point indices are zero-based slots local to their cell. */
enum VibPathFlags { VIB_PATH_PREFERRED = 1, VIB_PATH_DISABLED = 2 };
typedef struct VibPathPoint { uint32_t index, flags; float x, y, z; } VibPathPoint;
typedef struct VibPathEdge { uint32_t from, to_cell, to; float x, y, z; } VibPathEdge;
typedef struct VibPathReference { uint32_t point, ref_id; float x, y, z; } VibPathReference;
typedef struct VibPathCell { uint32_t id, grid_id, revision, point_slots; } VibPathCell;
typedef struct VibPathGraph {
    uint32_t point_count, edge_count, reference_count;
    const VibPathPoint* points;
    const VibPathEdge* edges;
    const VibPathReference* references;
} VibPathGraph;
typedef struct VibNavigationService {
    uint32_t (VIB_MOD_CALL *cells)(const VibPathCell** cells);
    int (VIB_MOD_CALL *read)(uint32_t cell_id, VibPathGraph* out);
} VibNavigationService;

#define VIB_NAVIGATION_EDIT_SERVICE_ID "viblivion.navigation-edit"
typedef struct VibNavigationEditService {
    /* Apply to currently attached endpoints. Readers observe edits by the next frame. */
    int (VIB_MOD_CALL *set_edge)(uint32_t cell, uint32_t point, uint32_t other_cell, uint32_t other_point, int enabled);
} VibNavigationEditService;

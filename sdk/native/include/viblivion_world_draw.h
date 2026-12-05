#pragma once
#include "viblivion_mod.h"

#define VIB_WORLD_DRAW_SERVICE_ID "viblivion.world-draw"
enum VibPrimitive { VIB_LINES = 1, VIB_TRIANGLES = 2 };
typedef struct VibDrawVertex { float x, y, z; uint32_t rgb; } VibDrawVertex;
/* During on_frame, begin a package-local group. 1 reuses cached geometry,
   2 opens a replacement, 0 rejects. Append complete line pairs or triangles,
   with RGB 0xRRGGBB per vertex. Finish atomically. Omitted groups expire. */
typedef struct VibWorldDrawService {
    int (VIB_MOD_CALL *begin)(void* owner, uint64_t id, uint32_t revision);
    int (VIB_MOD_CALL *append)(void* owner, uint32_t primitive, const VibDrawVertex* vertices, uint32_t count);
    int (VIB_MOD_CALL *finish)(void* owner);
    void (VIB_MOD_CALL *cancel)(void* owner);
} VibWorldDrawService;

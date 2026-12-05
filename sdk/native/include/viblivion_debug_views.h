#pragma once
#include "viblivion_mod.h"

#define VIB_DEBUG_VIEWS_SERVICE_ID "viblivion.debug-views"

enum VibDebugView { VIB_DEBUG_PATH_GRID = 1 };

typedef struct VibDebugViewService {
    /* Request an engine visualization for this frame from an on_frame callback.
       Simultaneous requests share the same geometry. */
    int (VIB_MOD_CALL *show)(uint32_t view);
} VibDebugViewService;

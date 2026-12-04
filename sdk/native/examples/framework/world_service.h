#pragma once
#include "viblivion_mod.h"

/* example.world-framework owns the "world" service and this ABI. */
typedef struct ExampleWorldService {
    uint32_t (VIB_MOD_CALL *world_entries)(void);
    int (VIB_MOD_CALL *player_reference)(VibForm* result);
} ExampleWorldService;

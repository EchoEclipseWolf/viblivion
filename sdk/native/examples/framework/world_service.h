#pragma once
#include "viblivion_mod.h"

#define EXAMPLE_WORLD_SERVICE_ID "example.world"

/* Shared contract for any implementation of the example.world service. */
typedef struct ExampleWorldService {
    uint32_t (VIB_MOD_CALL *world_entries)(void);
    int (VIB_MOD_CALL *player_reference)(VibForm* result);
} ExampleWorldService;

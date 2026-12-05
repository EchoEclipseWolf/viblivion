#pragma once
#include "viblivion_mod.h"

#define VIB_GAMEPLAY_SERVICE_ID "viblivion.gameplay"
enum { VIB_PLAYER_SPELL_COST, VIB_PLAYER_STRENGTH_CAPACITY, VIB_SCALE_COUNT };

typedef struct VibScaleOption {
    const char* label;
    const char* suffix;
    int32_t minimum, maximum, step, initial;
    float factor_at_minimum, factor_at_maximum;
} VibScaleOption;

typedef struct VibGameplayService {
    /* Initialization only, one option per target per modifier package. Copies the descriptor. */
    int (VIB_MOD_CALL *add_scale)(void* context, uint32_t target, const VibScaleOption* option);
} VibGameplayService;

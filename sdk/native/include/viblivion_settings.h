#pragma once
#include "viblivion_mod.h"

#define VIB_SETTINGS_SERVICE_ID "viblivion.settings"

typedef struct VibSettingOption {
    const char* key;
    const char* label;
    const char* suffix;
    int32_t minimum, maximum, step, initial;
} VibSettingOption;

typedef struct VibSettingsService {
    /* Register at initialization. The host copies all fields. */
    int (VIB_MOD_CALL *add)(void* context, const VibSettingOption* option);
    /* On the game thread, read a registered value after the menu commits. */
    int (VIB_MOD_CALL *get)(void* context, const char* key, int32_t* value);
} VibSettingsService;

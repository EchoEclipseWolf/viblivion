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

typedef struct VibSettingsService11 {
    VibSettingsService base;
    /* Flip a registered 0/1 setting during a frame and save the new value. */
    int (VIB_MOD_CALL *toggle)(void* context, const char* key);
} VibSettingsService11;

/* Read when write is zero, otherwise apply the requested value. Return success
   and the current value. The callback and user data live until mod unload. */
typedef int (VIB_MOD_CALL *VibSettingAccess)(void* user, int write, int32_t* value);
typedef struct VibSettingsService12 {
    VibSettingsService11 base;
    /* Bind a registered integer setting during init. Restores its saved value. */
    int (VIB_MOD_CALL *bind)(void* context, const char* key, VibSettingAccess access, void* user);
} VibSettingsService12;

static inline int VIB_MOD_CALL vib_setting_integer(void* user, int write, int32_t* value)
{
    int32_t* state = (int32_t*)user;
    if (write) *state = *value;
    else *value = *state;
    return 1;
}

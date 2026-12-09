#pragma once
#include "viblivion_mod.h"

#define VIB_MOD_PAGE_SERVICE_ID "viblivion.mod-page"
enum { VIB_PAGE_OPTION, VIB_PAGE_SECTION, VIB_PAGE_STATUS, VIB_PAGE_PROGRESS, VIB_PAGE_BUTTON, VIB_PAGE_TEXT };

typedef struct VibModPageService {
    /* Initialization only. OPTION places an existing setting, shortcut or scale by key.
       STATUS takes initial text, PROGRESS takes a label and fraction, TEXT takes label and default. */
    int (VIB_MOD_CALL *add)(void* owner, const char* key, uint32_t kind, const char* label, const char* text, double fraction);
    /* Update a status or progress row on the game thread. For progress, text is the current caption.
       Since 1.1, update a button label by passing its new text. */
    int (VIB_MOD_CALL *update)(void* owner, const char* key, const char* text, double fraction);
    /* Consume one button press. Poll in onFrame to respond while F11 is open. */
    int (VIB_MOD_CALL *pressed)(void* owner, const char* key);
    /* Current committed text. Borrowed until this setting changes or the package reloads. */
    const char* (VIB_MOD_CALL *text)(void* owner, const char* key);
} VibModPageService;

typedef struct VibModPageService12 {
    VibModPageService base;
    /* Place a registered numeric setting on the page. Pass NULL and zero for a slider,
       or one label per step (2 to 8) for a segmented selector. Labels are copied. */
    int (VIB_MOD_CALL *control)(void* owner, const char* key, const char* const* labels, uint32_t count);
} VibModPageService12;

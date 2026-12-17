#pragma once
#include "viblivion_mod.h"

#define VIB_OVERLAY_SERVICE_ID "viblivion.overlay"
#define VIB_SHORTCUTS_SERVICE_ID "viblivion.shortcuts"

/* A chord uses a game keyboard scan code plus zero or more modifiers. */
enum VibKey { VIB_F10 = 0x44, VIB_SHIFT = 256, VIB_CTRL = 512, VIB_ALT = 1024 };
typedef struct VibShortcutService {
    int(VIB_MOD_CALL* add)(void* context, const char* key, const char* label, uint32_t chord);
    int(VIB_MOD_CALL* pressed)(void* context, const char* key);
} VibShortcutService;

typedef struct VibShortcutService11
{
    VibShortcutService v10;
    int(VIB_MOD_CALL* held)(void* context, const char* key);
    /* The label is borrowed until the next label call. */
    const char*(VIB_MOD_CALL* label)(void* context, const char* key);
} VibShortcutService11;

typedef struct VibPanelLine {
    const char *label, *value;
    float fraction; /* [0,1] shows a bar; negative omits it */
} VibPanelLine;

enum VibPanelAnchor { VIB_PANEL_TOP_LEFT, VIB_PANEL_ABOVE_POINT };
typedef struct VibPanel {
    uint32_t id, anchor; /* stable package-local ID */
    float x, y;          /* normalized screen coordinates from top left */
    const char *title, *caption;
    uint32_t count;
    const VibPanelLine* lines;
} VibPanel;

typedef struct VibOverlayService {
    /* Project a world position, returning zero outside the camera frustum. */
    int(VIB_MOD_CALL* project)(float x, float y, float z, float* screen_x, float* screen_y);
    /* Submit once per frame. Copies bounded text and rows before returning. */
    int(VIB_MOD_CALL* panel)(void* context, const VibPanel* panel);
} VibOverlayService;

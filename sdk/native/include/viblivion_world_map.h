#pragma once
#include "viblivion_mod.h"

#define VIB_WORLD_MAP_SERVICE_ID "viblivion.world-map"
#define VIB_MAP_MAX_POINTS 131072u
#define VIB_MAP_MOVE 0x80000000u

/* Frame observations only. world_id is zero indoors. map_id is zero unless
   the world map page is in front. Positions are in exterior game units. */
typedef struct VibMapFrame
{
    uint32_t frame, world_id, parent_id, map_id;
    float seconds, x, y;
    uint32_t paused, gamepad, buttons;
} VibMapFrame;

/* The face button mapped to the game's Y action varies by driver. */
enum VibMapPad
{
    VIB_MAP_KEYBOARD = 0,
    VIB_MAP_PAD_Y = 1,
    VIB_MAP_PAD_TRIANGLE = 2,
    VIB_MAP_PAD_X = 3
};

enum VibMapButton
{
    VIB_MAP_LEFT_STICK = 1,
    VIB_MAP_FACE_Y = 2,
    VIB_MAP_LEFT = 4,
    VIB_MAP_RIGHT = 8,
    VIB_MAP_DOWN = 16,
    VIB_MAP_UP = 32
};

/* Compact, little-endian polyline. VIB_MAP_MOVE starts a new stroke.
   The low 31 bits are available for package data, e.g. time. */
typedef struct VibMapPoint
{
    int16_t x, y;
    uint32_t flags;
} VibMapPoint;

typedef struct VibMapHint
{
    const char *key, *action;
} VibMapHint;

typedef struct VibMapLayer
{
    uint32_t map_id, count;
    const VibMapPoint* points;
    float units, width, opacity; /* grid step, stroke width in dp, [0,1] */
    uint32_t rgb;
    uint32_t marker; /* optionally extend the last stroke to a marker in game units */
    float marker_x, marker_y;
    const char *title, *status; /* an empty title hides the whole legend */
    float progress; /* [0,1] */
    uint32_t hint_count;
    const VibMapHint* hints; /* up to six key/action pairs */
    uint32_t pad_chords; /* reserve left-stick click + D-pad while visible */
} VibMapLayer;

typedef struct VibWorldMapService
{
    int(VIB_MOD_CALL* frame)(VibMapFrame* out);
    /* Called from on_frame. The host copies the data and never creates map hit targets. */
    int(VIB_MOD_CALL* draw)(void* context, const VibMapLayer* layer);
} VibWorldMapService;

/* 1.1. The journal owns the controls and returns one action per frame.
   Seek uses a fraction in [0,1]. The route itself remains click-through. */
enum VibMapAction
{
    VIB_MAP_NONE,
    VIB_MAP_TOGGLE,
    VIB_MAP_PLAY,
    VIB_MAP_SLOWER,
    VIB_MAP_FASTER,
    VIB_MAP_SEEK
};
typedef struct VibMapPlayback
{
    uint32_t expanded, playing, position_ms, duration_ms;
    float speed;
    const char* title;
} VibMapPlayback;

typedef struct VibWorldMapService11
{
    VibWorldMapService v10;
    int(VIB_MOD_CALL* playback)(void* context, const VibMapPlayback* state, float* seek);
} VibWorldMapService11;

/* 1.2. Journal icons in eight-unit grid coordinates. Locations use the
   journal's icon index and state 1 (known) or 2 (discovered). Quest arrows
   use state 1 (direct) or 2 (through a door). No live reference is retained. */
#define VIB_MAP_MAX_ICONS 2048u
#define VIB_MAP_QUEST 99u
typedef struct VibMapIcon
{
    int16_t x, y;
    uint16_t type, state;
} VibMapIcon;

typedef struct VibMapReplay
{
    uint32_t map_id, count;
    const VibMapIcon* icons;
    float pulse_x, pulse_y, pulse_phase; /* game units, [0,1], negative disables */
} VibMapReplay;

typedef struct VibWorldMapService12
{
    VibWorldMapService11 v11;
    /* Returns count or -1 when unavailable. Supply VIB_MAP_MAX_ICONS entries. */
    int(VIB_MOD_CALL* snapshot)(VibMapIcon* out);
    /* Changes on fast travel and scripted relocation, including across menus. */
    uint32_t(VIB_MOD_CALL* travel_serial)(void);
    /* Replace journal icons for one frame only. An empty list hides all icons. */
    int(VIB_MOD_CALL* replay)(void* context, const VibMapReplay* state);
} VibWorldMapService12;

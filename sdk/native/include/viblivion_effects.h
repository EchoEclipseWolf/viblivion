#pragma once
#include "viblivion_mod.h"

#define VIB_EFFECTS_SERVICE_ID "viblivion.effects"
#define VIB_SCENE_PARTICLES_SERVICE_ID "viblivion.scene-particles"

enum VibEffectMode { VIB_EFFECT_REPLACE, VIB_EFFECT_APPEND, VIB_EFFECT_FALLBACK };
typedef struct VibEffectPoint { float x, y, z; } VibEffectPoint;
typedef struct VibEffectFrame {
    VibEffectPoint anchor;
    uint32_t world_id;
    float seconds, intensity;
    int restarted;
} VibEffectFrame;
typedef int (VIB_MOD_CALL *VibEffectCallback)(void* user, const char* slot, const VibEffectFrame* frame);
typedef struct VibEffectsService {
    /* One handler per package and slot, registered during initialization. */
    int (VIB_MOD_CALL *add)(void* owner, const char* slot, int32_t priority, unsigned mode,
                            VibEffectCallback callback, void* user);
    /* May change composition in on_frame before the next dispatch. */
    int (VIB_MOD_CALL *configure)(void* owner, const char* slot, int32_t priority, unsigned mode);
    /* Winning enabled replacement; optionally omit the calling package. NULL means engine default.
       Returned package ID is borrowed for this call's enclosing host callback. */
    const char* (VIB_MOD_CALL *winner)(void* owner, const char* slot, int omit_self);
    /* on_frame: drive "package.id:local_id" for this frame. Other packages may register handlers.
       The host sets restarted when a handler resumes. */
    int (VIB_MOD_CALL *emit)(void* owner, const char* local_id, const VibEffectFrame* frame);
} VibEffectsService;

typedef struct VibSceneSprite {
    VibEffectPoint position;
    float radius, opacity;
    uint32_t rgb;
    float u0, v0, u1, v1; /* Atlas rectangle, normally 0,0,1,1. */
} VibSceneSprite;
typedef struct VibSceneParticlesService {
    /* Effect callbacks submit camera-facing world-space sprites, grouped by Data-relative texture.
       Submissions expire on the next effect pass. Radius is in game units. */
    int (VIB_MOD_CALL *sprite)(void* owner, const char* texture, const VibSceneSprite* sprite);
    int (VIB_MOD_CALL *cast)(void* owner, VibEffectPoint from, VibEffectPoint to, VibEffectPoint* hit);
} VibSceneParticlesService;

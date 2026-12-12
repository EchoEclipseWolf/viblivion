#pragma once
#include "viblivion_actors.h"

#define VIB_ACTOR_DETAILS_SERVICE_ID "viblivion.actor-details"
typedef struct VibActorDetails {
    VibActorSnapshot actor;
    uint32_t level, package_id;
    float magicka, fatigue;
    float attributes[8]; /* STR, INT, WIL, AGI, SPD, END, PER, LCK */
    char package_name[128], package_type[40];
} VibActorDetails;
typedef struct VibActorDetailsService {
    int(VIB_MOD_CALL* inspect)(uint32_t id, VibActorDetails* details);
    /* Above the current 3D bound of an attached actor. */
    int(VIB_MOD_CALL* anchor)(uint32_t id, float* x, float* y, float* z);
} VibActorDetailsService;

typedef struct VibActorProfile {
    uint32_t level, class_id, services; /* TES4 AIDT service flags */
    uint32_t save_cell_id; /* saved parent, available even when detached */
    uint8_t guard, essential, dead;
    char name[128], class_name[128];
} VibActorProfile;

/* ABI 1.1. Profile is independent of the running package and attached 3D. */
typedef struct VibActorDetailsService11 {
    VibActorDetailsService v1;
    int(VIB_MOD_CALL* profile)(uint32_t id, VibActorProfile* result);
    /* 21 current values in TES4 actor value order, Armorer through Speechcraft. */
    int(VIB_MOD_CALL* skills)(uint32_t id, float values[21]);
} VibActorDetailsService11;

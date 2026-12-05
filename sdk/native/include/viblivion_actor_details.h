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

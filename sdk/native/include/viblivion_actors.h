#ifndef VIBLIVION_ACTORS_H
#define VIBLIVION_ACTORS_H

#include "viblivion_mod.h"

#define VIB_ACTORS_SERVICE_ID "viblivion.actors"

/* ABI 1 snapshot. IDs belong to the current world. Names use the game's text encoding. */
typedef struct VibActorSnapshot {
    uint32_t base_id;
    uint32_t cell_id;      /* zero if the actor has no parent cell */
    float health;          /* current engine value at the instant of the call */
    char name[128];        /* up to 127 bytes of the display name, NUL terminated */
} VibActorSnapshot;

typedef struct VibActorService {
    /* Main-thread event callbacks only. Copies into caller-owned storage.
       Returns zero and clears the output if the reference is unavailable. */
    int (VIB_MOD_CALL *read)(uint32_t reference_id, VibActorSnapshot* result);
} VibActorService;

#endif

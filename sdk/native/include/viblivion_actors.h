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

/* High is the most active tier. A minimum of MiddleHigh includes High. */
enum VibProcessLevel { VIB_PROCESS_HIGH, VIB_PROCESS_MIDDLE_HIGH, VIB_PROCESS_MIDDLE_LOW, VIB_PROCESS_LOW };
enum VibActorKind { VIB_ACTOR_ANY, VIB_ACTOR_NPC, VIB_ACTOR_CREATURE };

typedef struct VibActiveActor {
    uint32_t id, base_id, cell_id;
    uint32_t process_level, kind;
    float x, y, z;
    uint32_t record_type; /* four-character base record signature */
} VibActiveActor;

typedef struct VibActorQuery {
    uint32_t min_process, kind;
    uint32_t base_id, cell_id; /* zero matches any */
} VibActorQuery;

typedef struct VibActorView {
    uint64_t generation;
    uint32_t count;
    const VibActiveActor* rows;
} VibActorView;

/* Import viblivion.actors@1.1 for frame queries. ABI 1.0 readers retain their original prefix.
   A view borrows immutable host memory through the current frame or world transition.
   Check current_generation before using a retained view. Both calls require a main-thread callback. */
typedef struct VibActorService11 {
    VibActorService v1;
    int (VIB_MOD_CALL *query)(const VibActorQuery* query, VibActorView* result);
    uint64_t (VIB_MOD_CALL *current_generation)(void);
} VibActorService11;

#endif

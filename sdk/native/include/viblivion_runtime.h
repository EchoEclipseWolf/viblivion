#ifndef VIBLIVION_RUNTIME_H
#define VIBLIVION_RUNTIME_H

#include "viblivion_mod.h"

/* A runtime service receives the subject package's host and UTF-8 resource directory.
   create returns a new instance or NULL. A failed event retires only that instance.
   The host calls destroy once per successful create. Runtime tables live for the session. */
typedef struct VibRuntimeService {
    void* (VIB_MOD_CALL *create)(const VibHost* subject, const char* resources);
    int (VIB_MOD_CALL *on_event)(void* instance, const VibEvent* event);
    void (VIB_MOD_CALL *destroy)(void* instance);
} VibRuntimeService;

#endif

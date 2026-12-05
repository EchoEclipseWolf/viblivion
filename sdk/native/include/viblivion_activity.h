#pragma once
#include "viblivion_mod.h"

#define VIB_ACTIVITY_SERVICE_ID "viblivion.activity"
enum VibActivityKind { VIB_ACTIVITY_SCRIPT, VIB_ACTIVITY_LUAU, VIB_ACTIVITY_NATIVE };
typedef struct VibActivityRow {
    uint32_t kind, form_id;
    uint64_t calls, self_ns; /* completed executions, elapsed ns excluding nested executions */
    char name[128];
} VibActivityRow;

typedef struct VibActivitySample {
    uint64_t sequence;
    double seconds;
    uint32_t count;
    const VibActivityRow* rows;
} VibActivitySample;

typedef struct VibActivityService {
    /* Call during on_frame for each frame you need measurements. All consumers share
       one window. Zero seconds means warming up. Rows are borrowed for this callback. */
    int(VIB_MOD_CALL* sample)(VibActivitySample* result);
} VibActivityService;

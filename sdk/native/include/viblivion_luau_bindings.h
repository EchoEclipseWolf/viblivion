#pragma once
#include "viblivion_mod.h"

#define VIB_LUAU_BINDINGS_SERVICE_ID "viblivion.luau-bindings"

enum { VIB_LUAU_NIL, VIB_LUAU_BOOL, VIB_LUAU_NUMBER, VIB_LUAU_STRING, VIB_LUAU_ARRAY, VIB_LUAU_RECORD };
typedef struct VibLuauValue {
    uint32_t kind, count;
    double number; /* Also used for booleans (0 or 1). */
    const char* string; /* count bytes, including any embedded NULs. */
    const struct VibLuauValue* items; /* count entries. Records alternate string keys and values. */
} VibLuauValue;

/* Synchronously copies one return value. May be called several times, in return order. */
typedef int (VIB_MOD_CALL *VibLuauReturn)(void* output, const VibLuauValue* value);
typedef int (VIB_MOD_CALL *VibLuauMethod)(void* user, const VibLuauValue* args, uint32_t argc,
                                          VibLuauReturn emit, void* output);

typedef struct VibLuauBindingsService {
    /* During initialization attach a method to this provider's declared service and ABI major. */
    int (VIB_MOD_CALL *add)(void* context, const char* service, uint32_t major, const char* method,
                            VibLuauMethod call, void* user);
} VibLuauBindingsService;

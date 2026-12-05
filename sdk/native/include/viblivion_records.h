#pragma once
#include "viblivion_world.h"

#define VIB_RECORDS_SERVICE_ID "viblivion.records"
enum VibRecordField { VIB_RECORD_WEIGHT, VIB_RECORD_VALUE, VIB_RECORD_WEAPON_DAMAGE, VIB_RECORD_SPELL_COST, VIB_RECORD_FIELD_COUNT };
typedef struct VibRecord {
    uint32_t id, type, fields; /* fields is a bitmask indicating the valid values below. */
    double values[VIB_RECORD_FIELD_COUNT];
} VibRecord;
typedef struct VibRecordsService {
    /* Sorted winning plugin form IDs for a four-character record type. Copy before the next list call. */
    uint32_t (VIB_MOD_CALL *list)(void* owner, uint32_t type, const uint32_t** ids);
    int (VIB_MOD_CALL *read)(void* owner, uint32_t id, VibRecord* record);
    /* Package-owned absolute overrides. Last enabled package in activation order wins per field. */
    int (VIB_MOD_CALL *set)(void* owner, uint32_t id, uint32_t field, double value);
    int (VIB_MOD_CALL *clear)(void* owner, uint32_t id, uint32_t field);
} VibRecordsService;

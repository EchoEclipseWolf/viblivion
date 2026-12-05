#pragma once
#include "../../sdk/native/include/viblivion_actors.h"

namespace NativeMods
{
using Log = void (*)(const char*);
using LookupForm = decltype(VibHost::lookup_form);
using ReadActor = decltype(VibActorService::read);

// The co-save can also pass through a package's data on a build without a native loader.
using SaveWriter = void (*)(const char* id, uint32_t schema, const uint8_t* data, uint32_t size);
constexpr uint32_t MaxPackageId = 96;
constexpr uint32_t MaxRecordLength = 1 + MaxPackageId + VIB_MOD_MAX_SAVE_BYTES;
void WriteRecords(SaveWriter writer);
bool StageRecord(uint32_t schema, const uint8_t* record, uint32_t length);
void ClearPendingRecords();
void FinishLoad(bool success);

#if defined(TES4_PTR64) && !defined(__SWITCH__)
void Start(Log log, LookupForm lookup, ReadActor readActor);
void Dispatch(const VibEvent& event);
#else
inline void Start(Log, LookupForm, ReadActor) {}
inline void Dispatch(const VibEvent&) {}
#endif
}

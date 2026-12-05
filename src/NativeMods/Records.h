#pragma once
#include "../../sdk/native/include/viblivion_records.h"
#include <vector>

namespace NativeMods {
struct RecordHooks {
    void (*list)(uint32_t type, std::vector<uint32_t>& ids);
    bool (*read)(uint32_t id, VibRecord& record);
    void (*changed)(unsigned fields);
};
#if defined(TES4_PTR64) && !defined(__SWITCH__)
bool HasRecordField(unsigned field);
bool FindRecordEdit(uint32_t id, unsigned field, double& value);
#else
inline bool HasRecordField(unsigned) { return false; }
inline bool FindRecordEdit(uint32_t, unsigned, double&) { return false; }
#endif
}

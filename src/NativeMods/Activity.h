#pragma once
#include <stddef.h>
#include "../../sdk/native/include/viblivion_activity.h"

#if defined(TES4_PTR64) && !defined(__SWITCH__)
#include <atomic>
namespace NativeMods
{
extern std::atomic<uint64_t> recording;
void RememberFormName(const void* form, const char* name);
void CopyFormName(const void* form, char* out, size_t size);

class ActivityScope
{
  public:
    ActivityScope(uint32_t kind, const void* identity, uint32_t formId, const char* name)
        : epoch(recording.load(std::memory_order_relaxed))
    {
        if (epoch) begin(kind, identity, formId, name);
    }
    ~ActivityScope()
    {
        if (epoch) finish();
    }
    ActivityScope(const ActivityScope&) = delete;
    ActivityScope& operator=(const ActivityScope&) = delete;

  private:
    void begin(uint32_t kind, const void* identity, uint32_t formId, const char* name);
    void finish();
    uint64_t epoch, start, nested;
    const void* key;
    const char* label;
    uint32_t formId, source;
    ActivityScope* parent;
};
} // namespace NativeMods
#else
namespace NativeMods
{
inline void RememberFormName(const void*, const char*) {}
inline void CopyFormName(const void*, char* out, size_t size)
{
    if (size) *out = 0;
}
struct ActivityScope {
    ActivityScope(uint32_t, const void*, uint32_t, const char*) {}
};
} // namespace NativeMods
#endif

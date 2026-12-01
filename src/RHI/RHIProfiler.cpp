// Sampling profiler for the render thread (RHI_PROFILE=1): a background thread samples the instruction pointer
// of the thread that created the device every millisecond and writes a histogram to RHIProfile.txt at exit
// (addresses relative to the image base; toolchain\tools\rhi_profile.py resolves them with the linker map).
#include "RHI/RHI.h"

#include <stdio.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <string>
#include <string.h>

#ifdef _WIN32   // samples thread contexts
namespace rhi
{

static HANDLE s_hTarget, s_hThread;
static volatile LONG s_lStop;
static std::unordered_map<uint64_t, uint32_t>* s_pHist;
static uint64_t s_uiSamples;

static DWORD WINAPI SamplerThread(void*)
{
    timeBeginPeriod(1);
    while (!s_lStop)
    {
        Sleep(1);
        if (SuspendThread(s_hTarget) == (DWORD)-1)
            break;
        CONTEXT k;
        k.ContextFlags = CONTEXT_CONTROL;
        BOOL bOk = GetThreadContext(s_hTarget, &k);
        ResumeThread(s_hTarget);  // before touching the heap: the target may hold the heap lock
        if (bOk)
        {
            uint64_t rip = k.Rip;
            (*s_pHist)[rip]++;
            s_uiSamples++;
        }
    }
    timeEndPeriod(1);
    return 0;
}

static void WriteProfile()
{
    if (!s_hThread)
        return;
    InterlockedExchange(&s_lStop, 1);
    WaitForSingleObject(s_hThread, 2000);
    FILE* f = fopen("RHIProfile.txt", "w");
    if (!f)
        return;
    std::vector<std::pair<uint64_t, uint32_t>> k(s_pHist->begin(), s_pHist->end());
    std::sort(k.begin(), k.end(), [](const std::pair<uint64_t, uint32_t>& a, const std::pair<uint64_t, uint32_t>& b) {
        return a.second > b.second;
    });
    fprintf(f, "samples %llu\n", (unsigned long long)s_uiSamples);
    HMODULE hExe = GetModuleHandleA(0);
    std::unordered_map<std::string, uint32_t> kModules;
    for (const auto& e : k)
    {
        HMODULE hMod = 0;
        GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)e.first, &hMod);
        if (hMod == hExe)
            fprintf(f, "%016llx %u\n", (unsigned long long)(e.first - (uint64_t)hExe), e.second);
        else
        {
            char acName[MAX_PATH] = "?";
            if (hMod)
                GetModuleFileNameA(hMod, acName, MAX_PATH);
            const char* pBase = strrchr(acName, '\\');
            kModules[pBase ? pBase + 1 : acName] += e.second;
        }
    }
    for (const auto& m : kModules)
        fprintf(f, "module %s %u\n", m.first.c_str(), m.second);
    fclose(f);
}

void StartProfilerForCurrentThread()
{
    const char* p = getenv("RHI_PROFILE");
    if (!p || *p != '1' || s_hThread)
        return;
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &s_hTarget,
                    THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, 0);
    s_pHist = new std::unordered_map<uint64_t, uint32_t>();
    s_hThread = CreateThread(0, 0, SamplerThread, 0, 0, 0);
    atexit(WriteProfile);
    Log("RHI: sampling profiler started");
}

}  // namespace rhi
#else
namespace rhi
{
void StartProfilerForCurrentThread() {}
}  // namespace rhi
#endif

// Nintendo Switch services for the POSIX shim, platform layer and Vulkan backend. Horizon.cpp implements them on
// libnx without Win32Compat.h (libnx's Thread, Mutex and Event clash with the engine's names); SwitchIni.cpp is the
// engine side. Plain types only, so both can include this.
#ifndef PORT_SWITCHPORT_H
#define PORT_SWITCHPORT_H

#ifdef __SWITCH__

namespace port
{
namespace nx
{
    // Malloc heap (newlib over the application heap libnx maps at start); peak since start.
    struct HeapStats
    {
        unsigned long long uiTotal, uiUsed, uiPeak;
    };
    HeapStats GetHeapStats();
    // Writes "<tag>: heap used/peak/total MB" to the log.
    void LogMemory(const char* apTag);

    unsigned long long CurrentThreadId();
    // Docked (TV) rather than handheld.
    bool IsDocked();
    // FastLoad boost: CPU at 1785 MHz, GPU at its minimum. For loading only.
    void SetCpuBoost(bool abOn);
    // libnx's default NWindow, for VK_NN_vi_surface.
    void* DefaultWindow();
    // Frees buffers another user configured on the default NWindow, so the Vulkan swapchain can size it.
    void ClaimDefaultWindow();
    // The application has the foreground (not suspended behind the HOME menu or an applet).
    bool IsInFocus();
    // Stats overlay line: heap, main-thread load since the last call, clocks, SoC temperature, battery.
    void StatsLine(char* apBuf, unsigned long auiSize);
    // At exit: the clock, temperature and battery sessions; the loader keeps the process, so nothing else closes them.
    void CloseClockServices();
    // Sampling profiler of the main thread when SWITCH_PROFILE=1 (from the main thread, after the overrides).
    void ProfilerStart();
    void ProfilerGate(bool abOn);   // pauses or resumes sampling
    void ProfilerDump();
    void ProfilerFinish();
    // GPU clock: SetGpuClock from the ini (handheld only) or SWITCH_GPU_MHZ; Tick re-applies it, exit restores it.
    void SetGpuClock(unsigned auiMHz, bool abHandheldOnly);
    void SetCpuClock(unsigned auiMHz);   // re-applied each second; the loading boost takes over while it runs
    void GpuClockOverride();
    void GpuClockRestore();
    // Error applet with one button (MessageBoxA has no SDL dialog on Horizon).
    void ShowError(const char* apTitle, const char* apText);
    // Once a frame from the event pump: logs memory now and then and notes docking changes.
    void Tick();

    // The dock state changed since the last call (Tick notes it); false while SWITCH_FORCE_DOCKED holds the profile.
    bool TakeDockChange(bool& abDocked);

    // Engine side (SwitchIni.cpp): creates Oblivion.ini from Oblivion_default.ini and the preset; newer presets merge.
    void PrepareIni();
    // Per launch: profile, size and GPU clock for the dock state (SWITCH_FORCE_DOCKED=1 forces docked).
    void ApplyDockProfile();
    // Moves a profile into the ini's main sections and sets the automatic size; false if already active.
    bool SwapProfile(bool abDocked);
    // The profile's keys as "Section:Key", the automatic iSize included.
    unsigned long ProfileKeyCount();
    const char* ProfileKey(unsigned long auiIndex);
    bool DockForced();
}
}

#endif
#endif

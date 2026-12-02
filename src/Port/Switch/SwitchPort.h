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

    // Engine side (SwitchIni.cpp): creates Oblivion.ini from Oblivion_default.ini and romfs:/preset.txt on first
    // run, then sizes the display for the dock state.
    void PrepareIni();
    // Per launch, after the command-line overrides: resolution, GPU clock and the preset's Docked. lines for the dock
    // state, as session values. SWITCH_FORCE_DOCKED=1 runs the docked profile on the handheld screen.
    void ApplyDockProfile();
}
}

#endif
#endif

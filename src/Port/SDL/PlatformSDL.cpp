// SDL2 window and event pump (see Port/Platform.h).
#ifdef TES4_SDL

#include <mutex>
#include "Port/Platform.h"
#include "Port/PortLog.h"
#include "Port/SDL/PortSDL.h"
#include "Port/Switch/SwitchPort.h"
#include <SDL.h>
#ifdef __APPLE__
#include <pthread.h>
#endif
#include <SDL_syswm.h>
#include <SDL_vulkan.h>

namespace port
{
    static SDL_Window* s_pWindow;
    static WindowCallbacks s_kCallbacks;
    static Uint64 s_uiPumpTicks, s_uiPumpMax;
    static UInt32 s_uiPumpCalls;

    // Outer frame offset of the client area (0 before the window is decorated).
    static void FrameBorders(int& aiLeft, int& aiTop)
    {
        int iBottom = 0, iRight = 0;
        aiLeft = aiTop = 0;
        SDL_GetWindowBordersSize(s_pWindow, &aiTop, &aiLeft, &iBottom, &iRight);
    }

    void* CreateMainWindow(const char* apTitle, void* ahInstance, const WindowCallbacks& akCallbacks)
    {
        s_kCallbacks = akCallbacks;
        SDL_SetMainReady();
        SDL_SetHint(SDL_HINT_WINDOWS_INTRESOURCE_ICON, "101");   // the exe's icon resource, as retail
        SDL_SetHint(SDL_HINT_WINDOWS_INTRESOURCE_ICON_SMALL, "101");
        SDL_SetHint(SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "1");
        SDL_SetHint(SDL_HINT_VIDEO_MINIMIZE_ON_FOCUS_LOSS, "0");
#ifdef _WIN32
        // Class name as retail, so the single-instance FindWindowA still finds a running game.
        SDL_RegisterApp(apTitle, 3 /* CS_VREDRAW | CS_HREDRAW */, ahInstance);
#endif
        if (SDL_Init(SDL_INIT_VIDEO) < 0)
        {
            PortLog("SDL_Init: %s\n", SDL_GetError());
            return 0;
        }
#ifdef __SWITCH__
        // SDL's Switch video has no Vulkan: the linked driver renders to the default NWindow; SDL keeps focus and events.
        s_pWindow = SDL_CreateWindow(apTitle, 0, 0, 1280, 720, SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN);
#else
        // The Vulkan backend loads its entry points through SDL's loader (VkPlatformSDL.cpp).
        const char* pVulkan = 0;
#ifdef __APPLE__
        // The loader next to the binary (CMakeLists.txt copies it): dyld does not search there for bare names.
        std::string kVulkan;
        if (char* pBase = SDL_GetBasePath())
        {
            kVulkan = std::string(pBase) + "libvulkan.1.dylib";
            SDL_free(pBase);
            if (access(kVulkan.c_str(), R_OK) == 0)
                pVulkan = kVulkan.c_str();
        }
#endif
        if (SDL_Vulkan_LoadLibrary(pVulkan) < 0)
            PortLog("SDL_Vulkan_LoadLibrary: %s\n", SDL_GetError());
#ifdef __APPLE__
        // Retina: the swapchain gets the display's pixels, not its points (a 2x downscale and macOS's upscale back).
        s_pWindow = SDL_CreateWindow(apTitle, 0, 0, 320, 240, SDL_WINDOW_SHOWN | SDL_WINDOW_VULKAN | SDL_WINDOW_ALLOW_HIGHDPI);
#else
        s_pWindow = SDL_CreateWindow(apTitle, 0, 0, 320, 240, SDL_WINDOW_SHOWN | SDL_WINDOW_VULKAN);
#endif
#endif
        if (!s_pWindow)
        {
            PortLog("SDL_CreateWindow: %s\n", SDL_GetError());
            return 0;
        }
        int iLeft, iTop;
        FrameBorders(iLeft, iTop);
        SDL_SetWindowPosition(s_pWindow, iLeft, iTop);
#ifdef __APPLE__
        SDL_RaiseWindow(s_pWindow);   // a process started from a shell is not activated; Windows focuses a new window
#endif
        SDL_StopTextInput();   // keys come as scancodes; no IME
        SDL_ShowCursor(SDL_DISABLE);   // hidden over the client area only, as WinProc's WM_NCHITTEST did
#ifdef __SWITCH__
        return s_pWindow;   // no window-manager info on Horizon
#endif
        SDL_SysWMinfo kInfo;
        SDL_VERSION(&kInfo.version);
        if (!SDL_GetWindowWMInfo(s_pWindow, &kInfo))
            return 0;
#ifdef _WIN32
        return kInfo.info.win.window;
#else
        return s_pWindow;
#endif
    }

    void* GetSDLWindow() { return s_pWindow; }

    void ShutdownPlatform()
    {
        if (s_pWindow)
            SDL_DestroyWindow(s_pWindow);
        s_pWindow = 0;
        SDL_Quit();
    }

    void SetWindowClientRect(SInt32 aiX, SInt32 aiY, UInt32 auiWidth, UInt32 auiHeight)
    {
#ifndef __SWITCH__
        SDL_SetWindowResizable(s_pWindow, SDL_TRUE);   // Present letterboxes the back buffer into any size
#endif
        SDL_SetWindowSize(s_pWindow, (int)auiWidth, (int)auiHeight);
        int iLeft, iTop;
        FrameBorders(iLeft, iTop);
        SDL_SetWindowPosition(s_pWindow, aiX + iLeft, aiY + iTop);
        SDL_ShowWindow(s_pWindow);
    }

    void PumpEvents()
    {
        // The intro movies pump from their own thread while the main thread loads: one pump at a time.
        static std::recursive_mutex s_kPumpLock;
        std::lock_guard<std::recursive_mutex> kPumpLock(s_kPumpLock);
        Uint64 uiStart = SDL_GetPerformanceCounter();
#ifndef _WIN32   // Windows writes each key through the Win32 profile calls
        FlushIniWrites();   // the frame's ini writes, in one save
#endif
        // One pump, then drain: SDL_PollEvent would pump again for every event.
#ifdef __APPLE__
        if (pthread_main_np())   // Cocoa pumps on the main thread only; its waits pump for other threads
#endif
            SDL_PumpEvents();
        SDL_Event e;
        while (SDL_PeepEvents(&e, 1, SDL_GETEVENT, SDL_FIRSTEVENT, SDL_LASTEVENT) > 0)
        {
            InputEvent(e);
            switch (e.type)
            {
            case SDL_QUIT:
                if (s_kCallbacks.pfnQuit)
                    s_kCallbacks.pfnQuit();
                break;
            case SDL_WINDOWEVENT:
                switch (e.window.event)
                {
                case SDL_WINDOWEVENT_FOCUS_GAINED:
#ifdef __APPLE__
                    // Cocoa captures a relative mouse only with the cursor over the window: bring it in.
                    if (SDL_GetRelativeMouseMode() && !(SDL_GetWindowFlags(s_pWindow) & SDL_WINDOW_MOUSE_FOCUS))
                    {
                        int iW, iH;
                        SDL_GetWindowSize(s_pWindow, &iW, &iH);
                        SDL_SetRelativeMouseMode(SDL_FALSE);
                        SDL_WarpMouseInWindow(s_pWindow, iW / 2, iH / 2);
                        SDL_SetRelativeMouseMode(SDL_TRUE);
                    }
#endif
                    if (s_kCallbacks.pfnActivate && !(SDL_GetWindowFlags(s_pWindow) & SDL_WINDOW_MINIMIZED))
                        s_kCallbacks.pfnActivate(true);
                    break;
                case SDL_WINDOWEVENT_FOCUS_LOST:
                    if (s_kCallbacks.pfnActivate)
                        s_kCallbacks.pfnActivate(false);
                    break;
                case SDL_WINDOWEVENT_MOVED:
                    if (s_kCallbacks.pfnMoved)
                    {
                        int iLeft, iTop;
                        FrameBorders(iLeft, iTop);
                        s_kCallbacks.pfnMoved(e.window.data1 - iLeft, e.window.data2 - iTop);
                    }
                    break;
                }
                break;
            case SDL_MOUSEMOTION:
                if (s_kCallbacks.pfnMouseMove && !SDL_GetRelativeMouseMode())
                    s_kCallbacks.pfnMouseMove(e.motion.x, e.motion.y);
                break;
            }
        }
#ifdef __SWITCH__
        nx::Tick();
#endif
        Uint64 uiTicks = SDL_GetPerformanceCounter() - uiStart;
        s_uiPumpTicks += uiTicks;
        if (uiTicks > s_uiPumpMax)
            s_uiPumpMax = uiTicks;
        ++s_uiPumpCalls;
    }

    void PumpStats(double& afAvgUs, double& afMaxUs, UInt32& auiCalls)
    {
        double fUs = 1e6 / (double)SDL_GetPerformanceFrequency();
        auiCalls = s_uiPumpCalls;
        afAvgUs = s_uiPumpCalls ? (double)s_uiPumpTicks * fUs / s_uiPumpCalls : 0.0;
        afMaxUs = (double)s_uiPumpMax * fUs;
    }

    void SystemStatsLine(char* apBuf, UInt32 auiSize)
    {
#ifdef __SWITCH__
        nx::StatsLine(apBuf, auiSize);
#else
        if (auiSize)
            apBuf[0] = 0;
#endif
    }

    bool IsWindowActive()
    {
#ifdef __SWITCH__
        return s_pWindow && nx::IsInFocus();   // SDL's Switch window never takes input focus
#else
        return s_pWindow && (SDL_GetWindowFlags(s_pWindow) & SDL_WINDOW_INPUT_FOCUS) != 0;
#endif
    }

    void RequestQuit()
    {
        SDL_Event e;
        SDL_zero(e);
        e.type = SDL_QUIT;
        SDL_PushEvent(&e);
    }

    bool HasDisplayMode(UInt32 auiWidth, UInt32 auiHeight, UInt32 auiRefreshRate)
    {
        int iCount = SDL_GetNumDisplayModes(0);
        for (int i = 0; i < iCount; ++i)
        {
            SDL_DisplayMode kMode;
            if (SDL_GetDisplayMode(0, i, &kMode) == 0 && (UInt32)kMode.w == auiWidth && (UInt32)kMode.h == auiHeight
                && (UInt32)kMode.refresh_rate == auiRefreshRate)
                return true;
        }
        return false;
    }

    static char s_acGlyphDir[260];   // MAX_PATH: FileFinder copies the full glyph path
    static bool s_bGlyphDirChecked;

    const char* GlyphDir()
    {
        if (s_bGlyphDirChecked)
            return s_acGlyphDir;
        s_bGlyphDirChecked = true;
#ifdef __SWITCH__
        SDL_strlcpy(s_acGlyphDir, "romfs:/Glyphs/", sizeof(s_acGlyphDir));
#else
        char* pBase = SDL_GetBasePath();
        if (!pBase)
            return s_acGlyphDir;
#ifdef _WIN32
        SDL_snprintf(s_acGlyphDir, sizeof(s_acGlyphDir), "%sGlyphs\\", pBase);
#else
        SDL_snprintf(s_acGlyphDir, sizeof(s_acGlyphDir), "%sGlyphs/", pBase);
#endif
        SDL_free(pBase);
#endif
        char acProbe[sizeof(s_acGlyphDir) + 32];
        SDL_snprintf(acProbe, sizeof(acProbe), "%ssteamdeck/icon_xbox_a.dds", s_acGlyphDir);
        SDL_RWops* pProbe = SDL_RWFromFile(acProbe, "rb");
        if (pProbe)
            SDL_RWclose(pProbe);
        else
            s_acGlyphDir[0] = 0;
        return s_acGlyphDir;
    }
}

#endif

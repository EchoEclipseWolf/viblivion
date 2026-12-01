// Platform layer of the TES4_SDL build: SDL2 window, events and input, OpenAL audio. Without TES4_SDL the retail
// Win32/DirectX code stays at each call site.
#ifndef PORT_PLATFORM_H
#define PORT_PLATFORM_H

#ifdef TES4_SDL

#include "Types.h"

struct IDirectSound8;

namespace port
{
    // Window events, as the retail WinProc handled them.
    struct WindowCallbacks
    {
        void (*pfnActivate)(bool abActive);         // focus gained (not minimised) or lost
        void (*pfnMoved)(SInt32 aiX, SInt32 aiY);   // outer frame position, as WM_WINDOWPOSCHANGED
        void (*pfnQuit)();                          // close button, Alt+F4 or RequestQuit
        bool (*pfnMouseMove)(SInt32 aiX, SInt32 aiY);   // client coordinates
    };

    // Creates the main window (a 320x240 placeholder until the renderer sizes it). Returns the engine's window handle
    // (an HWND on Windows, the SDL_Window* elsewhere).
    void* CreateMainWindow(const char* apTitle, void* ahInstance, const WindowCallbacks& akCallbacks);
    // The SDL_Window* behind it, for the Vulkan surface.
    void* GetSDLWindow();
    // Windowed mode: client area of the given size, outer frame at aiX, aiY; shows the window.
    void SetWindowClientRect(SInt32 aiX, SInt32 aiY, UInt32 auiWidth, UInt32 auiHeight);
    // Replaces every PeekMessage/DispatchMessage loop. Never waits.
    void PumpEvents();
    // Time spent in PumpEvents so far, for the harness.
    void PumpStats(double& afAvgUs, double& afMaxUs, UInt32& auiCalls);
    // The window has input focus (GetActiveWindow() == the main window).
    bool IsWindowActive();
    // Posts a quit, as WM_CLOSE to the window did.
    void RequestQuit();
    // Whether the primary display offers this mode.
    bool HasDisplayMode(UInt32 auiWidth, UInt32 auiHeight, UInt32 auiRefreshRate);

    // Input in the DirectInput shapes Controls keeps: DIK scancodes (the [Controls] ini bindings and the language
    // tables are keyed by them), DIMOUSESTATE2 and DIJOYSTATE with axes in -100..100. State reads zero while the
    // window is inactive, as a foreground DirectInput device did.
    struct MouseState { SInt32 lX, lY, lZ; UInt8 aucButtons[8]; };   // DIMOUSESTATE2
    struct PadState                                                    // DIJOYSTATE
    {
        SInt32 lX, lY, lZ, lRx, lRy, lRz;
        SInt32 alSlider[2];
        UInt32 auiPOV[4];
        UInt8 aucButtons[32];
    };
    struct PadCaps { UInt32 uiAxes, uiButtons, uiPOVs, uiAxisFlags, uiButtonFlags; };

    // abExclusiveMouse: relative mouse mode (hidden, confined cursor) while the window has focus.
    void InputInit(bool abExclusiveMouse);
    void InputPollKeyboard(UInt8 aucKeys[256]);
    void InputPollMouse(MouseState& akState);
    // Next buffered key change (DirectInput keeps 32); false when none.
    bool InputNextKey(UInt32& auiKey, bool& abDown);
    void InputClearKeys();
    UInt32 InputDoubleClickMs();
    // Opens up to auiMax game controllers (Xbox DirectInput layout) or other joysticks; returns the count.
    UInt32 InputOpenPads(PadCaps* apCaps, UInt32 auiMax);
    void InputClosePads();
    bool InputPollPad(UInt32 auiPad, PadState& akState);
    // A controller was attached or removed since the last call (reopen the pads to pick it up).
    bool InputPadsChanged();
    // Harness test: attaches a virtual Xbox-style controller (A and LB held, left stick right, left trigger in,
    // d-pad up) and lets the pads report while the window is inactive.
    bool InputTestVirtualPad();

    // Audio on OpenAL Soft (no HRTF, linear resampling). The device keeps DirectSound's interfaces: buffers, 3D
    // buffers and the listener map onto OpenAL sources, so the game's DirectSound calls stay as they are.
    long AudioCreateDevice(IDirectSound8** appDevice);
    UInt32 AudioErrorCount();   // OpenAL errors so far
    // Music, DirectShow's job: one MP3 stream decoded by minimp3 on a worker into small queued OpenAL buffers.
    bool MusicOpen(const char* apPath);   // closes the current track
    bool MusicPlay(bool abPaused);        // from the start
    void MusicPause();
    void MusicResume();
    void MusicStop();
    void MusicClose();
    void MusicSetVolume(SInt32 aiMillibels);
    bool MusicTakeFinished();             // the track ran out; reported once, as EC_COMPLETE was
    void* MusicHandle();                  // non-null stand-in for the DirectShow graph pointer
    void InputSetPadDeadzone(UInt32 auiPad, float afFraction);
}

#endif
#endif

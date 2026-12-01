// SDL2 implementation of VkPlatform.h (TES4_SDL). The native window argument is ignored: the one SDL window is used.
#ifdef TES4_SDL

#include "RHI/Vulkan/VkPlatform.h"
#include "Port/Platform.h"

#include <SDL.h>
#include <SDL_vulkan.h>
#include <algorithm>

namespace rhi
{
namespace vk
{
namespace platform
{

static SDL_Window* Window() { return (SDL_Window*)port::GetSDLWindow(); }

PFN_vkGetInstanceProcAddr GetLoader()
{
    return (PFN_vkGetInstanceProcAddr)SDL_Vulkan_GetVkGetInstanceProcAddr();
}

void GetSurfaceInstanceExtensions(std::vector<const char*>& kOut)
{
    unsigned int uiCount = 0;
    if (!SDL_Vulkan_GetInstanceExtensions(Window(), &uiCount, 0))
        return;
    size_t uiBase = kOut.size();
    kOut.resize(uiBase + uiCount);
    SDL_Vulkan_GetInstanceExtensions(Window(), &uiCount, kOut.data() + uiBase);
}

VkResult CreateSurface(VkInstance hInstance, void*, VkSurfaceKHR* pSurface)
{
    return SDL_Vulkan_CreateSurface(Window(), hInstance, pSurface) ? VK_SUCCESS : VK_ERROR_INITIALIZATION_FAILED;
}

bool GetWindowClientSize(void*, uint32_t& uiWidth, uint32_t& uiHeight)
{
    SDL_Window* pWindow = Window();
    if (!pWindow || (SDL_GetWindowFlags(pWindow) & SDL_WINDOW_MINIMIZED))
        return false;
    int w = 0, h = 0;
    SDL_Vulkan_GetDrawableSize(pWindow, &w, &h);
    uiWidth = (uint32_t)std::max(w, 0);
    uiHeight = (uint32_t)std::max(h, 0);
    return uiWidth && uiHeight;
}

void MakeFullscreenWindow(void*)
{
    if (SDL_Window* pWindow = Window())
        SDL_SetWindowFullscreen(pWindow, SDL_WINDOW_FULLSCREEN_DESKTOP);   // borderless, as the Win32 version
}

static DisplayMode FromSDL(const SDL_DisplayMode& m)
{
    DisplayMode k = {(uint32_t)m.w, (uint32_t)m.h, (uint32_t)m.refresh_rate, SDL_BITSPERPIXEL(m.format)};
    if (k.bitsPerPixel == 24)
        k.bitsPerPixel = 32;   // SDL reports XRGB8888 as 24
    return k;
}

void EnumDisplayModes(std::vector<DisplayMode>& kOut)
{
    kOut.clear();
    int iCount = SDL_GetNumDisplayModes(0);
    for (int i = 0; i < iCount; i++)
    {
        SDL_DisplayMode m;
        if (SDL_GetDisplayMode(0, i, &m))
            continue;
        DisplayMode k = FromSDL(m);
        if (k.bitsPerPixel != 32 && k.bitsPerPixel != 16)
            continue;
        bool bDup = false;
        for (const DisplayMode& o : kOut)
            bDup |= o.width == k.width && o.height == k.height && o.refreshRate == k.refreshRate &&
                    o.bitsPerPixel == k.bitsPerPixel;
        if (!bDup)
            kOut.push_back(k);
    }
    // WSLg and some Wayland compositors list nothing: offer the desktop mode.
    if (kOut.empty())
        kOut.push_back(GetCurrentDisplayMode());
    std::sort(kOut.begin(), kOut.end(), [](const DisplayMode& a, const DisplayMode& b) {
        if (a.width != b.width)
            return a.width < b.width;
        if (a.height != b.height)
            return a.height < b.height;
        return a.refreshRate < b.refreshRate;
    });
}

DisplayMode GetCurrentDisplayMode()
{
    SDL_DisplayMode m = {};
    SDL_GetDesktopDisplayMode(0, &m);
    DisplayMode k = FromSDL(m);
    if (k.bitsPerPixel != 16)
        k.bitsPerPixel = 32;
    return k;
}

void* GetPrimaryMonitor()
{
    return (void*)(intptr_t)1;   // display index 0; non-null as an HMONITOR
}

}  // namespace platform
}  // namespace vk
}  // namespace rhi

#endif

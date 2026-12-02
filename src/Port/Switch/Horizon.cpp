// libnx side of the Switch port (see SwitchPort.h): start-up checks, the SD card home, logging, thread placement and
// stacks, memory statistics, CPU boost and the dock state.
#ifdef __SWITCH__

#include "Port/Switch/SwitchPort.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>   // before malloc.h, whose calloc lacks stdlib's exception specification
#include <string.h>
#include <switch.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <malloc.h>
#include <pthread.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <atomic>

extern "C" char* fake_heap_start;
extern "C" char* fake_heap_end;

namespace
{
    // The user's Oblivion folder: Data, Oblivion.ini, plugins.txt and Saves. Nothing of the game ships in the .nro.
    const char kHome[] = "sdmc:/switch/oblivion";

    int g_iNxlink = -1;
    std::atomic<unsigned long long> g_uiPeak{0};
    std::atomic<unsigned> g_uiNextCore{0};
    bool g_bDocked;
    unsigned long long g_uiLastMemLog;
}

extern "C" void userAppInit(void)
{
    // Album (applet) mode leaves homebrew a few hundred MB; the game needs title takeover (~3.2 GB).
    AppletType eType = appletGetAppletType();
    if (eType != AppletType_Application && eType != AppletType_SystemApplication)
    {
        ErrorApplicationConfig kError;
        if (R_SUCCEEDED(errorApplicationCreate(&kError, "Oblivion needs the full memory of title mode.",
                "Started from the album, homebrew gets only a few hundred MB, too little for Oblivion.\n\n"
                "Start it through an installed game instead: hold R while launching any game, then pick "
                "Oblivion in the homebrew menu.")))
            errorApplicationShow(&kError);
        exit(1);
    }
    // HOME > Close ends appletMainLoop instead of killing the process, so the game can quit cleanly.
    appletLockExit();
    romfsInit();
    if (__nxlink_host.s_addr && R_SUCCEEDED(socketInitializeDefault()))
    {
        g_iNxlink = nxlinkStdio();
        if (g_iNxlink < 0)
            socketExit();
    }
    mkdir(kHome, 0777);
    chdir(kHome);
    if (g_iNxlink < 0)
    {
        // Unbuffered: a process that dies takes its stdio buffers with it.
        // open, not fopen: the link wraps fopen into the engine's path resolver, which static init has not set up yet.
        int fd = open("viblivion.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd >= 0)
        {
            dup2(fd, STDOUT_FILENO);
            dup2(fd, STDERR_FILENO);
            close(fd);
            setvbuf(stdout, 0, _IONBF, 0);
            setvbuf(stderr, 0, _IONBF, 0);
        }
    }
    // Shell folders fall back here if the ini asks for My Games (SHGetFolderPathA in FilesPosix.cpp).
    setenv("TES4_USER_DIR", "/switch/oblivion", 0);
    g_bDocked = port::nx::IsDocked();
    port::nx::SetCpuBoost(true);
    port::nx::HeapStats s = port::nx::GetHeapStats();
    fprintf(stderr, "Switch: %s, heap %llu MB, home %s\n", g_bDocked ? "docked" : "handheld", s.uiTotal >> 20, kHome);
}

extern "C" void userAppExit(void)
{
    port::nx::SetCpuBoost(false);
    appletUnlockExit();
    romfsExit();
    if (g_iNxlink >= 0)
        socketExit();
}

// Every thread (the engine's, SDL's, OpenAL's, the driver's) gets a usable stack and a core of its own: libnx starts
// them on the main thread's core 0 otherwise, which leaves cores 1 and 2 idle.
extern "C" int __real_pthread_create(pthread_t*, const pthread_attr_t*, void* (*)(void*), void*);

namespace
{
    struct ThreadStart
    {
        void* (*pfnStart)(void*);
        void* pArg;
        int iCore;
    };

    void* ThreadTrampoline(void* p)
    {
        ThreadStart k = *(ThreadStart*)p;
        free(p);
        svcSetThreadCoreMask(CUR_THREAD_HANDLE, k.iCore, 0x7);
        return k.pfnStart(k.pArg);
    }
}

extern "C" int __wrap_pthread_create(pthread_t* pThread, const pthread_attr_t* pAttr, void* (*pfnStart)(void*),
                                     void* pArg)
{
    pthread_attr_t kAttr;
    if (pAttr)
        kAttr = *pAttr;
    else
        pthread_attr_init(&kAttr);
    size_t uiStack = 0;
    if (pthread_attr_getstacksize(&kAttr, &uiStack) || uiStack < (1u << 20))
        pthread_attr_setstacksize(&kAttr, 1u << 20);
    ThreadStart* p = (ThreadStart*)malloc(sizeof(ThreadStart));
    if (!p)
        return EAGAIN;
    p->pfnStart = pfnStart;
    p->pArg = pArg;
    p->iCore = 1 + (int)(g_uiNextCore++ % 2);
    int r = __real_pthread_create(pThread, &kAttr, ThreadTrampoline, p);
    if (r)
        free(p);
    return r;
}

namespace port
{
namespace nx
{
    HeapStats GetHeapStats()
    {
        struct mallinfo m = mallinfo();
        HeapStats s;
        s.uiTotal = (unsigned long long)(fake_heap_end - fake_heap_start);
        unsigned long long uiFree = (unsigned long long)(fake_heap_end - (char*)sbrk(0)) + (unsigned long long)m.fordblks;
        s.uiUsed = uiFree < s.uiTotal ? s.uiTotal - uiFree : 0;
        unsigned long long uiPeak = g_uiPeak.load();
        while (s.uiUsed > uiPeak && !g_uiPeak.compare_exchange_weak(uiPeak, s.uiUsed))
            ;
        s.uiPeak = s.uiUsed > uiPeak ? s.uiUsed : uiPeak;
        return s;
    }

    void LogMemory(const char* apTag)
    {
        HeapStats s = GetHeapStats();
        fprintf(stderr, "%s: heap used %llu MB, peak %llu MB, total %llu MB\n", apTag, s.uiUsed >> 20, s.uiPeak >> 20,
                s.uiTotal >> 20);
    }

    unsigned long long CurrentThreadId()
    {
        u64 uiId = 0;
        svcGetThreadId(&uiId, CUR_THREAD_HANDLE);
        return uiId;
    }

    bool IsDocked() { return appletGetOperationMode() == AppletOperationMode_Console; }

    void SetCpuBoost(bool abOn) { appletSetCpuBoostMode(abOn ? ApmCpuBoostMode_FastLoad : ApmCpuBoostMode_Normal); }

    void* DefaultWindow() { return nwindowGetDefault(); }

    bool IsInFocus() { return appletGetFocusState() == AppletFocusState_InFocus; }

    void ClaimDefaultWindow()
    {
        NWindow* nw = nwindowGetDefault();
        fprintf(stderr, "Switch: NWindow %ux%u, slots 0x%llx, connected %d\n", nw->width, nw->height,
            (unsigned long long)nw->slots_configured, nw->is_connected);
        if (nw->slots_configured)
        {
            Result rc = nwindowReleaseBuffers(nw);
            fprintf(stderr, "Switch: released NWindow buffers: 0x%x\n", rc);
        }
    }

    void ShowError(const char* apTitle, const char* apText)
    {
        ErrorApplicationConfig kError;
        if (R_SUCCEEDED(errorApplicationCreate(&kError, apTitle, apText)))
            errorApplicationShow(&kError);
    }

    void Tick()
    {
        unsigned long long uiNow = armTicksToNs(armGetSystemTick()) / 1000000000ull;
        if (uiNow >= g_uiLastMemLog + 30)
        {
            g_uiLastMemLog = uiNow;
            LogMemory("Switch");
        }
        bool bDocked = IsDocked();
        if (bDocked != g_bDocked)
        {
            // The swapchain keeps its size; the compositor scales it to the new output.
            g_bDocked = bDocked;
            fprintf(stderr, "Switch: now %s\n", bDocked ? "docked" : "handheld");
        }
    }
}
}

#endif

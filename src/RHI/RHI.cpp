// Backend selection, logging and the screenshot request shared by all RHI backends.
#include "RHI/RHI.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace rhi
{

static CRITICAL_SECTION* LogLock()
{
    static CRITICAL_SECTION s_kLock;
    static LONG s_lInit;
    if (InterlockedCompareExchange(&s_lInit, 1, 0) == 0)
    {
        InitializeCriticalSection(&s_kLock);
        InterlockedExchange(&s_lInit, 2);
    }
    while (s_lInit != 2)
        Sleep(0);
    return &s_kLock;
}

void Log(const char* pFormat, ...)
{
    char acLine[2048];
    va_list kArgs;
    va_start(kArgs, pFormat);
    _vsnprintf(acLine, sizeof(acLine) - 2, pFormat, kArgs);
    va_end(kArgs);
    acLine[sizeof(acLine) - 2] = 0;
    size_t uiLen = strlen(acLine);
    if (!uiLen || acLine[uiLen - 1] != '\n')
    {
        acLine[uiLen++] = '\n';
        acLine[uiLen] = 0;
    }
    EnterCriticalSection(LogLock());
    static bool s_bFirst = true;
    FILE* pFile = fopen("RHI.log", s_bFirst ? "w" : "a");
    s_bFirst = false;
    if (pFile)
    {
        fputs(acLine, pFile);
        fclose(pFile);
    }
    LeaveCriticalSection(LogLock());
    OutputDebugStringA(acLine);
}

Instance* CreateInstance(Backend eBackend)
{
    StartProfilerForCurrentThread();
    Instance* pInstance = 0;
    (void)eBackend;
    pInstance = CreateVulkanInstance();
    Log("RHI: Vulkan backend %s", pInstance ? "created" : "FAILED");
    return pInstance;
}

Device* g_pActiveDevice;

static char s_acScreenshot[MAX_PATH];
static volatile LONG s_lScreenshotPending;

void RequestScreenshot(const char* pPath)
{
    EnterCriticalSection(LogLock());
    strncpy(s_acScreenshot, pPath, sizeof(s_acScreenshot) - 1);
    s_acScreenshot[sizeof(s_acScreenshot) - 1] = 0;
    InterlockedExchange(&s_lScreenshotPending, 1);
    LeaveCriticalSection(LogLock());
}

const char* TakeScreenshotRequest()
{
    static char s_acTaken[MAX_PATH];
    if (!s_lScreenshotPending)
        return 0;
    EnterCriticalSection(LogLock());
    strcpy(s_acTaken, s_acScreenshot);
    InterlockedExchange(&s_lScreenshotPending, 0);
    LeaveCriticalSection(LogLock());
    return s_acTaken;
}

}  // namespace rhi

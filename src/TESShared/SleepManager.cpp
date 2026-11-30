// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/SleepManager.cpp).
#include "TESShared/SleepManager.h"
#include <windows.h>

UInt32 SleepManager::iNextSleepTime;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00498EE0 XB1.2.1 ? PC1.2 0x00498DA0 PC1.1 0x004916D0 PC1.0 0x004919F0 XB1.0 ?.
void SleepManager::RequestSleep(UInt32 aiTime, bool abImmediate)
{
    if (abImmediate)
        Sleep(aiTime);
    else
        iNextSleepTime += aiTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00498F00 XB1.2.1 ? PC1.2 0x00498DC0 PC1.1 0x00491700 PC1.0 0x00491A20 XB1.0 ?.
void SleepManager::RunSleep()
{
    if (iNextSleepTime)
    {
        if (iNextSleepTime > 20)
            iNextSleepTime = 20;
        Sleep(iNextSleepTime);
        iNextSleepTime = 0;
    }
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/SleepManager.h).
#ifndef TESSHARED_SLEEPMANAGER_H
#define TESSHARED_SLEEPMANAGER_H

#include "Types.h"

// Type location src: OR PDB.
// CLASS SleepManager. Name src: OR PDB
class SleepManager
{
public:
    // Sleeps now or adds to the sleep time of RunSleep.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00498EE0 XB1.2.1 ? PC1.2 0x00498DA0 PC1.1 0x004916D0 PC1.0 0x004919F0 XB1.0 ?.
    static void RequestSleep(UInt32 aiTime, bool abImmediate);
    // Sleeps for the requested time, at most 20 ms.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00498F00 XB1.2.1 ? PC1.2 0x00498DC0 PC1.1 0x00491700 PC1.0 0x00491A20 XB1.0 ?.
    static void RunSleep();

protected:
    // GLOBAL PC1.2.1 0x00B350E8 XB1.2.1 ? PC1.2 0x00B350E8 PC1.1 0x00AF06E8 PC1.0 0x00AD9638 XB1.0 ?. Name src: OR PDB
    static UInt32 iNextSleepTime;
};

#endif

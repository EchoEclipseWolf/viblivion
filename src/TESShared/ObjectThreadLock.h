// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ObjectThreadLock.h).
#ifndef TESSHARED_OBJECTTHREADLOCK_H
#define TESSHARED_OBJECTTHREADLOCK_H

#include "OblivionVersion.h"
#include "BSHavok/bhkWorldM.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/GridDistant.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESMemContextForm.h"

// Per-form locks taken while a form is saved.
// Type location src: OR PDB.
// CLASS ObjectThreadLock. Name src: OR PDB
class ObjectThreadLock
{
public:
    // Owner thread and recursion count of a locked object.
    // Type location src: inferred.
    // CLASS LOCK_DATA. Name src: OR PDB
    struct LOCK_DATA
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LOCK_DATA() : iThreadID(0), iLockCount(0) {}
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LOCK_DATA(SInt32 aiThreadID) : iThreadID(aiThreadID), iLockCount(0) {}

        UInt32 iThreadID;           // 00. Name src: OR PDB
        UInt32 iLockCount;          // 04. Name src: OR PDB
    };

    // Waits until no other thread holds the form, then takes it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00496EA0 XB1.2.1 0x82200930 PC1.2 0x00496DB0 PC1.1 0x0048F650 PC1.0 0x0048F9D0 XB1.0 ?.
    void LockEnter(void* apObject);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00496F50 XB1.2.1 0x822009E0 PC1.2 0x00496E60 PC1.1 0x0048F700 PC1.0 0x0048FA80 XB1.0 ?.
    void LockLeave(void* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00496FD0 XB1.2.1 ? PC1.2 0x00496EE0 PC1.1 0x0048F780 PC1.0 0x0048FB00 XB1.0 ?.
    UInt32 GetLockedCount(void* apObject);

    // FUNCTION PC1.2.1 0x004970D0 XB1.2.1 INLINEE PC1.2 0x00496FC0 PC1.1 0x0048F950 PC1.0 0x0048FCB0 XB1.0 ?.
    ObjectThreadLock();
    // FUNCTION PC1.2.1 0x00497170 XB1.2.1 0x82A19470 PC1.2 0x00497060 PC1.1 0x0048F8C0 PC1.0 0x0048FC20 XB1.0 ?.
    ~ObjectThreadLock();

protected:
    NiTMap<void*, LOCK_DATA> ObjectLockMap;     // 00. Name src: OR PDB
public:
    UInt8 pad10[0x80 - 0x10];                   // 10. Name src: inferred
protected:
    BSCriticalSection ObjectLockCritSection;    // 80. Name src: OR PDB
    UInt32 iSleepTime;                          // 100. Name src: OR PDB
};

#endif // TESSHARED_OBJECTTHREADLOCK_H

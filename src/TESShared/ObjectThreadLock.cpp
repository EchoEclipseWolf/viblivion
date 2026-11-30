// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ObjectThreadLock.cpp).
#include "BSShared/BSXFlags.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/SeenData.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/SleepManager.h"
#include "TESShared/TES.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESRoad.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>

// Name src: EXE.
// FUNCTION PC1.2.1 0x004971E0 XB1.2.1 0x821C55E0 PC1.2 0x0064A910 PC1.1 0x00637100 PC1.0 0x00637370 XB1.0 ?.
template <>
NiTMapItem<void*, ObjectThreadLock::LOCK_DATA>* NiTMap<void*, ObjectThreadLock::LOCK_DATA>::NewItem()
{
    NiTMapItem<void*, ObjectThreadLock::LOCK_DATA>* item = new NiTMapItem<void*, ObjectThreadLock::LOCK_DATA>;
    item->m_val = ObjectThreadLock::LOCK_DATA();
    return item;
}

// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00497020 XB1.2.1 0x823F0C40 PC1.2 0x0064A880 PC1.1 0x0048F860 PC1.0 0x00636E00 XB1.0 ?.
template <>
void NiTMap<void*, ObjectThreadLock::LOCK_DATA>::DeleteItem(NiTMapItem<void*, ObjectThreadLock::LOCK_DATA>* pkItem)
{
    pkItem->m_val = ObjectThreadLock::LOCK_DATA();
    delete pkItem;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00496DF0 XB1.2.1 0x821C5470 PC1.2 0x00496D00 PC1.1 0x0048F5F0 PC1.0 0x0048F970 XB1.0 ?.
template bool NiTMapBase<DFALL<ObjectThreadLock::LOCK_DATA>, void*, ObjectThreadLock::LOCK_DATA>::GetAt(void*, ObjectThreadLock::LOCK_DATA&) const;

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00496D50 XB1.2.1 0x821C51F8 PC1.2 0x00496C60 PC1.1 0x0048F560 PC1.0 0x0048F8E0 XB1.0 ?.
template <> void NiTMapBase<DFALL<ObjectThreadLock::LOCK_DATA>, void*, ObjectThreadLock::LOCK_DATA>::SetAt(void* key, ObjectThreadLock::LOCK_DATA value)
{
    const UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<void*, ObjectThreadLock::LOCK_DATA>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            ClearValue(pkItem);
            SetValue(pkItem, key, value);
            return;
        }
        pkItem = pkItem->m_pkNext;
    }
    pkItem = NewItem();
    SetValue(pkItem, key, value);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    ++m_uiCount;
}

// FUNCTION PC1.2.1 0x004970D0 XB1.2.1 INLINEE PC1.2 0x00496FC0 PC1.1 0x0048F950 PC1.0 0x0048FCB0 XB1.0 ?.
ObjectThreadLock::ObjectThreadLock() : ObjectLockMap(37)
{
    iSleepTime = 10;
}

// FUNCTION PC1.2.1 0x00497170 XB1.2.1 0x82A19470 PC1.2 0x00497060 PC1.1 0x0048F8C0 PC1.0 0x0048FC20 XB1.0 ?.
ObjectThreadLock::~ObjectThreadLock()
{
    ObjectLockMap.RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00496EA0 XB1.2.1 0x82200930 PC1.2 0x00496DB0 PC1.1 0x0048F650 PC1.0 0x0048F9D0 XB1.0 ?.
void ObjectThreadLock::LockEnter(void* apObject)
{
    bool wait = true;
    while (true)
    {
        ObjectLockCritSection.Enter("na");
        LOCK_DATA lockdata;
        lockdata.iThreadID = 0;
        lockdata.iLockCount = 0;
        if (!ObjectLockMap.GetAt(apObject, lockdata))
        {
            lockdata.iLockCount = 1;
            lockdata.iThreadID = GetCurrentThreadId();
            ObjectLockMap.SetAt(apObject, lockdata);
            wait = false;
        }
        else if (lockdata.iThreadID == GetCurrentThreadId())
        {
            ++lockdata.iLockCount;
            ObjectLockMap.SetAt(apObject, lockdata);
            wait = false;
        }
        ObjectLockCritSection.Leave();
        if (!wait)
            break;
#ifndef XENON
        // Xbox spins without sleeping.
        SleepManager::RequestSleep(iSleepTime, true);
#endif
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00496F50 XB1.2.1 0x822009E0 PC1.2 0x00496E60 PC1.1 0x0048F700 PC1.0 0x0048FA80 XB1.0 ?.
void ObjectThreadLock::LockLeave(void* apObject)
{
    ObjectLockCritSection.Enter("na");
    LOCK_DATA lockdata;
    if (ObjectLockMap.GetAt(apObject, lockdata))
    {
        if (--lockdata.iLockCount == 0)
        {
            ObjectLockMap.RemoveAt(apObject);
        }
        else
        {
            ObjectLockMap.SetAt(apObject, lockdata);
        }
    }
    ObjectLockCritSection.Leave();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00496FD0 XB1.2.1 ? PC1.2 0x00496EE0 PC1.1 0x0048F780 PC1.0 0x0048FB00 XB1.0 ?.
UInt32 ObjectThreadLock::GetLockedCount(void* apObject)
{
    UInt32 ival = 0;
    ObjectLockCritSection.Enter("na");
    LOCK_DATA entry;
    if (ObjectLockMap.GetAt(apObject, entry))
        ival = entry.iLockCount;
    ObjectLockCritSection.Leave();
    return ival;
}



// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/HitCaster.h).
#ifndef OBLIVION_HITCASTER_H
#define OBLIVION_HITCASTER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

class bhkSimpleShapePhantom;
class bhkWorld;
class NiPoint3;
class bhkWorldObject;

// Casts weapon hits onto the collision of a world. Only the members used so far are declared.
// Type location src: OR PDB.
// CLASS HitCaster. Name src: OR PDB
class HitCaster
{
    friend class Actor;
public:
    // Allocated 16-byte aligned with the pad byte stored in front of the object.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize)
    {
        char* pRaw = (char*)g_formHeap.AllocateMemory(uiSize + 0x10, 1);
        UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
        pRaw += ucPad;
        pRaw[-1] = ucPad;
        return pRaw;
    }
    // Name src: inferred. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* Ptr)
    {
        if (Ptr)
            g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
    }
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x005358F0 XB1.2.1 ? PC1.2 0x00535800 PC1.1 0x0052A2E0 PC1.0 0x0052A830 XB1.0 ?.
    HitCaster(float afRadius, UInt32 aiGroup);
    // FUNCTION PC1.2.1 0x00535680 XB1.2.1 ? PC1.2 0x00535590 PC1.1 0x0052A070 PC1.0 0x0052A5C0 XB1.0 ?.
    ~HitCaster();
    // Creates the sphere phantom used for the casts.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00535730 XB1.2.1 0x82289888 PC1.2 0x00535640 PC1.1 0x0052A110 PC1.0 0x0052A660 XB1.0 ?.
    void Init(float afRadius, UInt32 aiGroup);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005354C0 XB1.2.1 0x82289B30 PC1.2 0x005353D0 PC1.1 0x0052A000 PC1.0 0x0052A550 XB1.0 ?.
    void Add(bhkWorld* apWorld);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Remove() { Add(0); }
    // The wrapper of the Havok world the phantom is in.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00535510 XB1.2.1 ? PC1.2 0x00535420 PC1.1 0x0052A050 PC1.0 0x0052A5A0 XB1.0 ?.
    bhkWorld* GetWorld();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00535460 XB1.2.1 ? PC1.2 0x00535370 PC1.1 0x00529FA0 PC1.0 0x0052A4F0 XB1.0 ?.
    void SetShapeGroup(UInt32 aiGroup);

    // Sets which layers the cast layer collides with.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00535310 XB1.2.1 0x82289BB0 PC1.2 0x00535220 PC1.1 0x00529D30 PC1.0 0x0052A280 XB1.0 ?.
    void SetCustomPickCollisions();
    // Casts the sphere from arStart along arDir and sorts the hits.

protected:
    hkAllCdPointCollector PointCollector;   // 000. Name src: OR PDB
    NiPointer<bhkSimpleShapePhantom> spShapePhantom; // 1A0. Name src: OR PDB
    bool bInit;                       // 1A4. Name src: OR PDB
    UInt32 iGroup;        // 1A8. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00535540 XB1.2.1 0x822899D8 PC1.2 0x00535450 PC1.1 0x00529E80 PC1.0 0x0052A3D0 XB1.0 ?.
    bool CastShape(const NiPoint3& aOrigin, const NiPoint3& aDirection, float afPickDistance);
};

#endif

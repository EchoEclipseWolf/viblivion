// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/DecalCaster.h).
#ifndef OBLIVION_DECALCASTER_H
#define OBLIVION_DECALCASTER_H

#include "BSHavok/bhkCollisionFilter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

class bhkWorld;
class bhkWorldObject;
class bhkSimpleShapePhantom;

// Casts decals onto the collision of a world. Only the members used so far are declared.
// Type location src: OR PDB.
// CLASS DecalCaster. Name src: OR PDB
class DecalCaster
{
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
    // FUNCTION PC1.2.1 0x00533C40 XB1.2.1 ? PC1.2 0x00533B00 PC1.1 0x00528720 PC1.0 0x00528C50 XB1.0 ?.
    DecalCaster(float afRadius, UInt32 aiGroup);
    // FUNCTION PC1.2.1 0x00533980 XB1.2.1 ? PC1.2 0x00533840 PC1.1 0x00528450 PC1.0 0x00528980 XB1.0 ?.
    ~DecalCaster();
    // Scene object of the collision object of an entry body.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00533930 XB1.2.1 ? PC1.2 0x005337F0 PC1.1 0x005282F0 PC1.0 0x00528820 XB1.0 ?.
    class NiAVObject* GetAVObject(UInt32 aiIndex);
    // Casts a segment through the decal phantom and returns the hit count.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00533830 XB1.2.1 0x82287FF8 PC1.2 0x005336F0 PC1.1 0x00528350 PC1.0 0x00528880 XB1.0 ?.
    UInt32 Pick(NiPoint3& arFrom, NiPoint3& arTo, float afRadius);
protected:
    // Creates the phantom of the decal volume.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00533A00 XB1.2.1 0x82287DE8 PC1.2 0x005338C0 PC1.1 0x005284C0 PC1.0 0x005289F0 XB1.0 ?.
    void Init(float afRadius, UInt32 aiGroup);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005337E0 XB1.2.1 0x82288108 PC1.2 0x005336A0 PC1.1 0x005282A0 PC1.0 0x005287D0 XB1.0 ?.
    void Add(bhkWorld* apWorld);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Remove() { Add(0); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkRootCdPoint& GetCollision(UInt32 auiIndex);
    // Whether the decal layer collides with a layer.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCollision(COL_LAYER aeLayer, bool abCollide) { bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, aeLayer, abCollide); }

protected:
    hkAllCdPointCollector PointCollector; // 000. Name src: OR PDB
    NiPointer<bhkSimpleShapePhantom> spShapePhantom; // 1A0. Name src: OR PDB
};

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPhantom.h).
#ifndef BSHAVOK_BHKPHANTOM_H
#define BSHAVOK_BHKPHANTOM_H

#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/Phantom/hkPhantom.h>
#include "Types.h"


#include <hkbase/htl/hkArray.h>
#include <hkbase/memory/hkThreadMemory.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"
#include <xmmintrin.h>

// Common head of the phantom cinfos.
// Type location src: FNV PDB.
// CLASS hkPhantomCinfo. Name src: OR PDB
class hkPhantomCinfo : public hkWorldObjectCinfo
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkPhantomCinfo()
    {
        m_broadPhaseType = BROAD_PHASE_PHANTOM;
    }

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
            g_formHeap.FreeIfNotNull((char*)Ptr - ((UInt8*)Ptr)[-1]);
    }
};

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: OR PDB.
// CLASS bhkPhantom. Name src: EXE
class bhkPhantom : public bhkWorldObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00531F60 XB1.2.1 0x82286CF8 PC1.2 0x00531B60 PC1.1 0x00526820 PC1.0 0x00526D80 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AED00 XB1.2.1 0x827B8320 PC1.2 0x007070C0 PC1.1 0x00756620 PC1.0 0x007565D0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AECE0 XB1.2.1 0x827B82D0 PC1.2 0x007070A0 PC1.1 0x00756600 PC1.0 0x007565B0 XB1.0 ?.
    virtual void UpdateCFilter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AECA0 XB1.2.1 0x827B8260 PC1.2 0x00707060 PC1.1 0x007565D0 PC1.0 0x00756580 XB1.0 ?.
    virtual bool Remove();
    // FUNCTION PC1.2.1 0x008AEC30 XB1.2.1 0x827B8210 PC1.2 0x00706FF0 PC1.1 0x00756570 PC1.0 0x00756520 XB1.0 ?.
    virtual ~bhkPhantom();

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkPhantom() { ++iCount; cFlags = 0; }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CalcAabb(hkAabb& arAabb)
    {
        hkPhantom* pPhantom = this ? (hkPhantom*)phkObject : 0;
        if (pPhantom)
            pPhantom->calcAabb(arAabb);
    }

    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum FLAGS
    {
        BATCH_ADD_PHANTOM = 0x1,
        BATCH_REMOVE_PHANTOM = 0x2,
    };

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkPhantom* operator*() { return (hkPhantom*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bhkPhantom* Getbhk(const hkWorldObject* apObject) { return (bhkPhantom*)const_cast<hkWorldObject*>(apObject)->getUserData(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetPhantomFlags(UInt8 aucMask) { return cFlags & aucMask; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPhantomFlags(UInt8 aucFlags, bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearPhantomFlags(UInt32 auiFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QPhantomFlags(UInt32 auiFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetPhantomFlags() { cFlags = 0; }

protected:
    UInt8 cFlags;                    // 10. Name src: OR PDB

public:
    // GLOBAL PC1.2.1 0x00BA7F5C XB1.2.1 ? PC1.2 0x00B9C95C PC1.1 0x00B6344C PC1.0 0x00B497CC XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

#endif

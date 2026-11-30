// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkAabbPhantom.h).
#ifndef BSHAVOK_BHKAABBPHANTOM_H
#define BSHAVOK_BHKAABBPHANTOM_H

#include "BSHavok/bhkPhantom.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "SDK/BSMemory/AlignedNew16.h"
#include "Types.h"

// Havok cinfo of an AABB phantom.
// Type location src: FNV PDB.
// CLASS hkAabbPhantomCinfo. Name src: OR PDB
struct hkAabbPhantomCinfo : public hkPhantomCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NEW_DELETE_ALIGNED16
    inline hkAabbPhantomCinfo()
    {
        aabb.m_min.getQuad() = _mm_setzero_ps();
        aabb.m_max.getQuad() = _mm_setzero_ps();
    }

    hkAabb aabb;  // 20. Name src: OR PDB
};

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS bhkAabbPhantom. Name src: EXE
class hkAabbPhantom;
struct hkAabb;
// Defers the hkAabbPhantom type to the SetAabb instantiation.
// Type location src: inferred.
template<class Aabb> struct HavokAabbPhantomOf { typedef hkAabbPhantom Type; };

// Type location src: OR PDB.
class bhkAabbPhantom : public bhkPhantom
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD670 XB1.2.1 0x827CEAE0 PC1.2 0x007159D0 PC1.1 0x00770770 PC1.0 0x0078ED40 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkAabbPhantom* operator*() { return (hkAabbPhantom*)phkObject; }
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00532D70 XB1.2.1 ? PC1.2 F0x005329D0 PC1.1 F0x006821A0 PC1.0 F0x00799030 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x40; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00699D70 XB1.2.1 0x82457118 PC1.2 0x006996D0 PC1.1 0x00682190 PC1.0 0x006824B0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA8D0 XB1.2.1 0x827CA8C0 PC1.2 0x00712C60 PC1.1 0x00770680 PC1.0 0x00770940 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA7F0 XB1.2.1 0x827CA808 PC1.2 0x00712B80 PC1.1 0x007705A0 PC1.0 0x00770860 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA650 XB1.2.1 0x827CA688 PC1.2 0x007129E0 PC1.1 0x00770440 PC1.0 0x00770700 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA920 XB1.2.1 0x827CA938 PC1.2 0x00712CB0 PC1.1 0x007706D0 PC1.0 0x00770990 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // FUNCTION PC1.2.1 0x008BA5E0 XB1.2.1 0x827CA638 PC1.2 0x00712970 PC1.1 0x007703E0 PC1.0 0x007706A0 XB1.0 ?.
    virtual ~bhkAabbPhantom();

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkAabbPhantom() { ++iCount; cFlags = 0; }
    // Builds the phantom from its cinfo. Name src: inferred
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00699CE0 XB1.2.1 ? PC1.2 0x00699640 PC1.1 0x00682110 PC1.0 0x00682430 XB1.0 ?.
    bhkAabbPhantom(hkAabbPhantomCinfo* apInfo);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA750 XB1.2.1 0x827CA788 PC1.2 0x00712AE0 PC1.1 0x00770510 PC1.0 0x007707D0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BA6F0 XB1.2.1 0x827CA720 PC1.2 0x00712A80 PC1.1 0x007704D0 PC1.0 0x00770790 XB1.0 ?.
    void GetCinfo(hkAabbPhantomCinfo& arInfo);
    // Bounds of the Havok phantom, min then max.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0088D820 XB1.2.1 0x82795E00 PC1.2 0x006E5C50 PC1.1 0x00704E20 PC1.0 0x00705070 XB1.0 ?.
    void GetAabb(hkAabb& arB);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template<class Aabb> void SetAabb(const Aabb& arAabb)
    {
        if (void* pPhantom = phkObject)
        {
            MarkWrite();
            static_cast<typename HavokAabbPhantomOf<Aabb>::Type*>(pPhantom)->setAabb(arAabb);
            MarkWrite();
        }
    }

    // GLOBAL PC1.2.1 0x00BA802C XB1.2.1 ? PC1.2 0x00B9CA2C PC1.1 0x00B63A70 PC1.0 0x00B49DF8 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00699CE0 XB1.2.1 ? PC1.2 0x00699640 PC1.1 0x00682110 PC1.0 0x00682430 XB1.0 ?.
inline bhkAabbPhantom::bhkAabbPhantom(hkAabbPhantomCinfo* arInfo)
{
    Init((hkSerializableCinfo*)arInfo);
    ++iCount;
    cFlags = 0;
}

#endif

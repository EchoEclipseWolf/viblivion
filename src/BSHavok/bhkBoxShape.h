// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBoxShape.h).
#ifndef BSHAVOK_BHKBOXSHAPE_H
#define BSHAVOK_BHKBOXSHAPE_H

#include "BSHavok/bhkConvexShape.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "SDK/BSMemory/AlignedNew16.h"
#include "Types.h"

// Havok cinfo of a box: the half extents on top of the sphere-rep part.
// Type location src: FNV PDB.
// CLASS hkBoxShapeCinfo. Name src: OR PDB
struct hkBoxShapeCinfo : public hkConvexShapeCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NEW_DELETE_ALIGNED16
    hkBoxShapeCinfo()
    {
        hkVector4& rExtents = m_halfExtents; rExtents(0) = 1.0f; rExtents(1) = 1.0f; rExtents(2) = 1.0f;
    }

    bhkVector4 m_halfExtents;            // 10. Name src: OR PDB
};

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS bhkBoxShape. Name src: EXE
class hkBoxShape;

// Type location src: OR PDB.
class bhkBoxShape : public bhkConvexShape
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBoxShape* operator*() { return (hkBoxShape*)phkObject; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00564C80 XB1.2.1 0x822BBF48 PC1.2 0x00564BE0 PC1.1 0x00557F10 PC1.0 0x00558560 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008B7E10 XB1.2.1 0x827C7428 PC1.2 0x007101F0 PC1.1 0x00766910 PC1.0 0x00766C10 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8240 XB1.2.1 0x827C7998 PC1.2 0x00710620 PC1.1 0x00766CC0 PC1.0 0x00766FB0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B6A30 XB1.2.1 0x827C7598 PC1.2 F0x0071C1F0 PC1.1 0x00766A70 PC1.0 F0x0075E240 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008A2600 XB1.2.1 0x827B6D10 PC1.2 F0x006FAA50 PC1.1 F0x007345E0 PC1.0 F0x00734790 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00564C90 XB1.2.1 0x828E44F0 PC1.2 0x00564BF0 PC1.1 0x00557F20 PC1.0 0x00558570 XB1.0 ?.
    virtual UInt32 QCinfoSize();
    // FUNCTION PC1.2.1 0x008B7D50 XB1.2.1 0x827C7300 PC1.2 0x00710130 PC1.1 0x00766860 PC1.0 0x00766B60 XB1.0 ?.
    bhkBoxShape();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00564BF0 XB1.2.1 0x822BBF58 PC1.2 0x00564B50 PC1.1 0x00557E80 PC1.0 0x005584D0 XB1.0 ?.
    bhkBoxShape(const hkVector4& arExt);
    // Builds the box from half extents through Init.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00564080 XB1.2.1 0x82285E68 PC1.2 0x00564000 PC1.1 0x005579E0 PC1.0 0x00558070 XB1.0 ?.
    void Init(const hkVector4& arInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBoxShape* Gethk() const { return (hkBoxShape*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkVector4& GethkHalfExtents();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetCinfo(hkBoxShapeCinfo& arInfo);
    // Name src: OR PDB. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiPoint3 GetHalfExtents();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7E80 XB1.2.1 0x827C7470 PC1.2 0x00710260 PC1.1 0x00766970 PC1.0 0x00766C70 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7F40 XB1.2.1 0x827C7510 PC1.2 0x00710320 PC1.1 0x00766A20 PC1.0 0x00766D20 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8060 XB1.2.1 0x827C78C0 PC1.2 0x00710440 PC1.1 0x00766B20 PC1.0 0x00766E10 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8120 XB1.2.1 0x827C7618 PC1.2 0x00710500 PC1.1 0x00766BF0 PC1.0 0x00766EE0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7FA0 XB1.2.1 0x827C7718 PC1.2 0x00710380 PC1.1 0x00766A80 PC1.0 0x00766D70 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);
    // FUNCTION PC1.2.1 0x008B7DA0 XB1.2.1 0x827C72B0 PC1.2 0x00710180 PC1.1 0x007668B0 PC1.0 0x00766BB0 XB1.0 ?.
    virtual ~bhkBoxShape();

    // GLOBAL PC1.2.1 0x00BA7FF4 XB1.2.1 ? PC1.2 0x00B9C9F4 PC1.1 0x00B63948 PC1.0 0x00B49CD0 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
};

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00564BF0 XB1.2.1 0x822BBF58 PC1.2 0x00564B50 PC1.1 0x00557E80 PC1.0 0x005584D0 XB1.0 ?.
inline bhkBoxShape::bhkBoxShape(const hkVector4& arExt)
{
    ++iCount;
    Init(arExt);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00564C90 XB1.2.1 0x828E44F0 PC1.2 0x00564BF0 PC1.1 0x00557F20 PC1.0 0x00558570 XB1.0 ?.
inline UInt32 bhkBoxShape::QCinfoSize()
{
    return 0x20;
}

#endif

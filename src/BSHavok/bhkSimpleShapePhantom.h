// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSimpleShapePhantom.h).
#ifndef BSHAVOK_BHKSIMPLESHAPEPHANTOM_H
#define BSHAVOK_BHKSIMPLESHAPEPHANTOM_H

#include "BSHavok/bhkShapePhantom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/phantom/hkSimpleShapePhantom.h>
#include "Types.h"

class NiCloningProcess;
class hkSerializableCinfo;

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS bhkSimpleShapePhantom. Name src: EXE
class hkSimpleShapePhantom;

// Type location src: FNV PDB.
// CLASS hkSimpleShapePhantomCinfo. Name src: OR PDB
struct hkSimpleShapePhantomCinfo : public hkShapePhantomCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSimpleShapePhantomCinfo() {}
};

// Type location src: OR PDB.
class bhkSimpleShapePhantom : public bhkShapePhantom
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD670 XB1.2.1 ? PC1.2 F0x007159D0 PC1.1 F0x00770770 PC1.0 F0x0078ED40 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSimpleShapePhantom* operator*() { return (hkSimpleShapePhantom*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkArray<hkSimpleShapePhantom::hkCollisionDetail>& GetCollisionDetails() { return (**this)->getCollisionDetails(); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetCinfo(hkSimpleShapePhantomCinfo& arInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD5A0 XB1.2.1 ? PC1.2 F0x00707680 PC1.1 F0x0078EA70 PC1.0 F0x00756B40 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSimpleShapePhantomCinfo* QCinfoPtr() { bool bCreated; return (hkSimpleShapePhantomCinfo*)CreateCinfo(bCreated); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00532060 XB1.2.1 0x82286DD8 PC1.2 0x00531C60 PC1.1 0x00526910 PC1.0 0x00526E70 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF270 XB1.2.1 0x827B7DF8 PC1.2 F0x007070C0 PC1.1 0x00756B40 PC1.0 0x00756AF0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD2D0 XB1.2.1 0x82286DE8 PC1.2 0x00715690 PC1.1 0x0078E7E0 PC1.0 0x00526E80 XB1.0 ?.
    virtual UInt32 QCinfoSize();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF0E0 XB1.2.1 ? PC1.2 F0x007074A0 PC1.1 0x007569E0 PC1.0 0x00756990 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF1A0 XB1.2.1 ? PC1.2 F0x00707560 PC1.1 0x00756A90 PC1.0 0x00756A40 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // FUNCTION PC1.2.1 0x008AEFB0 XB1.2.1 0x827B7AD8 PC1.2 0x00707370 PC1.1 0x007568D0 PC1.0 0x00756880 XB1.0 ?.
    virtual ~bhkSimpleShapePhantom();

    // FUNCTION PC1.2.1 0x008AF020 XB1.2.1 0x82286BB0 PC1.2 0x007073E0 PC1.1 0x00756930 PC1.0 0x007568E0 XB1.0 ?.
    bhkSimpleShapePhantom();
    // FUNCTION PC1.2.1 0x00531FC0 XB1.2.1 0x82286B48 PC1.2 0x00531BC0 PC1.1 0x00526880 PC1.0 0x00526DE0 XB1.0 ?.
    bhkSimpleShapePhantom(hkSimpleShapePhantomCinfo* arInfo);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF070 XB1.2.1 ? PC1.2 0x00707430 PC1.1 0x00756980 PC1.0 0x00756930 XB1.0 ?.
    static NiObject* CreateObject();

    // GLOBAL PC1.2.1 0x00BA7F74 XB1.2.1 ? PC1.2 0x00B9C974 PC1.1 0x00B63464 PC1.0 0x00B497E4 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkSimpleShapePhantom::GetCinfo(hkSimpleShapePhantomCinfo& arInfo)
{
    bhkShapePhantom::GetCinfo(arInfo);
}

// FUNCTION PC1.2.1 0x008AF020 XB1.2.1 0x82286BB0 PC1.2 0x007073E0 PC1.1 0x00756930 PC1.0 0x007568E0 XB1.0 ?.
inline bhkSimpleShapePhantom::bhkSimpleShapePhantom()
{
    ++iCount;
    cFlags = 0;
}

// FUNCTION PC1.2.1 0x00531FC0 XB1.2.1 0x82286B48 PC1.2 0x00531BC0 PC1.1 0x00526880 PC1.0 0x00526DE0 XB1.0 ?.
inline bhkSimpleShapePhantom::bhkSimpleShapePhantom(hkSimpleShapePhantomCinfo* arInfo)
{
    Init((hkSerializableCinfo*)arInfo);
    ++iCount;
    cFlags = 0;
}

#endif

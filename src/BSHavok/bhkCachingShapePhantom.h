// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCachingShapePhantom.h).
#ifndef BSHAVOK_BHKCACHINGSHAPEPHANTOM_H
#define BSHAVOK_BHKCACHINGSHAPEPHANTOM_H

#include "BSHavok/bhkShapePhantom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

class NiCloningProcess;
class hkSerializableCinfo;

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: FNV PDB.
// CLASS bhkCachingShapePhantom. Name src: EXE
// CLASS hkCachingShapePhantomCinfo. Name src: OR PDB
class hkCachingShapePhantomCinfo : public hkShapePhantomCinfo
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCachingShapePhantomCinfo() {}
};

// Type location src: OR PDB.
class bhkCachingShapePhantom : public bhkShapePhantom
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD670 XB1.2.1 ? PC1.2 F0x007159D0 PC1.1 F0x00770770 PC1.0 F0x0078ED40 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD5A0 XB1.2.1 0x827CE9A8 PC1.2 0x00707680 PC1.1 0x0078EA70 PC1.0 0x00756B40 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD2D0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x0078E7E0 PC1.0 F0x00526E80 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x60; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BD2C0 XB1.2.1 ? PC1.2 0x00715680 PC1.1 0x0078E7D0 PC1.0 0x0078EAB0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD550 XB1.2.1 0x827CE930 PC1.2 0x00707630 PC1.1 0x0078EA20 PC1.0 0x0078ECF0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD3C0 XB1.2.1 0x827CE7E8 PC1.2 0x007074A0 PC1.1 0x0078E8C0 PC1.0 0x0078EB90 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD480 XB1.2.1 0x827CE880 PC1.2 0x00707560 PC1.1 0x0078E970 PC1.0 0x0078EC40 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // FUNCTION PC1.2.1 0x008BD250 XB1.2.1 0x827CE6B0 PC1.2 0x00715610 PC1.1 0x0078E770 PC1.0 0x0078EA50 XB1.0 ?.
    virtual ~bhkCachingShapePhantom();

    // FUNCTION PC1.2.1 0x008BD2E0 XB1.2.1 0x827CE728 PC1.2 0x007156A0 PC1.1 0x0078E7F0 PC1.0 0x0078EAC0 XB1.0 ?.
    bhkCachingShapePhantom();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD350 XB1.2.1 0x827CE7A0 PC1.2 0x00715710 PC1.1 0x0078E860 PC1.0 0x0078EB30 XB1.0 ?.
    static NiObject* CreateObject();

    // GLOBAL PC1.2.1 0x00BA804C XB1.2.1 ? PC1.2 0x00B9CA4C PC1.1 0x00B65678 PC1.0 0x00B4BA00 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// FUNCTION PC1.2.1 0x008BD2E0 XB1.2.1 0x827CE728 PC1.2 0x007156A0 PC1.1 0x0078E7F0 PC1.0 0x0078EAC0 XB1.0 ?.
inline bhkCachingShapePhantom::bhkCachingShapePhantom()
{
    ++iCount;
    cFlags = 0;
}

#endif

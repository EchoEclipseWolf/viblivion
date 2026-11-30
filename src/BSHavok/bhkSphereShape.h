// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSphereShape.h).
#ifndef BSHAVOK_BHKSPHERESHAPE_H
#define BSHAVOK_BHKSPHERESHAPE_H

#include "BSHavok/bhkConvexShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;
class NiNode;

// CLASS bhkSphereShape. Name src: EXE
class hkSphereShape;

// Type location src: OR PDB.
class bhkSphereShape : public bhkConvexShape
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSphereShape* operator*() { return (hkSphereShape*)phkObject; }
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00419750 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 8; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00532150 XB1.2.1 0x82285F28 PC1.2 0x00531DA0 PC1.1 0x005269F0 PC1.0 0x00526F60 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008AF380 XB1.2.1 0x827B7760 PC1.2 0x007077A0 PC1.1 0x00756C40 PC1.0 0x00756C60 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 0x008AF2C0 XB1.2.1 0x827B76F8 PC1.2 0x007076E0 PC1.1 0x00756B90 PC1.0 0x00756BB0 XB1.0 ?.
    bhkSphereShape();
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00532090 XB1.2.1 0x82285F38 PC1.2 0x00531CE0 PC1.1 0x00526940 PC1.0 0x00526EB0 XB1.0 ?.
    bhkSphereShape(float afRadius, bool abScale);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF680 XB1.2.1 0x827B7A60 PC1.2 0x00707AD0 PC1.1 0x00756F00 PC1.0 0x00756F20 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF3F0 XB1.2.1 0x827B77A8 PC1.2 0x00707810 PC1.1 0x00756CA0 PC1.0 0x00756CC0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF4F0 XB1.2.1 0x827B7848 PC1.2 0x00707910 PC1.1 0x00756D90 PC1.0 0x00756DB0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF550 XB1.2.1 0x827B78E8 PC1.2 0x007079A0 PC1.1 0x00756DF0 PC1.0 0x00756E10 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF4B0 XB1.2.1 0x827B7698 PC1.2 0x007078D0 PC1.1 0x00756D50 PC1.0 0x00756D70 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF600 XB1.2.1 0x827B79B0 PC1.2 0x00707A50 PC1.1 0x00756E90 PC1.0 0x00756EB0 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);
    // FUNCTION PC1.2.1 0x008AF310 XB1.2.1 0x827B7648 PC1.2 0x00707730 PC1.1 0x00756BE0 PC1.0 0x00756C00 XB1.0 ?.
    virtual ~bhkSphereShape();

    // GLOBAL PC1.2.1 0x00BA7F80 XB1.2.1 ? PC1.2 0x00B9C980 PC1.1 0x00B63470 PC1.0 0x00B497F0 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

#endif

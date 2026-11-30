// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSphereRepShape.h).
#ifndef BSHAVOK_BHKSPHEREREPSHAPE_H
#define BSHAVOK_BHKSPHEREREPSHAPE_H

#include "BSHavok/bhkShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

// Havok cinfo for sphere-represented shapes.
// Type location src: FNV PDB.
// CLASS hkSphereRepShapeCinfo. Name src: OR PDB
struct hkSphereRepShapeCinfo : public hkShapeCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkSphereRepShapeCinfo() {}
};

// Cinfo of convex shapes: adds the convex radius.
// Type location src: inferred.
// CLASS hkConvexShapeCinfo. Name src: OR PDB
struct hkConvexShapeCinfo : public hkSphereRepShapeCinfo
{
    float m_radius;                     // 04. Name src: OR PDB

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkConvexShapeCinfo() : m_radius(fDefaultRadius) {}

    // GLOBAL PC1.2.1 0x00B2EFC4 XB1.2.1 0x82A5159C PC1.2 0x00B24DDC PC1.1 0x00AE68D4 PC1.0 0x00AD12C4 XB1.0 ?. Name src: OR PDB
    static float fDefaultRadius;
};

// Cinfo of bhkSphereShape.
// Type location src: inferred.
// CLASS hkSphereShapeCinfo. Name src: OR PDB
struct hkSphereShapeCinfo : public hkConvexShapeCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkSphereShapeCinfo() {}
};

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: OR PDB.
// CLASS bhkSphereRepShape. Name src: EXE
class bhkSphereRepShape : public bhkShape
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00531E20 XB1.2.1 0x82285D98 PC1.2 F0x00531990 PC1.1 0x005267C0 PC1.0 0x00526CF0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AE9A0 XB1.2.1 0x827B73F8 PC1.2 F0x006FAEA0 PC1.1 0x007563D0 PC1.0 0x00756370 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82285DA8 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkSphereRepShape() { ++iCount; }
    // FUNCTION PC1.2.1 0x008AE930 XB1.2.1 0x827B73A8 PC1.2 0x00706CF0 PC1.1 0x00756370 PC1.0 0x00756310 XB1.0 ?.
    virtual ~bhkSphereRepShape();

    // GLOBAL PC1.2.1 0x00BA7F44 XB1.2.1 ? PC1.2 0x00B9C944 PC1.1 0x00B63434 PC1.0 0x00B497B4 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

#endif

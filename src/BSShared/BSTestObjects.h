// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSTestObjects.h).
#pragma once
#include "Types.h"

class NiAVObject;
class NiPoint3;
class NiColorA;

// Debug display geometry builders.
// Type location src: OR PDB.
// CLASS BSTestObjects. Name src: OR PDB
class BSTestObjects
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FBC40 XB1.2.1 0x825A82D8 PC1.2 0x007B48C0 PC1.1 0x0076C660 PC1.0 0x0076C960 XB1.0 ?.
    static NiAVObject* CreateBox(NiPoint3& arExtents, const NiColorA* apColor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FC010 XB1.2.1 0x825A8740 PC1.2 0x007B4C90 PC1.1 0x0076CAA0 PC1.0 0x0076CDA0 XB1.0 ?.
    static NiAVObject* CreateSphere(float afRadius, UInt32 aiSlices, UInt32 aiStacks, const NiColorA* apColor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FCDC0 XB1.2.1 0x825A9328 PC1.2 0x007B5A40 PC1.1 0x0076D5F0 PC1.0 0x0076D8F0 XB1.0 ?.
    static NiAVObject* CreateDirArrow(const NiPoint3& arDir, const NiColorA* apColor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FD1D0 XB1.2.1 0x825A9718 PC1.2 0x007B5E50 PC1.1 0x0076DA00 PC1.0 0x0076DD00 XB1.0 ?.
    static NiAVObject* CreateCoordinateJack(float afScale);

    // GLOBAL PC1.2.1 0x00AD1338 XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static const NiColorA pColorA[10];
};

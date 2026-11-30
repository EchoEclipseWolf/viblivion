// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharControllerShape.h).
#ifndef BSHAVOK_BHKCHARCONTROLLERSHAPE_H
#define BSHAVOK_BHKCHARCONTROLLERSHAPE_H

#include "BSHavok/bhkConvexVerticesShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkcollide/shape/ConvexVertices/hkConvexVerticesShape.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkStridedVertices.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkCharControllerShape. Name src: EXE
class bhkCharControllerShape : public bhkConvexVerticesShape
{
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008D2770 XB1.2.1 0x827E65D8 PC1.2 0x0072A9E0 PC1.1 0x007A65A0 PC1.0 0x007A66F0 XB1.0 ?.
    static bhkCharControllerShape* CreateFromHull(hkArray<hkVector4>& arVerts);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00564C90 XB1.2.1 ? PC1.2 F0x00564BF0 PC1.1 F0x00557F20 PC1.0 F0x00558570 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x20; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008D2760 XB1.2.1 ? PC1.2 0x0072A9D0 PC1.1 0x007A6560 PC1.0 0x007A66B0 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008D26C0 XB1.2.1 0x827E64E0 PC1.2 0x0072A930 PC1.1 0x007A64D0 PC1.0 0x007A6620 XB1.0 ?.
    bhkCharControllerShape(hkConvexVerticesShapeCinfo* apInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008D25A0 XB1.2.1 0x827E6370 PC1.2 0x0072A810 PC1.1 0x007A63B0 PC1.0 0x007A6500 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
};

// Type location src: OR PDB.
// CLASS hkCharControllerShape. Name src: EXE
class hkCharControllerShape : public hkConvexVerticesShape
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCharControllerShape(const hkStridedVertices& arVertices, const hkArray<hkVector4>& arPlanes, hkReal afRadius)
        : hkConvexVerticesShape(arVertices, arPlanes, afRadius) {}
    // Upright capsule-like hull: the box is the cached AABB moved by the translation only.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008D2450 XB1.2.1 ? PC1.2 0x0072A710 PC1.1 0x007A62B0 PC1.0 0x007A6400 XB1.0 ?.
    virtual void getAabb(const hkTransform& arLocalToWorld, hkReal afTolerance, hkAabb& arOut) const;
};

#endif

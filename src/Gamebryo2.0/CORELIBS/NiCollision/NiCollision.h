// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCollision.h).
#ifndef GAMEBRYO_NICOLLISION_H
#define GAMEBRYO_NICOLLISION_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphereBV.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: OR PDB.
// CLASS NiCollisionConvert. Name src: Gamebryo 2.3.0.1
class NiCollisionConvert
{
public:
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095D830 XB1.2.1 ? PC1.2 0x006BE970 PC1.1 0x006A5670 PC1.0 0x006A54E0 XB1.0 ?.
    static NiBoundingVolume* ConvertToSphereBV_Fast(float fRadius,
        const NiPoint3& kCenter);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095D860 XB1.2.1 0x8288C4E8 PC1.2 0x006BE9A0 PC1.1 0x006A56A0 PC1.0 0x006A5510 XB1.0 ?.
    static NiBoundingVolume* ConvertToSphereBV_Safe(float fRadius,
        const NiPoint3& kCenter);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095D8B0 XB1.2.1 0x8288C568 PC1.2 0x006BE9F0 PC1.1 0x006A56F0 PC1.0 0x006A5560 XB1.0 ?.
    static NiBoundingVolume* ConvertToBoxBV(unsigned short usQuantity,
        const NiPoint3* pkVertex);

protected:
    // A static instance of sphereBV used during NiMain's collision testing
    // when converting an NiBound to an NiSphereBV.
    static NiSphereBV ms_kSphereABV;
};

#endif

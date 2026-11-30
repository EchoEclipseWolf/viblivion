// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCollision.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBox.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoxBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollision.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"

// DEST PC1.2.1 0x00A27BB0 XB1.2.1 ? PC1.2 0x00A264F0 PC1.1 0x009FA420 PC1.0 0x009E8DB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA9A70 XB1.2.1 ? PC1.2 0x00B3C22C PC1.1 0x00B0060C PC1.0 0x00AE6954 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiSphereBV NiCollisionConvert::ms_kSphereABV;

// "Fast" version returns a reference to static member data for speed.
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095D830 XB1.2.1 ? PC1.2 0x006BE970 PC1.1 0x006A5670 PC1.0 0x006A54E0 XB1.0 ?.
NiBoundingVolume* NiCollisionConvert::ConvertToSphereBV_Fast(float fRadius,
    const NiPoint3& kCenter)
{
    ms_kSphereABV.SetRadius(fRadius);
    ms_kSphereABV.SetCenter(kCenter);
    return &ms_kSphereABV;
}

// "Safe" version returns a pointer to an allocated NiSphereBV.
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095D860 XB1.2.1 0x8288C4E8 PC1.2 0x006BE9A0 PC1.1 0x006A56A0 PC1.0 0x006A5510 XB1.0 ?.
NiBoundingVolume* NiCollisionConvert::ConvertToSphereBV_Safe(float fRadius,
    const NiPoint3& kCenter)
{
    NiSphereBV* pkSphereBV = new NiSphereBV;

    pkSphereBV->SetRadius(fRadius);
    pkSphereBV->SetCenter(kCenter);

    return pkSphereBV;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095D8B0 XB1.2.1 0x8288C568 PC1.2 0x006BE9F0 PC1.1 0x006A56F0 PC1.0 0x006A5560 XB1.0 ?.
NiBoundingVolume* NiCollisionConvert::ConvertToBoxBV(
    unsigned short usQuantity, const NiPoint3* pkVertex)
{
    assert(usQuantity > 0 && pkVertex);
    if (usQuantity == 0 || pkVertex == 0)
        return 0;

    NiBox kBox;
    kBox.CreateFromData(usQuantity, pkVertex);

    NiBoxBV* pkBoxBV = new NiBoxBV;
    pkBoxBV->SetBox(kBox);

    return pkBoxBV;
}

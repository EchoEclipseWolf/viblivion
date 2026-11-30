// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCollisionSDM.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoxBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollision.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionData.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionSDM.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiHalfSpaceBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphereBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiUnionBV.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h"

// GLOBAL PC1.2.1 0x00BA9A65 XB1.2.1 ? PC1.2 0x00B3C221 PC1.1 0x00B00601 PC1.0 0x00AE6949 XB1.0 ?. Name src: Gamebryo 2.3.0.1
bool NiCollisionSDM::ms_bInitialized = false;

// Name src: Gamebryo 2.3.0.1. Locals src: OR PDB. GLOBAL PC1.2.1 0x00BA9A68 XB1.2.1 ? PC1.2 0x00B3C224 PC1.1 0x00B00604 PC1.0 0x00AE694C XB1.0 ? `NiCollisionSDM::NiCollisionSDM'::`2'::siCounter
// FUNCTION PC1.2.1 0x0095A250 XB1.2.1 ? PC1.2 0x006BB360 PC1.1 0x006A2650 PC1.0 0x006A24C0 XB1.0 ?.
NiCollisionSDM::NiCollisionSDM()
{
    static int siCounter = 0;
    if (siCounter++ == 0)
    {
        NiStaticDataManager::AddLibrary(NiCollisionSDM::Init,
            NiCollisionSDM::Shutdown);
    }
}

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00959F00 XB1.2.1 0x82888300 PC1.2 0x006BB010 PC1.1 0x006A2330 PC1.0 0x006A21A0 XB1.0 ?.
void NiCollisionSDM::Init()
{
    NiImplementSDMInitCheck();

    NiStream::RegisterLoader("NiCollisionData", NiCollisionData::CreateObject);

    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::BOX_BV] = NiBoxBV::CreateFromStream;
    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::CAPSULE_BV] = NiCapsuleBV::CreateFromStream;
    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::HALFSPACE_BV] = NiHalfSpaceBV::CreateFromStream;
    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::LOZENGE_BV] = NiSphereBV::ConvertLozengeToSphereBoundingVolume;
    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::SPHERE_BV] = NiSphereBV::CreateFromStream;
    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::UNION_BV] = NiUnionBV::CreateFromStream;

    unsigned int uiSize = NiBoundingVolume::MAXTYPE_BV;
    unsigned int uiSizeSqr = uiSize*uiSize;

    NiBVTestIntersectFunction* pTIF =
        new NiBVTestIntersectFunction[uiSizeSqr];

    pTIF[ 0] = NiSphereBV::SphereSphereTestIntersect;
    pTIF[ 1] = 0; // Sphere-Box
    pTIF[ 2] = 0; // Sphere-Capsule
    pTIF[ 3] = 0; // Sphere-UNUSED
    pTIF[ 4] = 0; // Sphere-Union
    pTIF[ 5] = 0; // Sphere-HalfSpace

    pTIF[ 6] = NiBoxBV::BoxSphereTestIntersect;
    pTIF[ 7] = NiBoxBV::BoxBoxTestIntersect;
    pTIF[ 8] = NiBoxBV::BoxCapsuleTestIntersect;
    pTIF[ 9] = 0; // Box-UNUSED
    pTIF[10] = 0; // Box-Union
    pTIF[11] = 0; // Box-HalfSpace

    pTIF[12] = NiCapsuleBV::CapsuleSphereTestIntersect;
    pTIF[13] = 0; // Capsule-Box
    pTIF[14] = NiCapsuleBV::CapsuleCapsuleTestIntersect;
    pTIF[15] = 0; // Capsule-UNUSED
    pTIF[16] = 0; // Capsule-Union
    pTIF[17] = 0; // Capsule-HalfSpace

    pTIF[18] = 0; // UNUSED-Sphere
    pTIF[19] = 0; // UNUSED-Box
    pTIF[20] = 0; // UNUSED-Capsule
    pTIF[21] = 0; // UNUSED-UNUSED
    pTIF[22] = 0; // UNUSED-Union
    pTIF[23] = 0; // UNUSED-HalfSpace

    pTIF[24] = NiUnionBV::UnionOtherTestIntersect; // Union-Sphere
    pTIF[25] = NiUnionBV::UnionOtherTestIntersect; // Union-Box
    pTIF[26] = NiUnionBV::UnionOtherTestIntersect; // Union-Capsule
    pTIF[27] = 0;                                  // Union-UNUSED
    pTIF[28] = NiUnionBV::UnionUnionTestIntersect; // Union-Union
    pTIF[29] = NiUnionBV::UnionOtherTestIntersect; // Union-HalfSpace

    pTIF[30] = NiHalfSpaceBV::HalfSpaceSphereTestIntersect;
    pTIF[31] = NiHalfSpaceBV::HalfSpaceBoxTestIntersect;
    pTIF[32] = NiHalfSpaceBV::HalfSpaceCapsuleTestIntersect;
    pTIF[33] = 0; // HalfSpace-UNUSED
    pTIF[34] = 0; // HalfSpace-Union
    pTIF[35] = NiHalfSpaceBV::HalfSpaceHalfSpaceTestIntersect;

    NiBVFindIntersectFunction* pFIF =
        new NiBVFindIntersectFunction[uiSizeSqr];

    pFIF[ 0] = NiSphereBV::SphereSphereFindIntersect;
    pFIF[ 1] = 0; // Sphere-Box
    pFIF[ 2] = 0; // Sphere-Capsule
    pFIF[ 3] = 0; // Sphere-UNUSED
    pFIF[ 4] = 0; // Sphere-Union
    pFIF[ 5] = 0; // Sphere-HalfSpace

    pFIF[ 6] = NiBoxBV::BoxSphereFindIntersect;
    pFIF[ 7] = NiBoxBV::BoxBoxFindIntersect;
    pFIF[ 8] = NiBoxBV::BoxCapsuleFindIntersect;
    pFIF[ 9] = 0; // Box-UNUSED
    pFIF[10] = 0; // Box-Union
    pFIF[11] = 0; // Box-HalfSpace

    pFIF[12] = NiCapsuleBV::CapsuleSphereFindIntersect;
    pFIF[13] = 0; // Capsule-Box
    pFIF[14] = NiCapsuleBV::CapsuleCapsuleFindIntersect;
    pFIF[15] = 0; // Capsule-UNUSED
    pFIF[16] = 0; // Capsule-Union
    pFIF[17] = 0; // Capsule-HalfSpace

    pFIF[18] = 0; // UNUSED-Sphere
    pFIF[19] = 0; // UNUSED-Box
    pFIF[20] = 0; // UNUSED-Capsule
    pFIF[21] = 0; // UNUSED-UNUSED
    pFIF[22] = 0; // UNUSED-Union
    pFIF[23] = 0; // UNUSED-HalfSpace

    pFIF[24] = NiUnionBV::UnionOtherFindIntersect;
    pFIF[25] = NiUnionBV::UnionOtherFindIntersect;
    pFIF[26] = NiUnionBV::UnionOtherFindIntersect;
    pFIF[27] = NiUnionBV::UnionOtherFindIntersect;
    pFIF[28] = NiUnionBV::UnionUnionFindIntersect;
    pFIF[29] = NiUnionBV::UnionOtherFindIntersect;

    pFIF[30] = NiHalfSpaceBV::HalfSpaceSphereFindIntersect;
    pFIF[31] = NiHalfSpaceBV::HalfSpaceBoxFindIntersect;
    pFIF[32] = NiHalfSpaceBV::HalfSpaceCapsuleFindIntersect;
    pFIF[33] = 0; // HalfSpace-UNUSED
    pFIF[34] = 0; // HalfSpace-Union
    pFIF[35] = NiHalfSpaceBV::HalfSpaceHalfSpaceFindIntersect;

    NiBVTriTestIntersectFunction* pTTF =
        new NiBVTriTestIntersectFunction[uiSize];

    pTTF[0] = NiSphereBV::SphereTriTestIntersect;
    pTTF[1] = NiBoxBV::BoxTriTestIntersect;
    pTTF[2] = NiCapsuleBV::CapsuleTriTestIntersect;
    pTTF[3] = 0; // UNUSED-TRI
    pTTF[4] = NiUnionBV::UnionTriTestIntersect;
    pTTF[5] = NiHalfSpaceBV::HalfSpaceTriTestIntersect;

    NiBVTriFindIntersectFunction* pFTF =
        new NiBVTriFindIntersectFunction[uiSize];

    pFTF[0] = NiSphereBV::SphereTriFindIntersect;
    pFTF[1] = NiBoxBV::BoxTriFindIntersect;
    pFTF[2] = NiCapsuleBV::CapsuleTriFindIntersect;
    pFTF[3] = 0; // UNUSED-TRI
    pFTF[4] = NiUnionBV::UnionTriFindIntersect;
    pFTF[5] = NiHalfSpaceBV::HalfSpaceTriFindIntersect;

    NiBoundingVolume::ms_pfnTestFuncTable = pTIF;
    NiBoundingVolume::ms_pfnFindFuncTable = pFIF;
    NiBoundingVolume::ms_pfnTriTestFuncTable = pTTF;
    NiBoundingVolume::ms_pfnTriFindFuncTable = pFTF;
    NiBoundingVolume::ms_pfnConvertToSphereBV_Fast = 
        NiCollisionConvert::ConvertToSphereBV_Fast;
    NiBoundingVolume::ms_pfnConvertToSphereBV_Safe = 
        NiCollisionConvert::ConvertToSphereBV_Safe;
    NiBoundingVolume::ms_pfnConvertToBoxBV = 
        NiCollisionConvert::ConvertToBoxBV;
#if defined (_PS3) && defined(ENABLE_PARALLEL_PICK)
    NiCollisionWorkflow::InitializePools();
#endif
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0095A1B0 XB1.2.1 0x828886A8 PC1.2 0x006BB2C0 PC1.1 0x006A25A0 PC1.0 0x006A2410 XB1.0 ?.
void NiCollisionSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiStream::UnregisterLoader("NiCollisionData");

    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::BOX_BV] = 0;
    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::CAPSULE_BV] = 0;
    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::HALFSPACE_BV] = 0;
    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::LOZENGE_BV] = 0;
    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::SPHERE_BV] = 0;
    NiBoundingVolume::ms_apfnLoaders[NiBoundingVolume::UNION_BV] = 0;

    NiFree(NiBoundingVolume::ms_pfnTestFuncTable);
    NiFree(NiBoundingVolume::ms_pfnFindFuncTable);
    NiFree(NiBoundingVolume::ms_pfnTriTestFuncTable);
    NiFree(NiBoundingVolume::ms_pfnTriFindFuncTable);

    NiBoundingVolume::ms_pfnTestFuncTable = 0;
    NiBoundingVolume::ms_pfnFindFuncTable = 0;
    NiBoundingVolume::ms_pfnTriTestFuncTable = 0;
    NiBoundingVolume::ms_pfnTriFindFuncTable = 0;
    NiBoundingVolume::ms_pfnConvertToSphereBV_Fast = 0;
    NiBoundingVolume::ms_pfnConvertToSphereBV_Safe = 0;
    NiBoundingVolume::ms_pfnConvertToBoxBV = 0;
}

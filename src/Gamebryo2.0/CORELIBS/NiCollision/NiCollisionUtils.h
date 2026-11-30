// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCollisionUtils.h).
#ifndef GAMEBRYO_NICOLLISIONUTILS_H
#define GAMEBRYO_NICOLLISIONUTILS_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

class NiAVObject;

// Type location src: OR PDB.
// CLASS NiCollisionUtils. Name src: inferred
class NiCollisionUtils
{
public:
    // Collision-group intersection tests. Name src: Gamebryo 1.2.2.6.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool BoundingVolumeTestIntersect(float fTime, NiAVObject* pkObj1, NiAVObject* pkObj2);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool BoundingVolumeFindIntersect(float fTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
        float& fIntrTime, NiPoint3& kIntrPoint, bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int TriTriTestIntersect(float fTime, NiAVObject* pkGeom1, NiAVObject* pkGeom2, bool& bCollision);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int TriTriFindIntersect(float fTime, NiAVObject* pkGeom1, NiAVObject* pkGeom2, bool bCalcNormals,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool TriToBndVolTestIntersect(float fTime, NiAVObject* pkTBG, NiAVObject* pkOther, bool& bCollision);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int TriToBndVolFindIntersect(float fTime, NiAVObject* pkTBG, NiAVObject* pkOther, bool bCalcNormals,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0096E4C0 XB1.2.1 ? PC1.2 0x006CF7A0 PC1.1 0x006B5130 PC1.0 0x006B4FA0 XB1.0 ?.
    static bool FindBoundIntersect(NiAVObject* pkObj, const NiPoint3& kOrigin,
        const NiPoint3& kDir);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (+!bCull&&; -&&!bCull).
    // FUNCTION PC1.2.1 0x0096E5E0 XB1.2.1 ? PC1.2 0x006CF8C0 PC1.1 0x006B5210 PC1.0 0x006B5080 XB1.0 ?.
    static bool IntersectTriangle(const NiPoint3& kOrigin,
        const NiPoint3& kDir, const NiPoint3& kV1,
        const NiPoint3& kV2, const NiPoint3& kV3, bool bCull,
        NiPoint3& kIntersect, float& r, float& s,
        float& t);
};

#endif

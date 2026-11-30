// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCollisionTraversals.h).
#ifndef GAMEBRYO_NICOLLISIONTRAVERSALS_H
#define GAMEBRYO_NICOLLISIONTRAVERSALS_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionData.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

class NiAVObject;
class NiNode;
class NiPick;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriStrips;
class NiTriShape;

namespace NiCollisionTraversals
{
    // GLOBAL PC1.2.1 0x00BA9A6C XB1.2.1 0x82AEDF21 PC1.2 0x00B3C228 PC1.1 0x00B00608 PC1.0 0x00AE6950 XB1.0 ?. Name src: OR PDB
    extern bool sbPickParticles;
    bool FindIntersections(const NiPoint3& origin, const NiPoint3& direction,
        NiPick& pick, NiAVObject* root);
    bool FindIntersectionsSwitchNode(const NiPoint3& origin,
        const NiPoint3& direction, NiPick& pick, NiSwitchNode* switchNode);
    bool FindIntersectionsNode(const NiPoint3& origin,
        const NiPoint3& direction, NiPick& pick, NiNode* node);
    bool FindIntersectionsTriBasedGeom(const NiPoint3& origin,
        const NiPoint3& direction, NiPick& pick, NiTriBasedGeom* geometry);
    bool FindIntersectionsOneStripFastPath(const NiPoint3& origin,
        const NiPoint3& direction, NiPick& pick, NiTriStrips* geometry);
    bool FindIntersectionsTriShapeFastPath(const NiPoint3& origin,
        const NiPoint3& direction, NiPick& pick, NiTriShape* geometry);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CreateWorldVertices(NiAVObject* pkObj);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateWorldVertices(NiAVObject* pkObj);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
	NiCollisionGroup::Record& kRecord1);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int TestCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
	NiCollisionGroup::Record& kRecord1, bool& bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int BoundsTestCheck(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, 
    NiCollisionData::CollisionTest eCollisionTest);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int TestCollisionDataAndCollisions(float fDeltaTime,
	NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int FindCollisionDataAndCollisions(float fDeltaTime,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int TestCollisionsForRecord0(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollisionSuccess);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int TestCollisionsForRecord1(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollisionSuccess);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int TestPropagateCollisions(float fDeltaTime, 
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollisionSuccess);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool ShouldPropagationOccur(NiCollisionData::PropagationMode ePropagation,
    bool bCollisionSuccess);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int FindCollisionsForRecord0(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int FindCollisionsForRecord1(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int PropagateCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
	NiCollisionGroup::Record& kRecord1, bool bCollisionSuccess);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int TestHandleCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
	NiCollisionGroup::Record& kRecord1, bool& bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int HandleCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
	NiCollisionGroup::Record& kRecord1, NiCollisionGroup::Intersect& kIntr,
	bool& bCollision);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int FindCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
	NiCollisionGroup::Record& kRecord1);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CreateOBB(NiAVObject* pkRoot, int iBinSize);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Find_NIBOUNDvsNIBOUND(float fDeltaTime, NiAVObject* pkObj1,
	NiAVObject* pkObj2, bool bCalcNormals, NiCollisionGroup::Intersect& kIntr,
	bool& bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Find_OBBvsOBB(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Find_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Find_OBBvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool bNormals, NiCollisionGroup::Intersect& kIntr, bool &bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Find_TRIvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    bool bNormals, NiCollisionGroup::Intersect& kIntr, bool& bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Find_ABVvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    bool bCalcNormals, NiCollisionGroup::Intersect& kIntr, bool& bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Find_TRIvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    bool bCalcNormals, NiCollisionGroup::Intersect& kIntr, bool &bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Test_NIBOUNDvsNIBOUND(float fDeltaTime, NiAVObject* pkObj1,
	NiAVObject* pkObj2, bool& bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Test_OBBvsOBB(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, 
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Test_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, 
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Test_OBBvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
    bool& bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Test_TRIvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
	bool& bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Test_TRIvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    bool &bCollision);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Test_ABVvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2,
    bool& bCollision);
}

#endif

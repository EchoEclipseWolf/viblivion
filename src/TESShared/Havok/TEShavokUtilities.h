// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/TEShavokUtilities.h).
#ifndef TESSHARED_TESHAVOKUTILITIES_H
#define TESSHARED_TESHAVOKUTILITIES_H

#include "Types.h"
#include "BSHavok/bhkCharacterListener.h"

class NiPoint3;

class NiNode;
class hkCdBody;
class hkCollidable;
class TESObjectREFR;
class NiAVObject;

// CLASS TESHavokUtilities. Name src: OR PDB
class hkVector4;
// Type location src: OR PDB.
class TESHavokUtilities
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00536260 XB1.2.1 0x8228A970 PC1.2 0x00536150 PC1.1 0x0052AC80 PC1.0 0x0052B1F0 XB1.0 ?.
    static float GetMaterialBuoyancy(UInt32 auiMaterial);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00536740 XB1.2.1 0x8228AFB8 PC1.2 0x00536630 PC1.1 0x0052B140 PC1.0 0x0052B6B0 XB1.0 ?.
    static void RemoveHavokFromSceneGraph(NiAVObject* apObject);
    // Reference owning a collidable.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00536110 XB1.2.1 0x8228AC70 PC1.2 0x00536000 PC1.1 0x0052AD10 PC1.0 0x0052B280 XB1.0 ?.
    static TESObjectREFR* FindCollidableRef(const hkCollidable* apCol);
    // GLOBAL PC1.2.1 0x00B116E0 XB1.2.1 ? PC1.2 0x00B116E0 PC1.1 0x00AD2670 PC1.0 0x00ABD070 XB1.0 ?. Name src: OR PDB
    static float pfMouseForceMult[32];
    // GLOBAL PC1.2.1 0x00B11760 XB1.2.1 ? PC1.2 0x00B11760 PC1.1 0x00AD26F0 PC1.0 0x00ABD0F0 XB1.0 ?. Name src: OR PDB
    static float pfExplosionMult[32];
    // Material of the shape hit, or of the landscape at a point.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00536140 XB1.2.1 0x8228A790 PC1.2 0x00536030 PC1.1 0x0052AB60 PC1.0 0x0052B0D0 XB1.0 ?.
    static MATERIAL_TYPE GetMaterial(const hkCdBody& arBody, const NiPoint3& arPosition);
    // Name src: OR PDB
    static MATERIAL_TYPE GetMaterial(const hkRigidBody*, const NiPoint3&);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00536660 XB1.2.1 0x8228AE88 PC1.2 0x00536550 PC1.1 0x0052B070 PC1.0 0x0052B5E0 XB1.0 ?.
    static void AddVelocity(class NiAVObject* apObject, hkVector4& aVelocity);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005367B0 XB1.2.1 0x8228B050 PC1.2 0x005366A0 PC1.1 0x0052B1A0 PC1.0 0x0052B710 XB1.0 ?.
    static void InspectHavokObjects(class NiAVObject* apObject, SInt32& aiConvexVerticesCount, SInt32& aiShapeCollectionTriCount);
    // Average buoyancy of the materials of a body, scaled by its layer.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005362F0 XB1.2.1 0x8228AA40 PC1.2 0x005361E0 PC1.1 0x0052AD40 PC1.0 0x0052B2B0 XB1.0 ?.
    static float GetTotalBuoyancy(bhkRigidBody* apBody);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00536460 XB1.2.1 ? PC1.2 0x00536350 PC1.1 0x0052AE80 PC1.0 0x0052B3F0 XB1.0 ?.
    static float GetMouseSpringForceMult(class hkRigidBody* apBody);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005364B0 XB1.2.1 0x8228ACC8 PC1.2 0x005363A0 PC1.1 0x0052AED0 PC1.0 0x0052B440 XB1.0 ?.
    static void AddExplosionImpulse(NiAVObject* apObject, hkVector4& aLocation, float afMagnitude);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005368B0 XB1.2.1 0x8228B1E0 PC1.2 0x005367A0 PC1.1 0x0052B290 PC1.0 0x0052B800 XB1.0 ?.
    static bool CheckForDynamicRigidBody(NiAVObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005361B0 XB1.2.1 ? PC1.2 0x005360A0 PC1.1 0x0052ABD0 PC1.0 0x0052B140 XB1.0 ?.
    static const char* GetParticleFilenameForMaterial(MATERIAL_TYPE aemat);
};

#endif

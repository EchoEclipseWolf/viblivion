// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkUtilFunctions.h).
#ifndef BSHAVOK_BHKUTILFUNCTIONS_H
#define BSHAVOK_BHKUTILFUNCTIONS_H

#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/basetypes/hkSphere.h>
#include "Types.h"

class NiAVObject;
class NiNode;
class bhkWorldObject;
class bhkRigidBody;
class bhkShape;
class hkCdBody;
class hkCollidable;

// CLASS bhkUtilFunctions. Name src: OR PDB
class hkShape;
class hkShapeCollection;
class bhkShapeCollection;
struct hkPickHit;
class NiRefObject;
// Type location src: OR PDB.
class bhkUtilFunctions
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AFB50 XB1.2.1 0x827B89B8 PC1.2 0x00707FA0 PC1.1 0x00757440 PC1.0 0x00757460 XB1.0 ?.
    static bhkWorldObject* FindBipedPart(NiAVObject* apObject, UInt32 auiLayer);
    // Closest biped body found by GetClosestBody.
    // CLASS bhkUtilFunctions::ClosestBody. Name src: OR PDB
    struct __declspec(align(16)) ClosestBody
    {
        bhkRigidBody* pBody;            // 00
        hkContactPoint Contact;         // 10
    };

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AFD70 XB1.2.1 0x827B8D40 PC1.2 0x007081C0 PC1.1 0x00757650 PC1.0 0x00757670 XB1.0 ?.
    static bhkRigidBody* GetClosestBody(NiNode* apRoot, hkSphere& arSphere, bool abIgnoreHead);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AFCE0 XB1.2.1 0x827B8C88 PC1.2 0x00708130 PC1.1 0x007575B0 PC1.0 0x007575D0 XB1.0 ?.
    static NiAVObject* GetNiAVObject(const hkCollidable* apCollidable);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AFDC0 XB1.2.1 0x827B8D78 PC1.2 0x00708210 PC1.1 0x00757690 PC1.0 0x007576B0 XB1.0 ?.
    static bhkRigidBody* CreateTree(float afHeight, float afRadius);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AFC40 XB1.2.1 ? PC1.2 0x00708090 PC1.1 0x00757520 PC1.0 0x00757540 XB1.0 ?.
    static const hkShapeCollection* FindhkShapeCollection(const hkCdBody& arBody);
protected:
    // Walks the scene graph below apObject testing every biped capsule (layer 8) against the sphere arPoint and keeps the
    // closest contact in arClosest; abIncludePart1 also tests body part 1.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF8C0 XB1.2.1 0x827B8650 PC1.2 0x00707D10 PC1.1 0x007571F0 PC1.0 0x00757210 XB1.0 ?.
    static bool GetClosestBodyRec(NiAVObject* apObject, hkSphere& arSphere, ClosestBody& arClosest, bool abIgnoreHead);
public:
    // Shape-collection wrapper below the bv-tree of a body's root.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AFBE0 XB1.2.1 0x827B8AA0 PC1.2 0x00708030 PC1.1 0x007574C0 PC1.0 0x007574E0 XB1.0 ?.
    static bhkShapeCollection* FindbhkShapeCollection(const hkCdBody& arBody);
    // Material of a collision body without a bhkShape.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AFC90 XB1.2.1 0x827B8C00 PC1.2 0x007080E0 PC1.1 0x00757570 PC1.0 0x00757590 XB1.0 ?.
    static SInt32 GetMaterialValue(const hkCdBody& arBody);
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x00494F10 XB1.2.1 ? PC1.2 0x00494E20 PC1.1 0x0048D7E0 PC1.0 0x0048DB90 XB1.0 ?.
bhkShape* __fastcall GetWorldObjectShape(bhkWorldObject* apObject);

#endif

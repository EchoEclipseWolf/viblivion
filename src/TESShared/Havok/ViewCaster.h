// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/ViewCaster.h).
#pragma once
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"

class bhkSimpleShapePhantom;
class bhkRigidBody;
class TESObjectREFR;
class NiPoint3;

// Owned object deleted by the interface manager.
// Type location src: FNV PDB.
// CLASS ViewCaster. Name src: OR PDB
class ViewCaster
{
    friend class PlayerCharacter;
public:

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetShapeGroup();
    // FUNCTION PC1.2.1 0x00538B20 XB1.2.1 ? PC1.2 0x00538B30 PC1.1 0x0052D3D0 PC1.0 0x0052D940 XB1.0 ?.
    ViewCaster();
    // FUNCTION PC1.2.1 0x00538B60 XB1.2.1 ? PC1.2 0x00538B70 PC1.1 0x0052D410 PC1.0 0x0052D980 XB1.0 ?.
    ~ViewCaster();
    // Stores the collision group and applies it to the world object.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00538A90 XB1.2.1 ? PC1.2 0x00538A80 PC1.1 0x0052D4A0 PC1.0 0x0052DA10 XB1.0 ?.
    void SetShapeGroup(UInt32 aiGroup);
    // Creates the sphere phantom used for the collision queries.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00538D10 XB1.2.1 0x8228D658 PC1.2 0x00538D60 PC1.1 0x0052D650 PC1.0 0x0052DBE0 XB1.0 ?.
    void Init(float afRadius, UInt32 aiGroup);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00538910 XB1.2.1 ? PC1.2 F0x00468020 PC1.1 F0x0052D270 PC1.0 F0x0052D7E0 XB1.0 ?.
    bool IsInitialized();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00531F10 XB1.2.1 ? PC1.2 0x00538B10 PC1.1 F0x00526B20 PC1.0 F0x0052DAA0 XB1.0 ?.
    class bhkWorld* GetWorld();
    // Moves the phantom into a Havok world.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00538AE0 XB1.2.1 ? PC1.2 0x00538AD0 PC1.1 0x0052D4F0 PC1.0 0x0052DA60 XB1.0 ?.
    void Add(class bhkWorld* apWorld);
    // The reference under a ray: the nearest one whose shape the ray hits, picked meshes, or the reference
    // nearest the ray.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00538EC0 XB1.2.1 0x8228D7B0 PC1.2 0x00538F10 PC1.1 0x0052D810 PC1.0 0x0052DDA0 XB1.0 ?.
    TESObjectREFR* FindActivateREFR(const NiPoint3& aOrigin, const NiPoint3& aDirection, float afPickDistance, float& afObjectDistance,
        bool& abIsFuzzy);

protected:
    NiPointer<bhkSimpleShapePhantom> spShapePhantom; // 00 bhkWorldObject. Name src: OR PDB
    bool bInit;                    // 04. Name src: OR PDB
    UInt32 iGroup;                 // 08. Name src: OR PDB
protected:
    // Collision object picked under the crosshair.
    // GLOBAL PC1.2.1 0x00B365A8 XB1.2.1 ? PC1.2 0x00B365A8 PC1.1 0x00AF50D8 PC1.0 0x00ADC3C0 XB1.0 ?. Name src: OR PDB
    static bhkRigidBody* pFuzzyBody;
};

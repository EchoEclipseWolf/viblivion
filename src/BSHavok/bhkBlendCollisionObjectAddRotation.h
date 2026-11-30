// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBlendCollisionObjectAddRotation.h).
#ifndef BSHAVOK_BHKBLENDCOLLISIONOBJECTADDROTATION_H
#define BSHAVOK_BHKBLENDCOLLISIONOBJECTADDROTATION_H

#include "BSHavok/bhkBlendCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkBlendCollisionObjectAddRotation. Name src: EXE
class bhkBlendCollisionObjectAddRotation : public bhkBlendCollisionObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0088E7F0 XB1.2.1 ? PC1.2 0x006E6BF0 PC1.1 0x00710140 PC1.0 0x007103A0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x0088E7C0 XB1.2.1 0x82798300 PC1.2 0x006E6BC0 PC1.1 0x00710110 PC1.0 0x00710370 XB1.0 ?.
    bhkBlendCollisionObjectAddRotation();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E950 XB1.2.1 ? PC1.2 0x006E6D50 PC1.1 0x00710280 PC1.0 0x007104E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E800 XB1.2.1 0x82798278 PC1.2 0x006E6C00 PC1.1 0x00710160 PC1.0 0x007103C0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E810 XB1.2.1 0x82798280 PC1.2 0x006E6C10 PC1.1 0x00710170 PC1.0 0x007103D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E820 XB1.2.1 0x82798288 PC1.2 0x006E6C20 PC1.1 0x00710180 PC1.0 0x007103E0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E830 XB1.2.1 0x82798290 PC1.2 0x006E6C30 PC1.1 0x00710190 PC1.0 0x007103F0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E840 XB1.2.1 0x82798298 PC1.2 0x006E6C40 PC1.1 0x007101A0 PC1.0 0x00710400 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Rebuilds the target world rotation from the parent, the local rotation and the added one.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0088E9F0 XB1.2.1 0x827984B0 PC1.2 0x006E6DF0 PC1.1 0x00710320 PC1.0 0x00710580 XB1.0 ?.
    virtual void UpdateWorldData();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00710150 PC1.0 0x007103B0 XB1.0 ?.
    virtual ~bhkBlendCollisionObjectAddRotation();
    // Takes over the Havok object, blend values and target of another blend collision object.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E880 XB1.2.1 0x82798368 PC1.2 0x006E6C80 PC1.1 0x007101D0 PC1.0 0x00710430 XB1.0 ?.
    void CopyFrom(bhkBlendCollisionObject* apBlendObj);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAdditionalRotation(const NiMatrix3& arRotation);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiMatrix3 GetAdditionalRotation();

protected:
    NiMatrix3 AdditionalRotation;              // 28. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(bhkBlendCollisionObjectAddRotation* apDest, NiCloningProcess& arCloneData);
};

#endif

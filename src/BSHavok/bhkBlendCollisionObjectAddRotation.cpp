// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBlendCollisionObjectAddRotation.cpp).
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "TESShared/BSBipNode.h"
#include "TESShared/ModelLoader.h"

// INIT PC1.2.1 0x00A120A0 XB1.2.1 ? PC1.2 0x00A00220 PC1.1 0x009DBEE0 PC1.0 0x009CA890 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7A14 XB1.2.1 ? PC1.2 0x00B9C414 PC1.1 0x00B62304 PC1.0 0x00B48684 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkBlendCollisionObjectAddRotation, bhkBlendCollisionObject);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088E880 XB1.2.1 0x82798368 PC1.2 0x006E6C80 PC1.1 0x007101D0 PC1.0 0x00710430 XB1.0 ?.
void bhkBlendCollisionObjectAddRotation::CopyFrom(bhkBlendCollisionObject* apBlendObj)
{
    NiPointer<bhkWorldObject> pobj = apBlendObj->GetWorldObject();
    apBlendObj->SetWorldObject(0);
    SetWorldObject(pobj);
    SetVelGain(apBlendObj->QVelGain());
    SetHeirGain(apBlendObj->QHeirGain());
    SetStoredWorld(apBlendObj->pStoredWorld);
    SetSceneGraphObject(apBlendObj->GetTargetObject());
}

// FUNCTION PC1.2.1 0x0088E7C0 XB1.2.1 0x82798300 PC1.2 0x006E6BC0 PC1.1 0x00710110 PC1.0 0x00710370 XB1.0 ?.
CPP_INLINE bhkBlendCollisionObjectAddRotation::bhkBlendCollisionObjectAddRotation()
{
    AdditionalRotation = NiMatrix3::IDENTITY;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088E950 XB1.2.1 ? PC1.2 0x006E6D50 PC1.1 0x00710280 PC1.0 0x007104E0 XB1.0 ?.
NiObject* bhkBlendCollisionObjectAddRotation::CreateClone(NiCloningProcess& arCloneData)
{
    bhkBlendCollisionObjectAddRotation* pobj = new bhkBlendCollisionObjectAddRotation;
    CopyMembers(pobj, arCloneData);
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkBlendCollisionObjectAddRotation::CopyMembers(bhkBlendCollisionObjectAddRotation* apDest, NiCloningProcess& arCloneData)
{
    bhkBlendCollisionObject::CopyMembers(apDest, arCloneData);
    apDest->AdditionalRotation = AdditionalRotation;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088E800 XB1.2.1 0x82798278 PC1.2 0x006E6C00 PC1.1 0x00710160 PC1.0 0x007103C0 XB1.0 ?.
void bhkBlendCollisionObjectAddRotation::LoadBinary(NiStream& arStream)
{
    bhkBlendCollisionObject::LoadBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088E810 XB1.2.1 0x82798280 PC1.2 0x006E6C10 PC1.1 0x00710170 PC1.0 0x007103D0 XB1.0 ?.
void bhkBlendCollisionObjectAddRotation::LinkObject(NiStream& arStream)
{
    bhkBlendCollisionObject::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088E820 XB1.2.1 0x82798288 PC1.2 0x006E6C20 PC1.1 0x00710180 PC1.0 0x007103E0 XB1.0 ?.
bool bhkBlendCollisionObjectAddRotation::RegisterStreamables(NiStream& arStream)
{
    return bhkBlendCollisionObject::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088E830 XB1.2.1 0x82798290 PC1.2 0x006E6C30 PC1.1 0x00710190 PC1.0 0x007103F0 XB1.0 ?.
void bhkBlendCollisionObjectAddRotation::SaveBinary(NiStream& arStream)
{
    bhkBlendCollisionObject::SaveBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088E840 XB1.2.1 0x82798298 PC1.2 0x006E6C40 PC1.1 0x007101A0 PC1.0 0x00710400 XB1.0 ?.
bool bhkBlendCollisionObjectAddRotation::IsEqual(NiObject* apObject)
{
    return bhkBlendCollisionObject::IsEqual(apObject);
}

// FUNCTION PC1.2.1 0x0088E850 XB1.2.1 0x827982A0 PC1.2 0x006E6C50 PC1.1 0x007101B0 PC1.0 0x00710410 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0088E9F0 XB1.2.1 0x827984B0 PC1.2 0x006E6DF0 PC1.1 0x00710320 PC1.0 0x00710580 XB1.0 ?.
void bhkBlendCollisionObjectAddRotation::UpdateWorldData()
{
    if (spWorldObject)
        bhkBlendCollisionObject::UpdateWorldData();
    NiMatrix3 kRotation = GetAdditionalRotation();
    NiAVObject* pTarget = GetTargetObject();
    GetTargetObject()->SetWorldRotate(GetTargetObject()->GetParent()->GetWorldRotate() * pTarget->GetRotate() * kRotation);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00710150 PC1.0 0x007103B0 XB1.0 ?.
bhkBlendCollisionObjectAddRotation::~bhkBlendCollisionObjectAddRotation()
{}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiMatrix3 bhkBlendCollisionObjectAddRotation::GetAdditionalRotation()
{
    return AdditionalRotation;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSXFlags.cpp).
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// GLOBAL PC1.2.1 0x00A7D0EC XB1.2.1 0x8203AEE8 PC1.2 0x00A87A64 PC1.1 0x00A4D860 PC1.0 0x00A3CCC0 XB1.0 ?. Name src: OR PDB
const char BSXFlags::pTag[] = "BSX";

// INIT PC1.2.1 0x00A097B0 XB1.2.1 ? PC1.2 0x00A04180 PC1.1 0x009DC0B0 PC1.0 0x009CAA60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F484 XB1.2.1 0x82A83FD8 PC1.2 0x00B9E704 PC1.1 0x00B623A8 PC1.0 0x00B48728 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSXFlags, NiIntegerExtraData);

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x00718950 XB1.0 ?.
void BSXFlags::Init()
{
    SetName(pTag);
}

// FUNCTION PC1.2.1 0x006FA780 XB1.2.1 ? PC1.2 0x007B3410 PC1.1 F0x00718680 PC1.0 F0x007188E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006FA820 XB1.2.1 0x825A6588 PC1.2 0x007B3490 PC1.1 0x00718710 PC1.0 0x00718980 XB1.0 ?.
BSXFlags::BSXFlags()
{
    Init();
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FA890 XB1.2.1 0x825A65F0 PC1.2 0x007B3530 PC1.1 0x00718770 PC1.0 0x007189E0 XB1.0 ?.
BSXFlags::BSXFlags(SInt32 aiValue)
    : NiIntegerExtraData(aiValue)
{
    Init();
}

// FUNCTION PC1.2.1 F0x006FA7F0 XB1.2.1 ? PC1.2 F0x007B3500 PC1.1 F0x007186F0 PC1.0 F0x00718960 XB1.0 ?.
BSXFlags::~BSXFlags()
{}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00700640 XB1.2.1 ? PC1.2 0x007B3420 PC1.1 F0x006F0F80 PC1.0 F0x006F1110 XB1.0 ?.
NiObject* BSXFlags::CreateClone(NiCloningProcess& arCloneData)
{
    return this;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSXFlags::CopyMembers(BSXFlags* pDest, NiCloningProcess& arCloneData)
{
    NiIntegerExtraData::CopyMembers(pDest, arCloneData);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FA790 XB1.2.1 0x825A6528 PC1.2 0x007B3430 PC1.1 0x00718690 PC1.0 0x007188F0 XB1.0 ?.
void BSXFlags::LoadBinary(NiStream& arStream)
{ NiIntegerExtraData::LoadBinary(arStream); }

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FA7A0 XB1.2.1 0x825A6530 PC1.2 0x007B3440 PC1.1 0x007186A0 PC1.0 0x00718900 XB1.0 ?.
void BSXFlags::LinkObject(NiStream& arStream)
{ NiIntegerExtraData::LinkObject(arStream); }

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FA7B0 XB1.2.1 0x825A6538 PC1.2 0x007B3450 PC1.1 0x007186B0 PC1.0 0x00718910 XB1.0 ?.
bool BSXFlags::RegisterStreamables(NiStream& arStream)
{
    return !NiIntegerExtraData::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FA7D0 XB1.2.1 0x825A6568 PC1.2 0x007B3470 PC1.1 0x007186D0 PC1.0 0x00718930 XB1.0 ?.
void BSXFlags::SaveBinary(NiStream& arStream)
{ NiIntegerExtraData::SaveBinary(arStream); }

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FA7E0 XB1.2.1 0x825A6570 PC1.2 0x007B3480 PC1.1 0x007186E0 PC1.0 0x00718940 XB1.0 ?.
bool BSXFlags::IsEqual(NiObject* apObject)
{ return NiIntegerExtraData::IsEqual(apObject); }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FA900 XB1.2.1 0x825A6650 PC1.2 0x007B35A0 PC1.1 0x007187D0 PC1.0 0x00718A40 XB1.0 ?.
NiObject* BSXFlags::CreateObject()
{
    BSXFlags* object = new BSXFlags;
    object->SetName(0);
    return object;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FA9A0 XB1.2.1 0x825A67C0 PC1.2 0x007B3640 PC1.1 - PC1.0 - XB1.0 ?.
void BSXFlags::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiIntegerExtraData::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    bool bAnimated = static_cast<UInt8>(static_cast<UInt32>(m_iValue) >> 0) & 1;
    apStrings->Add(NiGetViewerString("bAnimated", bAnimated));
    bool bHavok = static_cast<UInt8>(static_cast<UInt32>(m_iValue) >> 1) & 1;
    apStrings->Add(NiGetViewerString("bHavok", bHavok));
    bool bRagDoll = static_cast<UInt8>(static_cast<UInt32>(m_iValue) >> 2) & 1;
    apStrings->Add(NiGetViewerString("bRagDoll", bRagDoll));
    bool bComplex = static_cast<UInt8>(static_cast<UInt32>(m_iValue) >> 3) & 1;
    apStrings->Add(NiGetViewerString("bComplex", bComplex));
    bool bFlame = static_cast<UInt8>(static_cast<UInt32>(m_iValue) >> 4) & 1;
    apStrings->Add(NiGetViewerString("bFlame", bFlame));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FA970 XB1.2.1 0x821CF438 PC1.2 0x007B3610 PC1.1 0x00718840 PC1.0 0x00718AB0 XB1.0 ?.
BSXFlags* BSXFlags::Find(NiObjectNET* apObject)
{
    BSXFlags* pd = 0;
    if (apObject)
    {
        NiExtraData* pe = apObject->GetExtraData(BSXFlags::pTag);
        pd = NiDynamicCast(BSXFlags, pe);
    }
    return pd;
}

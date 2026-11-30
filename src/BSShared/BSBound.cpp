// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSBound.cpp).
#include "BSShared/BSBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// GLOBAL PC1.2.1 0x00A7D2CC XB1.2.1 0x8203B0B8 PC1.2 0x00A87C44 PC1.1 0x00A51364 PC1.0 0x00A407B4 XB1.0 ?. Name src: OR PDB
const char BSBound::pTag[] = "BBX";

// INIT PC1.2.1 0x00A09840 XB1.2.1 ? PC1.2 0x00A04210 PC1.1 0x009DDAA0 PC1.0 0x009CC450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F4BC XB1.2.1 0x82A84010 PC1.2 0x00B9E73C PC1.1 0x00B63424 PC1.0 0x00B497A4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSBound, NiExtraData);

// FUNCTION PC1.2.1 0x006FB8B0 XB1.2.1 0x825A7E98 PC1.2 0x007B4530 PC1.1 0x00751C00 PC1.0 0x00751C10 XB1.0 ?.
BSBound::BSBound() : NiExtraData(BSBound::pTag)
{
    Center = NiPoint3::ZERO;
    Extents = NiPoint3::ZERO;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00700640 XB1.2.1 ? PC1.2 F0x007B3420 PC1.1 F0x006F0F80 PC1.0 F0x006F1110 XB1.0 ?.
NiObject* BSBound::CreateClone(NiCloningProcess& arCloneData)
{
    return this;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSBound::CopyMembers(BSBound* pDest, NiCloningProcess& arCloneData)
{
    NiExtraData::CopyMembers(pDest, arCloneData);
    pDest->Center = Center;
    pDest->Extents = Extents;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FB910 XB1.2.1 0x825A7DC8 PC1.2 0x007B4590 PC1.1 0x00751C60 PC1.0 0x00751C70 XB1.0 ?.
void BSBound::LoadBinary(NiStream& arStream)
{
    NiExtraData::LoadBinary(arStream);
    Center.LoadBinary(arStream);
    Extents.LoadBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 0x8267EB70 PC1.2 F0x0090E1A0 PC1.1 0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void BSBound::LinkObject(NiStream& arStream)
{ NiExtraData::LinkObject(arStream); }

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FB940 XB1.2.1 0x825A7E18 PC1.2 0x007B45C0 PC1.1 0x00751C90 PC1.0 0x00751CA0 XB1.0 ?.
bool BSBound::RegisterStreamables(NiStream& arStream)
{
    return !NiExtraData::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FB960 XB1.2.1 0x825A7E48 PC1.2 0x007B45E0 PC1.1 0x00751CB0 PC1.0 0x00751CC0 XB1.0 ?.
void BSBound::SaveBinary(NiStream& arStream)
{
    NiExtraData::SaveBinary(arStream);
    Center.SaveBinary(arStream);
    Extents.SaveBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FB990 XB1.2.1 0x825A7F30 PC1.2 0x007B4610 PC1.1 0x00751CE0 PC1.0 0x00751CF0 XB1.0 ?.
bool BSBound::IsEqual(NiObject* apObject)
{
    bool bres = NiExtraData::IsEqual(apObject);
    if (bres)
    {
        BSBound* other = static_cast<BSBound*>(apObject);
        bres = Center == other->Center;
        bres &= (Extents.x == other->Extents.x &&
                  this->Extents.y == other->Extents.y &&
                  Extents.z == other->Extents.z);
    }
    return bres;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FBA20 XB1.2.1 0x825A7FF0 PC1.2 0x007B46A0 PC1.1 0x00751D70 PC1.0 0x00751D80 XB1.0 ?.
NiObject* BSBound::CreateObject()
{
    BSBound* object = new BSBound;
    object->SetName(0);
    return object;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FBAC0 XB1.2.1 0x825A8130 PC1.2 0x007B4740 PC1.1 0x00751E10 PC1.0 0x00751E20 XB1.0 ?.
void BSBound::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiExtraData::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(Center.GetViewerString("Center"));
    apStrings->Add(Extents.GetViewerString("Extents"));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FBA90 XB1.2.1 0x825A8098 PC1.2 0x007B4710 PC1.1 0x00751DE0 PC1.0 0x00751DF0 XB1.0 ?.
BSBound* BSBound::Find(NiObjectNET* apObject)
{
    BSBound* pb = 0;
    if (apObject)
    {
        NiExtraData* pe = apObject->GetExtraData(BSBound::pTag);
        pb = (BSBound*)NiObject::DynamicCast(&BSBound::ms_RTTI, pe);
    }
    return pb;
}

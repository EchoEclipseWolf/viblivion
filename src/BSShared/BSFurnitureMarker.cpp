// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSFurnitureMarker.cpp).
#include "BSShared/BSFurnitureMarker.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <math.h>

// GLOBAL PC1.2.1 0x00A7D238 XB1.2.1 0x8203B034 PC1.2 0x00A87BB0 PC1.1 0x00A50354 PC1.0 0x00A3F7A4 XB1.0 ?. Name src: OR PDB
const char BSFurnitureMarker::pTag[] = "FRN";

// FUNCTION PC1.2.1 0x006FB080 XB1.2.1 ? PC1.2 0x007B3D00 PC1.1 ? PC1.0 ? XB1.0 ?.

// Name src: OR PDB
void BSFurnitureMarker::Init()
{
    SetName(pTag);
}

// FUNCTION PC1.2.1 0x006FB280 XB1.2.1 ? PC1.2 0x007B3F00 PC1.1 0x00743DC0 PC1.0 0x00743F60 XB1.0 ?.
BSFurnitureMarker::BSFurnitureMarker()
{
    Init();
}

// GLOBAL PC1.2.1 0x00B3F4A0 XB1.2.1 ? PC1.2 0x00B9E720 PC1.1 0x00B630BC PC1.0 0x00B4943C XB1.0 ? `NiTArray<FurnitureMark>::SetAt'::`2'::empty. Name src: inferred
// GLOBAL PC1.2.1 0x00B3F4B0 XB1.2.1 ? PC1.2 0x00B9E730 PC1.1 0x00B630CC PC1.0 0x00B4944C XB1.0 ? `NiTArray<FurnitureMark>::SetAt'::`2'::$S1. Name src: inferred
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FAFA0 XB1.2.1 0x825A71A8 PC1.2 0x007B3C20 PC1.1 0x00743AE0 PC1.0 0x00743C80 XB1.0 ?.
template void NiTArray<FurnitureMark>::SetAt(unsigned int index, const FurnitureMark& marker);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FB4E0 XB1.2.1 0x825A7C78 PC1.2 0x007B4160 PC1.1 0x00743FD0 PC1.0 0x00744100 XB1.0 ?.
void BSFurnitureMarker::LoadBinary(NiStream& arStream)
{
    NiExtraData::LoadBinary(arStream);
    UInt32 imarks;
    NiStreamLoadBinary(arStream, imarks);

    if (!imarks)
        return;
    NiTArray<FurnitureMark>* markers = &aMarks;
    markers->SetSize(imarks);
    FurnitureMark loadMark;
    for (UInt32 i = 0; i < imarks; ++i)
    {
        loadMark.LoadBinary(arStream);
        UInt32 I = markers->m_usSize;
        if (I >= markers->m_usMaxSize)
            markers->SetSize(I + markers->m_usGrowBy);
        markers->SetAt(I, loadMark);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 0x8267EB78 PC1.2 F0x008FB5E0 PC1.1 0x007DE820 PC1.0 0x00728DD0 XB1.0 ?.
bool BSFurnitureMarker::RegisterStreamables(NiStream& arStream)
{
    return NiExtraData::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FB590 XB1.2.1 0x825A7D40 PC1.2 0x007B4210 PC1.1 0x00744080 PC1.0 0x00744190 XB1.0 ?.
void BSFurnitureMarker::SaveBinary(NiStream& arStream)
{
    NiExtraData::SaveBinary(arStream);
    UInt32 imarks = aMarks.m_usESize;
    NiStreamSaveBinary(arStream, imarks);
    for (UInt32 I = 0; I < imarks; ++I)
    {
        QMark(I).SaveBinary(arStream);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FAED0 XB1.2.1 0x825A70C0 PC1.2 F0x00714D60 PC1.1 F0x0078DFF0 PC1.0 0x00743BD0 XB1.0 ?.
bool BSFurnitureMarker::IsEqual(NiObject* apObject)
{
    return NiExtraData::IsEqual(apObject);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FB340 XB1.2.1 0x825A76F0 PC1.2 0x007B3FC0 PC1.1 0x00743E50 PC1.0 0x00743FF0 XB1.0 ?.
NiObject* BSFurnitureMarker::CreateObject()
{
    BSFurnitureMarker* object = new BSFurnitureMarker;
    object->SetName(0);
    return object;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FB600 XB1.2.1 0x825A7770 PC1.2 0x007B4280 PC1.1 0x007440F0 PC1.0 0x007441E0 XB1.0 ?.
void BSFurnitureMarker::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiExtraData::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    UInt32 imarks = aMarks.m_usESize;
    apStrings->Add(NiGetViewerString("iMarks", imarks));
    for (UInt32 I = 0; I < imarks; ++I)
    {
        apStrings->Add(NiGetViewerString("Mark", I));
        FurnitureMark& rmark = QMark(I);
        apStrings->Add(NiGetViewerString(" Number", rmark.QNumber()));
        apStrings->Add(rmark.Position.GetViewerString(" Pos"));
        apStrings->Add(NiGetViewerString(" Heading",
            static_cast<float>(rmark.sHeading) / 1000.0f));
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FB0A0 XB1.2.1 0x825A7348 PC1.2 0x007B3D20 PC1.1 0x00743C10 PC1.0 0x00743DB0 XB1.0 ?.
BSFurnitureMarker* BSFurnitureMarker::Find(NiObjectNET* apObject)
{
    BSFurnitureMarker* pd = 0;
    if (apObject)
    {
        NiExtraData* pe = apObject->GetExtraData(BSFurnitureMarker::pTag);
        pd = (BSFurnitureMarker*)NiObject::DynamicCast(&BSFurnitureMarker::ms_RTTI, pe);
    }
    return pd;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FAEE0 XB1.2.1 0x825A70C8 PC1.2 0x007B3B60 PC1.1 0x00743A50 PC1.0 0x00743BF0 XB1.0 ?.
void FurnitureMark::SetHeading(float afHeading)
{
    while (afHeading < 0.0f) afHeading += NI_TWO_PI;
    while (afHeading >= NI_TWO_PI) afHeading -= NI_TWO_PI;
    sHeading = static_cast<UInt16>(afHeading * 1000.0f);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FB3B0 XB1.2.1 0x825A7B10 PC1.2 0x007B4030 PC1.1 0x00743EC0 PC1.0 0x00744060 XB1.0 ?.
void FurnitureMark::LoadBinary(NiStream& arStream)
{
    Position.LoadBinary(arStream);
    NiStreamLoadBinary(arStream, sHeading);
    NiStreamLoadBinary(arStream, cNumber);
    UInt8 cpad;
    NiStreamLoadBinary(arStream, cpad);
    if (static_cast<SInt16>(this->sHeading) < 0)
        SetHeading(static_cast<SInt16>(sHeading) / 1000.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FB460 XB1.2.1 0x825A7BE0 PC1.2 0x007B40E0 PC1.1 0x00743F60 PC1.0 0x007440C0 XB1.0 ?.
void FurnitureMark::SaveBinary(NiStream& arStream)
{
    Position.SaveBinary(arStream);
    NiStreamSaveBinary(arStream, sHeading);
    NiStreamSaveBinary(arStream, cNumber);
    NiStreamSaveBinary(arStream, this->cNumber);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006FAE10 XB1.2.1 ? PC1.2 0x007B3AB0 PC1.1 0x007439A0 PC1.0 0x00743B20 XB1.0 ?.
inline bool FurnitureMark::operator==(const FurnitureMark& arSource) const
{
    return this->Position == arSource.Position &&
        cNumber == arSource.cNumber && this->sHeading == arSource.sHeading;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006FAE60 XB1.2.1 0x825A6538 PC1.2 0x007B3B00 PC1.1 0x007439F0 PC1.0 0x00743B70 XB1.0 ?.
bool FurnitureMark::operator!=(const FurnitureMark& other) const
{
    return !(*this == other);
}

// FUNCTION PC1.2.1 0x006FB300 XB1.2.1 0x825A72D0 PC1.2 0x007B3F80 PC1.1 0x00743E30 PC1.0 0x00743FD0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FB050 XB1.2.1 ? PC1.2 0x007B3CD0 PC1.1 0x00743BA0 PC1.0 0x007A0800 XB1.0 ?.

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006FAF80 XB1.2.1 ? PC1.2 0x007B3C00 PC1.1 0x00743AC0 PC1.0 0x00743C60 XB1.0 ?.
template <>
NiTArray<FurnitureMark>::~NiTArray()
{
    delete[] m_pBase;
}

// INIT PC1.2.1 0x00A09820 XB1.2.1 ? PC1.2 0x00A041F0 PC1.1 0x009DD8E0 PC1.0 0x009CC290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F4B4 XB1.2.1 0x82A84008 PC1.2 0x00B9E734 PC1.1 0x00B630D0 PC1.0 0x00B49450 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSFurnitureMarker, NiExtraData);

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00401080 XB1.2.1 0x82110200 PC1.2 0x00401080 PC1.1 0x00401020 PC1.0 0x00401080 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void BSFurnitureMarker::LinkObject(NiStream& arStream)
{ NiExtraData::LinkObject(arStream); }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00743BD0 PC1.0 0x00743D70 XB1.0 ?.
BSFurnitureMarker::~BSFurnitureMarker()
{}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00700640 XB1.2.1 ? PC1.2 F0x007B3420 PC1.1 F0x006F0F80 PC1.0 F0x006F1110 XB1.0 ?.
NiObject* BSFurnitureMarker::CreateClone(NiCloningProcess& arCloneData)
{
    return this;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSFurnitureMarker::CopyMembers(BSFurnitureMarker* pDest, NiCloningProcess& arCloneData)
{
    NiExtraData::CopyMembers(pDest, arCloneData);
    for (UInt32 i = 0; i < aMarks.GetEffectiveSize(); i++)
    {
        UInt32 uiIndex = pDest->aMarks.GetSize();
        if (uiIndex >= pDest->aMarks.GetAllocatedSize())
            pDest->aMarks.SetSize(uiIndex + pDest->aMarks.m_usGrowBy);
        pDest->aMarks.SetAt(uiIndex, aMarks.GetAt(i));
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006FB0D0 XB1.2.1 0x825A7488 PC1.2 0x007B3D50 PC1.1 0x00743C40 PC1.0 0x00743DE0 XB1.0 ?.
template void NiTArray<FurnitureMark>::SetSize(unsigned int size);

// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkExtraData.cpp).
#include "BSHavok/bhkExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Types.h"

// INIT PC1.2.1 0x00A12700 XB1.2.1 ? PC1.2 0x00A00880 PC1.1 0x009E4380 PC1.0 0x009D2D50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8044 XB1.2.1 0x82AEC530 PC1.2 0x00B9CA44 PC1.1 0x00B65670 PC1.0 0x00B4B9F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkExtraData, NiExtraData);

// FUNCTION PC1.2.1 0x008BCFF0 XB1.2.1 0x827CE410 PC1.2 0x007153B0 PC1.1 0x0078E540 PC1.0 0x0078E820 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BC980 XB1.2.1 0x827CE0C0 PC1.2 0x00714D30 PC1.1 0x0078DFC0 PC1.0 0x0078E210 XB1.0 ?.
void bhkExtraData::ProcessClone(NiCloningProcess& arCloneData)
{
    NiExtraData::ProcessClone(arCloneData);
}

// FUNCTION PC1.2.1 0x008BCDE0 XB1.2.1 0x827CE398 PC1.2 0x007151A0 PC1.1 0x0078E350 PC1.0 0x0078E630 XB1.0 ?.
bhkExtraData::bhkExtraData()
    : pControllerA(0, 1)
{
    SetName("HKE");
}

// FUNCTION PC1.2.1 0x008BCE70 XB1.2.1 0x827CE270 PC1.2 0x00715230 PC1.1 0x0078E3D0 PC1.0 0x0078E6B0 XB1.0 ?.
bhkExtraData::~bhkExtraData()
{
    RemoveAllControllers();
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BD1D0 XB1.2.1 0x827CE650 PC1.2 0x00715590 PC1.1 0x0078E700 PC1.0 0x0078E9E0 XB1.0 ?.
NiObject* bhkExtraData::CreateClone(NiCloningProcess& arCloneData)
{
    bhkExtraData* pobj = new bhkExtraData;
    CopyMembers(pobj, arCloneData);
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BD130 XB1.2.1 0x827CE570 PC1.2 0x007154F0 PC1.1 0x0078E660 PC1.0 0x0078E940 XB1.0 ?.
void bhkExtraData::CopyMembers(bhkExtraData* pDest, NiCloningProcess& arCloneData)
{
    NiExtraData::CopyMembers(pDest, arCloneData);
    UInt32 uiconts = pControllerA.m_uiESize;
    pDest->pControllerA.SetSize(uiconts);
    for (UInt32 i = 0; i < uiconts; ++i)
    {
        NiTimeController* pcon = (NiTimeController*)(NiObject*)pControllerA.m_pBase[i];
        if (pcon)
            pcon = (NiTimeController*)pcon->CreateClone(arCloneData);
        pDest->PrependController(pcon);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BC990 XB1.2.1 0x827CE0C8 PC1.2 0x00714D40 PC1.1 0x0078DFD0 PC1.0 0x0078E220 XB1.0 ?.
void bhkExtraData::LoadBinary(NiStream& arStream)
{
    NiExtraData::LoadBinary(arStream);
    arStream.ReadMultipleLinkIDs();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BD190 XB1.2.1 0x827CE5F0 PC1.2 0x00715550 PC1.1 0x0078E6C0 PC1.0 0x0078E9A0 XB1.0 ?.
void bhkExtraData::LinkObject(NiStream& arStream)
{
    NiExtraData::LinkObject(arStream);
    UInt32 ilinks = arStream.GetNumberOfLinkIDs();
    for (UInt32 i = 0; i < ilinks; i++)
    {
        NiTimeController* pcon = (NiTimeController*)arStream.GetObjectFromLinkID();
        if (pcon)
            PrependController(pcon);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BC9B0 XB1.2.1 0x827CE160 PC1.2 0x00714D70 PC1.1 0x0078E000 PC1.0 0x0078E240 XB1.0 ?.
bool bhkExtraData::RegisterStreamables(NiStream& arStream)
{
    bool bres = NiExtraData::RegisterStreamables(arStream);
    UInt32 uiconts = pControllerA.m_uiESize;
    for (UInt32 i = 0; i < uiconts; ++i)
    {
        NiTimeController* pcon = pControllerA.m_pBase[i];
        if (pcon)
            pcon->RegisterStreamables(arStream);
    }
    return bres;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BCF10 XB1.2.1 0x827CE1D0 PC1.2 0x007152D0 PC1.1 0x0078E460 PC1.0 0x0078E740 XB1.0 ?.
void bhkExtraData::SaveBinary(NiStream& arStream)
{
    NiExtraData::SaveBinary(arStream);
    UInt32 uiconts = pControllerA.m_uiESize;
    NiStreamSaveBinary(arStream, uiconts);
    for (UInt32 I = 0; I < uiconts; ++I)
    {
        NiObject* pcon = pControllerA.m_pBase[I];
        if (pcon)
            arStream.SaveLinkID(pcon);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BCF80 XB1.2.1 0x827CE460 PC1.2 0x00715340 PC1.1 0x0078E4D0 PC1.0 0x0078E7B0 XB1.0 ?.
NiObject* bhkExtraData::CreateObject()
{
    bhkExtraData* pData = new bhkExtraData;
    pData->SetName(0);
    return pData;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BD010 XB1.2.1 0x827CE2F0 PC1.2 0x007153D0 PC1.1 0x0078E560 PC1.0 0x0078E840 XB1.0 ?.
void bhkExtraData::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiExtraData::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    UInt32 uiconts = pControllerA.m_uiESize;
    for (UInt32 i = 0; i < uiconts; ++i)
    {
        NiTimeController* pcon = pControllerA.m_pBase[i];
        if (pcon)
            pcon->GetViewerStrings(apStrings);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BD090 XB1.2.1 0x827CE4B8 PC1.2 0x00715450 PC1.1 0x0078E5D0 PC1.0 0x0078E8B0 XB1.0 ?.
void bhkExtraData::PrependController(NiTimeController* apController)
{
    if (apController)
    {
        NiPointer<NiTimeController> spController(apController);
        pControllerA.Add(spController);
    }
}


// FUNCTION PC1.2.1 0x008BCA00 XB1.2.1 ? PC1.2 0x00714DC0 PC1.1 0x0078E040 PC1.0 0x0078E280 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006FAED0 XB1.2.1 ? PC1.2 0x00714D60 PC1.1 0x0078DFF0 PC1.0 F0x00743BD0 XB1.0 ?.
bool bhkExtraData::IsEqual(NiObject* apObject)
{
    return NiExtraData::IsEqual(apObject);
}

// The controller array's own instances (folded with the NiObject array's in 1.2.1).
// FUNCTION PC1.2.1 0x008BCA30 XB1.2.1 0x825A4B30 PC1.2 0x00714DF0 PC1.1 0x0078E070 PC1.0 0x0078E2B0 XB1.0 ?.
template void NiTLargeArray<NiPointer<NiTimeController> >::SetSize(UInt32 uiMaxSize);
// FUNCTION PC1.2.1 0x008BCC50 XB1.2.1 0x827CE100 PC1.2 0x00715010 PC1.1 0x0078E270 PC1.0 0x0078E4B0 XB1.0 ?.
template void NiTLargeArray<NiPointer<NiTimeController> >::RemoveAll();

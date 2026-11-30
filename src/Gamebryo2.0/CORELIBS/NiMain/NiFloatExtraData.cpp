// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A09FA0 XB1.2.1 ? PC1.2 0x00A05FB0 PC1.1 0x009DD680 PC1.0 0x009CC030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD3C XB1.2.1 0x82A8556C PC1.2 0x00BA4C3C PC1.1 0x00B6301C PC1.0 0x00B4939C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiFloatExtraData, NiExtraData);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00721230 XB1.2.1 0x82617358 PC1.2 0x008ECB30 PC1.1 0x0073F900 PC1.0 0x0073FA90 XB1.0 ?.
NiObject* NiFloatExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiFloatExtraData* pExtra = new NiFloatExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiFloatExtraData::CopyMembers(NiFloatExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    pDest->m_fValue = m_fValue;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730A50 XB1.2.1 0x82627830 PC1.2 0x008FB6A0 PC1.1 0x007A2270 PC1.0 0x007A2410 XB1.0 ?.
void NiFloatExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fValue);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730A90 XB1.2.1 0x82627890 PC1.2 0x008FB6E0 PC1.1 0x007A22B0 PC1.0 0x007A2450 XB1.0 ?.
void NiFloatExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fValue);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00721200 XB1.2.1 0x82617328 PC1.2 0x008ECB00 PC1.1 0x0073F8D0 PC1.0 0x0073FA60 XB1.0 ?.
bool NiFloatExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
        return false;

    NiFloatExtraData* pExtra = (NiFloatExtraData*) pObject;

    if (m_fValue != pExtra->m_fValue)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007212C0 XB1.2.1 0x82617438 PC1.2 0x008ECBC0 PC1.1 0x0073F980 PC1.0 0x0073FB10 XB1.0 ?.
void NiFloatExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiFloatExtraData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_fValue", m_fValue));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiFloatExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiFloatExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x004A05B0 XB1.2.1 0x821CF348 PC1.2 0x004A0430 PC1.1 0x004989F0 PC1.0 0x00498AE0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00721190 XB1.2.1 0x826173C8 PC1.2 0x008ECA90 PC1.1 0x0073F860 PC1.0 0x0073F9F0 XB1.0 ?.
NiObject* NiFloatExtraData::CreateObject()
{
    return new NiFloatExtraData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00721170 XB1.2.1 0x826172E8 PC1.2 0x008ECA70 PC1.1 0x0073F840 PC1.0 0x0073F9D0 XB1.0 ?.


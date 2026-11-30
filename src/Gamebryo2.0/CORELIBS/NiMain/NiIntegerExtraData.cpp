// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A340 XB1.2.1 ? PC1.2 0x00A06250 PC1.1 0x009E4A30 PC1.0 0x009D3400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FFA0 XB1.2.1 0x82A8575C PC1.2 0x00BA4E3C PC1.1 0x00B65988 PC1.0 0x00B4BD08 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiIntegerExtraData, NiExtraData);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007309C0 XB1.2.1 0x82627750 PC1.2 0x008FB610 PC1.1 0x007A21F0 PC1.0 0x007A2390 XB1.0 ?.
NiObject* NiIntegerExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiIntegerExtraData* pExtra = new NiIntegerExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007309A0 XB1.2.1 ? PC1.2 0x008FB5F0 PC1.1 0x007A21D0 PC1.0 0x007A2370 XB1.0 ?.
bool NiIntegerExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
    {
        return false;
    }

    NiIntegerExtraData* pExtra = (NiIntegerExtraData*) pObject;

    if (m_iValue != pExtra->m_iValue)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00730AD0 XB1.2.1 0x826278F0 PC1.2 0x008FB720 PC1.1 0x007A22F0 PC1.0 0x007A2490 XB1.0 ?.
void NiIntegerExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiIntegerExtraData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_iValue", m_iValue));
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiIntegerExtraData::CopyMembers(NiIntegerExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    pDest->m_iValue = m_iValue;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00730A50 XB1.2.1 ? PC1.2 F0x008FB6A0 PC1.1 F0x007A2270 PC1.0 F0x007A2410 XB1.0 ?.
void NiIntegerExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_iValue);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00730A90 XB1.2.1 ? PC1.2 F0x008FB6E0 PC1.1 F0x007A22B0 PC1.0 F0x007A2450 XB1.0 ?.
void NiIntegerExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_iValue);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiIntegerExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiIntegerExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x006FA7F0 XB1.2.1 0x825A66C8 PC1.2 0x007B3500 PC1.1 0x007186F0 PC1.0 0x00718960 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730920 XB1.2.1 0x826277C0 PC1.2 0x008FB560 PC1.1 0x007A2160 PC1.0 0x007A2300 XB1.0 ?.
NiObject* NiIntegerExtraData::CreateObject()
{
    return new NiIntegerExtraData;
}


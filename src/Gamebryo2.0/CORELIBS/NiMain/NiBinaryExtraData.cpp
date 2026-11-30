// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBinaryExtraData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiBinaryExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>

// INIT PC1.2.1 0x00A0A100 XB1.2.1 ? PC1.2 0x00A06110 PC1.1 0x009DD960 PC1.0 0x009CC310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FDA0 XB1.2.1 0x82A85714 PC1.2 0x00BA4CA0 PC1.1 0x00B63100 PC1.0 0x00B49480 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBinaryExtraData, NiExtraData);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00728050 XB1.2.1 0x82620998 PC1.2 0x008F3980 PC1.1 0x007474F0 PC1.0 0x007475E0 XB1.0 ?.
NiObject* NiBinaryExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiBinaryExtraData* pExtra = new NiBinaryExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007473D0 PC1.0 0x007474C0 XB1.0 ?.
void NiBinaryExtraData::CopyMembers(NiBinaryExtraData* dest,
    NiCloningProcess& cloning)
{
    NiExtraData::CopyMembers(dest, cloning);
    if (m_uiSize > 0)
    {
        dest->m_pcBinaryData = (char*)operator new(m_uiSize);
        memcpy(dest->m_pcBinaryData, m_pcBinaryData, m_uiSize);
        dest->m_uiSize = m_uiSize;
    }
    else
    {
        dest->m_uiSize = 0;
        dest->m_pcBinaryData = 0;
    }
    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NiAlloc; , -> *)operator new(; -);NIASSERT(m_pcBinaryData).
// FUNCTION PC1.2.1 0x00728110 XB1.2.1 0x82620A40 PC1.2 0x008F3A40 PC1.1 0x00747570 PC1.0 0x00747660 XB1.0 ?.
void NiBinaryExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uiSize);
    if (m_uiSize > 0)
    {
        m_pcBinaryData = (char*)operator new(m_uiSize);
        NiStreamLoadBinary(kStream, m_pcBinaryData, m_uiSize);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00728180 XB1.2.1 0x82620AC8 PC1.2 0x008F3AB0 PC1.1 0x007475E0 PC1.0 0x007476D0 XB1.0 ?.
void NiBinaryExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uiSize);
    if (m_uiSize > 0)
    {
        NiStreamSaveBinary(kStream, m_pcBinaryData, m_uiSize);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00727FA0 XB1.2.1 0x826208C0 PC1.2 0x008F38D0 PC1.1 0x007474B0 PC1.0 0x007475A0 XB1.0 ?.
bool NiBinaryExtraData::IsEqual(NiObject* pObject)
{
    if ( !pObject )
        return false;

    NiBinaryExtraData* pExtra = (NiBinaryExtraData*) pObject;

    if (m_uiSize != pExtra->m_uiSize)
    {
        return false;
    }

    if (memcmp(m_pcBinaryData, pExtra->m_pcBinaryData, m_uiSize) != 0)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007281F0 XB1.2.1 0x82620B48 PC1.2 0x008F3B20 PC1.1 0x00747640 PC1.0 0x00747730 XB1.0 ?.
void NiBinaryExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiBinaryExtraData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiSize", m_uiSize));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiBinaryExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiBinaryExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x004C1630 XB1.2.1 0x821FEE60 PC1.2 0x004C1640 PC1.1 0x004B75C0 PC1.0 0x004B7710 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00727F20 XB1.2.1 0x82620928 PC1.2 0x008F3850 PC1.1 0x00747430 PC1.0 0x00747520 XB1.0 ?.
NiObject* NiBinaryExtraData::CreateObject()
{
    return new NiBinaryExtraData;
}

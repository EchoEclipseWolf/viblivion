// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiFloatsExtraData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatsExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A300 XB1.2.1 ? PC1.2 0x00A06810 PC1.1 0x009EA380 PC1.0 0x009D8D30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FF90 XB1.2.1 0x82A85A84 PC1.2 0x00BA5118 PC1.1 0x00B67064 PC1.0 0x00B4D3DC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiFloatsExtraData, NiExtraData);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007300D0 XB1.2.1 0x8263C2D8 PC1.2 0x0090D140 PC1.1 0x007DE720 PC1.0 0x007E5FF0 XB1.0 ?.
void NiFloatsExtraData::CopyMembers(NiFloatsExtraData* pDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if (m_pfValue && (m_uiSize > 0))
    {
        pDest->m_uiSize = m_uiSize;

        pDest->m_pfValue = new float[m_uiSize];

        assert(pDest->m_pfValue);

        for (unsigned int i=0; i < m_uiSize; i++)
        {
            pDest->m_pfValue[i] = m_pfValue[i];
        }
    }
    else
    {
        pDest->m_pfValue = NULL;
        pDest->m_uiSize = 0;
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00730240 XB1.2.1 0x8263C518 PC1.2 0x0090D2B0 PC1.1 0x007DE8A0 PC1.0 0x007DE7C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00730090 XB1.2.1 0x8263C288 PC1.2 0x0090D100 PC1.1 0x007DE6E0 PC1.0 0x007DE690 XB1.0 ?.
bool NiFloatsExtraData::SetValue(UInt32 uiIndex, float fValue)
{
    if (uiIndex < m_uiSize)
    {
        m_pfValue[uiIndex] = fValue;
        return true;
    }

    return false;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007300B0 XB1.2.1 0x8263C2B0 PC1.2 0x0090D120 PC1.1 0x007DE700 PC1.0 0x007DE6B0 XB1.0 ?.
float NiFloatsExtraData::GetValue(UInt32 uiIndex) const
{
    if (uiIndex < m_uiSize)
    {
        return (m_pfValue[uiIndex]);
    }
    else
    {
        return (0.0f);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730280 XB1.2.1 0x8263C440 PC1.2 0x0090D2F0 PC1.1 0x007DE8F0 PC1.0 0x007DE810 XB1.0 ?.
NiObject* NiFloatsExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiFloatsExtraData* pkExtra = new NiFloatsExtraData;
    CopyMembers(pkExtra, kCloning);
    return pkExtra;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730150 XB1.2.1 0x8263C4A8 PC1.2 0x0090D1C0 PC1.1 0x007DE790 PC1.0 0x007DE6D0 XB1.0 ?.
NiObject* NiFloatsExtraData::CreateObject()
{
    return new NiFloatsExtraData;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFloatsExtraData::SetArray(const unsigned int uiSize,
                                 const float* pfValue)
{
    NiFree(m_pfValue);

    if (pfValue && (uiSize > 0))
    {
        m_uiSize = uiSize;

        m_pfValue = NiAlloc(float, uiSize);

        assert(m_pfValue);

        for (unsigned int i=0; i < uiSize; i++)
        {
            m_pfValue[i] = pfValue[i];
        }
    }
    else
    {
        m_uiSize = 0;
        m_pfValue = NULL;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730310 XB1.2.1 0x8263C600 PC1.2 0x0090D380 PC1.1 0x007E6390 PC1.0 F0x007E6220 XB1.0 ?.
void NiFloatsExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiSize);
    if (m_uiSize > 0)
    {
        m_pfValue = new float[m_uiSize];
        NiStreamLoadBinary(kStream, m_pfValue, m_uiSize);
    }
    else
    {
        m_pfValue = NULL;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007303A0 XB1.2.1 0x8263C588 PC1.2 F0x0090CF60 PC1.1 0x007E6410 PC1.0 0x007DE890 XB1.0 ?.
void NiFloatsExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiSize);
    NiStreamSaveBinary(kStream, m_pfValue, m_uiSize);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007301D0 XB1.2.1 ? PC1.2 0x0090D240 PC1.1 0x007DE830 PC1.0 0x007DE750 XB1.0 ?.
bool NiFloatsExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
    {
        return false;
    }

    NiFloatsExtraData* pExtra = (NiFloatsExtraData*)(pObject);

    if (m_uiSize != pExtra->m_uiSize)
    {
        return false;
    }

    if ((m_pfValue && !pExtra->m_pfValue)
     || (!m_pfValue && pExtra->m_pfValue))
    {
        return false;
    }

    if (m_pfValue)
    {
        for (unsigned int i=0; i < m_uiSize; i++)
        {
            if (m_pfValue[i] != pExtra->m_pfValue[i])
            {
                return false;
            }
        }
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00730400 XB1.2.1 0x8263C6B0 PC1.2 0x0090D410 PC1.1 0x007DE970 PC1.0 0x007DE8F0 XB1.0 ?.
void NiFloatsExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiFloatsExtraData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiSize", m_uiSize));

    for (unsigned int i=0; i < m_uiSize; i++)
    {
        pStrings->Add(NiGetViewerString("m_pfValue[i]", m_pfValue[i]));
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiFloatsExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiFloatsExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

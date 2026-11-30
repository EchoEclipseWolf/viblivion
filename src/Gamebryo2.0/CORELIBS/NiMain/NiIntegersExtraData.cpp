// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiIntegersExtraData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegersExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A750 XB1.2.1 ? PC1.2 0x00A067F0 PC1.1 0x009EA8B0 PC1.0 0x009D9260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401EC XB1.2.1 0x82A85A70 PC1.2 0x00BA5110 PC1.1 0x00B671C4 PC1.0 0x00B4D53C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiIntegersExtraData, NiExtraData);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740990 XB1.2.1 0x8263B7E0 PC1.2 0x0090CD30 PC1.1 F0x007DE720 PC1.0 F0x007E5FF0 XB1.0 ?.
void NiIntegersExtraData::CopyMembers(NiIntegersExtraData* pDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if (m_piValue && (m_uiSize > 0))
    {
        pDest->m_uiSize = m_uiSize;

        pDest->m_piValue = new int[m_uiSize];

        assert(pDest->m_piValue);

        for (unsigned int i=0; i < m_uiSize; i++)
        {
            pDest->m_piValue[i] = m_piValue[i];
        }
    }
    else
    {
        pDest->m_piValue = NULL;
        pDest->m_uiSize = 0;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740B30 XB1.2.1 0x8263B948 PC1.2 0x0090CED0 PC1.1 0x007E6310 PC1.0 0x007E61A0 XB1.0 ?.
NiObject* NiIntegersExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiIntegersExtraData* pkExtra = new NiIntegersExtraData;
    CopyMembers(pkExtra, kCloning);
    return pkExtra;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740A90 XB1.2.1 ? PC1.2 0x0090CE30 PC1.1 0x007E6250 PC1.0 0x007E60E0 XB1.0 ?.
bool NiIntegersExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
    {
        return false;
    }

    NiIntegersExtraData* pExtra = (NiIntegersExtraData*)(pObject);

    if (m_uiSize != pExtra->m_uiSize)
    {
        return false;
    }

    if ((m_piValue && !pExtra->m_piValue)
     || (!m_piValue && pExtra->m_piValue))
    {
        return false;
    }

    if (m_piValue)
    {
        for (unsigned int i=0; i < m_uiSize; i++)
        {
            if (m_piValue[i] != pExtra->m_piValue[i])
            {
                return false;
            }
        }
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00740BC0 XB1.2.1 0x8263BA90 PC1.2 0x0090CFC0 PC1.1 0x007E6470 PC1.0 0x007E62A0 XB1.0 ?.
void NiIntegersExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiIntegersExtraData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiSize", m_uiSize));

    for (unsigned int i=0; i < m_uiSize; i++)
    {
        pStrings->Add(NiGetViewerString("m_piValue[i]", m_piValue[i]));
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00730310 XB1.2.1 ? PC1.2 F0x0090D380 PC1.1 F0x007E6390 PC1.0 0x007E6220 XB1.0 ?.
void NiIntegersExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiSize);
    if (m_uiSize > 0)
    {
        m_piValue = new int[m_uiSize];
        NiStreamLoadBinary(kStream, m_piValue, m_uiSize);
    }
    else
    {
        m_piValue = NULL;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007303A0 XB1.2.1 ? PC1.2 0x0090CF60 PC1.1 F0x007E6410 PC1.0 F0x007DE890 XB1.0 ?.
void NiIntegersExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiSize);
    NiStreamSaveBinary(kStream, m_piValue, m_uiSize);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiIntegersExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiIntegersExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x00740AF0 XB1.2.1 0x8263BA20 PC1.2 0x0090CE90 PC1.1 0x007E62C0 PC1.0 0x007E6150 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740A10 XB1.2.1 0x8263B9B0 PC1.2 0x0090CDB0 PC1.1 0x007E61D0 PC1.0 0x007E6060 XB1.0 ?.
NiObject* NiIntegersExtraData::CreateObject()
{
    return new NiIntegersExtraData;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiIntegersExtraData::SetArray(const unsigned int uiSize,
                                   const int* piValue)
{
    NiFree(m_piValue);

    if (piValue && (uiSize > 0))
    {
        m_uiSize = uiSize;

        m_piValue = NiAlloc(int, uiSize);

        assert(m_piValue);

        for (unsigned int i=0; i < uiSize; i++)
        {
            m_piValue[i] = piValue[i];
        }
    }
    else
    {
        m_uiSize = 0;
        m_piValue = NULL;
    }
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiIntegersExtraData::SetValue(const unsigned int uiIndex,
                                   int iValue)
{
    if (uiIndex < m_uiSize)
    {
        m_piValue[uiIndex] = iValue;
        return true;
    }

    return false;
}

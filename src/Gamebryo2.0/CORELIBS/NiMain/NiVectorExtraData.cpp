// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiVectorExtraData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVectorExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"

// INIT PC1.2.1 0x00A0A540 XB1.2.1 ? PC1.2 0x00A066A0 PC1.1 0x009EA720 PC1.0 0x009D90D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40168 XB1.2.1 0x82A85A0C PC1.2 0x00BA50BC PC1.1 0x00B67160 PC1.0 0x00B4D4D8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiVectorExtraData, NiExtraData);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073B170 XB1.2.1 0x82636AF0 PC1.2 0x00909140 PC1.1 0x007E1FB0 PC1.0 0x007E1EE0 XB1.0 ?.
NiObject* NiVectorExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiVectorExtraData* pExtra = new NiVectorExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiVectorExtraData::CopyMembers(NiVectorExtraData* dest,
    NiCloningProcess& cloning)
{
    NiExtraData::CopyMembers(dest, cloning);
    dest->m_fX = m_fX;
    dest->m_fY = m_fY;
    dest->m_fZ = m_fZ;
    dest->m_fW = m_fW;
    
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073B220 XB1.2.1 0x82636B88 PC1.2 0x009091F0 PC1.1 0x007E2050 PC1.0 0x007E1F80 XB1.0 ?.
void NiVectorExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0500000E)
    {
        NiPoint3 kTmpVector3;
        kTmpVector3.LoadBinary(kStream);
        m_fX = kTmpVector3.x;
        m_fY = kTmpVector3.y;
        m_fZ = kTmpVector3.z;
        m_fW = 0.0f;
    }
    else
    {
        NiStreamLoadBinary(kStream, m_fX);
        NiStreamLoadBinary(kStream, m_fY);
        NiStreamLoadBinary(kStream, m_fZ);
        NiStreamLoadBinary(kStream, m_fW);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073B2F0 XB1.2.1 0x82636C88 PC1.2 0x009092C0 PC1.1 0x007E2120 PC1.0 0x007E2050 XB1.0 ?.
void NiVectorExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fX);
    NiStreamSaveBinary(kStream, m_fY);
    NiStreamSaveBinary(kStream, m_fZ);
    NiStreamSaveBinary(kStream, m_fW);
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0073B380 XB1.2.1 0x82636D40 PC1.2 0x00909350 PC1.1 0x007E21B0 PC1.0 0x007E20E0 XB1.0 ?.
void NiVectorExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);
    pStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    char* pcVectorString = new char[0x37];
    NiSprintf(pcVectorString, 0x37, "Vector = (%5.3f,%5.3f,%5.3f,%5.3f)",
        m_fX, m_fY, m_fZ, m_fW);
    pStrings->Add(pcVectorString);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiVectorExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiVectorExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073B120 XB1.2.1 0x82636A28 PC1.2 0x009090F0 PC1.1 0x007E1F60 PC1.0 0x007E1E90 XB1.0 ?.
bool NiVectorExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
        return false;
    NiVectorExtraData* pExtra = (NiVectorExtraData*)pObject;
    if (m_fX != pExtra->m_fX || m_fY != pExtra->m_fY
        || m_fZ != pExtra->m_fZ || m_fW != pExtra->m_fW)
        return false;
    return true;
}

// FUNCTION PC1.2.1 0x0073B080 XB1.2.1 0x82636A90 PC1.2 0x00909050 PC1.1 0x007E1EB0 PC1.0 0x007E1DE0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073B0B0 XB1.2.1 0x826369A8 PC1.2 0x00909080 PC1.1 0x007E1EE0 PC1.0 0x007E1E10 XB1.0 ?.
NiObject* NiVectorExtraData::CreateObject()
{
    return new NiVectorExtraData;
}

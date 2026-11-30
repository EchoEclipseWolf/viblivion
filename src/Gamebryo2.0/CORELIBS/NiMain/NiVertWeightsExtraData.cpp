// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiVertWeightsExtraData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertWeightsExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0A360 XB1.2.1 ? PC1.2 0x00A06500 PC1.1 0x009E4320 PC1.0 0x009D2CF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FFA8 XB1.2.1 0x82A8580C PC1.2 0x00BA4F2C PC1.1 0x00B65654 PC1.0 0x00B4B9DC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiVertWeightsExtraData, NiExtraData);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiVertWeightsExtraData::CopyMembers(NiVertWeightsExtraData* pkDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pkDest, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730C20 XB1.2.1 0x82629EE8 PC1.2 0x009010B0 PC1.1 0x0078BF00 PC1.0 0x0078C160 XB1.0 ?.
NiObject* NiVertWeightsExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiVertWeightsExtraData* pExtra = new NiVertWeightsExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730CA0 XB1.2.1 0x8262A010 PC1.2 0x00901130 PC1.1 0x0078BF80 PC1.0 0x0078C1E0 XB1.0 ?.
void NiVertWeightsExtraData::LoadBinary(NiStream& kStream)
{
    //NiStreamLoadBinary(kStream, m_usWeightCount);
    //m_pWeights = new float[m_usWeightCount];
    //assert( m_pWeights );
    //for (int i = 0; i < m_usWeightCount; i++)
    //    NiStreamLoadBinary(stream, m_pWeights[i]);

    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 16))
    {
        NiExtraData::LoadBinary(kStream);

        unsigned int uiTmpWeightCount;
        NiStreamLoadBinary(kStream, uiTmpWeightCount);

        for (unsigned int i=0; i < uiTmpWeightCount; i++)
        {
            float fTmpWeight;
            NiStreamLoadBinary(kStream, fTmpWeight);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730BD0 XB1.2.1 0x82629EA8 PC1.2 0x00901060 PC1.1 0x0078BEB0 PC1.0 0x0078C110 XB1.0 ?.
bool NiVertWeightsExtraData::IsEqual(NiObject* pObject)
{
    if ( !NiExtraData::IsEqual(pObject) )
        return false;

//    NiVertWeightsExtraData *pExtra = (NiVertWeightsExtraData*) pObject;
//    if ( m_usWeightCount != pExtra->m_usWeightCount )
//        return false;
//    for (unsigned short usWeight = 0; usWeight < m_usWeightCount; usWeight++)
//    {
//        if ( m_pWeights[usWeight] != pExtra->m_pWeights[usWeight] )
//            return false;
//    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00730D30 XB1.2.1 0x8262A0B0 PC1.2 0x009011C0 PC1.1 0x0078C010 PC1.0 0x0078C270 XB1.0 ?.
void NiVertWeightsExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(
        NiVertWeightsExtraData::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiVertWeightsExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiVertWeightsExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiVertWeightsExtraData::SaveBinary(NiStream& kStream)
{
    //NiExtraData::SaveBinary(kStream);

    //NiStreamSaveBinary(stream, m_usWeightCount);
    //for (int i = 0; i < m_usWeightCount; i++)
    //    NiStreamSaveBinary(stream, m_pWeights[i]);
}

// FUNCTION PC1.2.1 0x00730BF0 XB1.2.1 0x82629FB0 PC1.2 0x00901080 PC1.1 0x0078BED0 PC1.0 0x0078C130 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730B70 XB1.2.1 ? PC1.2 0x00901000 PC1.1 0x0078BE60 PC1.0 0x0078C0C0 XB1.0 ?.
NiObject* NiVertWeightsExtraData::CreateObject()
{
    return new NiVertWeightsExtraData;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A04F20 XB1.2.1 ? PC1.2 0x00A11FA0 PC1.1 0x009E0BA0 PC1.0 0x009CF570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DC80 XB1.2.1 ? PC1.2 0x00BA8A68 PC1.1 0x00B64800 PC1.0 0x00B4AB88 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPosData, NiObject);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9D00 XB1.2.1 ? PC1.2 0x00976320 PC1.1 0x0077A000 PC1.0 0x0077A1E0 XB1.0 ?.
void NiPosData::SetAnim(NiPosKey* pkKeys,
    unsigned int uiNumKeys, NiPosKey::KeyType eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = NiAnimationKey::NOINTERP;
        m_ucKeySize = 0;
        return;
    }

    m_ucKeySize = NiPosKey::GetKeySize(eType);

    m_uiNumKeys = uiNumKeys;
    m_pkKeys = pkKeys;
    m_eType = eType;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D8CB0 XB1.2.1 ? PC1.2 0x00975280 PC1.1 0x0077A040 PC1.0 0x0077A220 XB1.0 ?.
void NiPosData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime)
{
    // This should not exist without any keys
    assert (m_uiNumKeys != 0);

    NiAnimationKey* pkKeys = (NiAnimationKey*)m_pkKeys;
    NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::POSKEY,
        m_eType, pkKeys, m_uiNumKeys, fStartTime, fEndTime);
    m_pkKeys = (NiPosKey*)pkKeys;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPosDataPtr -> NiPointer<NiPosData>).
// FUNCTION PC1.2.1 0x006D9EA0 XB1.2.1 0x82681B60 PC1.2 0x009764C0 PC1.1 0x0077A1E0 PC1.0 0x0077A3C0 XB1.0 ?.
NiPointer<NiPosData> NiPosData::GetSequenceData(float fStartTime, float fEndTime)
{
    NiPointer<NiPosData> spNewData = NiSmartPointerCast(NiPosData, CreateDeepCopy());

    if (m_uiNumKeys > 0)
    {
        NiAnimationKey* pkNewKeys = NULL;
        unsigned int uiNewNumKeys = 0;
        NiAnimationKey::CopySequence(NiAnimationKey::POSKEY, m_eType,
            m_pkKeys, m_uiNumKeys, fStartTime, fEndTime, pkNewKeys,
            uiNewNumKeys);
        spNewData->ReplaceAnim((NiPosKey*) pkNewKeys, uiNewNumKeys,
            m_eType);
    }

    return spNewData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9D40 XB1.2.1 0x82681980 PC1.2 0x00976360 PC1.1 0x0077A080 PC1.0 0x0077A260 XB1.0 ?.
NiObject* NiPosData::CreateObject()
{
    return new NiPosData;
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9C90 XB1.2.1 0x826818C8 PC1.2 0x009762B0 PC1.1 0x00779F90 PC1.0 0x0077A170 XB1.0 ?.
NiPosData::~NiPosData()
{
    if (m_pkKeys)
    {
        NiPosKey::DeleteFunction pfnDeleteFunc =
            NiPosKey::GetDeleteFunction(m_eType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9E40 XB1.2.1 0x82681AC0 PC1.2 0x00976460 PC1.1 0x0077A180 PC1.0 0x0077A360 XB1.0 ?.
void NiPosData::ReplaceAnim(NiPosKey* pkKeys,
    unsigned int uiNumKeys, NiPosKey::KeyType eType)
{
    // Delete old copies of data
    if (m_pkKeys)
    {
        NiPosKey::DeleteFunction pfnDeleteFunc =
            NiPosKey::GetDeleteFunction(m_eType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkKeys);
    }

    SetAnim(pkKeys, uiNumKeys, eType);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9F90 XB1.2.1 0x82681C90 PC1.2 0x009765B0 PC1.1 0x0077A2F0 PC1.0 0x0077A4D0 XB1.0 ?.
void NiPosData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);

    // load position keys
    unsigned int uiNumKeys;
    NiStreamLoadBinary(stream, uiNumKeys);
    if ( uiNumKeys > 0 )
    {
        // load type of position
        NiPosKey::KeyType ePosType;
        NiStreamLoadEnum(stream,ePosType);
        m_ucKeySize = NiPosKey::GetKeySize(ePosType);

        // load positions
        NiPosKey::CreateFunction cf = NiPosKey::GetCreateFunction(ePosType);
        assert(cf);
        NiPosKey* pkPosKeys = (NiPosKey*) cf(stream, uiNumKeys);
        assert(pkPosKeys);

        NiPosKey::FillDerivedValsFunction derived =
            NiPosKey::GetFillDerivedFunction(ePosType);
        assert(derived);
        derived(pkPosKeys, uiNumKeys, m_ucKeySize);
        ReplaceAnim(pkPosKeys, uiNumKeys, ePosType);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA040 XB1.2.1 0x82681D80 PC1.2 0x00976660 PC1.1 0x0077A3A0 PC1.0 0x0077A580 XB1.0 ?.
void NiPosData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);

    // save position keys
    NiStreamSaveBinary(stream, m_uiNumKeys);
    if ( m_uiNumKeys > 0 )
    {
        // save type of position
        NiStreamSaveEnum(stream, m_eType);

        // save positions
        NiPosKey::SaveFunction sf = NiPosKey::GetSaveFunction(m_eType);
        assert(sf);
        sf(stream, m_pkKeys, m_uiNumKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9DC0 XB1.2.1 0x826819F8 PC1.2 0x009763E0 PC1.1 0x0077A100 PC1.0 0x0077A2E0 XB1.0 ?.
bool NiPosData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiPosData* pkData = (NiPosData*) pkObject;

    if (m_uiNumKeys != pkData->m_uiNumKeys || m_eType != pkData->m_eType ||
        m_ucKeySize != pkData->m_ucKeySize)
    {
        return false;
    }

    NiPosKey::EqualFunction equal = NiPosKey::GetEqualFunction(m_eType);
    assert(equal);
    for (unsigned int uiI = 0; uiI < m_uiNumKeys; uiI++)
    {
        if (!equal(*m_pkKeys->GetKeyAt(uiI, m_ucKeySize),
            *pkData->m_pkKeys->GetKeyAt(uiI, m_ucKeySize)))
        {
            return false;
        }
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006DA0C0 XB1.2.1 0x82681E30 PC1.2 0x009766E0 PC1.1 0x0077A410 PC1.0 0x0077A5F0 XB1.0 ?.
void NiPosData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiObject::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiPosData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiNumKeys",m_uiNumKeys));
}

// FUNCTION PC1.2.1 0x006D3810 XB1.2.1 ? PC1.2 0x0096FF30 PC1.1 0x00773A20 PC1.0 0x00773CC0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiPosData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiPosData::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
}

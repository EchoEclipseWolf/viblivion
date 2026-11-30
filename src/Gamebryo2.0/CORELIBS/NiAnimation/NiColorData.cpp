// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiColorData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A06A20 XB1.2.1 ? PC1.2 0x00A13920 PC1.1 0x009E26A0 PC1.0 0x009D1070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E350 XB1.2.1 ? PC1.2 0x00BA90D8 PC1.1 0x00B64ECC PC1.0 0x00B4B254 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiColorData, NiObject);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiColorData::NiColorData()
{
    m_uiNumKeys = 0;
    m_pkKeys = 0;
    m_eType = NiAnimationKey::NOINTERP;
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4470 XB1.2.1 ? PC1.2 0x00980400 PC1.1 0x007843E0 PC1.0 0x00784670 XB1.0 ?.
NiColorData::~NiColorData()
{
    if (m_pkKeys)
    {
        NiColorKey::DeleteFunction pfnDeleteFunc =
            NiColorKey::GetDeleteFunction(m_eType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4640 XB1.2.1 0x8268D3E8 PC1.2 0x009805D0 PC1.1 0x007845A0 PC1.0 0x00784830 XB1.0 ?.
void NiColorData::ReplaceAnim(NiColorKey* pkKeys,
    unsigned int uiNumKeys, NiColorKey::KeyType eType)
{
    // Delete old copies of data
    if (m_pkKeys)
    {
        NiColorKey::DeleteFunction pfnDeleteFunc =
            NiColorKey::GetDeleteFunction(m_eType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkKeys);
    }

    SetAnim(pkKeys, uiNumKeys, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiColorData::SetAnim(NiColorKey* pkKeys,
    unsigned int uiNumKeys, NiColorKey::KeyType eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = NiAnimationKey::NOINTERP;
        m_ucKeySize = 0;
        return;
    }

    m_ucKeySize = NiColorKey::GetKeySize(eType);

    m_uiNumKeys = uiNumKeys;
    m_pkKeys = pkKeys;
    m_eType = eType;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E44E0 XB1.2.1 0x8268D1B8 PC1.2 0x00980470 PC1.1 0x00784450 PC1.0 0x007846E0 XB1.0 ?.
void NiColorData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime)
{
    // This should not exist without any keys
    assert(m_uiNumKeys != 0);

    NiAnimationKey* pkKeys = (NiAnimationKey*)m_pkKeys;
    NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::COLORKEY,
        m_eType, pkKeys, m_uiNumKeys, fStartTime, fEndTime);
    m_pkKeys = (NiColorKey*)pkKeys;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiColorDataPtr -> NiPointer<NiColorData>).
// FUNCTION PC1.2.1 0x006E46A0 XB1.2.1 0x8268D488 PC1.2 0x00980630 PC1.1 0x00784600 PC1.0 0x00784890 XB1.0 ?.
NiPointer<NiColorData> NiColorData::GetSequenceData(float fStartTime, float fEndTime)
{
    NiPointer<NiColorData> spNewData = NiSmartPointerCast(NiColorData,
        CreateDeepCopy());

    if (m_uiNumKeys > 0)
    {
        NiAnimationKey* pkNewKeys = NULL;
        unsigned int uiNewNumKeys = 0;
        NiAnimationKey::CopySequence(NiAnimationKey::COLORKEY, m_eType,
            m_pkKeys, m_uiNumKeys, fStartTime, fEndTime, pkNewKeys,
            uiNewNumKeys);
        spNewData->ReplaceAnim((NiColorKey*) pkNewKeys, uiNewNumKeys,
            m_eType);
    }

    return spNewData;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4790 XB1.2.1 0x8268D5B8 PC1.2 0x00980720 PC1.1 0x00784710 PC1.0 0x007849A0 XB1.0 ?.
void NiColorData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);

    // load position keys
    unsigned int uiNumKeys;
    NiStreamLoadBinary(stream, uiNumKeys);
    if (uiNumKeys > 0)
    {
        // load type of position
        NiColorKey::KeyType eColorType;
        NiStreamLoadEnum(stream, eColorType);

        // load positions
        NiColorKey::CreateFunction cf =
            NiColorKey::GetCreateFunction(eColorType);
        assert(cf);
        NiColorKey* pkColorKeys = (NiColorKey*) cf(stream, uiNumKeys);
        assert(pkColorKeys);

        ReplaceAnim(pkColorKeys, uiNumKeys, eColorType);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4820 XB1.2.1 0x8268D670 PC1.2 0x009807B0 PC1.1 0x007847A0 PC1.0 0x00784A30 XB1.0 ?.
void NiColorData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);

    // save position keys
    NiStreamSaveBinary(stream, m_uiNumKeys);
    if (m_uiNumKeys > 0)
    {
        // save type of position
        NiStreamSaveEnum(stream, m_eType);

        // save positions
        NiColorKey::SaveFunction sf = NiColorKey::GetSaveFunction(m_eType);
        assert(sf);
        sf(stream, m_pkKeys, m_uiNumKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E45A0 XB1.2.1 0x8268D290 PC1.2 0x00980530 PC1.1 0x00784500 PC1.0 0x00784790 XB1.0 ?.
bool NiColorData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiColorData* pkData = (NiColorData*) pkObject;

    if (m_uiNumKeys != pkData->m_uiNumKeys ||
        m_eType != pkData->m_eType ||
        m_ucKeySize != pkData->m_ucKeySize)
    {
        return false;
    }

    NiColorKey::EqualFunction equal = NiColorKey::GetEqualFunction(m_eType);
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
// FUNCTION PC1.2.1 0x006E48A0 XB1.2.1 0x8268D720 PC1.2 0x00980830 PC1.1 0x00784810 PC1.0 0x00784AA0 XB1.0 ?.
void NiColorData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiObject::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiColorData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiNumKeys",m_uiNumKeys));
}

// FUNCTION PC1.2.1 0x006E4620 XB1.2.1 ? PC1.2 0x009805B0 PC1.1 0x00784580 PC1.0 0x00784810 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4520 XB1.2.1 0x8268D218 PC1.2 0x009804B0 PC1.1 0x00784490 PC1.0 0x00784720 XB1.0 ?.
NiObject* NiColorData::CreateObject()
{
    return new NiColorData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiColorData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiColorData::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
}

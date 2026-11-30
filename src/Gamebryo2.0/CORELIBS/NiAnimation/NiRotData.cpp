// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiRotData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A04AA0 XB1.2.1 ? PC1.2 0x00A11B20 PC1.1 0x009E0720 PC1.0 0x009CF0F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DB70 XB1.2.1 ? PC1.2 0x00BA8958 PC1.1 0x00B646D8 PC1.0 0x00B4AA60 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiRotData, NiObject);

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D8C40 XB1.2.1 ? PC1.2 0x00975210 PC1.1 0x00778F00 PC1.0 0x00779170 XB1.0 ?.
NiRotData::~NiRotData()
{
    if (m_pkKeys)
    {
        NiRotKey::DeleteFunction pfnDeleteFunc = NiRotKey::GetDeleteFunction(
            m_eType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkKeys);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D8CB0 XB1.2.1 ? PC1.2 F0x00975280 PC1.1 F0x0077A040 PC1.0 F0x0077A220 XB1.0 ?.
void NiRotData::SetAnim(NiRotKey* pkKeys, unsigned int uiNumKeys,
    NiRotKey::KeyType eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_uiNumKeys = 0;
        m_pkKeys = NULL;
        m_eType = NiRotKey::NOINTERP;
        m_ucKeySize = 0;
        return;
    }

    m_ucKeySize = NiRotKey::GetKeySize(eType);

    m_uiNumKeys = uiNumKeys;
    m_pkKeys = pkKeys;
    m_eType = eType;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D8E10 XB1.2.1 0x82680700 PC1.2 0x009753E0 PC1.1 0x00779090 PC1.0 0x00779300 XB1.0 ?.
void NiRotData::ReplaceAnim(NiRotKey* pkKeys, unsigned int uiNumKeys,
    NiRotKey::KeyType eType)
{
    // Delete old copies of data
    if (m_pkKeys)
    {
        NiRotKey::DeleteFunction pfnDeleteFunc = NiRotKey::GetDeleteFunction(
            m_eType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkKeys);
    }

    SetAnim(pkKeys, uiNumKeys, eType);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D8CB0 XB1.2.1 ? PC1.2 F0x00975280 PC1.1 F0x0077A040 PC1.0 F0x0077A220 XB1.0 ?.
void NiRotData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime)
{
    // This should not exist without any keys
    assert(m_uiNumKeys != 0);

    NiAnimationKey* pkKeys = (NiAnimationKey*) m_pkKeys;
    NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::POSKEY,
        m_eType, pkKeys, m_uiNumKeys, fStartTime, fEndTime);
    m_pkKeys = (NiRotKey*) pkKeys;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiRotDataPtr -> NiPointer<NiRotData>).
// FUNCTION PC1.2.1 0x006D8E70 XB1.2.1 0x826807A0 PC1.2 0x00975440 PC1.1 0x007790F0 PC1.0 0x00779360 XB1.0 ?.
NiPointer<NiRotData> NiRotData::GetSequenceData(float fStartTime, float fEndTime)
{
    NiPointer<NiRotData> spNewData = NiSmartPointerCast(NiRotData, CreateDeepCopy());

    if (m_uiNumKeys > 0)
    {
        NiAnimationKey* pkNewKeys = NULL;
        unsigned int uiNewNumKeys = 0;
        NiAnimationKey::CopySequence(NiAnimationKey::ROTKEY, m_eType,
            m_pkKeys, m_uiNumKeys, fStartTime, fEndTime, pkNewKeys,
            uiNewNumKeys);
        spNewData->ReplaceAnim((NiRotKey*) pkNewKeys, uiNewNumKeys,
            m_eType);
    }

    return spNewData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D8CF0 XB1.2.1 ? PC1.2 0x009752C0 PC1.1 0x00778F70 PC1.0 0x007791E0 XB1.0 ?.
NiObject* NiRotData::CreateObject()
{
    return new NiRotData;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D8F60 XB1.2.1 0x826808D0 PC1.2 F0x006F5AA0 PC1.1 0x00779200 PC1.0 0x00779470 XB1.0 ?.
void NiRotData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    unsigned int uiNumKeys;
    NiStreamLoadBinary(kStream, uiNumKeys);
    if (uiNumKeys > 0)
    {
        NiRotKey::KeyType eRotType;
        NiStreamLoadEnum(kStream, eRotType);
        m_ucKeySize = NiRotKey::GetKeySize(eRotType);
        
        NiRotKey::CreateFunction pfnCreateFunc = NiRotKey::GetCreateFunction(
            eRotType);
        assert(pfnCreateFunc);
        NiRotKey* pkRotKeys = (NiRotKey*) pfnCreateFunc(kStream, uiNumKeys);
        assert(pkRotKeys);

        NiRotKey::FillDerivedValsFunction pfnFillDerivedFunc =
            NiRotKey::GetFillDerivedFunction(eRotType);
        assert(pfnFillDerivedFunc);
        pfnFillDerivedFunc(pkRotKeys, uiNumKeys,m_ucKeySize);
        ReplaceAnim(pkRotKeys, uiNumKeys, eRotType);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9010 XB1.2.1 0x826809C0 PC1.2 F0x006F5BF0 PC1.1 0x007792B0 PC1.0 0x00779520 XB1.0 ?.
void NiRotData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiNumKeys);
    if (m_uiNumKeys > 0)
    {
        NiStreamSaveEnum(kStream, m_eType);

        NiRotKey::SaveFunction pfnSaveFunc = NiRotKey::GetSaveFunction(
            m_eType);
        assert(pfnSaveFunc);
        pfnSaveFunc(kStream, m_pkKeys, m_uiNumKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D8D70 XB1.2.1 0x826805A8 PC1.2 F0x009744E0 PC1.1 0x00778FF0 PC1.0 0x00779260 XB1.0 ?.
bool NiRotData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiRotData* pkData = (NiRotData*) pkObject;

    if (m_uiNumKeys != pkData->m_uiNumKeys || m_eType != pkData->m_eType ||
        m_ucKeySize != pkData->m_ucKeySize)
    {
        return false;
    }

    NiRotKey::EqualFunction pfnEqualFunc = NiRotKey::GetEqualFunction(
        m_eType);
    assert(pfnEqualFunc);
    for (unsigned int ui = 0; ui < m_uiNumKeys; ui++)
    {
        if (!pfnEqualFunc(*m_pkKeys->GetKeyAt(ui, m_ucKeySize),
            *pkData->m_pkKeys->GetKeyAt(ui, m_ucKeySize)))
        {
            return false;
        }
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D9090 XB1.2.1 0x82680A70 PC1.2 F0x006F5C60 PC1.1 0x00779320 PC1.0 0x00779590 XB1.0 ?.
void NiRotData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiRotData::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_uiNumKeys", m_uiNumKeys));
}

// FUNCTION PC1.2.1 0x006D8DF0 XB1.2.1 ? PC1.2 0x009753C0 PC1.1 0x00779070 PC1.0 0x007792E0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiRotData::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiRotData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}

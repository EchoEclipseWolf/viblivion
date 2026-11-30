// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A065A0 XB1.2.1 ? PC1.2 0x00A10640 PC1.1 0x009E2220 PC1.0 0x009D0BF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E238 XB1.2.1 ? PC1.2 0x00BA840C PC1.1 0x00B64DAC PC1.0 0x00B4B134 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiFloatData, NiObject);

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3340 XB1.2.1 0x82679F10 PC1.2 0x0096EA00 PC1.1 0x007832B0 PC1.0 0x007834C0 XB1.0 ?.
NiFloatData::~NiFloatData()
{
    if (m_pkKeys)
    {
        NiFloatKey::DeleteFunction pfnDeleteFunc =
            NiFloatKey::GetDeleteFunction(m_eType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3540 XB1.2.1 0x8267A108 PC1.2 0x0096EC00 PC1.1 0x007834B0 PC1.0 0x007836C0 XB1.0 ?.
void NiFloatData::ReplaceAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys,
    NiFloatKey::KeyType eType)
{
    // Delete old copies of data
    if (m_pkKeys)
    {
        NiFloatKey::DeleteFunction pfnDeleteFunc =
            NiFloatKey::GetDeleteFunction(m_eType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkKeys);
    }

    SetAnim(pkKeys, uiNumKeys, eType);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E33B0 XB1.2.1 ? PC1.2 0x0096EA70 PC1.1 0x00783320 PC1.0 0x00783530 XB1.0 ?.
void NiFloatData::SetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys,
    NiFloatKey::KeyType eType)
{
    if ( !pkKeys || uiNumKeys == 0 || eType == NiAnimationKey::NOINTERP)
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_ucKeySize = 0;
        m_eType = NiAnimationKey::NOINTERP;
        return;
    }

    m_ucKeySize = NiFloatKey::GetKeySize(eType);
    
    m_uiNumKeys = uiNumKeys;
    m_pkKeys = pkKeys;
    m_eType = eType;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3400 XB1.2.1 0x82679EC0 PC1.2 0x0096EAC0 PC1.1 0x00783370 PC1.0 0x00783580 XB1.0 ?.
void NiFloatData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime)
{
    // This should not exist without any keys
    assert (m_uiNumKeys != 0);

    NiAnimationKey* pkKeys = (NiAnimationKey*)m_pkKeys;
    NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY,
        m_eType, pkKeys, m_uiNumKeys, fStartTime, fEndTime);
    m_pkKeys = (NiFloatKey*)pkKeys;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiFloatDataPtr -> NiPointer<NiFloatData>).
// FUNCTION PC1.2.1 0x006E35A0 XB1.2.1 0x8267A1A8 PC1.2 0x0096EC60 PC1.1 0x00783510 PC1.0 0x00783720 XB1.0 ?.
NiPointer<NiFloatData> NiFloatData::GetSequenceData(float fStartTime, float fEndTime)
{
    NiPointer<NiFloatData> spNewData = NiSmartPointerCast(NiFloatData,
        CreateDeepCopy());

    if (m_uiNumKeys > 0)
    {
        NiAnimationKey* pkNewKeys = NULL;
        unsigned int uiNewNumKeys = 0;
        NiAnimationKey::CopySequence(NiAnimationKey::FLOATKEY, m_eType,
            m_pkKeys, m_uiNumKeys, fStartTime, fEndTime, pkNewKeys,
            uiNewNumKeys);
        spNewData->ReplaceAnim((NiFloatKey*) pkNewKeys, uiNewNumKeys,
            m_eType);
    }

    return spNewData;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3690 XB1.2.1 0x8267A2D8 PC1.2 0x0096ED50 PC1.1 0x00783620 PC1.0 0x00783830 XB1.0 ?.
void NiFloatData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);

    unsigned int uiNumKeys;
    NiStreamLoadBinary(stream,uiNumKeys);

    if ( uiNumKeys > 0 )
    {
        // load type of float keys
        NiFloatKey::KeyType eType;
        NiStreamLoadEnum(stream,eType);
        m_ucKeySize = NiFloatKey::GetKeySize(eType);
                
        // load keys
        NiFloatKey::CreateFunction cf = NiFloatKey::GetCreateFunction(eType);
        NiFloatKey* pkKeys = (NiFloatKey*) cf(stream, uiNumKeys);
        assert(pkKeys);

        NiFloatKey::FillDerivedValsFunction derived =
            NiFloatKey::GetFillDerivedFunction(eType);
        assert(derived);
        derived(pkKeys, uiNumKeys, m_ucKeySize);

        ReplaceAnim(pkKeys, uiNumKeys, eType);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3740 XB1.2.1 0x8267A3C0 PC1.2 0x0096EE00 PC1.1 0x007836D0 PC1.0 0x007838E0 XB1.0 ?.
void NiFloatData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);

    NiStreamSaveBinary(stream, m_uiNumKeys);

    if (m_uiNumKeys > 0)
    {
        // save type of interpolation keys
        NiStreamSaveEnum(stream, m_eType);

        // save keys
        NiFloatKey::SaveFunction sf = NiFloatKey::GetSaveFunction(m_eType);
        assert(sf);
        sf(stream, m_pkKeys, m_uiNumKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E34C0 XB1.2.1 0x8267A040 PC1.2 0x0096EB80 PC1.1 0x00783430 PC1.0 0x00783640 XB1.0 ?.
bool NiFloatData::IsEqual(NiObject* pkObject)
{
    unsigned int i;
    
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiFloatData* pkData = (NiFloatData*) pkObject;

    if (m_uiNumKeys != pkData->m_uiNumKeys ||
        m_eType != pkData->m_eType ||
        m_ucKeySize != pkData->m_ucKeySize)
    {
        return false;
    }

    NiFloatKey::EqualFunction equal = NiFloatKey::GetEqualFunction(m_eType);
    assert(equal);

    for (i = 0; i < m_uiNumKeys; i++)
    {
        if (!equal(*m_pkKeys->GetKeyAt(i, m_ucKeySize), 
            *pkData->m_pkKeys->GetKeyAt(i, m_ucKeySize)))
        {
            return false;
        }
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E37C0 XB1.2.1 0x8267A468 PC1.2 0x0096EE80 PC1.1 0x00783740 PC1.0 0x00783950 XB1.0 ?.
void NiFloatData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiObject::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiFloatData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiNumKeys",m_uiNumKeys));
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x006D1810 XB1.2.1 0x82648EC0 PC1.2 0x00914CE0 PC1.1 0x00779410 PC1.0 0x0075F310 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3440 XB1.2.1 ? PC1.2 0x0096EB00 PC1.1 0x007833B0 PC1.0 0x007835C0 XB1.0 ?.
NiObject* NiFloatData::CreateObject()
{
    return new NiFloatData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiFloatData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiFloatData::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
}

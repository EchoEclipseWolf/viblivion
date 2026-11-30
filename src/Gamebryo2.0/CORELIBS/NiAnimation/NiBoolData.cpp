// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoolData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A07DA0 XB1.2.1 ? PC1.2 0x00A104C0 PC1.1 0x009E3A20 PC1.0 0x009D23F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E838 XB1.2.1 ? PC1.2 0x00BA83AC PC1.1 0x00B653AC PC1.0 0x00B4B734 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBoolData, NiObject);

// FUNCTION PC1.2.1 0x006E8A10 XB1.2.1 0x82648E10 PC1.2 0x00914CB0 PC1.1 0x00787B50 PC1.0 0x00787DD0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8740 XB1.2.1 0x82679918 PC1.2 0x0096E560 PC1.1 0x00788460 PC1.0 0x007886F0 XB1.0 ?.
NiObject* NiBoolData::CreateObject()
{
    return new NiBoolData;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E88C0 XB1.2.1 0x82679AA8 PC1.2 0x0096E6E0 PC1.1 0x007885D0 PC1.0 0x00788860 XB1.0 ?.
void NiBoolData::ReplaceAnim(NiBoolKey* pkKeys, unsigned int uiNumKeys,
        NiBoolKey::KeyType eType)
{
    // Delete old copies of data
    if (m_pkKeys)
    {
        NiBoolKey::DeleteFunction pfnDeleteFunc =
            NiBoolKey::GetDeleteFunction(m_eType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkKeys);
    }

    SetAnim(pkKeys, uiNumKeys, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBoolData::SetAnim(NiBoolKey* pkKeys, unsigned int uiNumKeys,
        NiBoolKey::KeyType eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = NiBoolKey::NOINTERP;
        m_ucKeySize = 0;
        return;
    }

    m_ucKeySize = NiBoolKey::GetKeySize(eType);

    m_uiNumKeys = uiNumKeys;
    m_pkKeys = pkKeys;
    m_eType = eType;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8700 XB1.2.1 0x826798C8 PC1.2 0x0096E520 PC1.1 0x00788420 PC1.0 0x007886B0 XB1.0 ?.
void NiBoolData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime)
{
    // This should not exist without any keys
    assert(m_uiNumKeys != 0);

    NiAnimationKey* pkKeys = (NiAnimationKey*) m_pkKeys;
    NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::BOOLKEY,
        m_eType, pkKeys, m_uiNumKeys, fStartTime, fEndTime);
    m_pkKeys = (NiBoolKey*) pkKeys;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiBoolDataPtr -> NiPointer<NiBoolData>).
// FUNCTION PC1.2.1 0x006E8920 XB1.2.1 0x82679B48 PC1.2 0x0096E740 PC1.1 0x00788630 PC1.0 0x007888C0 XB1.0 ?.
NiPointer<NiBoolData> NiBoolData::GetSequenceData(float fStartTime, float fEndTime)
{
    NiPointer<NiBoolData> spNewData = NiSmartPointerCast(NiBoolData, CreateDeepCopy());

    if (m_uiNumKeys > 0)
    {
        NiAnimationKey* pkNewKeys = NULL;
        unsigned int uiNewNumKeys = 0;
        NiAnimationKey::CopySequence(NiAnimationKey::BOOLKEY, m_eType,
            m_pkKeys, m_uiNumKeys, fStartTime, fEndTime, pkNewKeys,
            uiNewNumKeys);
        spNewData->ReplaceAnim((NiBoolKey*) pkNewKeys, uiNewNumKeys,
            m_eType);
    }

    return spNewData;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8A30 XB1.2.1 0x82679C78 PC1.2 0x0096E830 PC1.1 0x00788740 PC1.0 0x007889D0 XB1.0 ?.
void NiBoolData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    // load visible keys
    unsigned int uiNumKeys;
    NiBoolKey::KeyType eBoolType = NiBoolKey::STEPKEY;
    NiStreamLoadBinary(kStream,uiNumKeys);

    if (uiNumKeys > 0)
    {
        if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 104))
        {
            NiStreamLoadEnum(kStream, eBoolType);
        }

        m_ucKeySize = NiBoolKey::GetKeySize(eBoolType);

        NiBoolKey::CreateFunction pfnCreateFunc = NiBoolKey::GetCreateFunction(
            eBoolType);
        assert(pfnCreateFunc);
        NiBoolKey* pkBoolKeys = (NiBoolKey*) pfnCreateFunc(kStream, uiNumKeys);
        assert(pkBoolKeys);

        NiBoolKey::FillDerivedValsFunction pfnFillDerivedFunc =
            NiBoolKey::GetFillDerivedFunction(eBoolType);
        assert(pfnFillDerivedFunc);
        pfnFillDerivedFunc(pkBoolKeys, uiNumKeys,m_ucKeySize);
        ReplaceAnim(pkBoolKeys, uiNumKeys, eBoolType);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8AF0 XB1.2.1 ? PC1.2 0x0096E8F0 PC1.1 0x00788800 PC1.0 0x00788A90 XB1.0 ?.
void NiBoolData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiNumKeys);
    if (m_uiNumKeys > 0)
    {
        NiStreamSaveEnum(kStream, m_eType);

        NiBoolKey::SaveFunction pfnSaveFunc = NiBoolKey::GetSaveFunction(
            m_eType);
        assert(pfnSaveFunc);
        pfnSaveFunc(kStream, m_pkKeys, m_uiNumKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E87C0 XB1.2.1 0x82679990 PC1.2 0x0096E5E0 PC1.1 0x007884E0 PC1.0 0x00788770 XB1.0 ?.
bool NiBoolData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiBoolData* pkData = (NiBoolData*) pkObject;

    if (m_uiNumKeys != pkData->m_uiNumKeys || m_eType != pkData->m_eType ||
        m_ucKeySize != pkData->m_ucKeySize)
    {
        return false;
    }

    NiBoolKey::EqualFunction pfnEqualFunc = NiBoolKey::GetEqualFunction(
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
// FUNCTION PC1.2.1 0x006E8B70 XB1.2.1 ? PC1.2 0x0096E970 PC1.1 0x00788870 PC1.0 0x00788B00 XB1.0 ?.
void NiBoolData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiObject::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiBoolData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiNumKeys",m_uiNumKeys));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiBoolData::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiBoolData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8840 XB1.2.1 0x82679A58 PC1.2 0x0096E660 PC1.1 0x00788560 PC1.0 0x007887F0 XB1.0 ?.
NiBoolData::~NiBoolData()
{
    delete[] m_pkKeys;
}

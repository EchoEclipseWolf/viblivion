// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTransformData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiEulerRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A05FA0 XB1.2.1 ? PC1.2 0x00A13020 PC1.1 0x009E1C20 PC1.0 0x009D05F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E0C4 XB1.2.1 0x82A86D60 PC1.2 0x00BA8EAC PC1.1 0x00B64C2C PC1.0 0x00B4AFB4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTransformData, NiObject);

void NiTransformDataKeyCountWarning(const char* message);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_uiNumRotKeys -> m_usNumRotKeys).
// FUNCTION PC1.2.1 0x006E1E90 XB1.2.1 0x8268AA38 PC1.2 0x0097E3B0 PC1.1 0x00781D50 PC1.0 0x00781F30 XB1.0 ?.
void NiTransformData::ReplaceRotAnim(NiRotKey* pkKeys, UInt32 uiNumKeys, NiAnimationKey::KeyType eType)
{
    // Delete old copies of data
    CleanRotAnim(m_pkRotKeys, m_usNumRotKeys, m_eRotType);

    SetRotAnim(pkKeys, uiNumKeys, eType);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E1F00 XB1.2.1 0x8268AAF0 PC1.2 0x0097E420 PC1.1 0x00781DC0 PC1.0 0x00781FA0 XB1.0 ?.
void NiTransformData::ReplacePosAnim(NiPosKey* pkKeys, UInt32 uiNumKeys, NiAnimationKey::KeyType eType)
{
    // Delete old copies of data
    if (m_pkPosKeys)
        NiAnimationKey::GetDeleteFunction(NiAnimationKey::POSKEY, m_ePosType)(m_pkPosKeys);
    if (!pkKeys || uiNumKeys == 0)
    {
        m_usNumPosKeys = 0;
        m_pkPosKeys = 0;
        m_ePosType = NiAnimationKey::NOINTERP;
        m_ucPosSize = 0;
        return;
    }
    m_usNumPosKeys = uiNumKeys;
    m_pkPosKeys = pkKeys;
    m_ePosType = eType;
    m_ucPosSize = NiAnimationKey::GetKeySize(NiAnimationKey::POSKEY, eType);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E1F60 XB1.2.1 0x8268AB90 PC1.2 0x0097E480 PC1.1 0x00781E20 PC1.0 0x00782000 XB1.0 ?.
void NiTransformData::ReplaceScaleAnim(NiFloatKey* pkKeys, UInt32 uiNumKeys, NiAnimationKey::KeyType eType)
{
    // Delete old copies of data
    if (m_pkScaleKeys)
        NiAnimationKey::GetDeleteFunction(NiAnimationKey::FLOATKEY, m_eScaleType)(m_pkScaleKeys);
    if (!pkKeys || uiNumKeys == 0)
    {
        m_usNumScaleKeys = 0;
        m_pkScaleKeys = 0;
        m_ucScaleSize = 0;
        m_eScaleType = NiAnimationKey::NOINTERP;
        return;
    }
    m_usNumScaleKeys = uiNumKeys;
    m_pkScaleKeys = pkKeys;
    m_eScaleType = eType;
    m_ucScaleSize = NiAnimationKey::GetKeySize(NiAnimationKey::FLOATKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiTransformData::SetRotAnim(NiRotKey* keys, UInt32 count, NiAnimationKey::KeyType type)
{
    if (!keys || count == 0)
    {
        m_usNumRotKeys = 0;
        m_pkRotKeys = 0;
        m_eRotType = NiAnimationKey::NOINTERP;
        m_ucRotSize = 0;
        return;
    }
    m_usNumRotKeys = count;
    m_pkRotKeys = (NiRotKey*)keys;
    m_eRotType = type;
    m_ucRotSize = NiAnimationKey::GetKeySize(NiAnimationKey::ROTKEY, type);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_uiNumPosKeys -> m_usNumPosKeys; m_uiNumPosKeys -> m_usNumPosKeys; NiPosKey -> NiAnimationKey; +NiAnimationKey::POSKEY,).
// FUNCTION PC1.2.1 0x006E1A80 XB1.2.1 ? PC1.2 0x0097DFA0 PC1.1 0x00781960 PC1.0 0x00781B40 XB1.0 ?.
void NiTransformData::SetPosAnim(NiPosKey* pkKeys, UInt32 uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_usNumPosKeys = 0;
        m_pkPosKeys = 0;
        m_ePosType = NiAnimationKey::NOINTERP;
        m_ucPosSize = 0;
        return;
    }

    m_usNumPosKeys = uiNumKeys;
    m_pkPosKeys = pkKeys;
    m_ePosType = eType;
    m_ucPosSize = NiAnimationKey::GetKeySize(NiAnimationKey::POSKEY, eType);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_uiNumScaleKeys -> m_usNumScaleKeys; m_uiNumScaleKeys -> m_usNumScaleKeys; NiFloatKey -> NiAnimationKey; +NiAnimationKey::FLOATKEY,).
// FUNCTION PC1.2.1 0x006E1AC0 XB1.2.1 ? PC1.2 0x0097DFE0 PC1.1 0x007819A0 PC1.0 0x00781B80 XB1.0 ?.
void NiTransformData::SetScaleAnim(NiFloatKey* pkKeys, UInt32 uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_usNumScaleKeys = 0;
        m_pkScaleKeys = 0;
        m_ucScaleSize = 0;
        m_eScaleType = NiAnimationKey::NOINTERP;
        return;
    }

    m_usNumScaleKeys = uiNumKeys;
    m_pkScaleKeys = pkKeys;
    m_eScaleType = eType;
    m_ucScaleSize = NiAnimationKey::GetKeySize(NiAnimationKey::FLOATKEY, eType);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006E1B00 XB1.2.1 0x8268A5A8 PC1.2 0x0097E020 PC1.1 0x007819E0 PC1.0 0x00781BC0 XB1.0 ?.
void NiTransformData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime)
{
    UInt32 uitempKeys;
    NiAnimationKey* pkKeys;

    if (m_usNumRotKeys)
    {
        uitempKeys = m_usNumRotKeys;
        pkKeys = m_pkRotKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::ROTKEY,
            m_eRotType, pkKeys, uitempKeys,
            fStartTime, fEndTime);
        m_usNumRotKeys = static_cast<UInt16>(uitempKeys);
        m_pkRotKeys = (NiRotKey*)pkKeys;
    }
    if (m_usNumPosKeys)
    {
        uitempKeys = m_usNumPosKeys;
        pkKeys = m_pkPosKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::POSKEY,
            m_ePosType, pkKeys, uitempKeys,
            fStartTime, fEndTime);
        m_usNumPosKeys = static_cast<UInt16>(uitempKeys);
        m_pkPosKeys = (NiPosKey*)pkKeys;
    }
    if (m_usNumScaleKeys)
    {
        uitempKeys = m_usNumScaleKeys;
        pkKeys = m_pkScaleKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY,
            m_eScaleType, pkKeys, uitempKeys,
            fStartTime, fEndTime);
        m_usNumScaleKeys = static_cast<UInt16>(uitempKeys);
        m_pkScaleKeys = (NiFloatKey*)pkKeys;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E1FC0 XB1.2.1 0x8268AC28 PC1.2 0x0097E4E0 PC1.1 0x00781E80 PC1.0 0x00782060 XB1.0 ?.
NiPointer<NiTransformData> NiTransformData::GetSequenceData(float fStartTime, float fEndTime)
{
    NiPointer<NiTransformData> spNewData = NiSmartPointerCast(NiTransformData,
        CreateDeepCopy());

    NiAnimationKey* pkNewKeys = NULL;
    unsigned int uiNewNumKeys = 0;

    if (m_usNumRotKeys > 0)
    {
        NiAnimationKey::CopySequence(NiAnimationKey::ROTKEY, m_eRotType,
            m_pkRotKeys, m_usNumRotKeys, fStartTime, fEndTime, pkNewKeys,
            uiNewNumKeys);
        spNewData->ReplaceRotAnim((NiRotKey*) pkNewKeys, uiNewNumKeys,
            m_eRotType);
    }

    if (m_usNumPosKeys > 0)
    {
        NiAnimationKey::CopySequence(NiAnimationKey::POSKEY, m_ePosType,
            m_pkPosKeys, m_usNumPosKeys, fStartTime, fEndTime, pkNewKeys,
            uiNewNumKeys);
        spNewData->ReplacePosAnim((NiPosKey*) pkNewKeys, uiNewNumKeys,
            m_ePosType);
    }

    if (m_usNumScaleKeys > 0)
    {
        NiAnimationKey::CopySequence(NiAnimationKey::FLOATKEY, m_eScaleType,
            m_pkScaleKeys, m_usNumScaleKeys, fStartTime, fEndTime, pkNewKeys,
            uiNewNumKeys);
        spNewData->ReplaceScaleAnim((NiFloatKey*) pkNewKeys, uiNewNumKeys,
            m_eScaleType);
    }

    return spNewData;
}

// FUNCTION PC1.2.1 0x006E1DE0 XB1.2.1 0x8268A980 PC1.2 0x0097E300 PC1.1 0x00781CB0 PC1.0 0x00781E90 XB1.0 ?.
NiTransformData::~NiTransformData()
{
    CleanRotAnim(m_pkRotKeys, m_usNumRotKeys, m_eRotType);

    if (m_pkPosKeys)
    {
        NiAnimationKey::DeleteFunction deleteFunction =
            NiAnimationKey::GetDeleteFunction(NiAnimationKey::POSKEY, m_ePosType);
        deleteFunction(m_pkPosKeys);
    }

    if (m_pkScaleKeys)
    {
        NiAnimationKey::DeleteFunction deleteFunction =
            NiAnimationKey::GetDeleteFunction(NiAnimationKey::FLOATKEY, m_eScaleType);
        deleteFunction(m_pkScaleKeys);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiTransformData::CleanRotAnim(NiRotKey* pkRotKeys, UInt32 uiRotKeys, NiAnimationKey::KeyType eType)
{
    if (pkRotKeys && eType == NiAnimationKey::EULERKEY)
        reinterpret_cast<NiEulerRotKey*>(pkRotKeys)->CleanUp();
    if (pkRotKeys)
    {
        NiAnimationKey::DeleteFunction pfnDeleteFunc =
            NiAnimationKey::GetDeleteFunction(NiAnimationKey::ROTKEY, m_eRotType);
        pfnDeleteFunc(pkRotKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x006E2180 XB1.2.1 0x8268AE28 PC1.2 0x0097E6A0 PC1.1 0x00782030 PC1.0 0x00782210 XB1.0 ?.
void NiTransformData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);

    // load rotation keys
    unsigned int uiNumKeys;
    NiStreamLoadBinary(stream, uiNumKeys);
    if ( uiNumKeys > 0 )
    {
        // load type of rotation
        NiRotKey::KeyType eRotType;
        NiStreamLoadEnum(stream, eRotType);
        unsigned char ucSize = NiRotKey::GetKeySize(eRotType);

        // load rotations
        NiRotKey::CreateFunction cf = NiRotKey::GetCreateFunction(eRotType);
        assert(cf);
        NiRotKey* pkRotKeys = (NiRotKey*) cf(stream, uiNumKeys);
        assert(pkRotKeys);

        NiRotKey::FillDerivedValsFunction derived =
            NiRotKey::GetFillDerivedFunction(eRotType);
        assert(derived);
        derived(pkRotKeys, uiNumKeys, ucSize);
        // 2.0: key counts are stored as 16 bits
        if (uiNumKeys > 0xFFFF)
        {
            uiNumKeys = 0xFFFF;
            NiTransformDataKeyCountWarning(
                "Transform data loading has more than 65535 rotation keys!");
        }
        ReplaceRotAnim(pkRotKeys, uiNumKeys, eRotType);
    }

    // load position keys
    NiStreamLoadBinary(stream, uiNumKeys);
    if ( uiNumKeys > 0 )
    {
        // load type of position
        NiPosKey::KeyType ePosType;
        NiStreamLoadEnum(stream, ePosType);
        unsigned char ucSize = NiPosKey::GetKeySize(ePosType);

        // load positions
        NiPosKey::CreateFunction cf = NiPosKey::GetCreateFunction(ePosType);
        assert(cf);
        NiPosKey* pkPosKeys = (NiPosKey*) cf(stream, uiNumKeys);
        assert(pkPosKeys);

        NiPosKey::FillDerivedValsFunction derived =
            NiPosKey::GetFillDerivedFunction(ePosType);
        assert(derived);
        derived(pkPosKeys, uiNumKeys, ucSize);
        // 2.0: key counts are stored as 16 bits
        if (uiNumKeys > 0xFFFF)
        {
            uiNumKeys = 0xFFFF;
            NiTransformDataKeyCountWarning(
                "Transform data loading has more than 65535 position keys!");
        }
        ReplacePosAnim(pkPosKeys, uiNumKeys, ePosType);
    }

    // load scale keys
    NiStreamLoadBinary(stream, uiNumKeys);
    if ( uiNumKeys > 0 )
    {
        // load type of scale
        NiFloatKey::KeyType eScaleType;
        NiStreamLoadEnum(stream, eScaleType);
        unsigned char ucSize = NiFloatKey::GetKeySize(eScaleType);

        // load scales
        NiFloatKey::CreateFunction cf =
            NiFloatKey::GetCreateFunction(eScaleType);
        assert(cf);
        NiFloatKey* pkScaleKeys = (NiFloatKey*) cf(stream, uiNumKeys);
        assert(pkScaleKeys);

        NiFloatKey::FillDerivedValsFunction derived =
            NiFloatKey::GetFillDerivedFunction(eScaleType);
        assert(derived);
        derived(pkScaleKeys, uiNumKeys, ucSize);
        // 2.0: key counts are stored as 16 bits
        if (uiNumKeys > 0xFFFF)
        {
            uiNumKeys = 0xFFFF;
            NiTransformDataKeyCountWarning(
                "Transform data loading has more than 65535 scale keys!");
        }
        ReplaceScaleAnim(pkScaleKeys, uiNumKeys, eScaleType);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E23A0 XB1.2.1 0x8268B0C8 PC1.2 0x0097E8C0 PC1.1 0x00782240 PC1.0 0x00782420 XB1.0 ?.
void NiTransformData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);

    UInt32 uiNumKeys = m_usNumRotKeys;
    NiStreamSaveBinary(stream, uiNumKeys);
    if (m_usNumRotKeys > 0)
    {
        NiStreamSaveBinary(stream, m_eRotType);
        NiAnimationKey::SaveFunction save = NiAnimationKey::GetSaveFunction(NiAnimationKey::ROTKEY, m_eRotType);
        uiNumKeys = m_usNumRotKeys;
        save(stream, m_pkRotKeys, uiNumKeys);
    }

    uiNumKeys = m_usNumPosKeys;
    NiStreamSaveBinary(stream, uiNumKeys);
    if (m_usNumPosKeys > 0)
    {
        NiStreamSaveBinary(stream, m_ePosType);
        NiAnimationKey::SaveFunction save = NiAnimationKey::GetSaveFunction(NiAnimationKey::POSKEY, m_ePosType);
        uiNumKeys = m_usNumPosKeys;
        save(stream, m_pkPosKeys, uiNumKeys);
    }

    uiNumKeys = m_usNumScaleKeys;
    NiStreamSaveBinary(stream, uiNumKeys);
    if (m_usNumScaleKeys > 0)
    {
        NiStreamSaveBinary(stream, m_eScaleType);
        NiAnimationKey::SaveFunction save = NiAnimationKey::GetSaveFunction(NiAnimationKey::FLOATKEY, m_eScaleType);
        uiNumKeys = m_usNumScaleKeys;
        save(stream, m_pkScaleKeys, uiNumKeys);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E1CA0 XB1.2.1 0x8268A7A0 PC1.2 0x0097E1C0 PC1.1 0x00781B50 PC1.0 0x00781D30 XB1.0 ?.
bool NiTransformData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiTransformData* data = static_cast<NiTransformData*>(pkObject);
    if (m_usNumRotKeys != data->m_usNumRotKeys ||
        m_eRotType != data->m_eRotType ||
        m_usNumPosKeys != data->m_usNumPosKeys ||
        m_ePosType != data->m_ePosType ||
        m_usNumScaleKeys != data->m_usNumScaleKeys ||
        m_eScaleType != data->m_eScaleType ||
        m_ucRotSize != data->m_ucRotSize ||
        m_ucPosSize != data->m_ucPosSize ||
        m_ucScaleSize != data->m_ucScaleSize)
    {
        return false;
    }

    NiAnimationKey::EqualFunction equal = NiAnimationKey::GetEqualFunction(NiAnimationKey::ROTKEY, m_eRotType);
    UInt32 uiI;
    for (uiI = 0; uiI < m_usNumRotKeys; ++uiI)
    {
        UInt8* second =
            (UInt8*)data->m_pkRotKeys + uiI * m_ucRotSize;
        UInt8* first = (UInt8*)m_pkRotKeys + uiI * m_ucRotSize;
        if (!equal(*(const NiAnimationKey*)first, *(const NiAnimationKey*)second))
            return false;
    }

    equal = NiAnimationKey::GetEqualFunction(NiAnimationKey::POSKEY, m_ePosType);
    for (uiI = 0; uiI < m_usNumPosKeys; ++uiI)
    {
        UInt8* second =
            (UInt8*)data->m_pkPosKeys + uiI * m_ucPosSize;
        UInt8* first = (UInt8*)m_pkPosKeys + uiI * m_ucPosSize;
        if (!equal(*(const NiAnimationKey*)first, *(const NiAnimationKey*)second))
            return false;
    }

    equal = NiAnimationKey::GetEqualFunction(NiAnimationKey::FLOATKEY, m_eScaleType);
    for (uiI = 0; uiI < m_usNumScaleKeys; ++uiI)
    {
        UInt8* second =
            (UInt8*)data->m_pkScaleKeys + uiI * m_ucScaleSize;
        UInt8* first =
            (UInt8*)m_pkScaleKeys + uiI * m_ucScaleSize;
        if (!equal(*(const NiAnimationKey*)first, *(const NiAnimationKey*)second))
            return false;
    }
    return true;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006E2500 XB1.2.1 0x8268B288 PC1.2 0x0097EA20 PC1.1 0x00782390 PC1.0 0x00782570 XB1.0 ?.
void NiTransformData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiObject::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiTransformData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_usNumRotKeys",m_usNumRotKeys));
    pStrings->Add(NiGetViewerString("m_usNumPosKeys",m_usNumPosKeys));
    pStrings->Add(NiGetViewerString("m_usNumScaleKeys",m_usNumScaleKeys));
}

// FUNCTION PC1.2.1 0x006E2160 XB1.2.1 0x8268ADD8 PC1.2 0x0097E680 PC1.1 0x00782010 PC1.0 0x007821F0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E1C00 XB1.2.1 ? PC1.2 0x0097E120 PC1.1 0x00781AC0 PC1.0 0x00781CA0 XB1.0 ?.
NiObject* NiTransformData::CreateObject()
{
    return new NiTransformData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiTransformData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiTransformData::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
}

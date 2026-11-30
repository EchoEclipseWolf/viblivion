// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTransformInterpolator.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiEulerRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A041A0 XB1.2.1 ? PC1.2 0x00A11220 PC1.1 0x009DFE20 PC1.0 0x009CE7F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3D91C XB1.2.1 0x82A86CA4 PC1.2 0x00BA8704 PC1.1 0x00B64490 PC1.0 0x00B4A818 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTransformInterpolator, NiKeyBasedInterpolator);

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006D5B20 XB1.2.1 0x8267D4D0 PC1.2 0x009721E0 PC1.1 0x00775CE0 PC1.0 0x00775F70 XB1.0 ?.
NiTransformInterpolator::NiTransformInterpolator(NiTransformData* pkData) :
    m_spData(pkData), m_usLastTransIdx(0), m_usLastRotIdx(0),
    m_usLastScaleIdx(0)
{
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006D5C30 XB1.2.1 0x8267D648 PC1.2 0x009722F0 PC1.1 0x00775D80 PC1.0 0x00776010 XB1.0 ?.
NiTransformInterpolator::NiTransformInterpolator(NiQuatTransform kPoseValue) :
    m_kTransformValue(kPoseValue), m_spData(NULL), 
    m_usLastTransIdx(0), m_usLastRotIdx(0), m_usLastScaleIdx(0)
{
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D6660 XB1.2.1 0x8267DFB8 PC1.2 0x00972D20 PC1.1 0x007767B0 PC1.0 0x00776A40 XB1.0 ?.
void NiTransformInterpolator::CopyMembers(NiTransformInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_kTransformValue = m_kTransformValue;

    pkDest->m_spData = m_spData;
    pkDest->m_usLastTransIdx = m_usLastTransIdx;
    pkDest->m_usLastRotIdx = m_usLastRotIdx;
    pkDest->m_usLastScaleIdx = m_usLastScaleIdx;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5C70 XB1.2.1 ? PC1.2 0x00972330 PC1.1 0x00775DC0 PC1.0 0x00776050 XB1.0 ?.
UInt32 NiTransformInterpolator::GetKeyCount(UInt16 usChannel) const
{
    if (usChannel == POSITION)
    {
        if (!m_spData)
            return 0;
        else
            return m_spData->GetNumPosKeys();
    }
    else if (usChannel == ROTATION)
    {
        if (! m_spData)
            return 0;
        else
            return  m_spData->GetNumRotKeys();
    }
    else if (usChannel == SCALE)
    {
        if (! m_spData)
            return 0;
        else
            return  m_spData->GetNumScaleKeys();
    }
    else
    {
        assert(usChannel < 3);
        return 0;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D5CC0 XB1.2.1 ? PC1.2 0x00972380 PC1.1 0x00775E10 PC1.0 0x007760A0 XB1.0 ?.
NiAnimationKey::KeyType NiTransformInterpolator::GetKeyType(UInt16 usChannel) const
{
    if (usChannel == POSITION)
    {
        if (!m_spData)
            return NiAnimationKey::NOINTERP;
        UInt32 uiNumKeys;
        NiAnimationKey::KeyType eType;
        UInt8 ucSize;
        m_spData->GetPosAnim(uiNumKeys, eType, ucSize);
        return eType;
    }
    else if (usChannel == ROTATION)
    {
        if (!m_spData)
            return NiAnimationKey::NOINTERP;
        UInt32 uiNumKeys;
        NiAnimationKey::KeyType eType;
        UInt8 ucSize;
        m_spData->GetRotAnim(uiNumKeys, eType, ucSize);
        return eType;
    }
    else if (usChannel == SCALE)
    {
        if (!m_spData)
            return NiAnimationKey::NOINTERP;
        UInt32 uiNumKeys;
        NiAnimationKey::KeyType eType;
        UInt8 ucSize;
        m_spData->GetScaleAnim(uiNumKeys, eType, ucSize);
        return eType;
    }
    return NiAnimationKey::NOINTERP;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5AA0 XB1.2.1 ? PC1.2 0x009721B0 PC1.1 0x00775CA0 PC1.0 0x00775F30 XB1.0 ?.
NiAnimationKey::KeyContent NiTransformInterpolator::GetKeyContent(UInt16 usChannel) const
{
    if (usChannel == POSITION)
        return NiAnimationKey::POSKEY;
    else if (usChannel == ROTATION)
        return NiAnimationKey::ROTKEY;
    else if (usChannel == SCALE)
        return NiAnimationKey::FLOATKEY;
    
    assert(usChannel < 3);
    return NiAnimationKey::NUMKEYCONTENTS;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D5D10 XB1.2.1 ? PC1.2 0x009723D0 PC1.1 0x00775E60 PC1.0 0x007760F0 XB1.0 ?.
NiAnimationKey* NiTransformInterpolator::GetKeyArray(UInt16 usChannel) const
{
    if (usChannel == POSITION)
    {
        if (!m_spData)
            return 0;
        UInt32 uiNumKeys;
        NiAnimationKey::KeyType eType;
        UInt8 ucSize;
        return m_spData->GetPosAnim(uiNumKeys, eType, ucSize);
    }
    else if (usChannel == ROTATION)
    {
        if (!m_spData)
            return 0;
        UInt32 uiNumKeys;
        NiAnimationKey::KeyType eType;
        UInt8 ucSize;
        return m_spData->GetRotAnim(uiNumKeys, eType, ucSize);
    }
    else if (usChannel == SCALE)
    {
        if (!m_spData)
            return 0;
        UInt32 uiNumKeys;
        NiAnimationKey::KeyType eType;
        UInt8 ucSize;
        return m_spData->GetScaleAnim(uiNumKeys, eType, ucSize);
    }
    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D5D60 XB1.2.1 ? PC1.2 0x00972420 PC1.1 0x00775EB0 PC1.0 0x00776140 XB1.0 ?.
UInt8 NiTransformInterpolator::GetKeyStride(UInt16 usChannel) const
{
    if (usChannel == POSITION)
    {
        if (!m_spData)
            return 0;
        UInt32 uiNumKeys;
        NiAnimationKey::KeyType eType;
        UInt8 ucSize;
        m_spData->GetPosAnim(uiNumKeys, eType, ucSize);
        return ucSize;
    }
    else if (usChannel == ROTATION)
    {
        if (!m_spData)
            return 0;
        UInt32 uiNumKeys;
        NiAnimationKey::KeyType eType;
        UInt8 ucSize;
        m_spData->GetRotAnim(uiNumKeys, eType, ucSize);
        return ucSize;
    }
    else if (usChannel == SCALE)
    {
        if (!m_spData)
            return 0;
        UInt32 uiNumKeys;
        NiAnimationKey::KeyType eType;
        UInt8 ucSize;
        m_spData->GetScaleAnim(uiNumKeys, eType, ucSize);
        return ucSize;
    }
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D5DB0 XB1.2.1 ? PC1.2 0x00972470 PC1.1 0x00775F00 PC1.0 0x00776190 XB1.0 ?.
void NiTransformInterpolator::GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const
{
    fBeginKeyTime = NI_INFINITY;
    fEndKeyTime = -NI_INFINITY;
    bool bKeys = false;

    UInt32 uiNumKeys;
    NiAnimationKey::KeyType eRotType;
    UInt8 ucSize;
    UInt8* keys = (UInt8*)GetPosData(uiNumKeys, eRotType, ucSize);
    if (uiNumKeys > 0)
    {
        float fKeyTime = reinterpret_cast<NiAnimationKey*>(keys)->GetTime();
        if (fKeyTime < fBeginKeyTime)
            fBeginKeyTime = fKeyTime;
        fKeyTime = reinterpret_cast<NiAnimationKey*>(keys + (uiNumKeys - 1) * ucSize)->GetTime();
        if (fKeyTime > fEndKeyTime)
            fEndKeyTime = fKeyTime;
        bKeys = true;
    }

    keys = (UInt8*)GetRotData(uiNumKeys, eRotType, ucSize);
    if (uiNumKeys > 0)
    {
        if (eRotType == NiAnimationKey::EULERKEY)
        {
            NiEulerRotKey* pkEulerKey = reinterpret_cast<NiEulerRotKey*>(keys);
            for (UInt8 i = 0; i < 3; ++i)
            {
                UInt32 uiNumFloatKeys = pkEulerKey->GetNumKeys(i);
                if (uiNumFloatKeys > 0)
                {
                    UInt8 ucFloatKeySize = pkEulerKey->GetKeySize(i);
                    NiFloatKey* pkFloatKeys = pkEulerKey->GetKeys(i);
                    float fKeyTime = pkFloatKeys->GetKeyAt(0, ucFloatKeySize)->GetTime();
                    if (fKeyTime < fBeginKeyTime)
                        fBeginKeyTime = fKeyTime;
                    fKeyTime = pkFloatKeys->GetKeyAt(uiNumFloatKeys - 1, ucFloatKeySize)->GetTime();
                    if (fKeyTime > fEndKeyTime)
                        fEndKeyTime = fKeyTime;
                    bKeys = true;
                }
            }
        }
        else
        {
            float fKeyTime = reinterpret_cast<NiAnimationKey*>(keys)->GetTime();
            if (fKeyTime < fBeginKeyTime)
                fBeginKeyTime = fKeyTime;
            fKeyTime = reinterpret_cast<NiAnimationKey*>(keys + (uiNumKeys - 1) * ucSize)->GetTime();
            if (fKeyTime > fEndKeyTime)
                fEndKeyTime = fKeyTime;
            bKeys = true;
        }
    }

    keys = (UInt8*)GetScaleData(uiNumKeys, eRotType, ucSize);
    if (uiNumKeys > 0)
    {
        float fKeyTime = reinterpret_cast<NiAnimationKey*>(keys)->GetTime();
        if (fKeyTime < fBeginKeyTime)
            fBeginKeyTime = fKeyTime;
        fKeyTime = reinterpret_cast<NiAnimationKey*>(keys + (uiNumKeys - 1) * ucSize)->GetTime();
        if (fKeyTime > fEndKeyTime)
            fEndKeyTime = fKeyTime;
        bKeys = true;
    }

    if (!bKeys)
    {
        fBeginKeyTime = 0.0f;
        fEndKeyTime = 0.0f;
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5A90 XB1.2.1 ? PC1.2 0x009721A0 PC1.1 F0x00784940 PC1.0 F0x00784BD0 XB1.0 ?.
UInt16 NiTransformInterpolator::GetKeyChannelCount() const
{
    return 3;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5FB0 XB1.2.1 ? PC1.2 0x00972670 PC1.1 0x007760B0 PC1.0 0x00776340 XB1.0 ?.
void NiTransformInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (m_spData)
    {
        m_spData->GuaranteeKeysAtStartAndEnd(fStartTime, 
            fEndTime);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiTransformDataPtr -> NiPointer<NiTransformData>; m_uiLastTransIdx -> m_usLastTransIdx; m_uiLastRotIdx -> m_usLastRotIdx; m_uiLastScaleIdx -> m_usLastScaleIdx).
// FUNCTION PC1.2.1 0x006D5FE0 XB1.2.1 0x8267D890 PC1.2 0x009726A0 PC1.1 0x007760C0 PC1.0 0x00776350 XB1.0 ?.
NiInterpolator* NiTransformInterpolator::GetSequenceInterpolator(float fStartTime, float fEndTime)
{
    NiTransformInterpolator* pkSeqInterp = (NiTransformInterpolator*)
        NiKeyBasedInterpolator::GetSequenceInterpolator(fStartTime, fEndTime);

    if (m_spData)
    {
        NiPointer<NiTransformData> spNewData = m_spData->GetSequenceData(fStartTime,
            fEndTime);
        pkSeqInterp->SetTransformData(spNewData);
        pkSeqInterp->m_usLastTransIdx = 0;
        pkSeqInterp->m_usLastRotIdx = 0;
        pkSeqInterp->m_usLastScaleIdx = 0;
    }

    return pkSeqInterp;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D60B0 XB1.2.1 0x8267D970 PC1.2 0x00972770 PC1.1 0x007761A0 PC1.0 0x00776430 XB1.0 ?.
bool NiTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kTransformValue;
            
        if (m_kTransformValue.IsTransformInvalid())
            return false;
        return true;
    }

    NiTransformData* data;
    if (m_spData)
    {
        data = m_spData;
        UInt32 uiNumKeys;
        NiAnimationKey::KeyType eTransType;
        UInt8 ucSize;
        NiPosKey* pkScaleKeys = data->GetPosAnim(uiNumKeys, eTransType, ucSize);
        if (uiNumKeys > 0)
        {
            UInt32 uiTempLast = m_usLastTransIdx;
            m_kTransformValue.SetTranslate(NiPosKey::GenInterp(fTime,
                pkScaleKeys, eTransType, uiNumKeys, uiTempLast, ucSize));
            m_usLastTransIdx = static_cast<UInt16>(uiTempLast);
        }
    }

    if (m_spData)
    {
        data = m_spData;
        NiAnimationKey::KeyType eRotType;
        UInt8 ucSize;
        UInt32 uiNumKeys;
        NiRotKey* pkScaleKeys = data->GetRotAnim(uiNumKeys, eRotType, ucSize);
        if (uiNumKeys > 0)
        {
            UInt32 uiTempLast = m_usLastRotIdx;
            m_kTransformValue.SetRotate(NiRotKey::GenInterp(fTime, pkScaleKeys, eRotType, uiNumKeys, uiTempLast, ucSize));
            m_usLastRotIdx = static_cast<UInt16>(uiTempLast);
        }
    }

    if (m_spData)
    {
        data = m_spData;
        UInt32 uiNumKeys;
        NiAnimationKey::KeyType eScaleType;
        UInt8 ucSize;
        NiFloatKey* pkScaleKeys = data->GetScaleAnim(uiNumKeys, eScaleType, ucSize);
        if (uiNumKeys > 0)
        {
            UInt32 uiTempLast = m_usLastScaleIdx;
            m_kTransformValue.SetScale(NiFloatKey::GenInterp(fTime, pkScaleKeys, eScaleType, uiNumKeys, uiTempLast, ucSize));
            m_usLastScaleIdx = static_cast<UInt16>(uiTempLast);
        }
    }

    kValue = m_kTransformValue;
    if (m_kTransformValue.IsTransformInvalid())
        return false;
    m_fLastTime = fTime;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6230 XB1.2.1 0x8267D1E0 PC1.2 0x009728F0 PC1.1 0x00776370 PC1.0 0x00776600 XB1.0 ?.
bool NiTransformInterpolator::GetChannelPosed(UInt16 usChannel) const
{
    switch(usChannel)
    {
        case POSITION:
            if (m_spData && GetKeyCount(usChannel) > 0)
                return false;
            else 
                return m_kTransformValue.IsTranslateValid();
        case ROTATION:
            if (m_spData && GetKeyCount(usChannel) > 0)
                return false;
            else 
                return m_kTransformValue.IsRotateValid();
        case SCALE:
            if (m_spData && GetKeyCount(usChannel) > 0)
                return false;
            else 
                return m_kTransformValue.IsScaleValid();
        default:
            return false;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D62D0 XB1.2.1 0x8267DB40 PC1.2 0x00972990 PC1.1 0x00776410 PC1.0 0x007766A0 XB1.0 ?.
void NiTransformInterpolator::Collapse()
{
    if (!m_spData)
        return;

    NiQuatTransform kCollapsedTransform;

    unsigned int uiNumKeys;
    UInt32 eType;
    unsigned char ucSize;

    NiTransformData* pkData = m_spData;
    UInt8* pkPosKeys = (UInt8*)pkData->m_pkPosKeys;
    eType = pkData->m_ePosType;
    uiNumKeys = pkData->GetNumPosKeys();
    if (uiNumKeys == 0)
    {
        m_spData->ReplacePosAnim(0, 0, NiAnimationKey::NOINTERP);
        if (m_kTransformValue.IsTranslateValid())
        {
            kCollapsedTransform.SetTranslate(
                m_kTransformValue.GetTranslate());
        }
    }
    else
    {
        NiPoint3 kValue = *reinterpret_cast<NiPoint3*>(pkPosKeys + 4);
        bool bCollapse = false;
        if (uiNumKeys == 1)
        {
            bCollapse = true;
        }
        else if (eType == NiAnimationKey::LINKEY ||
            eType == NiAnimationKey::STEPKEY)
        {
            bCollapse = true;
            for (unsigned int ui = 1; bCollapse && ui < pkData->GetNumPosKeys(); ui++)
            {
                if (*reinterpret_cast<NiPoint3*>(pkPosKeys + ui * pkData->m_ucPosSize + 4) != kValue)
                    bCollapse = false;
            }
        }
        if (bCollapse)
        {
            pkData->ReplacePosAnim(0, 0, NiAnimationKey::NOINTERP);
            kCollapsedTransform.SetTranslate(kValue);
        }
        else if (m_kTransformValue.IsTranslateValid())
        {
            kCollapsedTransform.SetTranslate(
                m_kTransformValue.GetTranslate());
        }
    }

    pkData = m_spData;
    eType = pkData->m_eRotType;
    UInt8* pkRotKeys = (UInt8*)pkData->m_pkRotKeys;
    uiNumKeys = pkData->GetNumRotKeys();
    if (uiNumKeys == 0)
    {
        m_spData->ReplaceRotAnim(0, 0, NiAnimationKey::NOINTERP);
        if (m_kTransformValue.IsRotateValid())
        {
            kCollapsedTransform.SetRotate(m_kTransformValue.GetRotate());
        }
    }
    else
    {
        NiQuaternion kValue = *reinterpret_cast<NiQuaternion*>(pkRotKeys + 4);
        bool bCollapse = false;
        if (uiNumKeys == 1 && eType != NiAnimationKey::EULERKEY)
        {
            bCollapse = true;
        }
        else if (eType == NiAnimationKey::LINKEY ||
            eType == NiAnimationKey::STEPKEY)
        {
            bCollapse = true;
            for (unsigned int ui = 1; bCollapse && ui < uiNumKeys; ui++)
            {
                NiQuaternion* next = reinterpret_cast<NiQuaternion*>(pkRotKeys + ui * pkData->m_ucRotSize + 4);
                if (*next != kValue)
                    bCollapse = false;
            }
        }
        if (bCollapse)
        {
            m_spData->ReplaceRotAnim(0, 0, NiAnimationKey::NOINTERP);
            kCollapsedTransform.SetRotate(kValue);
        }
        else if (m_kTransformValue.IsRotateValid())
        {
            kCollapsedTransform.SetRotate(m_kTransformValue.GetRotate());
        }
    }

    pkData = m_spData;
    eType = pkData->m_eScaleType;
    UInt8* pkScaleKeys = (UInt8*)pkData->m_pkScaleKeys;
    uiNumKeys = pkData->GetNumScaleKeys();
    if (uiNumKeys == 0)
    {
        m_spData->ReplaceScaleAnim(0, 0, NiAnimationKey::NOINTERP);
        if (m_kTransformValue.IsScaleValid())
        {
            kCollapsedTransform.SetScale(m_kTransformValue.GetScale());
        }
    }
    else
    {
        float fValue = *reinterpret_cast<float*>(pkScaleKeys + 4);
        bool bCollapse = false;
        if (uiNumKeys == 1)
        {
            bCollapse = true;
        }
        else if (eType == NiAnimationKey::LINKEY ||
            eType == NiAnimationKey::STEPKEY)
        {
            bCollapse = true;
            for (unsigned int ui = 1; bCollapse && ui < uiNumKeys; ui++)
            {
                if (*reinterpret_cast<float*>(pkScaleKeys + ui * pkData->m_ucScaleSize + 4) != fValue)
                    bCollapse = false;
            }
        }
        if (bCollapse)
        {
            m_spData->ReplaceScaleAnim(0, 0, NiAnimationKey::NOINTERP);
            kCollapsedTransform.SetScale(fValue);
        }
        else if (m_kTransformValue.IsScaleValid())
        {
            kCollapsedTransform.SetScale(m_kTransformValue.GetScale());
        }
    }

    if (m_spData->GetNumPosKeys() == 0 && m_spData->GetNumRotKeys() == 0 &&
        m_spData->GetNumScaleKeys() == 0)
    {
        m_spData = NULL;
    }
    m_kTransformValue = kCollapsedTransform;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D68F0 XB1.2.1 0x8267E0D0 PC1.2 0x00972FB0 PC1.1 0x00776A40 PC1.0 0x00776CD0 XB1.0 ?.
NiObject* NiTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiTransformInterpolator* pkClone = new NiTransformInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D66E0 XB1.2.1 0x8267E038 PC1.2 0x00972DA0 PC1.1 0x00776830 PC1.0 0x00776AC0 XB1.0 ?.
NiObject* NiTransformInterpolator::CreateObject()
{
    return new NiTransformInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D67B0 XB1.2.1 0x8267D2E0 PC1.2 0x00972E70 PC1.1 0x00776890 PC1.0 0x00776B20 XB1.0 ?.
void NiTransformInterpolator::LoadBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::LoadBinary(kStream);

    m_kTransformValue.LoadBinary(kStream);

    m_spData = (NiTransformData*) kStream.ResolveLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6810 XB1.2.1 0x8267D338 PC1.2 0x00972ED0 PC1.1 0x007768F0 PC1.0 0x00776B80 XB1.0 ?.
bool NiTransformInterpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
    {
        return false;
    }

    if (m_spData)
        m_spData->RegisterStreamables(kStream);

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6840 XB1.2.1 0x8267D3A8 PC1.2 0x00972F00 PC1.1 0x00776920 PC1.0 0x00776BB0 XB1.0 ?.
void NiTransformInterpolator::SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::SaveBinary(kStream);

    m_kTransformValue.SaveBinary(kStream);
    kStream.SaveLinkID(m_spData);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D6870 XB1.2.1 0x8267D408 PC1.2 0x00972F30 PC1.1 0x00776950 PC1.0 0x00776BE0 XB1.0 ?.
bool NiTransformInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiKeyBasedInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiTransformInterpolator* pkDest = (NiTransformInterpolator*) pkObject;

    if (m_kTransformValue != pkDest->m_kTransformValue)
    {
        return false;
    }

    if ((m_spData && !pkDest->m_spData) ||
        (!m_spData && pkDest->m_spData) ||
        (m_spData && !m_spData->IsEqual(pkDest->m_spData)))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D69D0 XB1.2.1 0x8267E128 PC1.2 0x00973090 PC1.1 0x00776AB0 PC1.0 0x00776D40 XB1.0 ?.
void NiTransformInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiKeyBasedInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTransformInterpolator::ms_RTTI
        .GetName()));

    m_kTransformValue.GetViewerStrings(pkStrings);
    
    if (m_spData)
        m_spData->GetViewerStrings(pkStrings);
}

// FUNCTION PC1.2.1 0x006D5BB0 XB1.2.1 0x8267D5C8 PC1.2 0x00972270 PC1.1 0x007769D0 PC1.0 0x00776C60 XB1.0 ?.
// FUNCTION PC1.2.1 0x006D68D0 XB1.2.1 0x8267E080 PC1.2 0x00972F90 PC1.1 0x007769B0 PC1.0 0x00776C40 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiTransformInterpolator::LinkObject(NiStream& kStream)
{
    NiKeyBasedInterpolator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiTransformInterpolator::IsTransformValueSupported() const
{
    return true;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiQuaternionInterpolator.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiEulerRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuaternionInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A04DA0 XB1.2.1 ? PC1.2 0x00A11E20 PC1.1 0x009E0A20 PC1.0 0x009CF3F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DC68 XB1.2.1 0x82A86CEC PC1.2 0x00BA8A50 PC1.1 0x00B647B8 PC1.0 0x00B4AB40 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiQuaternionInterpolator, NiKeyBasedInterpolator);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiQuaternionInterpolator::NiQuaternionInterpolator(NiRotData* data)
    : m_kQuaternionValue(INVALID_QUATERNION),
      m_spQuaternionData(data), m_uiLastIdx(0) {}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiQuaternionInterpolator::NiQuaternionInterpolator(NiQuaternion poseValue)
    : m_kQuaternionValue(poseValue), m_spQuaternionData(0), m_uiLastIdx(0) {}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 F0x00779DA0 PC1.0 0x00779F80 XB1.0 ?.
NiQuaternionInterpolator::~NiQuaternionInterpolator()
{
    m_spQuaternionData = 0;
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x006D9AF0 XB1.2.1 ? PC1.2 F0x00976110 PC1.1 F0x00779D80 PC1.0 0x00779F60 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiQuaternionInterpolator::IsQuaternionValueSupported() const
{
    return true;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006D9480 XB1.2.1 ? PC1.2 F0x00975AB0 PC1.1 F0x007796A0 PC1.0 F0x00779940 XB1.0 ?.
UInt32 NiQuaternionInterpolator::GetKeyCount(UInt16 usChannel) const
{
    NiRotData* pkData = m_spQuaternionData;
    if (!pkData)
        return 0;
    return pkData->GetNumKeys();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiRotData*pkData=m_spQuaternionData;; m_spQuaternionData -> pkData; m_spQuaternionData -> pkData).
// FUNCTION PC1.2.1 F0x006E3910 XB1.2.1 ? PC1.2 F0x0097F8E0 PC1.1 F0x007796B0 PC1.0 F0x00779950 XB1.0 ?.
NiAnimationKey::KeyType NiQuaternionInterpolator::GetKeyType(UInt16 usChannel) const
{
    NiRotData* pkData = m_spQuaternionData;
    if (!pkData)
        return NiAnimationKey::NOINTERP;
    unsigned int uiNumKeys;
    NiRotKey::KeyType eType;
    unsigned char ucSize;
    pkData->GetAnim(uiNumKeys, eType, ucSize);
    return eType;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D93E0 XB1.2.1 ? PC1.2 0x009759C0 PC1.1 0x00779680 PC1.0 0x00779920 XB1.0 ?.
NiAnimationKey::KeyContent NiQuaternionInterpolator::GetKeyContent(UInt16 usChannel) const
{
    return NiAnimationKey::ROTKEY;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006D9490 XB1.2.1 ? PC1.2 F0x0097F8F0 PC1.1 F0x007796C0 PC1.0 F0x00779960 XB1.0 ?.
NiAnimationKey* NiQuaternionInterpolator::GetKeyArray(UInt16 usChannel) const
{
    NiRotData* pkData = m_spQuaternionData;
    if (!pkData)
        return 0;
    unsigned int uiNumKeys;
    NiRotKey::KeyType eType;
    unsigned char ucSize;
    return pkData->GetAnim(uiNumKeys, eType, ucSize);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiRotData*pkData=m_spQuaternionData;; m_spQuaternionData -> pkData; 0x00 -> 0; m_spQuaternionData -> pkData).
// FUNCTION PC1.2.1 F0x006E3920 XB1.2.1 ? PC1.2 F0x0097F900 PC1.1 F0x007796D0 PC1.0 F0x00779970 XB1.0 ?.
UInt8 NiQuaternionInterpolator::GetKeyStride(UInt16 usChannel) const
{
    NiRotData* pkData = m_spQuaternionData;
    if (!pkData)
        return 0;
    unsigned int uiNumKeys;
    NiRotKey::KeyType eType;
    unsigned char ucSize;
    pkData->GetAnim(uiNumKeys, eType, ucSize);
    return ucSize;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 F0x006E3D80 XB1.2.1 ? PC1.2 F0x0097FD60 PC1.1 F0x00779C60 PC1.0 0x00779E70 XB1.0 ?.
void NiQuaternionInterpolator::LoadBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::LoadBinary(kStream);
    m_kQuaternionValue.LoadBinary(kStream);
    m_spQuaternionData = static_cast<NiRotData*>(kStream.ResolveLinkID());
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}).
// FUNCTION PC1.2.1 0x006D9A30 XB1.2.1 ? PC1.2 0x00976050 PC1.1 F0x00779CC0 PC1.0 F0x00783F70 XB1.0 ?.
bool NiQuaternionInterpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream)) return false;
    if (m_spQuaternionData)
        m_spQuaternionData->RegisterStreamables(kStream);
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9A90 XB1.2.1 0x826810F0 PC1.2 0x009760B0 PC1.1 0x00779D20 PC1.0 0x00779F00 XB1.0 ?.
bool NiQuaternionInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiKeyBasedInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiQuaternionInterpolator* pkDest = (NiQuaternionInterpolator*) pkObject;

    if (m_kQuaternionValue != pkDest->m_kQuaternionValue)
    {
        return false;
    }
        
    if ((m_spQuaternionData && !pkDest->m_spQuaternionData) ||
        (!m_spQuaternionData && pkDest->m_spQuaternionData) ||
        (m_spQuaternionData && !m_spQuaternionData->IsEqual(
            pkDest->m_spQuaternionData)))
    {
        return false;
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D94A0 XB1.2.1 0x82681278 PC1.2 0x00975AC0 PC1.1 0x007796F0 PC1.0 0x00779990 XB1.0 ?.
void NiQuaternionInterpolator::GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const
{
    unsigned int uiNumKeys;
    NiRotKey::KeyType eType;
    unsigned char ucSize;
    NiAnimationKey* pkKeys = GetKeys(uiNumKeys, eType, ucSize);
    if (uiNumKeys > 0)
    {
        if (eType == NiRotKey::EULERKEY)
        {
            NiEulerRotKey* euler = reinterpret_cast<NiEulerRotKey*>(pkKeys);
            float fTempBeginKeyTime = NI_INFINITY;
            float fTempEndKeyTime = -NI_INFINITY;
            for (UInt8 axis = 0; axis < 3; ++axis)
            {
                float fTime;
                UInt32 axisCount = euler->GetNumKeys(axis);
                UInt8 axisStride = euler->GetKeySize(axis);
                NiAnimationKey* axisKeys =
                    static_cast<NiAnimationKey*>(euler->GetKeys(axis));
                fTime = axisKeys->GetTime();
                if (fTime < fTempBeginKeyTime)
                    fTempBeginKeyTime = fTime;
                fTime = axisKeys->GetKeyAt(
                    axisCount - 1, axisStride)->GetTime();
                if (fTime > fTempEndKeyTime)
                    fTempEndKeyTime = fTime;
            }
            fBeginKeyTime = fTempBeginKeyTime;
            fEndKeyTime = fTempEndKeyTime;
        }
        else
        {
            fBeginKeyTime = pkKeys->GetTime();
            fEndKeyTime = pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetTime();
        }
    }
    else
    {
        fBeginKeyTime = 0.0f;
        fEndKeyTime = 0.0f;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D95A0 XB1.2.1 0x82680E10 PC1.2 0x00975BC0 PC1.1 0x007797D0 PC1.0 0x00779A70 XB1.0 ?.
bool NiQuaternionInterpolator::GetChannelPosed(unsigned short usChannel) const
{
    if (m_spQuaternionData)
        return false;
    if (m_kQuaternionValue == INVALID_QUATERNION)
        return false;
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRotKey* NiQuaternionInterpolator::GetKeys(unsigned int& ruiNumKeys, NiRotKey::KeyType& reType,
    unsigned char& rucSize) const
{
    if (m_spQuaternionData)
        return m_spQuaternionData->GetAnim(ruiNumKeys, reType, rucSize);
    ruiNumKeys = 0;
    reType = NiAnimationKey::NOINTERP;
    rucSize = 0;
    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D95C0 XB1.2.1 0x82680E88 PC1.2 0x00975BE0 PC1.1 0x00779800 PC1.0 0x00779AA0 XB1.0 ?.
void NiQuaternionInterpolator::Collapse()
{
    if (m_spQuaternionData)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiRotKey* pkKeys = m_spQuaternionData->GetAnim(uiNumKeys, eType,
            ucSize);
        if (uiNumKeys == 0)
        {
            m_spQuaternionData = NULL;
            m_kQuaternionValue = INVALID_QUATERNION;
        }
        else
        {
            NiQuaternion kValue = pkKeys->GetKeyAt(0, ucSize)
                ->GetQuaternion();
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
                    if (pkKeys->GetKeyAt(ui, ucSize)->GetQuaternion() !=
                        kValue)
                    {
                        bCollapse = false;
                    }
                }
            }

            if (bCollapse)
            {
                m_spQuaternionData = NULL;
                m_kQuaternionValue = kValue;
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiQuaternionInterpolator::SetPoseValue(NiQuaternion poseValue)
{
    m_spQuaternionData = 0;
    m_kQuaternionValue = poseValue;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiRotDataPtr -> NiPointer<NiRotData>).
// FUNCTION PC1.2.1 0x006D9740 XB1.2.1 0x82681378 PC1.2 0x00975D60 PC1.1 0x00779960 PC1.0 0x00779C00 XB1.0 ?.
NiInterpolator* NiQuaternionInterpolator::GetSequenceInterpolator(float fStartTime, float fEndTime)
{
    NiQuaternionInterpolator* pkSeqInterp = (NiQuaternionInterpolator*)
        NiKeyBasedInterpolator::GetSequenceInterpolator(fStartTime, fEndTime);
    if (m_spQuaternionData)
    {
        NiPointer<NiRotData> spNewQuaternionData = m_spQuaternionData
            ->GetSequenceData(fStartTime, fEndTime);
        pkSeqInterp->SetQuaternionData(spNewQuaternionData);
        pkSeqInterp->m_uiLastIdx = 0;
    }

    return pkSeqInterp;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9800 XB1.2.1 0x82681450 PC1.2 0x00975E20 PC1.1 0x00779A40 PC1.0 0x00779CE0 XB1.0 ?.
bool NiQuaternionInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kQuaternionValue;
        if (m_kQuaternionValue == INVALID_QUATERNION)
            return false;
        return true;
    }

    unsigned int uiNumKeys;
    NiRotKey::KeyType eType;
    unsigned char ucSize;
    NiRotKey* pkKeys = GetKeys(uiNumKeys, eType,ucSize);
    if (uiNumKeys > 0)
    {
        m_kQuaternionValue = NiRotKey::GenInterp(fTime, pkKeys, eType,
            uiNumKeys, m_uiLastIdx, ucSize);
    }
    
    if (m_kQuaternionValue == INVALID_QUATERNION)
    {
        return false;
    }

    kValue = m_kQuaternionValue;
    m_fLastTime = fTime;

    return true;

}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D98F0 XB1.2.1 ? PC1.2 0x00975F10 PC1.1 0x00779B30 PC1.0 0x00783E40 XB1.0 ?.
void NiQuaternionInterpolator::CopyMembers(NiQuaternionInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_kQuaternionValue = m_kQuaternionValue;
    pkDest->m_spQuaternionData = m_spQuaternionData;
    pkDest->m_uiLastIdx = m_uiLastIdx;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9B10 XB1.2.1 0x826816B8 PC1.2 0x00976130 PC1.1 0x00779E10 PC1.0 0x00779FF0 XB1.0 ?.
NiObject* NiQuaternionInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiQuaternionInterpolator* pkClone = new NiQuaternionInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9980 XB1.2.1 0x82681618 PC1.2 0x00975FA0 PC1.1 0x00779BC0 PC1.0 0x00779DD0 XB1.0 ?.
NiObject* NiQuaternionInterpolator::CreateObject()
{
    return new NiQuaternionInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9A60 XB1.2.1 0x82681090 PC1.2 0x00976080 PC1.1 0x00779CF0 PC1.0 0x00779ED0 XB1.0 ?.
void NiQuaternionInterpolator::SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::SaveBinary(kStream);

    m_kQuaternionValue.SaveBinary(kStream);
    kStream.SaveLinkID(m_spQuaternionData);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D9BC0 XB1.2.1 0x82681790 PC1.2 0x009761E0 PC1.1 0x00779EC0 PC1.0 0x0077A0A0 XB1.0 ?.
void NiQuaternionInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiKeyBasedInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiQuaternionInterpolator::ms_RTTI
        .GetName()));

    pkStrings->Add(m_kQuaternionValue.GetViewerString("m_kQuaternionValue"));
    pkStrings->Add(NiGetViewerString("m_spQuaternionData",
        m_spQuaternionData));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9710 XB1.2.1 0x82681020 PC1.2 0x00975D30 PC1.1 0x00779950 PC1.0 0x00779BF0 XB1.0 ?.
void NiQuaternionInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (m_spQuaternionData)
    {
        m_spQuaternionData->GuaranteeKeysAtStartAndEnd(fStartTime, 
            fEndTime);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiQuaternionInterpolator::LinkObject(NiStream& kStream)
{
    NiKeyBasedInterpolator::LinkObject(kStream);
}

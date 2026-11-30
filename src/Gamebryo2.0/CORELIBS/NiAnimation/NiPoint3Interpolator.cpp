// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A050A0 XB1.2.1 ? PC1.2 0x00A12120 PC1.1 0x009E0D20 PC1.0 0x009CF6F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DCF0 XB1.2.1 0x82A86CFC PC1.2 0x00BA8AD8 PC1.1 0x00B6487C PC1.0 0x00B4AC04 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPoint3Interpolator, NiKeyBasedInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA160 XB1.2.1 0x82682138 PC1.2 0x009767D0 PC1.1 0x0077A4A0 PC1.0 0x0077A680 XB1.0 ?.
NiPoint3Interpolator::NiPoint3Interpolator(NiPosData* pkPoint3Data) :
    m_kPoint3Value(INVALID_POINT3), m_spPoint3Data(pkPoint3Data),
    m_uiLastIdx(0)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA240 XB1.2.1 0x82682268 PC1.2 0x009768B0 PC1.1 0x0077A500 PC1.0 0x0077A6E0 XB1.0 ?.
NiPoint3Interpolator::NiPoint3Interpolator(NiPoint3 kPoseValue) :
    m_kPoint3Value(kPoseValue), m_spPoint3Data(NULL),
    m_uiLastIdx(0)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA2D0 XB1.2.1 0x82681F38 PC1.2 0x00976940 PC1.1 0x0077A590 PC1.0 0x0077A770 XB1.0 ?.
bool NiPoint3Interpolator::GetChannelPosed(UInt16 usChannel) const
{
    if (m_spPoint3Data)
        return false;
    if (m_kPoint3Value == INVALID_POINT3)
        return false;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA320 XB1.2.1 0x826822D8 PC1.2 0x00976990 PC1.1 0x0077A5E0 PC1.0 0x0077A7C0 XB1.0 ?.
void NiPoint3Interpolator::Collapse()
{
    if (m_spPoint3Data)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiPosKey* pkKeys = m_spPoint3Data->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys == 0)
        {
            m_spPoint3Data = NULL;
            m_kPoint3Value = INVALID_POINT3;
        }
        else
        {
            NiPoint3 kValue = pkKeys->GetKeyAt(0, ucSize)->GetPos();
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
                    if (pkKeys->GetKeyAt(ui, ucSize)->GetPos() != kValue)
                    {
                        bCollapse = false;
                    }
                }
            }

            if (bCollapse)
            {
                m_spPoint3Data = NULL;
                m_kPoint3Value = kValue;
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey* NiPoint3Interpolator::GetKeys(unsigned int& ruiNumKeys, NiPosKey::KeyType& reType,
    unsigned char& rucSize) const
{
    if (m_spPoint3Data)
        return m_spPoint3Data->GetAnim(ruiNumKeys, reType, rucSize);
    ruiNumKeys = 0;
    reType = NiAnimationKey::NOINTERP;
    rucSize = 0;
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA440 XB1.2.1 0x82681FA0 PC1.2 0x00976AB0 PC1.1 0x0077A700 PC1.0 0x0077A8E0 XB1.0 ?.
void NiPoint3Interpolator::SetPoseValue(NiPoint3 kPoseValue)
{
    m_spPoint3Data = NULL;
    m_kPoint3Value = kPoseValue;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA6B0 XB1.2.1 ? PC1.2 0x00976D20 PC1.1 0x0077A970 PC1.0 0x0077AB50 XB1.0 ?.
void NiPoint3Interpolator::CopyMembers(NiPoint3Interpolator* pkDest, NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_kPoint3Value = m_kPoint3Value;
    pkDest->m_spPoint3Data = m_spPoint3Data;
    pkDest->m_uiLastIdx = m_uiLastIdx;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA490 XB1.2.1 0x82681FF8 PC1.2 0x00976B00 PC1.1 0x0077A750 PC1.0 0x0077A930 XB1.0 ?.
void NiPoint3Interpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (m_spPoint3Data)
    {
        m_spPoint3Data->GuaranteeKeysAtStartAndEnd(fStartTime, 
            fEndTime);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiPosDataPtr -> NiPointer<NiPosData>).
// FUNCTION PC1.2.1 0x006DA4C0 XB1.2.1 0x82682430 PC1.2 0x00976B30 PC1.1 0x0077A760 PC1.0 0x0077A940 XB1.0 ?.
NiInterpolator* NiPoint3Interpolator::GetSequenceInterpolator(float fStartTime, float fEndTime)
{
    NiPoint3Interpolator* pkSeqInterp = (NiPoint3Interpolator*)
        NiKeyBasedInterpolator::GetSequenceInterpolator(fStartTime, fEndTime);
    if (m_spPoint3Data)
    {
        NiPointer<NiPosData> spNewPoint3Data = m_spPoint3Data->GetSequenceData(
            fStartTime, fEndTime);
        pkSeqInterp->SetPoint3Data(spNewPoint3Data);
        pkSeqInterp->m_uiLastIdx = 0;
    }

    return pkSeqInterp;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DA580 XB1.2.1 0x82682508 PC1.2 0x00976BF0 PC1.1 0x0077A840 PC1.0 0x0077AA20 XB1.0 ?.
bool NiPoint3Interpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kPoint3Value;
        if (m_kPoint3Value == INVALID_POINT3)
            return false;
        return true;
    }

    if (m_spPoint3Data)
    {
        unsigned int uiNumKeys;
        NiPosKey::KeyType eType;
        unsigned char ucSize;
        NiPosKey* pkKeys = m_spPoint3Data->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys > 0)
        {
            m_kPoint3Value = NiPosKey::GenInterp(fTime, pkKeys,
                static_cast<NiAnimationKey::KeyType>(eType), uiNumKeys, m_uiLastIdx, ucSize);
        }
    }

    if (m_kPoint3Value == INVALID_POINT3)
        return false;

    kValue = m_kPoint3Value;
    m_fLastTime = fTime;
    return true;
    
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA920 XB1.2.1 0x82682870 PC1.2 0x00976F90 PC1.1 0x0077AC40 PC1.0 0x0077AE20 XB1.0 ?.
NiObject* NiPoint3Interpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiPoint3Interpolator* pkClone = new NiPoint3Interpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA740 XB1.2.1 0x82682698 PC1.2 0x00976DB0 PC1.1 0x0077AA00 PC1.0 0x0077ABE0 XB1.0 ?.
NiObject* NiPoint3Interpolator::CreateObject()
{
    return new NiPoint3Interpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA7E0 XB1.2.1 0x82682010 PC1.2 0x00976E50 PC1.1 0x0077AA90 PC1.0 0x0077AC70 XB1.0 ?.
void NiPoint3Interpolator::LoadBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::LoadBinary(kStream);

    m_kPoint3Value.LoadBinary(kStream);
    m_spPoint3Data = (NiPosData*) kStream.ResolveLinkID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA870 XB1.2.1 0x826820D8 PC1.2 0x00976EE0 PC1.1 0x0077AB20 PC1.0 0x0077AD00 XB1.0 ?.
void NiPoint3Interpolator::SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::SaveBinary(kStream);

    m_kPoint3Value.SaveBinary(kStream);
    kStream.SaveLinkID(m_spPoint3Data);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA8A0 XB1.2.1 0x82682730 PC1.2 0x00976F10 PC1.1 0x0077AB50 PC1.0 0x0077AD30 XB1.0 ?.
bool NiPoint3Interpolator::IsEqual(NiObject* pkObject)
{
    if (!NiKeyBasedInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiPoint3Interpolator* pkDest = (NiPoint3Interpolator*) pkObject;

    if (m_kPoint3Value != pkDest->m_kPoint3Value)
        return false;
    
    if ((m_spPoint3Data && !pkDest->m_spPoint3Data) ||
        (!m_spPoint3Data && pkDest->m_spPoint3Data) ||
        (m_spPoint3Data && !m_spPoint3Data->IsEqual(pkDest->m_spPoint3Data)))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006DA9D0 XB1.2.1 0x82682930 PC1.2 0x00977040 PC1.1 0x0077ACE0 PC1.0 0x0077AEC0 XB1.0 ?.
void NiPoint3Interpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiKeyBasedInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPoint3Interpolator::ms_RTTI.GetName()));

    pkStrings->Add(m_kPoint3Value.GetViewerString("m_kPoint3Value"));
    pkStrings->Add(NiGetViewerString("m_spPoint3Data", m_spPoint3Data));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA150 XB1.2.1 ? PC1.2 0x00976770 PC1.1 F0x004039F0 PC1.0 F0x00758EC0 XB1.0 ?.
NiAnimationKey::KeyContent NiPoint3Interpolator::GetKeyContent(UInt16 usChannel) const
{
    return NiAnimationKey::POSKEY;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA280 XB1.2.1 0x82681ED8 PC1.2 0x009768F0 PC1.1 0x0077A540 PC1.0 0x0077A720 XB1.0 ?.
UInt32 NiPoint3Interpolator::GetKeyCount(UInt16 usChannel) const
{
    if (!m_spPoint3Data)
        return 0;
    else
        return m_spPoint3Data->GetNumKeys();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA290 XB1.2.1 0x82681EF0 PC1.2 0x00976900 PC1.1 0x0077A550 PC1.0 0x0077A730 XB1.0 ?.
NiAnimationKey::KeyType NiPoint3Interpolator::GetKeyType(UInt16 usChannel) const
{
    if (!m_spPoint3Data)
        return NiAnimationKey::NOINTERP;

    unsigned int uiNumKeys;
    NiPosKey::KeyType eType;
    unsigned char ucSize;
    m_spPoint3Data->GetAnim(uiNumKeys, eType, ucSize);
    return eType; 
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA2A0 XB1.2.1 0x82681F08 PC1.2 0x00976910 PC1.1 0x0077A560 PC1.0 0x0077A740 XB1.0 ?.
NiAnimationKey* NiPoint3Interpolator::GetKeyArray(UInt16 usChannel) const
{
    if (!m_spPoint3Data)
        return NULL;

    unsigned int uiNumKeys;
    NiPosKey::KeyType eType;
    unsigned char ucSize;
    NiPosKey * pkKeys = m_spPoint3Data->GetAnim(uiNumKeys, eType, 
        ucSize);
    return pkKeys; 
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA2B0 XB1.2.1 0x82681F20 PC1.2 0x00976920 PC1.1 0x0077A570 PC1.0 0x0077A750 XB1.0 ?.
UInt8 NiPoint3Interpolator::GetKeyStride(UInt16 usChannel) const
{
    if (!m_spPoint3Data)
        return 0x00;

    unsigned int uiNumKeys;
    NiPosKey::KeyType eType;
    unsigned char ucSize;
    m_spPoint3Data->GetAnim(uiNumKeys, eType, ucSize);
    return ucSize; 
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DA840 XB1.2.1 0x82682068 PC1.2 0x00976EB0 PC1.1 0x0077AAF0 PC1.0 0x0077ACD0 XB1.0 ?.
bool NiPoint3Interpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
    {
        return false;
    }

    if (m_spPoint3Data)
        m_spPoint3Data->RegisterStreamables(kStream);

    return true;
}

// FUNCTION PC1.2.1 0x006DA1C0 XB1.2.1 0x826821E8 PC1.2 0x00976830 PC1.1 0x0077ABD0 PC1.0 0x0077ADB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006DA900 XB1.2.1 0x82682820 PC1.2 0x00976F70 PC1.1 0x0077ABB0 PC1.0 0x0077AD90 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiPoint3Interpolator::LinkObject(NiStream& kStream)
{
    NiKeyBasedInterpolator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiPoint3Interpolator::IsPoint3ValueSupported() const
{
    return true;
}

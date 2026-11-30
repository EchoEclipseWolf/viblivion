// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A03780 XB1.2.1 ? PC1.2 0x00A10080 PC1.1 0x009DDF80 PC1.0 0x009CC930 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CFBC XB1.2.1 0x82A86514 PC1.2 0x00BA7BC4 PC1.1 0x00B63568 PC1.0 0x00B498E8 XB1.0 ? NiFloatInterpolator::ms_RTTI. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiFloatInterpolator, NiKeyBasedInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2990 XB1.2.1 0x82677AB0 PC1.2 0x0096D640 PC1.1 0x0075ED00 PC1.0 0x0075EDF0 XB1.0 ?.
NiFloatInterpolator::NiFloatInterpolator(NiFloatData* pkFloatData) :
    m_fFloatValue(INVALID_FLOAT), m_spFloatData(pkFloatData), m_uiLastIdx(0)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D29E0 XB1.2.1 0x82677BC8 PC1.2 0x0096D710 PC1.1 0x0075ED50 PC1.0 0x0075EE40 XB1.0 ?.
NiFloatInterpolator::NiFloatInterpolator(float fPoseValue) :
    m_fFloatValue(fPoseValue), m_spFloatData(NULL), m_uiLastIdx(0)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2A50 XB1.2.1 0x82677C80 PC1.2 0x0096D750 PC1.1 0x0075EDA0 PC1.0 0x0075EEC0 XB1.0 ?.
bool NiFloatInterpolator::GetChannelPosed(unsigned short usChannel) const
{
    if (m_spFloatData)
        return false;
    if (m_fFloatValue == INVALID_FLOAT)
        return false;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2A80 XB1.2.1 0x82677CB8 PC1.2 0x0096D780 PC1.1 0x0075EDD0 PC1.0 0x0075EEF0 XB1.0 ?.
void NiFloatInterpolator::Collapse()
{
    if (m_spFloatData)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiFloatKey* pkKeys = m_spFloatData->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys == 0)
        {
            m_spFloatData = NULL;
            m_fFloatValue = INVALID_FLOAT;
        }
        else
        {
            float fValue = pkKeys->GetKeyAt(0, ucSize)->GetValue();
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
                    if (pkKeys->GetKeyAt(ui, ucSize)->GetValue() != fValue)
                    {
                        bCollapse = false;
                    }
                }
            }

            if (bCollapse)
            {
                m_spFloatData = NULL;
                m_fFloatValue = fValue;
            }
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2B70 XB1.2.1 0x82677DA8 PC1.2 0x0096D870 PC1.1 0x0075EEB0 PC1.0 0x0075EFD0 XB1.0 ?.
void NiFloatInterpolator::SetPoseValue(float fPoseValue)
{
    m_spFloatData = NULL;
    m_fFloatValue = fPoseValue;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2BB0 XB1.2.1 0x82677DF0 PC1.2 0x0096D8B0 PC1.1 0x0075EF00 PC1.0 0x0075F020 XB1.0 ?.
void NiFloatInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (m_spFloatData)
    {
        m_spFloatData->GuaranteeKeysAtStartAndEnd(fStartTime, 
            fEndTime);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiFloatDataPtr -> NiPointer<NiFloatData>).
// FUNCTION PC1.2.1 0x006D2BE0 XB1.2.1 0x82677FB0 PC1.2 0x0096D8E0 PC1.1 0x0075EF10 PC1.0 0x0075F030 XB1.0 ?.
NiInterpolator* NiFloatInterpolator::GetSequenceInterpolator(float fStartTime, float fEndTime)
{
    NiFloatInterpolator* pkSeqInterp = (NiFloatInterpolator*)
        NiKeyBasedInterpolator::GetSequenceInterpolator(fStartTime, fEndTime);
    if (m_spFloatData)
    {
        NiPointer<NiFloatData> spNewFloatData = m_spFloatData->GetSequenceData(
            fStartTime, fEndTime);
        pkSeqInterp->SetFloatData(spNewFloatData);
        pkSeqInterp->m_uiLastIdx = 0;
    }

    return pkSeqInterp;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2CA0 XB1.2.1 0x82678088 PC1.2 0x0096D9A0 PC1.1 0x0075EFF0 PC1.0 0x0075F110 XB1.0 ?.
bool NiFloatInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue)
{
    if (!TimeHasChanged(fTime))
    {
         fValue = m_fFloatValue;
         if (m_fFloatValue == INVALID_FLOAT)
            return false;
         return true;
    }

    unsigned int uiNumKeys;
    NiFloatKey::KeyType eType;
    unsigned char ucSize;
    NiFloatKey* pkKeys = GetKeys(uiNumKeys, eType, ucSize);
    if (uiNumKeys > 0)
    {
        m_fFloatValue = NiFloatKey::GenInterp(fTime, pkKeys, eType,
            uiNumKeys, m_uiLastIdx, ucSize);
    }
    
    if (m_fFloatValue == INVALID_FLOAT)
    {
        return false;
    }

    fValue = m_fFloatValue;
    m_fLastTime = fTime;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiFloatInterpolator::IsFloatValueSupported() const
{
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
UInt16 NiFloatInterpolator::GetKeyChannelCount() const { return 1; }

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2EC0 XB1.2.1 0x82678250 PC1.2 0x0096DBE0 PC1.1 0x0075F2B0 PC1.0 0x0075F3A0 XB1.0 ?.
NiObject* NiFloatInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiFloatInterpolator* pkClone = new NiFloatInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2D50 XB1.2.1 ? PC1.2 0x0096DA50 PC1.1 0x0075F090 PC1.0 0x0075F1B0 XB1.0 ?.
void NiFloatInterpolator::CopyMembers(NiFloatInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_fFloatValue = m_fFloatValue;
    pkDest->m_spFloatData = m_spFloatData;
    pkDest->m_uiLastIdx = m_uiLastIdx;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2DD0 XB1.2.1 0x82677E08 PC1.2 0x0096DAD0 PC1.1 0x0075F110 PC1.0 0x0075F230 XB1.0 ?.
NiObject* NiFloatInterpolator::CreateObject()
{
    return new NiFloatInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2F60 XB1.2.1 0x82678160 PC1.2 0x0096DC80 PC1.1 0x0075F340 PC1.0 0x0075F430 XB1.0 ?.
void NiFloatInterpolator::LoadBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fFloatValue);
    m_spFloatData = (NiFloatData*) kStream.ResolveLinkID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2FE0 XB1.2.1 0x826781D8 PC1.2 0x0096DD00 PC1.1 0x0075F3C0 PC1.0 0x0075F4B0 XB1.0 ?.
void NiFloatInterpolator::SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fFloatValue);
    kStream.SaveLinkID(m_spFloatData);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2E60 XB1.2.1 0x82677EF8 PC1.2 0x0096DB60 PC1.1 0x0075F1C0 PC1.0 0x0075F2B0 XB1.0 ?.
bool NiFloatInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiKeyBasedInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiFloatInterpolator* pkDest = (NiFloatInterpolator*) pkObject;

    if (m_fFloatValue != pkDest->m_fFloatValue)
        return false;

    if ((m_spFloatData && !pkDest->m_spFloatData) ||
        (!m_spFloatData && pkDest->m_spFloatData) ||
        (m_spFloatData && !m_spFloatData->IsEqual(pkDest->m_spFloatData)))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D3030 XB1.2.1 0x826782E0 PC1.2 0x0096DD50 PC1.1 0x0075F400 PC1.0 0x0075F4F0 XB1.0 ?.
void NiFloatInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiKeyBasedInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiFloatInterpolator::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_fFloatValue", m_fFloatValue));
    pkStrings->Add(NiGetViewerString("m_spFloatData", m_spFloatData));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7FD0 XB1.2.1 0x82677C20 PC1.2 0x0096D740 PC1.1 0x00787D60 PC1.0 0x0075EE70 XB1.0 ?.
unsigned int NiFloatInterpolator::GetKeyCount(unsigned short usChannel ) const 
{
    if (!m_spFloatData)
        return 0;
    else
        return m_spFloatData->GetNumKeys();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2A10 XB1.2.1 0x82677C38 PC1.2 0x0096EFA0 PC1.1 0x00787D70 PC1.0 0x0075EE80 XB1.0 ?.
NiAnimationKey::KeyType NiFloatInterpolator::GetKeyType(UInt16 usChannel) const
{
    if (!m_spFloatData)
        return NiAnimationKey::NOINTERP;

    unsigned int uiNumKeys;
    NiFloatKey::KeyType eType;
    unsigned char ucSize;
    m_spFloatData->GetAnim(uiNumKeys, eType, ucSize);
    return eType; 
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (FLOATKEY -> POSKEY).
// FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
NiAnimationKey::KeyContent NiFloatInterpolator::GetKeyContent(UInt16 usChannel) const { return NiAnimationKey::POSKEY; }

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2A20 XB1.2.1 0x82677C50 PC1.2 0x0096EFB0 PC1.1 0x00787D80 PC1.0 0x0075EE90 XB1.0 ?.
NiAnimationKey* NiFloatInterpolator::GetKeyArray(UInt16 usChannel) const
{
    if (!m_spFloatData)
        return NULL;

    unsigned int uiNumKeys;
    NiFloatKey::KeyType eType;
    unsigned char ucSize;
    NiFloatKey * pkKeys = m_spFloatData->GetAnim(uiNumKeys, eType, 
        ucSize);
    return pkKeys; 
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2A30 XB1.2.1 0x82677C68 PC1.2 0x0096EFC0 PC1.1 0x0075ED80 PC1.0 0x0075EEA0 XB1.0 ?.
UInt8 NiFloatInterpolator::GetKeyStride(UInt16 usChannel) const
{
    if (!m_spFloatData)
        return 0;

    unsigned int uiNumKeys;
    NiFloatKey::KeyType eType;
    unsigned char ucSize;
    m_spFloatData->GetAnim(uiNumKeys, eType, ucSize);
    return ucSize; 
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E8400 XB1.2.1 ? PC1.2 F0x0096F400 PC1.1 0x0075F190 PC1.0 F0x007883E0 XB1.0 ?.
bool NiFloatInterpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
    {
        return false;
    }

    if (m_spFloatData)
        m_spFloatData->RegisterStreamables(kStream);

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiFloatInterpolator::LinkObject(NiStream& kStream)
{
    NiKeyBasedInterpolator::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D2940 XB1.2.1 ? PC1.2 0x00914FE0 PC1.1 0x00764C00 PC1.0 0x0075EDA0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E7B90 XB1.2.1 ? PC1.2 F0x0096D690 PC1.1 0x0075F240 PC1.0 0x0075F330 XB1.0 ?.
NiFloatInterpolator::~NiFloatInterpolator()
{
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x006E8490 XB1.2.1 ? PC1.2 F0x0096DBC0 PC1.1 0x0075F220 PC1.0 F0x0075F310 XB1.0 ?.

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpolator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A07C20 XB1.2.1 ? PC1.2 0x00A14520 PC1.1 0x009E38A0 PC1.0 0x009D2270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E7E8 XB1.2.1 0x82A8651C PC1.2 0x00BA847C PC1.1 0x00B6537C PC1.0 0x00B4B704 XB1.0 ? NiBoolInterpolator::ms_RTTI. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBoolInterpolator, NiKeyBasedInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7F50 XB1.2.1 0x82678608 PC1.2 0x0096EF20 PC1.1 0x00787CE0 PC1.0 0x00787F70 XB1.0 ?.
NiBoolInterpolator::NiBoolInterpolator(NiBoolData* pkBoolData) :
    m_bBoolValue(INVALID_BOOL), m_spBoolData(pkBoolData), m_uiLastIdx(0)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7FA0 XB1.2.1 0x826786A0 PC1.2 0x0096EF70 PC1.1 0x00787D30 PC1.0 0x00787FC0 XB1.0 ?.
NiBoolInterpolator::NiBoolInterpolator(bool bPoseValue) :
    m_bBoolValue(bPoseValue), m_spBoolData(NULL), m_uiLastIdx(0)
{
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E7FD0 XB1.2.1 ? PC1.2 F0x0096D740 PC1.1 F0x00787D60 PC1.0 F0x0075EE70 XB1.0 ?.
UInt32 NiBoolInterpolator::GetKeyCount(UInt16 usChannel) const
{
    NiBoolData* pkData = m_spBoolData;
    if (!pkData)
        return 0;
    return pkData->GetNumKeys();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiBoolData*pkData=m_spBoolData;; m_spBoolData -> pkData; m_spBoolData -> pkData).
// FUNCTION PC1.2.1 F0x006D2A10 XB1.2.1 ? PC1.2 F0x0096EFA0 PC1.1 F0x00787D70 PC1.0 F0x0075EE80 XB1.0 ?.
NiAnimationKey::KeyType NiBoolInterpolator::GetKeyType(UInt16 usChannel) const
{
    NiBoolData* pkData = m_spBoolData;
    if (!pkData)
        return NiAnimationKey::NOINTERP;
    unsigned int uiNumKeys;
    NiBoolKey::KeyType eType;
    unsigned char ucSize;
    pkData->GetAnim(uiNumKeys, eType, ucSize);
    return eType;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7F40 XB1.2.1 ? PC1.2 0x0096EF10 PC1.1 0x00787CD0 PC1.0 0x00787F60 XB1.0 ?.
NiAnimationKey::KeyContent NiBoolInterpolator::GetKeyContent(UInt16 usChannel) const
{
    return NiAnimationKey::BOOLKEY;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006D2A20 XB1.2.1 ? PC1.2 F0x0096EFB0 PC1.1 F0x00787D80 PC1.0 F0x0075EE90 XB1.0 ?.
NiAnimationKey* NiBoolInterpolator::GetKeyArray(UInt16 usChannel) const
{
    NiBoolData* pkData = m_spBoolData;
    if (!pkData)
        return 0;
    unsigned int uiNumKeys;
    NiBoolKey::KeyType eType;
    unsigned char ucSize;
    return pkData->GetAnim(uiNumKeys, eType, ucSize);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiBoolData*pkData=m_spBoolData;; m_spBoolData -> pkData; m_spBoolData -> pkData).
// FUNCTION PC1.2.1 F0x006D2A30 XB1.2.1 ? PC1.2 F0x0096EFC0 PC1.1 F0x0075ED80 PC1.0 F0x0075EEA0 XB1.0 ?.
UInt8 NiBoolInterpolator::GetKeyStride(UInt16 usChannel) const
{
    NiBoolData* pkData = m_spBoolData;
    if (!pkData)
        return 0;
    unsigned int uiNumKeys;
    NiBoolKey::KeyType eType;
    unsigned char ucSize;
    pkData->GetAnim(uiNumKeys, eType, ucSize);
    return ucSize;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7FE0 XB1.2.1 0x826783C8 PC1.2 0x0096EFE0 PC1.1 0x00787D90 PC1.0 0x00787FF0 XB1.0 ?.
bool NiBoolInterpolator::GetChannelPosed(unsigned short usChannel) const
{
    if (m_spBoolData)
        return false;
    if (m_bBoolValue == INVALID_BOOL)
        return false;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8000 XB1.2.1 0x82678400 PC1.2 0x0096F000 PC1.1 0x00787DB0 PC1.0 0x00788010 XB1.0 ?.
void NiBoolInterpolator::Collapse()
{
    if (m_spBoolData)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiBoolKey* pkKeys = m_spBoolData->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys == 0)
        {
            m_spBoolData = NULL;
            m_bBoolValue = INVALID_BOOL;
        }
        else
        {
            bool bValue = pkKeys->GetKeyAt(0, ucSize)->GetBool();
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
                    if (pkKeys->GetKeyAt(ui, ucSize)->GetBool() != bValue)
                    {
                        bCollapse = false;
                    }
                }
            }

            if (bCollapse)
            {
                m_spBoolData = NULL;
                m_bBoolValue = bValue;
            }
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E80F0 XB1.2.1 0x826784F0 PC1.2 0x0096F0F0 PC1.1 0x00787E90 PC1.0 0x007880F0 XB1.0 ?.
void NiBoolInterpolator::SetPoseValue(bool bPoseValue)
{
    m_spBoolData = NULL;
    m_bBoolValue = bPoseValue;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBoolInterpolator::IsBoolValueSupported() const { return true; }

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
UInt16 NiBoolInterpolator::GetKeyChannelCount() const { return 1; }

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8140 XB1.2.1 0x82678538 PC1.2 0x0096F140 PC1.1 0x00787EE0 PC1.0 0x00788140 XB1.0 ?.
void NiBoolInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (m_spBoolData)
    {
        m_spBoolData->GuaranteeKeysAtStartAndEnd(fStartTime, 
            fEndTime);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiBoolDataPtr -> NiPointer<NiBoolData>).
// FUNCTION PC1.2.1 0x006E8170 XB1.2.1 0x826786F8 PC1.2 0x0096F170 PC1.1 0x00787EF0 PC1.0 0x00788150 XB1.0 ?.
NiInterpolator* NiBoolInterpolator::GetSequenceInterpolator(float fStartTime, float fEndTime)
{
    NiBoolInterpolator* pkSeqInterp = (NiBoolInterpolator*)
        NiKeyBasedInterpolator::GetSequenceInterpolator(fStartTime, fEndTime);
    if (m_spBoolData)
    {
        NiPointer<NiBoolData> spNewBoolData = m_spBoolData->GetSequenceData(
            fStartTime, fEndTime);
        pkSeqInterp->SetBoolData(spNewBoolData);
        pkSeqInterp->m_uiLastIdx = 0;
    }

    return pkSeqInterp;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8230 XB1.2.1 0x826787D0 PC1.2 0x0096F230 PC1.1 0x00787FD0 PC1.0 0x00788230 XB1.0 ?.
bool NiBoolInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue)
{
    if (!TimeHasChanged(fTime))
    {
        if (m_bBoolValue == INVALID_BOOL)
        {
            bValue = false;
            return false;
        }
        bValue = (m_bBoolValue != 0);
        return true;
    }

    unsigned int uiNumKeys;
    unsigned char ucSize;
    NiBoolKey::KeyType eType;
    NiBoolKey* pkKeys = GetKeys(uiNumKeys, eType, ucSize);
    if (uiNumKeys > 0)
    {
        bool bInterpValue = NiBoolKey::GenInterp(fTime, pkKeys, eType, 
            uiNumKeys, m_uiLastIdx, ucSize);
        m_bBoolValue = (bInterpValue != 0);
    }

    if (m_bBoolValue == INVALID_BOOL)
    {
        bValue = false;
        return false;
    }

    bValue = (m_bBoolValue != 0);
    m_fLastTime = fTime;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E84B0 XB1.2.1 0x826789B0 PC1.2 0x0096F490 PC1.1 0x00788200 PC1.0 0x00788490 XB1.0 ?.
NiObject* NiBoolInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBoolInterpolator* pkClone = new NiBoolInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E82F0 XB1.2.1 0x826788D8 PC1.2 0x0096F2F0 PC1.1 0x00788080 PC1.0 0x007882E0 XB1.0 ?.
void NiBoolInterpolator::CopyMembers(NiBoolInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_bBoolValue = m_bBoolValue;
    pkDest->m_spBoolData = m_spBoolData;
    pkDest->m_uiLastIdx = m_uiLastIdx;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8550 XB1.2.1 0x82678A40 PC1.2 0x0096F530 PC1.1 0x00788290 PC1.0 0x00788520 XB1.0 ?.
void NiBoolInterpolator::LoadBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_bBoolValue);
    m_spBoolData = (NiBoolData*) kStream.ResolveLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8400 XB1.2.1 0x82677E88 PC1.2 0x0096F400 PC1.1 F0x0075F190 PC1.0 0x007883E0 XB1.0 ?.
bool NiBoolInterpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
    {
        return false;
    }

    if (m_spBoolData)
        m_spBoolData->RegisterStreamables(kStream);

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E85D0 XB1.2.1 0x82678AB8 PC1.2 0x0096F5B0 PC1.1 0x00788310 PC1.0 0x007885A0 XB1.0 ?.
void NiBoolInterpolator::SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_bBoolValue);
    kStream.SaveLinkID(m_spBoolData);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8430 XB1.2.1 0x82678550 PC1.2 0x0096F430 PC1.1 0x00788180 PC1.0 0x00788410 XB1.0 ?.
bool NiBoolInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiKeyBasedInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBoolInterpolator* pkDest = (NiBoolInterpolator*) pkObject;

    if (m_bBoolValue != pkDest->m_bBoolValue)
        return false;
    
    if ((m_spBoolData && !pkDest->m_spBoolData) ||
        (!m_spBoolData && pkDest->m_spBoolData) ||
        (m_spBoolData && !m_spBoolData->IsEqual(pkDest->m_spBoolData)))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E8620 XB1.2.1 0x82678B30 PC1.2 0x0096F600 PC1.1 0x00788350 PC1.0 0x007885E0 XB1.0 ?.
void NiBoolInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiKeyBasedInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBoolInterpolator::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bBoolValue", m_bBoolValue));
    pkStrings->Add(NiGetViewerString("m_spBoolData", m_spBoolData));
}

// FUNCTION PC1.2.1 0x006E7B90 XB1.2.1 0x82677B48 PC1.2 0x0096D690 PC1.1 0x00787920 PC1.0 0x00787BA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006E8490 XB1.2.1 0x8267A7B0 PC1.2 0x0096DBC0 PC1.1 0x007881E0 PC1.0 0x00788470 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8370 XB1.2.1 0x82678930 PC1.2 0x0096F370 PC1.1 0x00788100 PC1.0 0x00788360 XB1.0 ?.
NiObject* NiBoolInterpolator::CreateObject()
{
    return new NiBoolInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBoolInterpolator::LinkObject(NiStream& kStream)
{
    NiKeyBasedInterpolator::LinkObject(kStream);
}

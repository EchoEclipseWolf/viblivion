// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiColorInterpolator.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A06720 XB1.2.1 ? PC1.2 0x00A13620 PC1.1 0x009E23A0 PC1.0 0x009D0D70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E2D0 XB1.2.1 0x82A86D80 PC1.2 0x00BA9058 PC1.1 0x00B64E58 PC1.0 0x00B4B1E0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiColorInterpolator, NiKeyBasedInterpolator);

namespace
{
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool IsInvalidColor(const NiColorA& value)
{
    return value.r == NiInterpolator::INVALID_FLOAT &&
        value.g == NiInterpolator::INVALID_FLOAT &&
        value.b == NiInterpolator::INVALID_FLOAT &&
        value.a == NiInterpolator::INVALID_FLOAT;
}
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3860 XB1.2.1 0x8268C4A0 PC1.2 0x0097F830 PC1.1 0x007837E0 PC1.0 0x007839F0 XB1.0 ?.
NiColorInterpolator::NiColorInterpolator(NiColorData* pkColorData) :
    m_kColorValue(INVALID_COLORA), m_spColorData(pkColorData),
    m_uiLastIdx(0)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E38D0 XB1.2.1 0x8268C560 PC1.2 0x0097F8A0 PC1.1 0x00783850 PC1.0 0x00783A60 XB1.0 ?.
NiColorInterpolator::NiColorInterpolator(NiColorA kPoseValue) :
    m_kColorValue(kPoseValue), m_spColorData(NULL),
    m_uiLastIdx(0)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiColorInterpolator::IsColorAValueSupported() const
{
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9480 XB1.2.1 0x8268C278 PC1.2 0x00975AB0 PC1.1 0x007796A0 PC1.0 0x00779940 XB1.0 ?.
unsigned int NiColorInterpolator::GetKeyCount(unsigned short usChannel ) const 
{
    if (!m_spColorData)
        return 0;
    else
        return m_spColorData->GetNumKeys();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3910 XB1.2.1 0x8268C290 PC1.2 0x0097F8E0 PC1.1 0x007796B0 PC1.0 0x00779950 XB1.0 ?.
NiAnimationKey::KeyType NiColorInterpolator::GetKeyType(UInt16 usChannel) const
{
    if (!m_spColorData)
        return NiAnimationKey::NOINTERP;

    unsigned int uiNumKeys;
    NiColorKey::KeyType eType;
    unsigned char ucSize;
    m_spColorData->GetAnim(uiNumKeys, eType, ucSize);
    return eType; 
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3850 XB1.2.1 0x82639100 PC1.2 0x0097F820 PC1.1 0x007837D0 PC1.0 0x007839E0 XB1.0 ?.
NiAnimationKey::KeyContent NiColorInterpolator::GetKeyContent(UInt16 usChannel) const
{
    return NiAnimationKey::COLORKEY;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D9490 XB1.2.1 0x8268C2A8 PC1.2 0x0097F8F0 PC1.1 0x007796C0 PC1.0 0x00779960 XB1.0 ?.
NiAnimationKey* NiColorInterpolator::GetKeyArray(UInt16 usChannel) const
{
    if (!m_spColorData)
        return NULL;

    unsigned int uiNumKeys;
    NiColorKey::KeyType eType;
    unsigned char ucSize;
    NiColorKey * pkKeys = m_spColorData->GetAnim(uiNumKeys, eType, 
        ucSize);
    return pkKeys; 
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3920 XB1.2.1 0x8268C2C0 PC1.2 0x0097F900 PC1.1 0x007796D0 PC1.0 0x00779970 XB1.0 ?.
unsigned char NiColorInterpolator::GetKeyStride(unsigned short usChannel ) const 
{
    if (!m_spColorData)
        return 0;

    unsigned int uiNumKeys;
    NiColorKey::KeyType eType;
    unsigned char ucSize;
    m_spColorData->GetAnim(uiNumKeys, eType, ucSize);
    return ucSize; 
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3940 XB1.2.1 0x8268C2D8 PC1.2 0x0097F920 PC1.1 0x00783890 PC1.0 0x00783AA0 XB1.0 ?.
bool NiColorInterpolator::GetChannelPosed(unsigned short usChannel) const
{
    if (m_spColorData)
        return false;
    if (m_kColorValue == INVALID_COLORA)
        return false;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3960 XB1.2.1 0x8268C5D8 PC1.2 0x0097F940 PC1.1 0x007838C0 PC1.0 0x00783AD0 XB1.0 ?.
void NiColorInterpolator::Collapse()
{
    if (m_spColorData)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiColorKey* pkKeys = m_spColorData->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys == 0)
        {
            m_spColorData = NULL;
            m_kColorValue = INVALID_COLORA;
        }
        else
        {
            NiColorA kValue = pkKeys->GetKeyAt(0, ucSize)->GetColor();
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
                    if (pkKeys->GetKeyAt(ui, ucSize)->GetColor() != kValue)
                    {
                        bCollapse = false;
                    }
                }
            }

            if (bCollapse)
            {
                m_spColorData = NULL;
                m_kColorValue = kValue;
            }
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3AA0 XB1.2.1 0x8268C350 PC1.2 0x0097FA80 PC1.1 0x00783A00 PC1.0 0x00783C10 XB1.0 ?.
void NiColorInterpolator::SetPoseValue(NiColorA kPoseValue)
{
    m_spColorData = NULL;
    m_kColorValue = kPoseValue;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3AF0 XB1.2.1 0x8268C3B8 PC1.2 0x0097FAD0 PC1.1 0x00783A50 PC1.0 0x00783C60 XB1.0 ?.
void NiColorInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (m_spColorData)
    {
        m_spColorData->GuaranteeKeysAtStartAndEnd(fStartTime, 
            fEndTime);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiColorDataPtr -> NiPointer<NiColorData>).
// FUNCTION PC1.2.1 0x006E3B20 XB1.2.1 0x8268C730 PC1.2 0x0097FB00 PC1.1 0x00783A60 PC1.0 0x00783C70 XB1.0 ?.
NiInterpolator* NiColorInterpolator::GetSequenceInterpolator(float fStartTime, float fEndTime)
{
    NiColorInterpolator* pkSeqInterp = (NiColorInterpolator*)
        NiKeyBasedInterpolator::GetSequenceInterpolator(fStartTime, fEndTime);
    if (m_spColorData)
    {
        NiPointer<NiColorData> spNewColorData = m_spColorData->GetSequenceData(
            fStartTime, fEndTime);
        pkSeqInterp->SetColorData(spNewColorData);
        pkSeqInterp->m_uiLastIdx = 0;
    }

    return pkSeqInterp;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3BE0 XB1.2.1 0x8268C808 PC1.2 0x0097FBC0 PC1.1 0x00783B40 PC1.0 0x00783D50 XB1.0 ?.
bool NiColorInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kColorValue;  
        if (m_kColorValue == INVALID_COLORA)
            return false;
        return true;
    }

    unsigned int uiNumKeys;
    NiColorKey::KeyType eType;
    unsigned char ucSize;
    NiColorKey* pkKeys = GetKeys(uiNumKeys, eType, ucSize);
    if (uiNumKeys > 0)
    {
        m_kColorValue = NiColorKey::GenInterp(fTime, pkKeys, eType,
            uiNumKeys, m_uiLastIdx, ucSize);
    }
    if (m_kColorValue == INVALID_COLORA)
    {
        return false;
    }

    kValue = m_kColorValue;  
    m_fLastTime = fTime;
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiColorInterpolator::CopyMembers(
    NiColorInterpolator* dest, NiCloningProcess& cloning)
{
    NiKeyBasedInterpolator::CopyMembers(dest, cloning);
    dest->m_kColorValue = m_kColorValue;
    dest->m_spColorData = m_spColorData;
    dest->m_uiLastIdx = m_uiLastIdx;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3E70 XB1.2.1 0x8268CBC0 PC1.2 0x0097FE50 PC1.1 0x00783DF0 PC1.0 0x007840C0 XB1.0 ?.
NiObject* NiColorInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiColorInterpolator* pkClone = new NiColorInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3D80 XB1.2.1 0x82681038 PC1.2 0x0097FD60 PC1.1 0x00779C60 PC1.0 F0x00779E70 XB1.0 ?.
void NiColorInterpolator::LoadBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::LoadBinary(kStream);

    m_kColorValue.LoadBinary(kStream);
    m_spColorData = (NiColorData*) kStream.ResolveLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D9A30 XB1.2.1 0x8268C3D0 PC1.2 F0x00976050 PC1.1 0x00779CC0 PC1.0 0x00783F70 XB1.0 ?.
bool NiColorInterpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
    {
        return false;
    }

    if (m_spColorData)
        m_spColorData->RegisterStreamables(kStream);

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3DE0 XB1.2.1 0x8268C440 PC1.2 0x0097FDC0 PC1.1 0x00783CD0 PC1.0 0x00781080 XB1.0 ?.
void NiColorInterpolator::SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::SaveBinary(kStream);

    m_kColorValue.SaveBinary(kStream);
    kStream.SaveLinkID(m_spColorData);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3E10 XB1.2.1 0x8268CA70 PC1.2 0x0097FDF0 PC1.1 0x00783D00 PC1.0 0x00783FD0 XB1.0 ?.
bool NiColorInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiKeyBasedInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiColorInterpolator* pkDest = (NiColorInterpolator*) pkObject;

    if (m_kColorValue != pkDest->m_kColorValue)
        return false;
    
    if ((m_spColorData && !pkDest->m_spColorData) ||
        (!m_spColorData && pkDest->m_spColorData) ||
        (m_spColorData && !m_spColorData->IsEqual(pkDest->m_spColorData)))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E3F20 XB1.2.1 0x8268CC98 PC1.2 0x0097FF00 PC1.1 0x00783EA0 PC1.0 0x00784170 XB1.0 ?.
void NiColorInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiKeyBasedInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiColorInterpolator::ms_RTTI.GetName()));

    pkStrings->Add(m_kColorValue.GetViewerString("m_kColorValue"));
    pkStrings->Add(NiGetViewerString("m_spColorData", m_spColorData));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D9400 XB1.2.1 0x826811F8 PC1.2 0x00975A30 PC1.1 0x00779DA0 PC1.0 0x00784050 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x006D9AF0 XB1.2.1 0x8268CB70 PC1.2 0x00976110 PC1.1 0x00779D80 PC1.0 0x00781A60 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E3CD0 XB1.2.1 0x8268C9D0 PC1.2 0x0097FCB0 PC1.1 0x00783C30 PC1.0 0x00783ED0 XB1.0 ?.
NiObject* NiColorInterpolator::CreateObject()
{
    return new NiColorInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiColorInterpolator::LinkObject(NiStream& kStream)
{
    NiKeyBasedInterpolator::LinkObject(kStream);
}

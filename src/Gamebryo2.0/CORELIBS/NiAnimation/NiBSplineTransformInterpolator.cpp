// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineTransformInterpolator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A06BA0 XB1.2.1 ? PC1.2 0x00A13AA0 PC1.1 0x009E2820 PC1.0 0x009D11F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E3D8 XB1.2.1 0x82A86D98 PC1.2 0x00BA9160 PC1.1 0x00B64F64 PC1.0 0x00B4B2EC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSplineTransformInterpolator, NiBSplineInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4930 XB1.2.1 0x8268D950 PC1.2 0x009808C0 PC1.1 0x007848A0 PC1.0 0x00784B30 XB1.0 ?.
NiBSplineTransformInterpolator::NiBSplineTransformInterpolator(NiBSplineData* pkData, UInt32 kTransCPHandle, UInt32 kRotCPHandle, UInt32 kScaleCPHandle, NiBSplineBasisData* pkBasisData) : NiBSplineInterpolator(pkData, 
    pkBasisData), m_kTransCPHandle(kTransCPHandle), 
    m_kRotCPHandle(kRotCPHandle),
    m_kScaleCPHandle(kScaleCPHandle)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4C30 XB1.2.1 0x8268DC88 PC1.2 0x00980BC0 PC1.1 0x00784B90 PC1.0 0x00784E50 XB1.0 ?.
bool NiBSplineTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kTransformValue;
            
        if (m_kTransformValue.IsTransformInvalid())
            return false;
        return true;
    }

    // Normalize the time to the range of the keys
    float fNormTime = (fTime - m_fStartTime)/(m_fEndTime - m_fStartTime);
    float afValues[4];

    if (NiBSplineData::INVALID_HANDLE != m_kTransCPHandle)
    {
        assert(m_spData);
        assert(m_spBasisData);
        m_spData->GetValueDegree3(fNormTime, (float*)afValues, 3, 
            m_spBasisData, m_kTransCPHandle);
        m_kTransformValue.SetTranslate(NiPoint3(afValues[0],
            afValues[1], afValues[2]));
    }
    if (NiBSplineData::INVALID_HANDLE != m_kRotCPHandle)
    {
        assert(m_spData);
        assert(m_spBasisData);
        m_spData->GetValueDegree3(fNormTime, (float*)afValues, 4, 
            m_spBasisData, m_kRotCPHandle);
        NiQuaternion kQuat(afValues[0], afValues[1], afValues[2], 
            afValues[3]);
        // We're using a fast normalize here because the BSpline 
        // curve interpolation should be pretty close to being
        // unitized already. This just snaps it back to the 
        // surface of the hypersphere.
        kQuat.FastNormalize();
        m_kTransformValue.SetRotate(kQuat);
    }
    if (NiBSplineData::INVALID_HANDLE != m_kScaleCPHandle)
    {
        assert(m_spData);
        assert(m_spBasisData);
        m_spData->GetValueDegree3(fNormTime, (float*)afValues, 1, 
            m_spBasisData, m_kScaleCPHandle); 
        m_kTransformValue.SetScale(afValues[0]);
    }
    
    kValue = m_kTransformValue;
    if (m_kTransformValue.IsTransformInvalid())
    {
        return false;
    }

    m_fLastTime = fTime;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D5A90 XB1.2.1 ? PC1.2 F0x009721A0 PC1.1 0x00784940 PC1.0 0x00784BD0 XB1.0 ?.
UInt16 NiBSplineTransformInterpolator::GetChannelCount() const
{
    return 3;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E49C0 XB1.2.1 0x8268DA00 PC1.2 0x00980950 PC1.1 0x00784950 PC1.0 0x00784BE0 XB1.0 ?.
bool NiBSplineTransformInterpolator::GetChannelPosed(UInt16 usChannel) const
{
    switch(usChannel)
    {
        case POSITION:
            if (GetControlPointCount(usChannel) > 0)
                return false;
            else 
                return m_kTransformValue.IsTranslateValid();
        case ROTATION:
            if (GetControlPointCount(usChannel) > 0)
                return false;
            else 
                return m_kTransformValue.IsRotateValid();
        case SCALE:
            if (GetControlPointCount(usChannel) > 0)
                return false;
            else 
                return m_kTransformValue.IsScaleValid();
        default:
            return false;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4A40 XB1.2.1 0x8268D7C8 PC1.2 0x009809D0 PC1.1 0x007849E0 PC1.0 0x00784C70 XB1.0 ?.
UInt32 NiBSplineTransformInterpolator::GetDimension(UInt16 usChannel) const
{
    switch(usChannel)
    {
        case POSITION:
            return 3;
        case ROTATION:
            return 4;
        case SCALE:
            return 1;
        default:
            return 0;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4A80 XB1.2.1 0x8268D800 PC1.2 0x00980A10 PC1.1 0x00784A10 PC1.0 0x00784CA0 XB1.0 ?.
UInt32 NiBSplineTransformInterpolator::GetDegree(UInt16 usChannel) const
{
    switch(usChannel)
    {
        case POSITION:
            return 3;
        case ROTATION:
            return 3;
        case SCALE:
            return 3;
        default:
            return 0;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4AB0 XB1.2.1 ? PC1.2 0x00980A40 PC1.1 0x00784A30 PC1.0 0x00784CC0 XB1.0 ?.
UInt32 NiBSplineTransformInterpolator::GetControlHandle(UInt16 usChannel) const
{
    switch(usChannel)
    {
        case POSITION:
            return m_kTransCPHandle;
        case ROTATION:
            return m_kRotCPHandle;
        case SCALE:
            return m_kScaleCPHandle;
        default:
            return NiBSplineData::INVALID_HANDLE;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4AE0 XB1.2.1 0x8268D868 PC1.2 0x00980A70 PC1.1 0x00784A60 PC1.0 0x00784CF0 XB1.0 ?.
void NiBSplineTransformInterpolator::SetControlHandle(UInt32 kControlHandle, UInt16 usChannel)
{
    switch(usChannel)
    {
        case POSITION:
            m_kTransCPHandle = kControlHandle;
            break;
        case ROTATION:
            m_kRotCPHandle = kControlHandle;
            break;
        case SCALE:
            m_kScaleCPHandle = kControlHandle;
            break;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4DB0 XB1.2.1 0x8268DAE0 PC1.2 0x00980D40 PC1.1 0x00784D40 PC1.0 0x00785000 XB1.0 ?.
NiObject* NiBSplineTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBSplineTransformInterpolator* pkClone = new 
        NiBSplineTransformInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4B20 XB1.2.1 0x8268D898 PC1.2 0x00980AB0 PC1.1 0x00784A90 PC1.0 0x00784D20 XB1.0 ?.
void NiBSplineTransformInterpolator::CopyMembers(NiBSplineTransformInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiBSplineInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_kTransformValue = m_kTransformValue;
    pkDest->m_kTransCPHandle = m_kTransCPHandle;
    pkDest->m_kRotCPHandle = m_kRotCPHandle;
    pkDest->m_kScaleCPHandle = m_kScaleCPHandle;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4B60 XB1.2.1 0x8268DB88 PC1.2 0x00980AF0 PC1.1 0x00784AD0 PC1.0 0x00784D60 XB1.0 ?.
NiObject* NiBSplineTransformInterpolator::CreateObject()
{
    return new NiBSplineTransformInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4E60 XB1.2.1 0x8268DEF0 PC1.2 0x00980DF0 PC1.1 0x00784DE0 PC1.0 0x007850A0 XB1.0 ?.
void NiBSplineTransformInterpolator::LoadBinary(NiStream& kStream)
{
    NiBSplineInterpolator::LoadBinary(kStream);

    m_kTransformValue.LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_kTransCPHandle);
    NiStreamLoadBinary(kStream, m_kRotCPHandle);
    NiStreamLoadBinary(kStream, m_kScaleCPHandle);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4EF0 XB1.2.1 0x8268DE50 PC1.2 0x00980E80 PC1.1 0x00784E60 PC1.0 0x00785120 XB1.0 ?.
void NiBSplineTransformInterpolator::SaveBinary(NiStream& kStream)
{
    NiBSplineInterpolator::SaveBinary(kStream);

    m_kTransformValue.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_kTransCPHandle);
    NiStreamSaveBinary(kStream, m_kRotCPHandle);
    NiStreamSaveBinary(kStream, m_kScaleCPHandle);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E4BE0 XB1.2.1 0x8268DBE8 PC1.2 0x00980B70 PC1.1 0x00784B40 PC1.0 0x00784DD0 XB1.0 ?.
bool NiBSplineTransformInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBSplineInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBSplineTransformInterpolator* pkDest = 
        (NiBSplineTransformInterpolator*) pkObject;

    if (m_kTransformValue != pkDest->m_kTransformValue)
    {
        return false;
    }

    if (pkDest->m_kTransCPHandle != m_kTransCPHandle ||
        pkDest->m_kRotCPHandle != m_kRotCPHandle ||
        pkDest->m_kScaleCPHandle != m_kScaleCPHandle)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E4F80 XB1.2.1 0x8268DF90 PC1.2 0x00980F10 PC1.1 0x00784EE0 PC1.0 0x007851A0 XB1.0 ?.
void NiBSplineTransformInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBSplineInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBSplineTransformInterpolator::ms_RTTI
        .GetName()));

    m_kTransformValue.GetViewerStrings(pkStrings);
    
    pkStrings->Add(NiGetViewerString("m_kTransCPHandle",
        m_kTransCPHandle));
    pkStrings->Add(NiGetViewerString("m_kRotCPHandle",
        m_kRotCPHandle));
    pkStrings->Add(NiGetViewerString("m_kScaleCPHandle",
        m_kScaleCPHandle));
    
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E55C0 XB1.2.1 ? PC1.2 F0x00981190 PC1.1 F0x00786720 PC1.0 F0x007869C0 XB1.0 ?.
bool NiBSplineTransformInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBSplineInterpolator::RegisterStreamables(kStream) ? true : false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBSplineTransformInterpolator::LinkObject(NiStream& kStream)
{
    NiBSplineInterpolator::LinkObject(kStream);
}

// FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 0x00784E40 XB1.0 ?.
NiBSplineTransformInterpolator::~NiBSplineTransformInterpolator()
{
}

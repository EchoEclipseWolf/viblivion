// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompTransformInterpolator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A07020 XB1.2.1 ? PC1.2 0x00A13F20 PC1.1 0x009E2CA0 PC1.0 0x009D1670 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E4E8 XB1.2.1 0x82A86DB0 PC1.2 0x00BA9270 PC1.1 0x00B65070 PC1.0 0x00B4B3F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSplineCompTransformInterpolator, NiBSplineTransformInterpolator);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompTransformInterpolator::CopyMembers(NiBSplineCompTransformInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiBSplineTransformInterpolator::CopyMembers(pkDest, kCloning);
    for (UInt32 i = 0; i < 6; ++i)
        pkDest->m_afCompScalars[i] = m_afCompScalars[i];
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5990 XB1.2.1 0x8268EDB0 PC1.2 0x00981950 PC1.1 0x007858D0 PC1.0 0x00785B70 XB1.0 ?.
bool NiBSplineCompTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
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
        m_spData->GetCompactedValueDegree3(fNormTime, (float*)afValues, 3, 
            m_spBasisData, m_kTransCPHandle, 
            m_afCompScalars[POSITION_OFFSET], 
            m_afCompScalars[POSITION_RANGE]);
        m_kTransformValue.SetTranslate(NiPoint3(afValues[0],
            afValues[1], afValues[2]));
    }
    if (NiBSplineData::INVALID_HANDLE != m_kRotCPHandle)
    {
        assert(m_spData);
        assert(m_spBasisData);
        m_spData->GetCompactedValueDegree3(fNormTime, (float*)afValues, 4, 
            m_spBasisData, m_kRotCPHandle, 
            m_afCompScalars[ROTATION_OFFSET], 
            m_afCompScalars[ROTATION_RANGE]);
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
        m_spData->GetCompactedValueDegree3(fNormTime, (float*)afValues, 1, 
            m_spBasisData, m_kScaleCPHandle, 
            m_afCompScalars[SCALE_OFFSET], 
            m_afCompScalars[SCALE_RANGE]); 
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
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBSplineCompTransformInterpolator::UsesCompressedControlPoints() const
{
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5B40 XB1.2.1 0x8268EC28 PC1.2 0x00981B00 PC1.1 0x00785AA0 PC1.0 0x00785D40 XB1.0 ?.
NiObject* NiBSplineCompTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBSplineCompTransformInterpolator* pkClone = new 
        NiBSplineCompTransformInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5BF0 XB1.2.1 0x8268ED00 PC1.2 0x00981BB0 PC1.1 0x00785B40 PC1.0 0x00785DE0 XB1.0 ?.
NiObject* NiBSplineCompTransformInterpolator::CreateObject()
{
    return new NiBSplineCompTransformInterpolator;
}

// FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
NiBSplineCompTransformInterpolator::~NiBSplineCompTransformInterpolator()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5C70 XB1.2.1 0x8268EF90 PC1.2 0x00981C30 PC1.1 0x00785BB0 PC1.0 0x00785E50 XB1.0 ?.
void NiBSplineCompTransformInterpolator::LoadBinary(NiStream& kStream)
{
    NiBSplineTransformInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_afCompScalars, NUM_SCALARS);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5CB0 XB1.2.1 0x8268EFF0 PC1.2 0x00981C70 PC1.1 0x00785BF0 PC1.0 0x00785E90 XB1.0 ?.
void NiBSplineCompTransformInterpolator::SaveBinary(NiStream& kStream)
{
    NiBSplineTransformInterpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_afCompScalars, NUM_SCALARS);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E58E0 XB1.2.1 0x8268EB98 PC1.2 0x009818A0 PC1.1 0x00785810 PC1.0 0x00785AB0 XB1.0 ?.
bool NiBSplineCompTransformInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBSplineTransformInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBSplineCompTransformInterpolator* pkDest = 
        (NiBSplineCompTransformInterpolator*) pkObject;

    for (unsigned int ui = 0; ui < NUM_SCALARS; ui++)
    {
        if (m_afCompScalars[ui] != pkDest->m_afCompScalars[ui])
            return false;
    }

    return true;
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5920 XB1.2.1 ? PC1.2 0x009818E0 PC1.1 0x00785860 PC1.0 0x00785B00 XB1.0 ?.
NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator(NiBSplineData* pkData, UInt32 kTransCPHandle, UInt32 kRotCPHandle, UInt32 kScaleCPHandle, NiBSplineBasisData* pkBasisData) : 
    NiBSplineTransformInterpolator(pkData, kTransCPHandle,
    kRotCPHandle, kScaleCPHandle, pkBasisData)
{
    for (unsigned int ui = 0; ui < NUM_SCALARS; ui++)
    {
        m_afCompScalars[ui] = NI_INFINITY;
    }
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E5CF0 XB1.2.1 0x8268F050 PC1.2 0x00981CB0 PC1.1 0x00785C30 PC1.0 0x00785ED0 XB1.0 ?.
void NiBSplineCompTransformInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBSplineTransformInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiBSplineCompTransformInterpolator::ms_RTTI.GetName()));   
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E5D50 XB1.2.1 ? PC1.2 F0x00982330 PC1.1 F0x00786260 PC1.0 F0x007864F0 XB1.0 ?.
bool NiBSplineCompTransformInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBSplineTransformInterpolator::RegisterStreamables(kStream) ? true : false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E6380 XB1.2.1 ? PC1.2 F0x00982040 PC1.1 F0x00786250 PC1.0 F0x00785AA0 XB1.0 ?.
void NiBSplineCompTransformInterpolator::LinkObject(NiStream& kStream)
{
    NiBSplineTransformInterpolator::LinkObject(kStream);
}

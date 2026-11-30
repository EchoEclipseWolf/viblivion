// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendQuaternionInterpolator.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendQuaternionInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <limits.h>

// INIT PC1.2.1 0x00A080A0 XB1.2.1 ? PC1.2 0x00A14B20 PC1.1 0x009E3D20 PC1.0 0x009D26F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E910 XB1.2.1 0x82A86DF0 PC1.2 0x00BA9578 PC1.1 0x00B6546C PC1.0 0x00B4B7F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBlendQuaternionInterpolator, NiBlendInterpolator);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA220 XB1.2.1 0x82692CC0 PC1.2 0x009850B0 PC1.1 0x00789F70 PC1.0 0x0078A1F0 XB1.0 ?.
bool NiBlendQuaternionInterpolator::InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const
{
    return pkInterpolator->IsQuaternionValueSupported();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA430 XB1.2.1 0x82693038 PC1.2 0x009852A0 PC1.1 0x0078A160 PC1.0 0x0078A3E0 XB1.0 ?.
bool NiBlendQuaternionInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue)
{
    // Generally speaking, when you want to blend between quaternions,
    // you use slerp. There are three qualities that any rotation
    // interpolation needs to satisfy.
    // 1) Commutativity
    // 2) Constant Velocity
    // 3) Minimal Torque (ie shortest path on great sphere)
    // Slerp has 2 and 3. For blending like this, we really want 1.
    // Therefore, we will use normalized lerp. This algorithm has the
    // properties of 1 and 3. 
    
    bool bValidValue = false;
    m_kQuaternionValue.SetValues(0.0f, 0.0f, 0.0f,
        0.0f);
    float fTotalValueWeight = 0.0f;
    for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
    {
        NiInterpolator* pkInterpolator = m_pkInterpArray[uc].m_spInterpolator;
        if (pkInterpolator && m_pkInterpArray[uc].m_fNormalizedWeight > 0.0f)
        {
            NiQuaternion kValue;
            float fUpdateTime = fTime;
            if (!GetUpdateTimeForItem(fUpdateTime, m_pkInterpArray[uc]))
                continue;

            bool bSuccess = pkInterpolator->Update(fUpdateTime, pkInterpTarget, 
                kValue);

            if (bSuccess)
            {
                // Dot only represents the angle between quats when they are
                // unitized. 
                if (fTotalValueWeight > 0.0f)
                {
                    float fCos = NiQuaternion::Dot(m_kQuaternionValue,
                        kValue);

                    // if the angle is negative, we need to invert the quat to 
                    // get the best path
                    if (fCos < 0.0f)
                    {
                        kValue = -kValue;
                    }
                }

                // Multiply in the weights to the quaternions.
                // Note that this makes them non-rotations.
                kValue = kValue * m_pkInterpArray[uc].m_fNormalizedWeight;
                m_kQuaternionValue = m_kQuaternionValue * fTotalValueWeight;

                // Accumulate the total weighted values into the 
                m_kQuaternionValue.SetValues(
                    kValue.GetW() + m_kQuaternionValue.GetW(), 
                    kValue.GetX() + m_kQuaternionValue.GetX(), 
                    kValue.GetY() + m_kQuaternionValue.GetY(),
                    kValue.GetZ() + m_kQuaternionValue.GetZ());

                // Need to re-normalize quaternion.
                m_kQuaternionValue.Normalize();
                fTotalValueWeight += m_pkInterpArray[uc].m_fNormalizedWeight;

                bValidValue = true;
            }
        }
    }

    if (!bValidValue)
    {
        kValue = m_kQuaternionValue = INVALID_QUATERNION;
        return false;
    }

    kValue = m_kQuaternionValue;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA6A0 XB1.2.1 0x82693330 PC1.2 0x00985510 PC1.1 0x0078A3C0 PC1.0 0x0078A640 XB1.0 ?.
bool NiBlendQuaternionInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue)
{
    // Do not use the TimeHasChanged check here, because blend interpolators
    // should always update their interpolators.

    bool bReturnValue = false;
    if (m_ucInterpCount == 1)
    {
        bReturnValue = StoreSingleValue(fTime, pkInterpTarget, kValue);
    }
    else if (m_ucInterpCount > 0)
    {
        ComputeNormalizedWeights();
       
        bReturnValue = BlendValues(fTime, pkInterpTarget, kValue);
    }
    
    m_fLastTime = fTime;
    return bReturnValue;

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA700 XB1.2.1 0x82692DC0 PC1.2 0x00985570 PC1.1 0x0078A420 PC1.0 0x0078A6A0 XB1.0 ?.
NiObject* NiBlendQuaternionInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBlendQuaternionInterpolator* pkClone =
        new NiBlendQuaternionInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBlendQuaternionInterpolator::CopyMembers(NiBlendQuaternionInterpolator* dest,
    NiCloningProcess& cloning)
{
    NiBlendInterpolator::CopyMembers(dest, cloning);
    dest->m_kQuaternionValue = m_kQuaternionValue;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA340 XB1.2.1 0x82692ED8 PC1.2 0x009851B0 PC1.1 0x0078A070 PC1.0 0x0078A2F0 XB1.0 ?.
bool NiBlendQuaternionInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue)
{
    if (!GetSingleUpdateTime(fTime))
    {
        m_kQuaternionValue = kValue = INVALID_QUATERNION;
        return false;
    }

    assert(m_pkSingleInterpolator != NULL);
    if (!m_pkSingleInterpolator->Update(fTime, 
        pkInterpTarget, m_kQuaternionValue))
    {
        m_kQuaternionValue = kValue = INVALID_QUATERNION;
        return false;
    }

    kValue = m_kQuaternionValue;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA230 XB1.2.1 0x82692CD8 PC1.2 0x009850C0 PC1.1 0x00789F80 PC1.0 0x0078A200 XB1.0 ?.
NiObject* NiBlendQuaternionInterpolator::CreateObject()
{
    return new NiBlendQuaternionInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA2B0 XB1.2.1 0x82692D20 PC1.2 0x00985140 PC1.1 0x0078A000 PC1.0 0x0078A280 XB1.0 ?.
void NiBlendQuaternionInterpolator::LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator::LoadBinary(kStream);

    m_kQuaternionValue.LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA2D0 XB1.2.1 0x82692D68 PC1.2 0x00985160 PC1.1 0x0078A020 PC1.0 0x0078A2A0 XB1.0 ?.
void NiBlendQuaternionInterpolator::SaveBinary(NiStream& kStream)
{
    NiBlendInterpolator::SaveBinary(kStream);

    m_kQuaternionValue.SaveBinary(kStream);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006EA7C0 XB1.2.1 0x826933B0 PC1.2 0x00985630 PC1.1 0x0078A4E0 PC1.0 0x0078A760 XB1.0 ?.
void NiBlendQuaternionInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBlendInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBlendQuaternionInterpolator::ms_RTTI
        .GetName()));

    pkStrings->Add(m_kQuaternionValue.GetViewerString("m_kQuaternionValue"));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA2F0 XB1.2.1 0x82692E38 PC1.2 0x00985180 PC1.1 0x0078A040 PC1.0 0x0078A2C0 XB1.0 ?.
bool NiBlendQuaternionInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBlendInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBlendQuaternionInterpolator* pkDest = (NiBlendQuaternionInterpolator*)
        pkObject;

    if (m_kQuaternionValue != pkDest->m_kQuaternionValue)
    {
        return false;
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBlendQuaternionInterpolator::LinkObject(NiStream& kStream)
{
    NiBlendInterpolator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 F0x009857C0 PC1.1 F0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
bool NiBlendQuaternionInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBlendQuaternionInterpolator::IsQuaternionValueSupported() const
{
    return true;
}

// FUNCTION PC1.2.1 F0x006CCF50 XB1.2.1 ? PC1.2 F0x00967CA0 PC1.1 F0x007262D0 PC1.0 F0x00726530 XB1.0 ?.
NiBlendQuaternionInterpolator::~NiBlendQuaternionInterpolator()
{
}

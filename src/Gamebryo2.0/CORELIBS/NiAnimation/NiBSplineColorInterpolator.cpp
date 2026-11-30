// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineColorInterpolator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasis.h"

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E66C0 XB1.2.1 0x8268FD48 PC1.2 0x009826A0 PC1.1 0x007865A0 PC1.0 0x00786820 XB1.0 ?.
NiBSplineColorInterpolator::NiBSplineColorInterpolator(NiBSplineData* pkData, UInt32 kColorACPHandle, NiBSplineBasisData* pkBasisData) : NiBSplineInterpolator(pkData,
    pkBasisData), m_kColorACPHandle(kColorACPHandle)
{
}

// INIT PC1.2.1 0x00A07620 XB1.2.1 ? PC1.2 0x00A14520 PC1.1 0x009E32A0 PC1.0 0x009D1C70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E668 XB1.2.1 0x82A86DD0 PC1.2 0x00BA93F0 PC1.1 0x00B651CC PC1.0 0x00B4B554 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSplineColorInterpolator, NiBSplineInterpolator);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6860 XB1.2.1 0x8268FE00 PC1.2 0x00982810 PC1.1 0x00786760 PC1.0 0x007869E0 XB1.0 ?.
bool NiBSplineColorInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kColorAValue;
        return true;
    }

    if (NiBSplineData::INVALID_HANDLE != m_kColorACPHandle)
    {
        // Normalize the time to the range of the keys
        float fNormTime = (fTime - m_fStartTime)/(m_fEndTime - m_fStartTime);
        float afValues[4];

        assert(m_spData);
        assert(m_spBasisData);
        m_spData->GetValueDegree3(fNormTime, (float*)afValues, 4, 
            m_spBasisData, m_kColorACPHandle);
        m_kColorAValue = NiColorA(afValues[0], afValues[1], afValues[2], 
            afValues[3]);
    }
    
    kValue = m_kColorAValue;

    m_fLastTime = fTime;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE190 XB1.2.1 ? PC1.2 0x009759B0 PC1.1 0x00727460 PC1.0 0x00787F50 XB1.0 ?.
UInt16 NiBSplineColorInterpolator::GetChannelCount() const
{
    return 1;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6710 XB1.2.1 0x8268E680 PC1.2 0x00981060 PC1.1 F0x00785420 PC1.0 0x00786870 XB1.0 ?.
bool NiBSplineColorInterpolator::GetChannelPosed(UInt16 usChannel) const
{
    if (COLORA == usChannel)
    {
        return (GetControlPointCount(usChannel) <= 0);
    }
    else
    {
        return false;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6740 XB1.2.1 ? PC1.2 0x009826F0 PC1.1 0x007865F0 PC1.0 0x007868A0 XB1.0 ?.
UInt32 NiBSplineColorInterpolator::GetDimension(UInt16 usChannel) const
{
    if (COLORA == usChannel)
        return 4;
    else
        return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E50D0 XB1.2.1 ? PC1.2 0x00981090 PC1.1 F0x00785030 PC1.0 F0x007852F0 XB1.0 ?.
UInt32 NiBSplineColorInterpolator::GetDegree(UInt16 usChannel) const
{
    if (COLORA == usChannel)
        return 3;
    else
        return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6760 XB1.2.1 ? PC1.2 0x00982710 PC1.1 0x00786610 PC1.0 0x007868C0 XB1.0 ?.
UInt32 NiBSplineColorInterpolator::GetControlHandle(UInt16 usChannel) const
{
    switch(usChannel)
    {
        case COLORA:
            return m_kColorACPHandle;
    }
    return NiBSplineData::INVALID_HANDLE;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6780 XB1.2.1 0x8268FCB8 PC1.2 0x00982730 PC1.1 0x00786630 PC1.0 0x007868E0 XB1.0 ?.
void NiBSplineColorInterpolator::SetControlHandle(UInt32 kControlHandle, UInt16 usChannel)
{
    switch(usChannel)
    {
        case COLORA:
            m_kColorACPHandle = kControlHandle;
            break;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6940 XB1.2.1 0x8268FF38 PC1.2 0x009828F0 PC1.1 0x00786840 PC1.0 0x00786AC0 XB1.0 ?.
NiObject* NiBSplineColorInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBSplineColorInterpolator* pkClone = new 
        NiBSplineColorInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E67A0 XB1.2.1 0x8268FCD0 PC1.2 0x00982750 PC1.1 0x00786650 PC1.0 0x00786900 XB1.0 ?.
void NiBSplineColorInterpolator::CopyMembers(NiBSplineColorInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiBSplineInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_kColorAValue = m_kColorAValue;
    pkDest->m_kColorACPHandle = m_kColorACPHandle;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E55C0 XB1.2.1 ? PC1.2 F0x00981190 PC1.1 F0x00786720 PC1.0 0x007869C0 XB1.0 ?.
bool NiBSplineColorInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBSplineInterpolator::RegisterStreamables(kStream) ? true : false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6A00 XB1.2.1 0x826900F0 PC1.2 0x009829B0 PC1.1 0x007868F0 PC1.0 0x00786B70 XB1.0 ?.
bool NiBSplineColorInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBSplineInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBSplineColorInterpolator* pkDest = 
        (NiBSplineColorInterpolator*) pkObject;

    if (m_kColorAValue != pkDest->m_kColorAValue)
    {
        return false;
    }
    if (pkDest->m_kColorACPHandle != m_kColorACPHandle)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E6AC0 XB1.2.1 0x82690220 PC1.2 0x00982A70 PC1.1 0x007869B0 PC1.0 0x00786C30 XB1.0 ?.
void NiBSplineColorInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBSplineInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBSplineColorInterpolator::ms_RTTI
        .GetName()));

    //m_kColorAValue.GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString("m_kColorACPHandle",
        m_kColorACPHandle));
    
}

// FUNCTION PC1.2.1 0x006ED400 XB1.2.1 0x8268FDB0 PC1.2 0x00982390 PC1.1 0x007DF180 PC1.0 0x007DF0E0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6A40 XB1.2.1 0x826901B0 PC1.2 0x009829F0 PC1.1 0x00786930 PC1.0 0x00786BB0 XB1.0 ?.
void NiBSplineColorInterpolator::LoadBinary(NiStream& kStream)
{
    NiBSplineInterpolator::LoadBinary(kStream);

    m_kColorAValue.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_kColorACPHandle);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E67E0 XB1.2.1 0x8268FFF0 PC1.2 0x00982790 PC1.1 0x00786690 PC1.0 0x00786940 XB1.0 ?.
NiObject* NiBSplineColorInterpolator::CreateObject()
{
    return new NiBSplineColorInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6A80 XB1.2.1 0x82690080 PC1.2 0x00982A30 PC1.1 0x00786970 PC1.0 0x00786BF0 XB1.0 ?.
void NiBSplineColorInterpolator::SaveBinary(NiStream& kStream)
{
    NiBSplineInterpolator::SaveBinary(kStream);

    m_kColorAValue.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_kColorACPHandle);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBSplineColorInterpolator::LinkObject(NiStream& kStream)
{
    NiBSplineInterpolator::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006E6B50 XB1.2.1 0x826903B0 PC1.2 0x00982B00 PC1.1 0x00786A40 PC1.0 0x00786CC0 XB1.0 ?.
template <>
void NiBSplineBasis<float, 3>::Compute(float Time, int& OutMin, int& OutMax) const
{
    if (*reinterpret_cast<const int*>(&Time) ==
        *reinterpret_cast<const int*>(&m_fLastTime))
    {
        OutMin = m_iMin;
        OutMax = m_iMax;
        return;
    }
    *reinterpret_cast<int*>(&m_fLastTime) =
        *reinterpret_cast<const int*>(&Time);

    const int iQm3 = m_iQuantity - 3;
    int i;
    if (Time < 1.0f)
        i = 3 + static_cast<int>(Time * iQm3);
    else
        i = m_iQuantity - 1;

    m_iMin = OutMin = i - 3;
    m_iMax = OutMax = i;

    const float fT = static_cast<float>(iQm3) * Time;
    const float oneThird = 1.0f / 3.0f;

    if (m_iQuantity >= 7)
    {
        const int iQm2 = iQm3 + 1;
        const int iQm1 = iQm2 + 1;
        const float fG0 = i > 5 ? static_cast<float>(i - 5) : 0.0f;
        const float fG1 = i > 4 ? static_cast<float>(i - 4) : 0.0f;
        const float fG2 = static_cast<float>(i - 3);
        const float fG3 = static_cast<float>(i - 2);
        const float fG4 = i < iQm2 ?
            static_cast<float>(i - 1) : static_cast<float>(iQm3);
        const float fG5 = i < iQm3 ?
            static_cast<float>(i) : static_cast<float>(iQm3);

        const float fInvG3mG1 = i == 3 ? 1.0f : 0.5f;
        const float fInvG4mG2 = i == iQm1 ? 1.0f : 0.5f;
        const float fInvG3mG0 = i == 3 ? 1.0f :
            (i == 4 ? 0.5f : oneThird);
        const float fInvG4mG1 =
            (i == 3 || i == iQm1) ? 0.5f : oneThird;
        const float fInvG5mG2 = i == iQm1 ? 1.0f :
            (i == iQm2 ? 0.5f : oneThird);

        const float fTmG0 = fT - fG0;
        const float fTmG1 = fT - fG1;
        const float fTmG2 = fT - fG2;
        const float fG3mT = fG3 - fT;
        const float fG4mT = fG4 - fT;
        const float fG5mT = fG5 - fT;
        const float fExpr0 = fG3mT * fInvG3mG1;
        const float fExpr1 = fTmG2 * fInvG4mG2;
        const float fExpr2 = fInvG3mG0 * fG3mT * fExpr0;
        const float fExpr3 = fInvG4mG1 *
            (fTmG1 * fExpr0 + fG4mT * fExpr1);
        const float fExpr4 = fInvG5mG2 * fTmG2 * fExpr1;

        m_afValue[0] = fG3mT * fExpr2;
        m_afValue[1] = fTmG0 * fExpr2 + fG4mT * fExpr3;
        m_afValue[2] = fTmG1 * fExpr3 + fG5mT * fExpr4;
        m_afValue[3] = fTmG2 * fExpr4;
        return;
    }

    if (m_iQuantity == 6)
    {
        if (i == 3)
        {
            const float f1mT = 1.0f - fT;
            const float f2mT = 2.0f - fT;
            const float f3mT = 3.0f - fT;
            const float fHalfT = 0.5f * fT;
            const float f1mTSqr = f1mT * f1mT;
            const float fExpr0 = 0.5f *
                (fT * f1mT + f2mT * fHalfT);
            const float fExpr1 = oneThird * fT * fHalfT;
            m_afValue[0] = f1mT * f1mTSqr;
            m_afValue[1] = fT * f1mTSqr +
                f2mT * fExpr0;
            m_afValue[2] = fT * fExpr0 +
                f3mT * fExpr1;
            m_afValue[3] = fT * fExpr1;
        }
        else if (i == 4)
        {
            const float fTm1 = fT - 1.0f;
            const float f2mT = 2.0f - fT;
            const float f3mT = 3.0f - fT;
            const float fHalfT = 0.5f * fT;
            const float f1mHalfT = 1.0f - fHalfT;
            const float fHalfTm1 = 0.5f * fTm1;
            const float f1mHalfTSqr = f1mHalfT * f1mHalfT;
            const float fExpr = oneThird *
                (fT * f1mHalfT + f3mT * fHalfTm1);
            const float fHalfTm1Sqr = fHalfTm1 * fHalfTm1;
            m_afValue[0] = f2mT * f1mHalfTSqr;
            m_afValue[1] = fT * f1mHalfTSqr +
                f3mT * fExpr;
            m_afValue[2] = fT * fExpr +
                f3mT * fHalfTm1Sqr;
            m_afValue[3] = fTm1 * fHalfTm1Sqr;
        }
        else
        {
            const float fTm1 = fT - 1.0f;
            const float fTm2 = fT - 2.0f;
            const float f3mT = 3.0f - fT;
            const float fHalf3mT = 0.5f * f3mT;
            const float fTm2Sqr = fTm2 * fTm2;
            const float fExpr0 =
                oneThird * f3mT * fHalf3mT;
            const float fExpr1 = 0.5f *
                (fTm1 * fHalf3mT + f3mT * fTm2);
            m_afValue[0] = f3mT * fExpr0;
            m_afValue[1] = fT * fExpr0 +
                f3mT * fExpr1;
            m_afValue[2] = fTm1 * fExpr1 +
                f3mT * fTm2Sqr;
            m_afValue[3] = fTm2 * fTm2Sqr;
        }
        return;
    }

    if (m_iQuantity == 5)
    {
        if (i == 3)
        {
            const float f1mT = 1.0f - fT;
            const float f2mT = 2.0f - fT;
            const float fHalfT = 0.5f * fT;
            const float f1mTSqr = f1mT * f1mT;
            const float fExpr = 0.5f *
                (fT * f1mT + f2mT * fHalfT);
            const float fHalfTSqr = fHalfT * fHalfT;
            m_afValue[0] = f1mT * f1mTSqr;
            m_afValue[1] = fT * f1mTSqr +
                f2mT * fExpr;
            m_afValue[2] = fT * fExpr + f2mT * fHalfTSqr;
            m_afValue[3] = fT * fHalfTSqr;
        }
        else
        {
            const float fTm1 = fT - 1.0f;
            const float f2mT = 2.0f - fT;
            const float fHalfT = 0.5f * fT;
            const float fTm1Sqr = fTm1 * fTm1;
            const float f1mHalfT = 1.0f - fHalfT;
            const float f1mHalfTSqr = f1mHalfT * f1mHalfT;
            const float fExpr = f1mHalfT * (fHalfT + fTm1);
            m_afValue[0] = f2mT * f1mHalfTSqr;
            m_afValue[1] = fT * f1mHalfTSqr +
                f2mT * fExpr;
            m_afValue[2] = fT * fExpr +
                f2mT * fTm1Sqr;
            m_afValue[3] = fTm1 * fTm1Sqr;
        }
        return;
    }

    if (m_iQuantity == 4)
    {
        const float f1mT = 1.0f - fT;
        const float fTSqr = fT * fT;
        const float f1mTSqr = f1mT * f1mT;
        m_afValue[0] = f1mT * f1mTSqr;
        m_afValue[1] = 3.0f * fT * f1mTSqr;
        m_afValue[2] = 3.0f * fTSqr * f1mT;
        m_afValue[3] = fT * fTSqr;
    }
}

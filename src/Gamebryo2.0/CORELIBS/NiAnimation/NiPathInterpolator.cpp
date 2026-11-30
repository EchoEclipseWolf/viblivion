// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPathInterpolator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPathInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <math.h>
#include <string.h>

// INIT PC1.2.1 0x00A05220 XB1.2.1 ? PC1.2 0x00A122A0 PC1.1 0x009E0EA0 PC1.0 0x009CF870 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DD4C XB1.2.1 0x82A86D0C PC1.2 0x00BA8B34 PC1.1 0x00B648D4 PC1.0 0x00B4AC5C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPathInterpolator, NiKeyBasedInterpolator);

namespace
{
// The game build calls the shared NiPosKey copy instead of a local one.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ComputeCoordinateFrame(float time, NiAnimationKey* first,
    NiAnimationKey* second, UInt32 type, NiPoint3& tangent,
    NiPoint3& normal, NiPoint3& binormal, float& curvature)
{
    NiPosKey::CoordinateFrame(time, (NiPosKey*)first, (NiPosKey*)second,
        (NiAnimationKey::KeyType)type, tangent, normal, binormal, curvature);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void MakeAxisRotation(float angle, const NiPoint3& axis, NiMatrix3& result)
{
    float sine = sinf(angle);
    float cosine = cosf(angle);
    float oneMinusCosine = 1.0f - cosine;
    result.SetEntry(0, 0, cosine + axis.x * axis.x * oneMinusCosine);
    result.SetEntry(0, 1, axis.x * axis.y * oneMinusCosine - axis.z * sine);
    result.SetEntry(0, 2, axis.x * axis.z * oneMinusCosine + axis.y * sine);
    result.SetEntry(1, 0, axis.y * axis.x * oneMinusCosine + axis.z * sine);
    result.SetEntry(1, 1, cosine + axis.y * axis.y * oneMinusCosine);
    result.SetEntry(1, 2, axis.y * axis.z * oneMinusCosine - axis.x * sine);
    result.SetEntry(2, 0, axis.z * axis.x * oneMinusCosine - axis.y * sine);
    result.SetEntry(2, 1, axis.z * axis.y * oneMinusCosine + axis.x * sine);
    result.SetEntry(2, 2, cosine + axis.z * axis.z * oneMinusCosine);
}
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006DC1D0 XB1.2.1 0x82684238 PC1.2 0x009787B0 PC1.1 0x0077C220 PC1.0 0x0077C400 XB1.0 ?.
NiPathInterpolator::NiPathInterpolator(NiPosData* pkPathData, NiFloatData* pkPctData) :
    m_spPathData(pkPathData), 
    m_spPctData(pkPctData), 
    m_kRotation(INVALID_QUATERNION),
    m_kPosition(INVALID_POINT3)
{
    m_uFlags = 0;
    m_uiLastPathIdx = 0;
    m_uiLastPctIdx = 0;

    SetAllowFlip(false);
    SetConstVelocity(false);
    SetFollow(false);
    m_fMaxBankAngle = 0.0f;
    m_fSmoothing = 0.0f;
    m_eBankDir = POSITIVE;
    m_sFollowAxis = 0;
    SetFlip(false);
    SetCurveTypeOpen(true);
    m_fMaxCurvature = 0.0f;

    // constant velocity data
    m_pfPartialLength = 0;
    m_fTotalLength = -1.0f;
    SetCVDataNeedsUpdate(true);
    m_fLastTime = -NI_INFINITY;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DAD90 XB1.2.1 ? PC1.2 0x00977370 PC1.1 0x0077AFF0 PC1.0 0x0077B1D0 XB1.0 ?.
UInt32 NiPathInterpolator::GetKeyCount(UInt16 usChannel) const
{
    if (usChannel == 0)
        return m_spPathData ? m_spPathData->GetNumKeys() : 0;
    if (usChannel == 1)
        return m_spPctData ? m_spPctData->GetNumKeys() : 0;
    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DADC0 XB1.2.1 ? PC1.2 0x009773A0 PC1.1 0x0077B020 PC1.0 0x0077B200 XB1.0 ?.
NiAnimationKey::KeyType NiPathInterpolator::GetKeyType(UInt16 usChannel) const
{
    if (usChannel == 0)
    {
        if (!m_spPathData)
            return NiAnimationKey::NOINTERP;
        unsigned int uiNumKeys;
        NiPosKey::KeyType eType;
        unsigned char ucSize;
        m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
        return eType;
    }
    if (usChannel == 1)
    {
        if (!m_spPctData)
            return NiAnimationKey::NOINTERP;
        unsigned int uiNumKeys;
        NiFloatKey::KeyType eType;
        unsigned char ucSize;
        m_spPctData->GetAnim(uiNumKeys, eType, ucSize);
        return eType;
    }
    return NiAnimationKey::NOINTERP;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (PATH -> 0; -else; PERCENTAGE -> 1).
// FUNCTION PC1.2.1 0x006DAAA0 XB1.2.1 ? PC1.2 0x00977120 PC1.1 0x0077ADC0 PC1.0 0x0077AFA0 XB1.0 ?.
NiAnimationKey::KeyContent NiPathInterpolator::GetKeyContent(UInt16 usChannel) const
{
    if (usChannel == 0)
        return NiAnimationKey::POSKEY;
    if (usChannel == 1)
        return NiAnimationKey::FLOATKEY;
    
    assert(usChannel < 2);
    return NiAnimationKey::NUMKEYCONTENTS;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DADF0 XB1.2.1 ? PC1.2 0x009773D0 PC1.1 0x0077B050 PC1.0 0x0077B230 XB1.0 ?.
NiAnimationKey* NiPathInterpolator::GetKeyArray(UInt16 usChannel) const
{
    if (usChannel == 0)
    {
        if (!m_spPathData)
            return 0;
        unsigned int uiNumKeys;
        NiPosKey::KeyType eType;
        unsigned char ucSize;
        return m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
    }
    if (usChannel == 1)
    {
        if (!m_spPctData)
            return 0;
        unsigned int uiNumKeys;
        NiFloatKey::KeyType eType;
        unsigned char ucSize;
        return m_spPctData->GetAnim(uiNumKeys, eType, ucSize);
    }
    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x006DAE20 XB1.2.1 ? PC1.2 0x00977400 PC1.1 0x0077B080 PC1.0 0x0077B260 XB1.0 ?.
UInt8 NiPathInterpolator::GetKeyStride(UInt16 usChannel) const
{
    if (usChannel == 0)
    {
        if (!m_spPathData)
            return 0;

        unsigned int uiNumKeys;
        NiPosKey::KeyType eType;
        unsigned char ucSize;
        m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
        return ucSize; 
    }
    else if (usChannel == 1)
    {
        if (!m_spPctData)
            return 0;
    
        unsigned int uiNumKeys;
        NiFloatKey::KeyType eType;
        unsigned char ucSize;
        m_spPctData->GetAnim(uiNumKeys, eType, ucSize);
        return ucSize; 
    }
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
bool NiPathInterpolator::GetChannelPosed(UInt16 usChannel) const
{
    return false;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DAE50 XB1.2.1 0x82682E88 PC1.2 0x00977430 PC1.1 0x0077B0B0 PC1.0 0x0077B290 XB1.0 ?.
NiPoint3 NiPathInterpolator::GenPathInterp(SInt32 iI1, SInt32 iI2, float fNormTime)
{
    UInt32 count;
    NiAnimationKey::KeyType type;
    UInt8 stride;
    NiAnimationKey* pkPathKeys = static_cast<NiAnimationKey*>(
        GetPathKeys(count, type, stride));
    NiPoint3 kResult;
    NiAnimationKey::GetInterpFunction(NiAnimationKey::POSKEY, type)(fNormTime,
        pkPathKeys->GetKeyAt(iI1, stride), pkPathKeys->GetKeyAt(iI2, stride),
        &kResult);
    return kResult;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DBBC0 XB1.2.1 0x82683AE8 PC1.2 0x009781A0 PC1.1 0x0077BC00 PC1.0 0x0077BDE0 XB1.0 ?.
void NiPathInterpolator::SetConstantVelocityData()
{
    if (!GetCVDataNeedsUpdate())
        return;
    m_fTotalLength = GetTotalPathLength();
    SetCVDataNeedsUpdate(false);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DC2C0 XB1.2.1 0x82684388 PC1.2 0x009788A0 PC1.1 0x0077C300 PC1.0 0x0077C4E0 XB1.0 ?.
bool NiPathInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        if (m_kPosition == INVALID_POINT3)
        {
            kValue.MakeInvalid();
            return false;
        }

        kValue.SetTranslate(m_kPosition);
        if (GetFollow())
            kValue.SetRotate(m_kRotation);
        return true;
    }

    UInt8 ucPctSize;
    NiAnimationKey::KeyType ePctType;
    UInt32 uiNumPctKeys;
    NiFloatKey* pctKeys = 0;
    if (m_spPctData)
    {
        pctKeys = m_spPctData->GetAnim(uiNumPctKeys, ePctType, ucPctSize);
    }
    if (!pctKeys)
        return false;
    UInt32 pathCount;
    NiAnimationKey::KeyType pathType;
    UInt8 pathSize;
    if (!GetPathKeys(pathCount, pathType, pathSize))
        return false;
    float fPct = NiFloatKey::GenInterp(fTime, pctKeys, ePctType, uiNumPctKeys, m_uiLastPctIdx, ucPctSize);
    UInt32 ui1;
    UInt32 ui2;
    float fNormTime;
    GetLoc(fPct, ui1, ui2, fNormTime);
    if (GetFollow())
    {
        NiMatrix3 kRefFrame;
        CalcRefFrame(ui1, ui2, fNormTime, kRefFrame);
        m_kRotation.FromRotation(kRefFrame);
    }
    m_kPosition = GenPathInterp(ui1, ui2, fNormTime);
    kValue.SetTranslate(m_kPosition);
    if (GetFollow())
        kValue.SetRotate(m_kRotation);
    m_fLastTime = fTime;
    return true;
    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiPathInterpolator::IsTransformValueSupported() const
{
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DBBE0 XB1.2.1 0x82683B38 PC1.2 0x009781C0 PC1.1 0x0077BC20 PC1.0 0x0077BE00 XB1.0 ?.
void NiPathInterpolator::GetPercentLoc(float fPercent, UInt32& uiI1, UInt32& uiI2, float& fNormTime)
{
    unsigned int uiNumPathKeys;
    NiPosKey::KeyType ePathType;
    unsigned char ucSize;
    GetPathKeys(uiNumPathKeys, ePathType, ucSize);
    assert(uiNumPathKeys >= 2);

    if (fPercent == 0.0f)
    {
        uiI1 = 0;
        uiI2 = 1;
        fNormTime = 0.0f;
        return;
    }
    else if (fPercent < 0.0f)
    {
        fPercent = NiFmod(fPercent, 1.0f) + 1.0f;
    }

    if (fPercent == 1.0f)
    {
        uiI1 = uiNumPathKeys - 2;
        uiI2 = uiNumPathKeys - 1;
        fNormTime = 1.0f;
        return;
    }
    else if (fPercent > 1.0f)
    {
        fPercent = NiFmod(fPercent, 1.0f);
    }

    // determine which polynomial segment corresponds to fPercent
    float fLength = fPercent*m_fTotalLength;
    float fDist, fTime;
    unsigned int ui0, ui1;
    for (ui0 = 0, ui1 = 1; ui0 < uiNumPathKeys-1; ui0++, ui1++)
    {
        if (fLength <= m_pfPartialLength[ui1])
        {
            // distance along segment
            fDist = fLength-m_pfPartialLength[ui0];
            
            // initial guess for integral upper limit
            fTime = fDist/(m_pfPartialLength[ui1]-m_pfPartialLength[ui0]);
            break;
        }
    }

    // use Newton's method to invert the path length integral
    const int iMaxIterations = 32;
    for (int i = 0; i < iMaxIterations; i++)
    {
        float fDiff = PathLength(ui0, ui1, fTime) - fDist;
        const float fTolerance = 1e-04f;
        if (NiAbs(fDiff) <= fTolerance)
            break;

        // assert: PathSpeed(i0,i1,fTime) != 0
        fTime -= fDiff/PathSpeed(ui0, ui1, fTime);
    }

    uiI1 = ui0;
    uiI2 = ui1;
    fNormTime = fTime;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DBDB0 XB1.2.1 0x82683D60 PC1.2 0x00978390 PC1.1 0x0077BE10 PC1.0 0x0077BFF0 XB1.0 ?.
void NiPathInterpolator::GetLoc(
    float fTime, UInt32& uiI1, UInt32& uiI2, float& fNormTime)
{
    if (GetConstVelocity())
    {
        GetPercentLoc(fTime, uiI1, uiI2, fNormTime);
        m_uiLastPathIdx = uiI1;
        return;
    }

    UInt32 count;
    NiAnimationKey::KeyType type;
    NiPosKey* keys;
    UInt8 stride;
    keys = GetPathKeys(count, type, stride);
    if (fTime <= keys->GetKeyAt(0, stride)->GetTime())
    {
        uiI1 = 0;
        uiI2 = 1;
        fNormTime = 0.0f;
        return;
    }
    if (fTime >= keys->GetKeyAt(count - 1, stride)->GetTime())
    {
        uiI1 = count - 2;
        uiI2 = count - 1;
        fNormTime = 1.0f;
        return;
    }

    bool found = false;
    bool bFirstLoop = true;
    UInt32 i1;
    UInt32 i2;
    for (i1 = m_uiLastPathIdx; i1 < count - 1;)
    {
        if (fTime == keys->GetKeyAt(i1, stride)->GetTime())
        {
            m_uiLastPathIdx = i1;
            i2 = i1 + 1;
            found = true;
            break;
        }
        else if (fTime > keys->GetKeyAt(i1, stride)->GetTime() &&
            fTime < keys->GetKeyAt(i1 + 1, stride)->GetTime())
        {
            m_uiLastPathIdx = i1;
            i2 = i1 + 1;
            found = true;
            break;
        }
        if (i1 == count - 2 && bFirstLoop)
        {
            i1 = 0;
            bFirstLoop = false;
            continue;
        }
        ++i1;
    }
    (void)found;
    fNormTime = (fTime - keys->GetKeyAt(i1, stride)->GetTime()) /
        (keys->GetKeyAt(i2, stride)->GetTime() -
         keys->GetKeyAt(i1, stride)->GetTime());
    uiI1 = i1;
    uiI2 = i2;
}

// GLOBAL PC1.2.1 0x00B3DD30 XB1.2.1 ? PC1.2 0x00BA8B18 PC1.1 0x00B648B8 PC1.0 0x00B4AC40 XB1.0 ? `NiPathInterpolator::CalcRefFrame'::`34'::s_fFourOverPi. Name src: Gamebryo 1.2.2.6
// GLOBAL PC1.2.1 0x00B3DD34 XB1.2.1 ? PC1.2 0x00BA8B1C PC1.1 0x00B648BC PC1.0 0x00B4AC44 XB1.0 ? `NiPathInterpolator::CalcRefFrame'::`34'::$S1. Name src: EXE
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x006DAEB0 XB1.2.1 0x82682F18 PC1.2 0x00977490 PC1.1 0x0077B120 PC1.0 0x0077B300 XB1.0 ?.
void NiPathInterpolator::CalcRefFrame(UInt32 ui1, UInt32 ui2, float fNormTime, NiMatrix3& kRefFrame)
{
    NiMatrix3 kTm = NiMatrix3::IDENTITY;

    unsigned int uiNumPathKeys;
    NiPosKey::KeyType ePathType;
    unsigned char ucSize;
    NiPosKey* pkPathKeys = GetPathKeys(uiNumPathKeys, ePathType, ucSize);

    if (uiNumPathKeys < 2)
    {
        kRefFrame = kTm;
        return;
    }

    NiPoint3 kTangent, kNormal, kBinormal;
    float fCurvature;

    if (GetAllowFlip())
    {
        // calculate coordinate frame as kNormal
        NiPosKey::CoordinateFrame(fNormTime, pkPathKeys->GetKeyAt(ui1, 
            ucSize), pkPathKeys->GetKeyAt(ui2, ucSize), ePathType, kTangent,
            kNormal, kBinormal, fCurvature);

        // This code checks to see if time is within abs(tracking value).
        // If it is, the kNormal is calculated by finding two normals, 
        // one on each side of the control point in question, and weighting
        // their combination to give a single kNormal.  The purpose is to
        // give a result that will smooth any discontinuities in the
        // second derivative that might cause jumping/jerking as a 

        NiPoint3 kTmpTan, kNormal1;
        float fA0, fA1, fCurvature1;

        if (m_fSmoothing)
        {
            if (fNormTime >= 1.0f - m_fSmoothing)
            {
                unsigned int ui2a =
                  (!GetCurveTypeOpen() && ui2 == uiNumPathKeys-1 ? 0 : ui2);
                if (ui2a < uiNumPathKeys-1)
                {
                    fA0 = (1.0f - fNormTime + m_fSmoothing) /
                        (2.0f*m_fSmoothing);
                    fA1 = 1.0f - fA0;

                    NiPosKey::CoordinateFrame(1.0f - m_fSmoothing,
                        pkPathKeys->GetKeyAt(ui1, ucSize),
                        pkPathKeys->GetKeyAt(ui2, ucSize),
                        ePathType, kTmpTan, kNormal, kBinormal, fCurvature);

                    NiPosKey::CoordinateFrame(m_fSmoothing,
                        pkPathKeys->GetKeyAt(ui2a, ucSize),
                        pkPathKeys->GetKeyAt(ui2a + 1, ucSize),
                        ePathType, kTmpTan, kNormal1, kBinormal, fCurvature1);

                    kNormal = fA0*kNormal + fA1*kNormal1;
                    kNormal.Unitize();
                    fCurvature = fA0*fCurvature + fA1*fCurvature1;
                    kBinormal = kTangent.Cross(kNormal);
                }
            }
            else if (fNormTime <= m_fSmoothing)
            {
                unsigned int ui1a =
                  (!GetCurveTypeOpen() && ui1 == 0 ? uiNumPathKeys-1 : ui1);
                if (ui1a >= 1)
                {
                    fA1 = (m_fSmoothing - fNormTime)/(2.0f*m_fSmoothing);
                    fA0 = 1.0f - fA1;

                    NiPosKey::CoordinateFrame(m_fSmoothing,
                        pkPathKeys->GetKeyAt(ui1, ucSize),
                        pkPathKeys->GetKeyAt(ui2, ucSize),
                        ePathType, kTmpTan, kNormal, kBinormal, fCurvature);

                    NiPosKey::CoordinateFrame(1.0f - m_fSmoothing,
                        pkPathKeys->GetKeyAt(ui1a - 1, ucSize),
                        pkPathKeys->GetKeyAt(ui1a, ucSize),ePathType,
                        kTmpTan, kNormal1, kBinormal, fCurvature1);
                    kNormal = fA0*kNormal + fA1*kNormal1;
                    kNormal.Unitize();
                    fCurvature = fA0*fCurvature + fA1*fCurvature1;
                    kBinormal = kTangent.Cross(kNormal);
                }
            }
        }

        // direction
        kTm.SetCol(0, kTangent);
    
        // up
        kTm.SetCol(1, -kNormal);
        
        // right
        kTm.SetCol(2, -kBinormal);
    }
    else
    {
        // calculate the coordinate frame
        NiPosKey::CoordinateFrame(fNormTime, pkPathKeys->GetKeyAt(ui1, 
            ucSize), pkPathKeys->GetKeyAt(ui2, ucSize), ePathType, kTangent,
            kNormal, kBinormal, fCurvature);

        kTm.SetCol(0, kTangent);

        // up
        NiPoint3 up = NiPoint3::UNIT_Z.UnitCross(kTangent);
        kTm.SetCol(1, up);

        NiPoint3 right = kTangent.Cross(up);
        kTm.SetCol(2, right);
    }

    // swap axes if necessary
    if (GetFlip())
    {
        NiPoint3 kTemp;
        // at
        kTm.SetCol(0, -kTangent);

        // up
        kTm.GetCol(1, kTemp);

        kTm.SetCol(1, -kTemp);
    }

    NiPoint3 kTmp, kTmp2;

    switch (m_sFollowAxis)
    {
        case 1:
            kTm.GetCol(0, kTmp);
            kTm.GetCol(1, kTmp2);
            kTm.SetCol(0, -kTmp2);
            kTm.SetCol(1, kTmp);
            break;
        case 2:
            kTm.GetCol(0, kTmp);
            kTm.GetCol(2, kTmp2);
            kTm.SetCol(0, -kTmp2);
            kTm.SetCol(2, kTmp);
            break;
    }

    if (GetBank())
    {
        static float s_fFourOverPi = 4.0f/NI_PI;
        float fBankAmt = float(m_eBankDir)*m_fMaxBankAngle;
        if (fCurvature < m_fMaxCurvature)
            fBankAmt *= s_fFourOverPi*NiATan(fCurvature/m_fMaxCurvature);

        NiMatrix3 kBankMat;
        kBankMat.MakeRotation(fBankAmt, kTangent);
        kTm = kBankMat * kTm;
    }

    kRefFrame = kTm;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DB660 XB1.2.1 ? PC1.2 0x00977C40 PC1.1 - PC1.0 - XB1.0 ?.
float NiPathInterpolator::PathSpeed(SInt32 iI0, SInt32 iI1, float fTime) const
{
    UInt32 count;
    NiAnimationKey::KeyType type;
    UInt8 stride;
    NiAnimationKey* pkPathKeys = static_cast<NiAnimationKey*>(
        GetPathKeys(count, type, stride));
    NiPoint3 derivative;
    NiAnimationKey::GetInterpD1Function(NiAnimationKey::POSKEY, type)(fTime,
        pkPathKeys->GetKeyAt(iI0, stride), pkPathKeys->GetKeyAt(iI1, stride),
        &derivative);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    return derivative.Length();
#else
    return sqrtf(derivative.x * derivative.x +
        derivative.y * derivative.y + derivative.z * derivative.z);
#endif
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DB6F0 XB1.2.1 ? PC1.2 0x00977CD0 PC1.1 0x0077B780 PC1.0 0x0077B960 XB1.0 ?.
float NiPathInterpolator::PathLength(SInt32 iI0, SInt32 iI1, float fTime) const
{
    // Legendre polynomial information for Gaussian quadrature of speed
    // on domain [0,fTime], 0 <= fTime <= 1.
    const int iDegree = 5;
    static float s_afModRoot[iDegree] =
    {
        // Legendre roots mapped to (root+1)/2
        0.046910077f,
        0.230765345f,
        0.5f,
        0.769234655f,
        0.953089922f
    };
    static float s_afModCoeff[iDegree] =
    {
        // original coefficients divided by 2
        0.118463442f,
        0.239314335f,
        0.284444444f,
        0.239314335f,
        0.118463442f
    };

    // Need to transform domain [0,fTime] to [-1,1].  If 0 <= x <= fTime
    // and -1 <= t <= 1, then x = fTime*(t+1)/2.
    float fResult = 0.0f;
    for (int i = 0; i < iDegree; i++)
        fResult += s_afModCoeff[i]*PathSpeed(iI0,iI1,fTime*s_afModRoot[i]);
    fResult *= fTime;

    return fResult;
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x006DBB10 XB1.2.1 0x82683A00 PC1.2 0x009780F0 PC1.1 0x0077BB70 PC1.0 0x0077BD50 XB1.0 ?.
float NiPathInterpolator::GetTotalPathLength() const
{
    if (m_fTotalLength < 0.0f)
    {
        unsigned int uiNumPathKeys;
        NiPosKey::KeyType ePathType;
        unsigned char ucSize;
        GetPathKeys(uiNumPathKeys, ePathType, ucSize);
        assert(uiNumPathKeys >= 1);
        NiFree(m_pfPartialLength);
        m_pfPartialLength = new float[uiNumPathKeys];
        assert(m_pfPartialLength);

        m_pfPartialLength[0] = 0.0f;
        for (unsigned int ui0 = 0, ui1 = 1; ui0 < uiNumPathKeys-1; ui0++,
            ui1++)
        {
            // arc length of curve between knots i0 and i1
            float fLength = PathLength(ui0,ui1,1.0f);
    
            // length of curve between knots 0 and i1
            m_pfPartialLength[ui1] = m_pfPartialLength[ui0] + fLength;
        }
        m_fTotalLength = m_pfPartialLength[uiNumPathKeys-1];
    }
    return m_fTotalLength;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DAAD0 XB1.2.1 0x82682B60 PC1.2 0x00977150 PC1.1 0x0077ADE0 PC1.0 0x0077AFC0 XB1.0 ?.
void NiPathInterpolator::GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const
{
    fBeginKeyTime = NI_INFINITY;
    fEndKeyTime = -NI_INFINITY;

    // Only get range for keys at channel 1 (the percent keys). The key times
    // for the path data must have keys that are timed from 0.0f to 1.0f and
    // do not correspond to actual time.
    unsigned int uiChannel = 1;
    if (GetKeyCount(uiChannel) > 0)
    {
        NiAnimationKey* pkBeginKey = GetKeyAt(0, uiChannel);
        NiAnimationKey* pkEndKey = GetKeyAt(GetKeyCount(uiChannel) - 1,
            uiChannel);
        if(pkBeginKey && pkEndKey)
        {
            if (pkBeginKey->GetTime() < fBeginKeyTime)
                fBeginKeyTime = pkBeginKey->GetTime();
            if (pkEndKey->GetTime() > fEndKeyTime)
                fEndKeyTime = pkEndKey->GetTime();
        }
    }

    if (fBeginKeyTime == NI_INFINITY && fEndKeyTime == -NI_INFINITY)
    {
        fBeginKeyTime = 0.0f;
        fEndKeyTime = 0.0f;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DB760 XB1.2.1 ? PC1.2 0x00977D40 PC1.1 0x0077B840 PC1.0 0x0077BA20 XB1.0 ?.
void NiPathInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    // m_spPathData must have keys that are timed from 0.0f to 1.0f, so
    // it should NOT have GuaranteeKeysAtStartAndEnd called on it.

    if (m_spPctData)
    {
        m_spPctData->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiFloatDataPtr -> NiPointer<NiFloatData>).
// FUNCTION PC1.2.1 0x006DB790 XB1.2.1 0x82683660 PC1.2 0x00977D70 PC1.1 0x0077B850 PC1.0 0x0077BA30 XB1.0 ?.
NiInterpolator* NiPathInterpolator::GetSequenceInterpolator(float fStartTime, float fEndTime)
{
    NiPathInterpolator* pkSeqInterp = (NiPathInterpolator*)
        NiKeyBasedInterpolator::GetSequenceInterpolator(fStartTime, fEndTime);
    if (m_spPctData)
    {
        NiPointer<NiFloatData> spNewPctData = m_spPctData->GetSequenceData(
            fStartTime, fEndTime);
        pkSeqInterp->SetPctData(spNewPctData);
        pkSeqInterp->m_uiLastPctIdx = 0;
    }

    return pkSeqInterp;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DC6A0 XB1.2.1 ? PC1.2 0x00978C80 PC1.1 0x0077C720 PC1.0 0x0077C900 XB1.0 ?.
NiObject* NiPathInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiPathInterpolator* pkCtrl = new NiPathInterpolator;
    CopyMembers(pkCtrl, kCloning);
    return pkCtrl;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DC480 XB1.2.1 0x826845C0 PC1.2 0x00978A60 PC1.1 0x0077C4C0 PC1.0 0x0077C6A0 XB1.0 ?.
void NiPathInterpolator::CopyMembers(NiPathInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;

    // NOTE.  By calling CreateClone() rather than passing m_spPathData &
    // m_spPctData directly, this allows any change in what "clone" means to
    // be encapsulated by the CreateClone() call and does not require 
    // changing the code here.
    if (m_spPathData)
    {
        pkDest->SetPathData((NiPosData*)m_spPathData->CreateClone(
            kCloning));
    }

    if (m_spPctData)
    {
        pkDest->SetPctData((NiFloatData*)m_spPctData->CreateClone(
            kCloning));
    }

    pkDest->SetAllowFlip(GetAllowFlip());
    pkDest->SetBank(GetBank());
    pkDest->SetBankDir(GetBankDir());
    pkDest->SetConstVelocity(GetConstVelocity());
    pkDest->SetFollow(GetFollow());
    pkDest->SetMaxBankAngle(GetMaxBankAngle());
    pkDest->SetSmoothing(GetSmoothing());
    pkDest->SetFollowAxis(GetFollowAxis());
    pkDest->SetFlip(GetFlip());
    pkDest->SetCurveTypeOpen(GetCurveTypeOpen());

    if (m_pfPartialLength != NULL)
    {
        unsigned int uiNumPathKeys;
        NiPosKey::KeyType ePathType;
        unsigned char ucSize;
        GetPathKeys(uiNumPathKeys, ePathType, ucSize);
        assert(uiNumPathKeys > 0);
        pkDest->m_pfPartialLength = new float[uiNumPathKeys];
        assert(pkDest->m_pfPartialLength != NULL);
        memcpy(pkDest->m_pfPartialLength, m_pfPartialLength, 
            sizeof(m_pfPartialLength[0]) * uiNumPathKeys);
    }

    pkDest->m_fTotalLength = m_fTotalLength;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DB850 XB1.2.1 0x82682C78 PC1.2 0x00977E30 PC1.1 0x0077B930 PC1.0 0x0077BB10 XB1.0 ?.
void NiPathInterpolator::ProcessClone(NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::ProcessClone(kCloning);

    if (m_spPathData)
    {
        m_spPathData->ProcessClone(kCloning);
    }

    if (m_spPctData)
    {
        m_spPctData->ProcessClone(kCloning);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DC5E0 XB1.2.1 0x826847B8 PC1.2 0x00978BC0 PC1.1 0x0077C670 PC1.0 0x0077C850 XB1.0 ?.
NiObject* NiPathInterpolator::CreateObject()
{
    return new NiPathInterpolator;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DAC80 XB1.2.1 0x82682D80 PC1.2 0x00977260 PC1.1 0x0077AEF0 PC1.0 0x0077B0D0 XB1.0 ?.
NiPathInterpolator::~NiPathInterpolator()
{
    m_spPathData = 0;
    m_spPctData = 0;
    delete[] m_pfPartialLength;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0074F830 XB1.2.1 ? PC1.2 0x00977110 PC1.1 0x0077ADB0 PC1.0 0x0077AF90 XB1.0 ?.
UInt16 NiPathInterpolator::GetKeyChannelCount() const
{
    return 2;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DBF20 XB1.2.1 0x82683EE8 PC1.2 0x00978500 PC1.1 0x0077BF90 PC1.0 0x0077C170 XB1.0 ?.
void NiPathInterpolator::LoadBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uFlags);
    NiStreamLoadEnum(kStream, m_eBankDir);
    NiStreamLoadBinary(kStream, m_fMaxBankAngle);
    NiStreamLoadBinary(kStream, m_fSmoothing);
    NiStreamLoadBinary(kStream, m_sFollowAxis);

    kStream.ReadLinkID();   // m_spPathData
    kStream.ReadLinkID();   // m_spPctData
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DC000 XB1.2.1 0x82683FE0 PC1.2 0x009785E0 PC1.1 0x0077C060 PC1.0 0x0077C240 XB1.0 ?.
void NiPathInterpolator::LinkObject(NiStream& kStream)
{
    NiKeyBasedInterpolator::LinkObject(kStream);

    m_spPathData = (NiPosData*)kStream.GetObjectFromLinkID();

    m_spPctData = (NiFloatData*)kStream.GetObjectFromLinkID();

    // Update constant velocity data.
    SetCVDataNeedsUpdate(true);
    if (GetConstVelocity())
        SetConstantVelocityData();

    // approximate the maximum curvature of path
    unsigned int uiNumPathKeys;
    NiPosKey::KeyType ePathType;
    unsigned char ucSize;
    NiPosKey* pkPathKeys = GetPathKeys(uiNumPathKeys, ePathType, ucSize);
    if (uiNumPathKeys > 0)
    {
        NiPosKey::CurvatureFunction pfnCF;
        pfnCF = NiPosKey::GetCurvatureFunction(ePathType);
        m_fMaxCurvature = pfnCF((NiAnimationKey*) pkPathKeys, uiNumPathKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DB890 XB1.2.1 0x82682CF0 PC1.2 0x00977E70 PC1.1 0x0077B960 PC1.0 0x0077BB40 XB1.0 ?.
bool NiPathInterpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
        return false;
    
    if (m_spPathData)
        m_spPathData->RegisterStreamables(kStream);

    if (m_spPctData)
        m_spPctData->RegisterStreamables(kStream);
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DC0F0 XB1.2.1 0x826840B0 PC1.2 0x009786D0 PC1.1 0x0077C150 PC1.0 0x0077C330 XB1.0 ?.
void NiPathInterpolator::SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);

    NiStreamSaveEnum(kStream, m_eBankDir);
    NiStreamSaveBinary(kStream, m_fMaxBankAngle);
    NiStreamSaveBinary(kStream, m_fSmoothing);
    NiStreamSaveBinary(kStream, m_sFollowAxis);

    kStream.SaveLinkID(m_spPathData);
    kStream.SaveLinkID(m_spPctData);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DB8D0 XB1.2.1 0x82683738 PC1.2 0x00977EB0 PC1.1 0x0077B9A0 PC1.0 0x0077BB80 XB1.0 ?.
bool NiPathInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiKeyBasedInterpolator::IsEqual(pkObject))
        return false;

    NiPathInterpolator* pkDest = (NiPathInterpolator*) pkObject;

    if ((m_spPathData && !pkDest->m_spPathData) ||
        (!m_spPathData && pkDest->m_spPathData) ||
        (m_spPathData && !m_spPathData->IsEqual(pkDest->m_spPathData)))
    {
        return false;
    }

    if ((m_spPctData && !pkDest->m_spPctData) ||
        (!m_spPctData && pkDest->m_spPctData) ||
        (m_spPctData && !m_spPctData->IsEqual(pkDest->m_spPctData)))
    {
        return false;
    }

    if ((m_pfPartialLength && !pkDest->m_pfPartialLength)
    ||   (!m_pfPartialLength && pkDest->m_pfPartialLength))
    {
        return false;
    }

    if (m_pfPartialLength)
    {
        unsigned int uiNumPathKeys;
        NiPosKey::KeyType ePathType;
        unsigned char ucPathSize;
        GetPathKeys(uiNumPathKeys, ePathType, ucPathSize);
        
        unsigned int uiCount = uiNumPathKeys*sizeof(float);
        if (memcmp(m_pfPartialLength,pkDest->m_pfPartialLength,uiCount) != 0)
            return false;
    }

    if (m_fTotalLength != pkDest->m_fTotalLength ||
        GetCVDataNeedsUpdate() != pkDest->GetCVDataNeedsUpdate() ||
        GetCurveTypeOpen() != pkDest->GetCurveTypeOpen() ||
        m_eBankDir != pkDest->m_eBankDir ||
        GetAllowFlip() != pkDest->GetAllowFlip() ||
        GetBank() != pkDest->GetBank() ||
        GetConstVelocity() != pkDest->GetConstVelocity() ||
        GetFollow() != pkDest->GetFollow() ||
        m_fMaxBankAngle != pkDest->m_fMaxBankAngle ||
        m_fSmoothing != pkDest->m_fSmoothing ||
        m_sFollowAxis != pkDest->m_sFollowAxis ||
        GetFlip() != pkDest->GetFlip())
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006DC650 XB1.2.1 0x826841C0 PC1.2 0x00978C30 PC1.1 0x0077C6D0 PC1.0 0x0077C8B0 XB1.0 ?.
void NiPathInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiKeyBasedInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPathInterpolator::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x006DBAF0 XB1.2.1 0x826839B0 PC1.2 0x009780D0 PC1.1 0x0077BB50 PC1.0 0x0077BD30 XB1.0 ?.

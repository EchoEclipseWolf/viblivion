// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBound.cpp).
#include <cstring>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphere.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include <string.h>

float NiBound::ms_fTolerance = 1e-06f;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716EA0 XB1.2.1 0x8260C320 PC1.2 0x008E2810 PC1.1 F0x006BBC60 PC1.0 0x0072A490 XB1.0 ?.
void NiBound::LoadBinary(NiStream& kStream)
{
    m_kCenter.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fRadius);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716EE0 XB1.2.1 0x828A1130 PC1.2 0x008F5A20 PC1.1 0x0072A240 PC1.0 0x0072A4D0 XB1.0 ?.
void NiBound::SaveBinary(NiStream& kStream)
{
    m_kCenter.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fRadius);
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// 1.2 change: moved out of line; before 1.2 it is an inline in NiBound.h.
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0047DA70 XB1.2.1 ? PC1.2 0x0047D8A0 PC1.1 0x00476310 PC1.0 0x004763A0 XB1.0 ?.
int NiBound::WhichSide(const NiPlane& kPlane) const
{
    float fDistance = kPlane.Distance(m_kCenter);

    if (fDistance <= -m_fRadius)
        return NiPlane::NEGATIVE_SIDE;
    else if (fDistance >= m_fRadius)
        return NiPlane::POSITIVE_SIDE;
    else
        return NiPlane::NO_SIDE;
}
#endif

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiBound::TestIntersect(float fTime, 
    const NiBound& kB0, const NiPoint3& kV0, 
    const NiBound& kB1, const NiPoint3& kV1)
{
    NiPoint3 kDeltaV = kV1 - kV0;
    float fA = kDeltaV.SqrLength();
    NiPoint3 kDeltaC = kB1.GetCenter() - kB0.GetCenter();
    float fC = kDeltaC.SqrLength();
    float fRadiusSum = kB0.GetRadius() + kB1.GetRadius();
    float fRadiusSumSqr = fRadiusSum * fRadiusSum;

    if (fA > 0.0f)
    {
        float fB = kDeltaC.Dot(kDeltaV);
        if (fB <= 0.0f)
        {
            if (-fTime * fA <= fB)
                return fA * fC - fB * fB <= fA * fRadiusSumSqr;
            else
                return fTime * (fTime * fA + 2.0f * fB) + fC <= fRadiusSumSqr;
        }
    }

    return fC <= fRadiusSumSqr;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiBound::FindIntersect(float fTime, 
    const NiBound& kB0, const NiPoint3& kV0, 
    const NiBound& kB1, const NiPoint3& kV1, float& fIntrTime, 
    NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, 
    NiPoint3& kNormal1)
{
    // compute the theoretical first time and point of contact

    NiPoint3 kDeltaV = kV1 - kV0;
    float fA = kDeltaV.SqrLength();
    NiPoint3 kDeltaC = kB1.GetCenter() - kB0.GetCenter();
    float fC = kDeltaC.SqrLength();
    float fRadiusSum = kB0.GetRadius() + kB1.GetRadius();
    float fRadiusSumSqr = fRadiusSum * fRadiusSum;

    if (fA > 0.0f)
    {
        float fB = kDeltaC.Dot(kDeltaV);
        if (fB <= 0.0f)
        {
            if (-fTime * fA <= fB
                || fTime * (fTime * fA + 2.0f * fB) + fC <= fRadiusSumSqr)
            {
                float fCDiff = fC - fRadiusSumSqr;
                float fDiscr = fB * fB - fA * fCDiff;
                if (fDiscr >= 0.0f)
                {
                    if (fCDiff <= 0.0f)
                    {
                        // spheres are already intersecting, use midpoint
                        // of segment connecting centers
                        fIntrTime = 0.0f;
                        kIntrPt = 0.5f*(kB0.GetCenter()+kB1.GetCenter());

                        if (bCalcNormals)
                        {
                            kNormal0 = kDeltaC;
                            kNormal0.Unitize();
                            kNormal1 = -kNormal0;
                        }
                    }
                    else
                    {
                        // first time of contact is in [0, tmin]
                        fIntrTime = -(fB+NiSqrt(fDiscr))/fA;

                        // clamp to handle floating point round-off errors
                        if (fIntrTime < 0.0f)
                            fIntrTime = 0.0f;
                        else if (fIntrTime > fTime)
                            fIntrTime = fTime;

                        NiPoint3 kCenDiff = kDeltaC + fIntrTime*kDeltaV;

                        kIntrPt = kB0.GetCenter() + fIntrTime*kV0 +
                            (kB0.GetRadius()/fRadiusSum)*kCenDiff;

                        if (bCalcNormals)
                        {
                            kNormal0 = kCenDiff;
                            kNormal0.Unitize();
                            kNormal1 = -kNormal0;
                        }
                    }
                    return true;
                }
            }
            return false;
        }
    }

    if (fC <= fRadiusSumSqr)
    {
        // spheres are already intersecting, use midpoint of segment
        // connecting centers
        fIntrTime = 0.0f;
        kIntrPt = 0.5f*(kB0.GetCenter()+kB1.GetCenter());

        if (bCalcNormals)
        {
            kNormal0 = kDeltaC;
            kNormal0.Unitize();
            kNormal1 = -kNormal0;
        }
        return true;
    }

    return false;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0072A040 XB1.2.1 0x82620EB8 PC1.2 0x008F59C0 PC1.1 0x007494F0 PC1.0 0x00749590 XB1.0 ?.
char* NiBound::GetViewerString(const char* pPrefix) const
{
    unsigned int uiLen = strlen(pPrefix) + 65;
    char* pString = NiAlloc(char, uiLen);
    NiSprintf(pString, uiLen, "%s = (%g, %g, %g) , %g", pPrefix, m_kCenter.x, 
        m_kCenter.y, m_kCenter.z, m_fRadius);
    return pString;
}

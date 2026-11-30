// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiDistSegPgm.cpp).
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBox.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoxBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSegment.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSqrDistance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096FBB0 XB1.2.1 ? PC1.2 0x006D0EF0 PC1.1 0x006B6640 PC1.0 0x006B64B0 XB1.0 ?.
float NiSqrDistance::Compute(const NiPoint3& kPnt, const NiSegment& kSeg, float& fSegParam)
{
    NiPoint3 kDiff = kPnt - kSeg.m_kOrigin;
    fSegParam = kSeg.m_kDirection.Dot(kDiff);

    if (fSegParam <= 0.0f)
    {
        fSegParam = 0.0f;
    }
    else
    {
        float fLenSqr = kSeg.m_kDirection.SqrLength();
        if (fSegParam >= fLenSqr)
        {
            fSegParam = 1.0f;
            kDiff -= kSeg.m_kDirection;
        }
        else
        {
            fSegParam /= fLenSqr;
            kDiff -= fSegParam * kSeg.m_kDirection;
        }
    }

    return kDiff.SqrLength();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096FCD0 XB1.2.1 0x8289C420 PC1.2 0x006D1010 PC1.1 0x006B6730 PC1.0 0x006B65A0 XB1.0 ?.
float NiSqrDistance::Compute(const NiSegment& kSeg0, const NiSegment& kSeg1, float& fSeg0Param, float& fSeg1Param)
{
    const float fTolerance = 1e-06f;
    float fTmp;

    NiPoint3 kDiff = kSeg0.m_kOrigin - kSeg1.m_kOrigin;
    float fA = kSeg0.m_kDirection.Dot(kSeg0.m_kDirection);
    float fB = -(kSeg0.m_kDirection.Dot(kSeg1.m_kDirection));
    float fC = kSeg1.m_kDirection.Dot(kSeg1.m_kDirection);
    float fD = kSeg0.m_kDirection.Dot(kDiff);
    float fE = -(kSeg1.m_kDirection.Dot(kDiff));
    float fF = kDiff.Dot(kDiff);

    // fA*fC-fB*fB = |Cross(Dir0, Dir1)|^2 >= 0
    float fDet = NiAbs(fA * fC - fB * fB); 

    if (kSeg0.m_kDirection.Cross(kSeg1.m_kDirection).SqrLength() > fTolerance)
    {
        // line segments are not parallel
        fSeg0Param = fB * fE - fC * fD;
        fSeg1Param = fB * fD - fA * fE;
        
        if (fSeg0Param >= 0)
        {
            if (fSeg0Param <= fDet)
            {
                if (fSeg1Param >= 0)
                {
                    if (fSeg1Param <= fDet)  // region 0 (interior)
                    {
                        // minimum at two interior points of 3D lines
                        float fInvDet = 1.0f / fDet;
                        fSeg0Param *= fInvDet;
                        fSeg1Param *= fInvDet;
                        return NiAbs(fSeg0Param * (fA * fSeg0Param + fB 
                            * fSeg1Param + 2 * fD) + fSeg1Param * (fB 
                            * fSeg0Param + fC * fSeg1Param + 2 * fE) + fF);
                    }
                    else  // region 3 (side)
                    {
                        fSeg1Param = 1;
                        fTmp = fB + fD;
                        if (fTmp >= 0)
                        {
                            fSeg0Param = 0;
                            return NiAbs(fC + 2 * fE + fF);
                        }
                        else if (-fTmp >= fA)
                        {
                            fSeg0Param = 1;
                            return NiAbs(fA + fC + fF + 2 * (fE + fTmp));
                        }
                        else
                        {
                            fSeg0Param = -fTmp / fA;
                            return NiAbs(fTmp * fSeg0Param + fC + 2 * fE 
                                + fF);
                        }
                    }
                }
                else  // region 7 (side)
                {
                    fSeg1Param = 0;
                    if (fD >= 0)
                    {
                        fSeg0Param = 0;
                        return NiAbs(fF);
                    }
                    else if (-fD >= fA)
                    {
                        fSeg0Param = 1;
                        return NiAbs(fA + 2 * fD + fF);
                    }
                    else
                    {
                        fSeg0Param = -fD / fA;
                        return NiAbs(fD * fSeg0Param + fF);
                    }
                }
            }
            else
            {
                if (fSeg1Param >= 0)
                {
                    if (fSeg1Param <= fDet)  // region 1 (side)
                    {
                        fSeg0Param = 1;
                        fTmp = fB + fE;
                        if (fTmp >= 0)
                        {
                            fSeg1Param = 0;
                            return NiAbs(fA + 2 * fD + fF);
                        }
                        else if (-fTmp >= fC)
                        {
                            fSeg1Param = 1;
                            return NiAbs(fA + fC + fF + 2 * (fD + fTmp));
                        }
                        else
                        {
                            fSeg1Param = -fTmp / fC;
                            return NiAbs(fTmp * fSeg1Param + fA + 2 * fD 
                                + fF);
                        }
                    }
                    else  // region 2 (corner)
                    {
                        fTmp = fB + fD;
                        if (-fTmp <= fA)
                        {
                            fSeg1Param = 1;
                            if (fTmp >= 0)
                            {
                                fSeg0Param = 0;
                                return NiAbs(fC + 2 * fE + fF);
                            }
                            else
                            {
                                 fSeg0Param = -fTmp / fA;
                                 return NiAbs(fTmp * fSeg0Param + fC + 2 
                                     * fE + fF);
                            }
                        }
                        else
                        {
                            fSeg0Param = 1;
                            fTmp = fB + fE;
                            if (-fTmp >= fC)
                            {
                                fSeg1Param = 1;
                                return NiAbs(fA + fC + fF + 2 * (fD + fTmp));
                            }
                            else if (fTmp > 0)
                            {
                                fSeg1Param = 0;
                                return NiAbs(fA + 2 * fD + fF);
                            }
                            else
                            {
                                fSeg1Param = -fTmp / fC;
                                return NiAbs(fTmp * fSeg1Param + fA + 2 * fD 
                                    + fF);
                            }
                        }
                    }
                }
                else  // region 8 (corner)
                {
                    if (-fD < fA)
                    {
                        fSeg1Param = 0;
                        if (fD >= 0)
                        {
                            fSeg0Param = 0;
                            return NiAbs(fF);
                        }
                        else
                        {
                            fSeg0Param = -fD / fA;
                            return NiAbs(fD * fSeg0Param + fF);
                        }
                    }
                    else
                    {
                        fSeg0Param = 1;
                        fTmp = fB + fE;
                        if (fTmp >= 0)
                        {
                            fSeg1Param = 0;
                            return NiAbs(fA + 2 * fD + fF);
                        }
                        else if (-fTmp >= fC)
                        {
                            fSeg1Param = 1;
                            return NiAbs(fA + fC + fF + 2 * (fD + fTmp));
                        }
                        else
                        {
                            fSeg1Param = -fTmp / fC;
                            return NiAbs(fTmp * fSeg1Param + fA + 2 * fD 
                                + fF);
                        }
                    }
                }
            }
        }
        else 
        {
            if (fSeg1Param >= 0)
            {
                if (fSeg1Param <= fDet)  // region 5 (side)
                {
                    fSeg0Param = 0;
                    if (fE >= 0)
                    {
                        fSeg1Param = 0;
                        return NiAbs(fF);
                    }
                    else if (-fE >= fC)
                    {
                        fSeg1Param = 1;
                        return NiAbs(fC + 2 * fE + fF);
                    }
                    else
                    {
                        fSeg1Param = -fE / fC;
                        return NiAbs(fE * fSeg1Param + fF);
                    }
                }
                else  // region 4 (corner)
                {
                    fTmp = fB + fD;
                    if (fTmp < 0)
                    {
                        fSeg1Param = 1;
                        if (-fTmp >= fA)
                        {
                            fSeg0Param = 1;
                            return NiAbs(fA + fC + fF + 2 * (fE + fTmp));
                        }
                        else
                        {
                            fSeg0Param = -fTmp / fA;
                            return NiAbs(fTmp * fSeg0Param + fC + 2 * fE 
                                + fF);
                        }
                    }
                    else
                    {
                        fSeg0Param = 0;
                        fTmp = fC + fE;
                        if (fTmp <= 0)
                        {
                            fSeg1Param = 1;
                            return NiAbs(fC + 2 * fE + fF);
                        }
                        else if (fE >= 0)
                        {
                            fSeg1Param = 0;
                            return NiAbs(fF);
                        }
                        else
                        {
                            fSeg1Param = -fE / fC;
                            return NiAbs(fE * fSeg1Param + fF);
                        }
                    }
                }
            }
            else   // region 6 (corner)
            {
                if (fD < 0)
                {
                    fSeg1Param = 0;
                    if (-fD >= fA)
                    {
                        fSeg0Param = 1;
                        return NiAbs(fA + 2 * fD + fF);
                    }
                    else
                    {
                        fSeg0Param = -fD / fA;
                        return NiAbs(fD * fSeg0Param + fF);
                    }
                }
                else
                {
                    fSeg0Param = 0;
                    if (fE >= 0)
                    {
                        fSeg1Param = 0;
                        return NiAbs(fF);
                    }
                    else if (-fE >= fC)
                    {
                        fSeg1Param = 1;
                        return NiAbs(fC + 2 * fE + fF);
                    }
                    else
                    {
                        fSeg1Param = -fE / fC;
                        return NiAbs(fE * fSeg1Param + fF);
                    }
                }
            }
        }
    }
    else
    {
        // line segments are parallel
        if (fB > 0)
        {
            // direction vectors form an obtuse angle
            if (fD >= 0)
            {
                fSeg0Param = 0;
                fSeg1Param = 0;
                return NiAbs(fF);
            }
            else if (-fD <= fA)
            {
                fSeg0Param = -fD / fA;
                fSeg1Param = 0;
                return NiAbs(fD * fSeg0Param + fF);
            }
            else
            {
                fSeg0Param = 1;
                fTmp = fA + fD;
                if (-fTmp >= fB)
                {
                    fSeg1Param = 1;
                    return NiAbs(fA + fC + fF + 2 * (fB + fD + fE));
                }
                else
                {
                    fSeg1Param = -fTmp / fB;
                    return NiAbs(fA + 2 * fD + fF + fSeg1Param * (fC 
                        * fSeg1Param + 2 * (fB + fE)));
                }
            }
        }
        else
        {
            // direction vectors form an acute angle
            if (-fD >= fA)
            {
                fSeg0Param = 1;
                fSeg1Param = 0;
                return NiAbs(fA + 2 * fD + fF);
            }
            else if (fD <= 0)
            {
                fSeg0Param = -fD / fA;
                fSeg1Param = 0;
                return NiAbs(fD * fSeg0Param + fF);
            }
            else
            {
                fSeg0Param = 0;
                if (fD >= -fB)
                {
                    fSeg1Param = 1;
                    return NiAbs(fC + 2 * fE + fF);
                }
                else
                {
                    fSeg1Param = -fD / fB;
                    return NiAbs(fF + fSeg1Param * (2 * fE 
                        + fC * fSeg1Param));
                }
            }
        }
    }
}

// Gamebryo 2.3.0.1 NiDistSegTri.cpp helper.
#define COMPARE_MIN(fTmpMinD, fMinD, fTmpSeg, fSeg, fTmpTri0, fTri0, \
    fTmpTri1, fTri1) \
{ \
    if(fTmpMinD<fMinD) \
    { \
        fMinD=fTmpMinD; \
        fSeg=fTmpSeg; \
        fTri0=fTmpTri0; \
        fTri1=fTmpTri1; \
    } \
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00974C80 XB1.2.1 ? PC1.2 0x006D6110 PC1.1 0x006BADB0 PC1.0 0x006BAC20 XB1.0 ?.
float NiSqrDistance::Compute(const NiPoint3& kPoint, const NiBox& kBox, float& fBoxParam0, float& fBoxParam1, float& fBoxParam2)
{
    float fSqrDistance = 0.0f;

    // Compute the squared distance in the box's coordinate system.
    NiPoint3 kDiff = kPoint - kBox.m_kCenter, kClosest;
    for (int i = 0; i < 3; i++)
    {
        float fDelta;
        kClosest[i] = kDiff.Dot(kBox.m_akAxis[i]);
        if (kClosest[i] < -kBox.m_afExtent[i])
        {
            fDelta = kClosest[i] + kBox.m_afExtent[i];
            fSqrDistance += fDelta*fDelta;
            kClosest[i] = -kBox.m_afExtent[i];
        }
        else if (kClosest[i] > kBox.m_afExtent[i])
        {
            fDelta = kClosest[i] - kBox.m_afExtent[i];
            fSqrDistance += fDelta*fDelta;
            kClosest[i] = kBox.m_afExtent[i];
        }
    }

    fBoxParam0 = kClosest[0];
    fBoxParam1 = kClosest[1];
    fBoxParam2 = kClosest[2];

    return fSqrDistance;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00975DF0 XB1.2.1 ? PC1.2 0x006D7280 PC1.1 0x006BBCA0 PC1.0 0x006BBB20 XB1.0 ?.
float NiSqrDistance::Compute(const NiPoint3& kPnt, const NiTrigon& kTri, float& fTriParam0, float& fTriParam1)
{
    NiPoint3 kDiff = kTri.m_kOrigin - kPnt;
    float fA = kTri.m_kEdge0.Dot(kTri.m_kEdge0);
    float fB = kTri.m_kEdge0.Dot(kTri.m_kEdge1);
    float fC = kTri.m_kEdge1.Dot(kTri.m_kEdge1);
    float fD = kDiff.Dot(kTri.m_kEdge0);
    float fE = kDiff.Dot(kTri.m_kEdge1);
    float fF = kDiff.Dot(kDiff);
    float fDet = NiAbs(fA * fC - fB * fB);  // = |Cross(e0, e1)|^2 >= 0
    // fA-2*fB+fC = Dot(e0, e0)-2*Dot(e0, e1)+Dot(e1, e1) = |e0-e1|^2 > 0

    fTriParam0 = fB * fE - fC * fD;
    fTriParam1 = fB * fD - fA * fE;

    if (fTriParam0 + fTriParam1 <= fDet)
    {
        if (fTriParam0 < 0.0f)
        {
            if (fTriParam1 < 0.0f)  // region 4
            {
                if (fD < 0.0f)
                {
                    fTriParam1 = 0.0f;
                    if (-fD >= fA)
                    {
                        fTriParam0 = 1.0f;
                        return NiAbs(fA + 2.0f * fD + fF);
                    }
                    else
                    {
                        fTriParam0 = -fD / fA;
                        return NiAbs(fD * fTriParam0 + fF);
                    }
                }
                else
                {
                    fTriParam0 = 0.0f;
                    if (fE >= 0.0f)
                    {
                        fTriParam1 = 0.0f;
                        return NiAbs(fF);
                    }
                    else if (-fE >= fC)
                    {
                        fTriParam1 = 1.0f;
                        return NiAbs(fC + 2.0f * fE + fF);
                    }
                    else
                    {
                        fTriParam1 = -fE / fC;
                        return NiAbs(fE * fTriParam1 + fF);
                    }
                }
            }
            else  // region 3
            {
                fTriParam0 = 0.0f;
                if (fE >= 0.0f)
                {
                    fTriParam1 = 0.0f;
                    return NiAbs(fF);
                }
                else if (-fE >= fC)
                {
                    fTriParam1 = 1.0f;
                    return NiAbs(fC + 2.0f * fE + fF);
                }
                else
                {
                    fTriParam1 = -fE / fC;
                    return NiAbs(fE * fTriParam1 + fF);
                }
            }
        }
        else if (fTriParam1 < 0.0f)  // region 5
        {
            fTriParam1 = 0.0f;
            if (fD >= 0.0f)
            {
                fTriParam0 = 0.0f;
                return NiAbs(fF);
            }
            else if (-fD >= fA)
            {
                fTriParam0 = 1.0f;
                return NiAbs(fA + 2.0f * fD + fF);
            }
            else
            {
                fTriParam0 = -fD / fA;
                return NiAbs(fD * fTriParam0 + fF);
            }
        }
        else  // region 0
        {
            // minimum at interior point
            float fInvDet = 1.0f / fDet;
            fTriParam0 *= fInvDet;
            fTriParam1 *= fInvDet;
            return NiAbs(fTriParam0 * (fA * fTriParam0 + fB * fTriParam1 
                + 2 * fD) + fTriParam1 * (fB * fTriParam0 + fC * fTriParam1
                + 2 * fE) + fF);
        }
    }
    else
    {
        float fTmp0;
        float fTmp1;
        float fNumer;
        float fDenom;

        if (fTriParam0 < 0.0f)  // region 2
        {
            fTmp0 = fB + fD;
            fTmp1 = fC + fE;
            if (fTmp1 > fTmp0)
            {
                fNumer = fTmp1 - fTmp0;
                fDenom = fA - 2.0f * fB + fC;
                if (fNumer >= fDenom)
                {
                    fTriParam0 = 1.0f;
                    fTriParam1 = 0.0f;
                    return NiAbs(fA + 2.0f * fD + fF);
                }
                else
                {
                    fTriParam0 = fNumer / fDenom;
                    fTriParam1 = 1.0f - fTriParam0;
                    return NiAbs(fC + 2.0f * fE + fF - fNumer * fTriParam0);
                }
            }
            else
            {
                fTriParam0 = 0.0f;
                if (fTmp1 <= 0.0f)
                {
                    fTriParam1 = 1.0f;
                    return NiAbs(fC + 2.0f * fE + fF);
                }
                else if (fE >= 0.0f)
                {
                    fTriParam1 = 0.0f;
                    return NiAbs(fF);
                }
                else
                {
                    fTriParam1 = -fE / fC;
                    return NiAbs(fE * fTriParam1 + fF);
                }
            }
        }
        else if (fTriParam1 < 0.0f)  // region 6
        {
            fTmp0 = fB + fE;
            fTmp1 = fA + fD;
            if (fTmp1 > fTmp0)
            {
                fNumer = fTmp1 - fTmp0;
                fDenom = fA - 2.0f * fB + fC;
                if (fNumer >= fDenom)
                {
                    fTriParam1 = 1.0f;
                    fTriParam0 = 0.0f;
                    return NiAbs(fC + 2.0f * fE + fF);
                }
                else
                {
                    fTriParam1 = fNumer / fDenom;
                    fTriParam0 = 1.0f - fTriParam1;
                    return NiAbs(fA + 2.0f * fD + fF - fNumer * fTriParam1);
                }
            }
            else
            {
                fTriParam1 = 0.0f;
                if (fTmp1 <= 0.0f)
                {
                    fTriParam0 = 1.0f;
                    return NiAbs(fA + 2.0f * fD + fF);
                }
                else if (fD >= 0.0f)
                {
                    fTriParam0 = 0.0f;
                    return NiAbs(fF);
                }
                else
                {
                    fTriParam0 = -fD / fA;
                    return NiAbs(fD * fTriParam0 + fF);
                }
            }
        }
        else  // region 1
        {
            fNumer = (fC + fE) - (fB + fD);
            if (fNumer <= 0)
            {
                fTriParam0 = 0.0f;
                fTriParam1 = 1.0f;
                return NiAbs(fC + 2.0f * fE + fF);
            }
            else
            {
                fDenom = fA - 2.0f * fB + fC;
                if (fNumer >= fDenom)
                {
                    fTriParam0 = 1.0f;
                    fTriParam1 = 0.0f;
                    return NiAbs(fA + 2.0f * fD + fF);
                }
                else
                {
                    fTriParam0 = fNumer / fDenom;
                    fTriParam1 = 1.0f - fTriParam0;
                    return NiAbs(fC + 2.0f * fE + fF - fNumer * fTriParam0);
                }
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00976B10 XB1.2.1 0x828A1A80 PC1.2 0x006D7E50 PC1.1 0x006BC630 PC1.0 0x006BC4B0 XB1.0 ?.
float NiSqrDistance::Compute(const NiPoint3& kPnt,
    const NiParallelogram& kPgm, float& fPgmParam0, float& fPgmParam1)
{
    NiPoint3 kDiff = kPgm.m_kOrigin - kPnt;
    float fA = kPgm.m_kEdge0.Dot(kPgm.m_kEdge0);
    float fB = kPgm.m_kEdge0.Dot(kPgm.m_kEdge1);
    float fC = kPgm.m_kEdge1.Dot(kPgm.m_kEdge1);
    float fD = kPgm.m_kEdge0.Dot(kDiff);
    float fE = kPgm.m_kEdge1.Dot(kDiff);
    float fF = kDiff.Dot(kDiff);
    float fDet = NiAbs(fA * fC - fB * fB);

    const float fTolerance = 1e-05f;
    if (fDet >= fTolerance)
    {
        float fTmp;

        fPgmParam0 = fB * fE - fC * fD;
        fPgmParam1 = fB * fD - fA * fE;

        if (fPgmParam0 < 0)
        {
            if (fPgmParam1 < 0)  // region 6
            {
                if (fD < 0)
                {
                    fPgmParam1 = 0;
                    if (-fD >= fA)
                    {
                        fPgmParam0 = 1;
                        return NiAbs(fA + 2 * fD + fF);
                    }
                    else
                    {
                        fPgmParam0 = -fD / fA;
                        return NiAbs(fD * fPgmParam0 + fF);
                    }
                }
                else
                {
                    fPgmParam0 = 0;
                    if (fE >= 0)
                    {
                        fPgmParam1 = 0;
                        return NiAbs(fF);
                    }
                    else if (-fE >= fC)
                    {
                        fPgmParam1 = 1;
                        return NiAbs(fC + 2 * fE + fF);
                    }
                    else
                    {
                        fPgmParam1 = -fE / fC;
                        return NiAbs(fE * fPgmParam1 + fF);
                    }
                }
            }
            else if (fPgmParam1 <= fDet)  // region 5
            {
                fPgmParam0 = 0;
                if (fE >= 0)
                {
                    fPgmParam1 = 0;
                    return NiAbs(fF);
                }
                else if (-fE >= fC)
                {
                    fPgmParam1 = 1;
                    return NiAbs(fC + 2 * fE + fF);
                }
                else
                {
                    fPgmParam1 = -fE / fC;
                    return NiAbs(fE * fPgmParam1 + fF);
                }
            }
            else  // region 4
            {
                fTmp = fB + fD;
                if (fTmp < 0)
                {
                    fPgmParam1 = 1;
                    if (-fTmp >= fA)
                    {
                        fPgmParam0 = 1;
                        return NiAbs(fA + fC + fF + 2 * (fB + fD + fE));
                    }
                    else
                    {
                        fPgmParam0 = -fTmp / fA;
                        return NiAbs(fTmp * fPgmParam0 + fC + 2 * fE + fF);
                    }
                }
                else
                {
                    fPgmParam0 = 0;
                    if (fE >= 0)
                    {
                        fPgmParam1 = 0;
                        return NiAbs(fF);
                    }
                    else if (-fE >= fC)
                    {
                        fPgmParam1 = 1;
                        return NiAbs(fC + 2 * fE + fF);
                    }
                    else
                    {
                        fPgmParam1 = -fE / fC;
                        return NiAbs(fE * fPgmParam1 + fF);
                    }
                }
            }
        }
        else if (fPgmParam0 <= fDet)
        {
            if (fPgmParam1 < 0)  // region 7
            {
                fPgmParam1 = 0;
                if (fD >= 0)
                {
                    fPgmParam0 = 0;
                    return NiAbs(fF);
                }
                else if (-fD >= fA)
                {
                    fPgmParam0 = 1;
                    return NiAbs(fA + 2 * fD + fF);
                }
                else
                {
                    fPgmParam0 = -fD / fA;
                    return NiAbs(fD * fPgmParam0 + fF);
                }
            }
            else if (fPgmParam1 <= fDet)  // region 0
            {
                // minimum at interior point
                float fInvDet = 1.0f / fDet;
                fPgmParam0 *= fInvDet;
                fPgmParam1 *= fInvDet;
                return NiAbs(fPgmParam0 * (fA * fPgmParam0 + fB * fPgmParam1
                    + 2 * fD) +  fPgmParam1 * (fB * fPgmParam0
                    + fC * fPgmParam1 + 2 * fE) + fF);
            }
            else  // region 3
            {
                fPgmParam1 = 1;
                fTmp = fB + fD;
                if (fTmp >= 0)
                {
                    fPgmParam0 = 0;
                    return NiAbs(fC + 2 * fE + fF);
                }
                else if (-fTmp >= fA)
                {
                    fPgmParam0 = 1;
                    return NiAbs(fA + fC + fF + 2 * (fB + fD + fE));
                }
                else
                {
                    fPgmParam0 = -fTmp / fA;
                    return NiAbs(fTmp * fPgmParam0 + fC + 2 * fE + fF);
                }
            }
        }
        else
        {
            if (fPgmParam1 < 0)  // region 8
            {
                if ( - fD < fA)
                {
                    fPgmParam1 = 0;
                    if (fD >= 0)
                    {
                        fPgmParam0 = 0;
                        return NiAbs(fF);
                    }
                    else
                    {
                        fPgmParam0 = -fD / fA;
                        return NiAbs(fD * fPgmParam0 + fF);
                    }
                }
                else
                {
                    fPgmParam0 = 1;
                    fTmp = fB + fE;
                    if (fTmp >= 0)
                    {
                        fPgmParam1 = 0;
                        return NiAbs(fA + 2 * fD + fF);
                    }
                    else if (-fTmp >= fC)
                    {
                        fPgmParam1 = 1;
                        return NiAbs(fA + fC + fF + 2 * (fB + fD + fE));
                    }
                    else
                    {
                        fPgmParam1 = -fTmp / fC;
                        return NiAbs(fTmp * fPgmParam1 + fA + 2 * fD + fF);
                    }
                }
            }
            else if (fPgmParam1 <= fDet)  // region 1
            {
                fPgmParam0 = 1;
                fTmp = fB + fE;
                if (fTmp >= 0)
                {
                    fPgmParam1 = 0;
                    return NiAbs(fA + 2 * fD + fF);
                }
                else if (-fTmp >= fC)
                {
                    fPgmParam1 = 1;
                    return NiAbs(fA + fC + fF + 2 * (fB + fD + fE));
                }
                else
                {
                    fPgmParam1 = -fTmp / fC;
                    return NiAbs(fTmp * fPgmParam1 + fA + 2 * fD + fF);
                }
            }
            else  // region 2
            {
                fTmp = fB + fD;
                if (-fTmp < fA)
                {
                    fPgmParam1 = 1;
                    if (fTmp >= 0)
                    {
                        fPgmParam0 = 0;
                        return NiAbs(fC + 2 * fE + fF);
                    }
                    else
                    {
                        fPgmParam0 = -fTmp / fA;
                        return NiAbs(fTmp * fPgmParam0 + fC + 2 * fE + fF);
                    }
                }
                else
                {
                    fPgmParam0 = 1;
                    fTmp = fB + fE;
                    if (fTmp >= 0)
                    {
                        fPgmParam1 = 0;
                        return NiAbs(fA + 2 * fD + fF);
                    }
                    else if (-fTmp >= fC)
                    {
                        fPgmParam1 = 1;
                        return NiAbs(fA + fC + fF + 2 * (fB + fD + fE));
                    }
                    else
                    {
                        fPgmParam1 = -fTmp / fC;
                        return NiAbs(fTmp * fPgmParam1 + fA + 2 * fD + fF);
                    }
                }
            }
        }
    }
    else
    {
        // parallelogram is degenerate (a line segment)
        NiSegment kSeg;
        kSeg.m_kOrigin = kPgm.m_kOrigin;

        if (fA >= fC)
        {
            kSeg.m_kDirection = kPgm.m_kEdge0;
            fPgmParam1 = 0.0f;
            return NiSqrDistance::Compute(kPnt, kSeg, fPgmParam0);
        }
        else
        {
            kSeg.m_kDirection = kPgm.m_kEdge1;
            fPgmParam0 = 0.0f;
            return NiSqrDistance::Compute(kPnt, kSeg, fPgmParam1);
        }
    }
}

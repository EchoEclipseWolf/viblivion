// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiSqrDistance.h).
#ifndef GAMEBRYO_NISQRDISTANCE_H
#define GAMEBRYO_NISQRDISTANCE_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiParallelogram.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSegment.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiTrigon.h"

class NiBox;

// Type location src: Gamebryo 2.3.0.1.
// CLASS NiSqrDistance. Name src: Gamebryo 1.2.2.6
class NiSqrDistance
{
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096FBB0 XB1.2.1 ? PC1.2 0x006D0EF0 PC1.1 0x006B6640 PC1.0 0x006B64B0 XB1.0 ?.
    static float Compute(const NiPoint3& kPnt, const NiSegment& kSeg,
        float& fSegParam);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096FCD0 XB1.2.1 0x8289C420 PC1.2 0x006D1010 PC1.1 0x006B6730 PC1.0 0x006B65A0 XB1.0 ?.
    static float Compute(const NiSegment& kSeg0, const NiSegment& kSeg1,
        float& fSeg0Param, float& fSeg1Param);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00974C80 XB1.2.1 ? PC1.2 0x006D6110 PC1.1 0x006BADB0 PC1.0 0x006BAC20 XB1.0 ?.
    static float Compute(const NiPoint3& kPoint, const NiBox& kBox,
        float& fPpdParam0, float& fPpdParam1, float& fPpdParam2);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00975DF0 XB1.2.1 ? PC1.2 0x006D7280 PC1.1 0x006BBCA0 PC1.0 0x006BBB20 XB1.0 ?.
    static float Compute(const NiPoint3& kPnt, const NiTrigon& kTri,
        float& fTriParam0, float& fTriParam1);
    // Name src: Gamebryo 2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00975AA0 XB1.2.1 0x828A0D88 PC1.2 0x006D6F30 PC1.1 0x006BB930 PC1.0 0x006BB7A0 XB1.0 ?.
    static float Compute(const NiSegment& kSeg, const NiBox& kBox,
        float& fSegParam, float& fBoxParam0, float& fBoxParam1,
        float& fBoxParam2);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x009726E0 XB1.2.1 0x8289DD28 PC1.2 0x006D3A20 PC1.1 0x006B87B0 PC1.0 0x006B8620 XB1.0 ?.
    static float Compute(const NiSegment& kSeg, const NiTrigon& kTri,
        float& fSegParam, float& fTriParam0, float& fTriParam1);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00973BF0 XB1.2.1 0x8289EF68 PC1.2 0x006D4F30 PC1.1 0x006B9DD0 PC1.0 0x006B9C40 XB1.0 ?.
    static float Compute(const NiTrigon& kTri,
        const NiParallelogram& kPgm, float& fTriParam0,
        float& fTriParam1, float& fPgmParam0,
        float& fPgmParam1);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00976B10 XB1.2.1 0x828A1A80 PC1.2 0x006D7E50 PC1.1 0x006BC630 PC1.0 0x006BC4B0 XB1.0 ?.
    static float Compute(const NiPoint3& kPoint,
        const NiParallelogram& kPgm, float& fPgmParam0,
        float& fPgmParam1);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x009708E0 XB1.2.1 0x8289CA38 PC1.2 0x006D1C20 PC1.1 0x006B6E10 PC1.0 0x006B6C80 XB1.0 ?.
    static float Compute(const NiSegment& kSeg,
        const NiParallelogram& kPgm, float& fSegParam,
        float& fPgmParam0, float& fPgmParam1);
};

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x009708E0 XB1.2.1 0x8289CA38 PC1.2 0x006D1C20 PC1.1 0x006B6E10 PC1.0 0x006B6C80 XB1.0 ?.
inline float NiSqrDistance::Compute(const NiSegment& kSeg, const NiParallelogram& kPgm, float& fSegParam, float& fPgmParam0, float& fPgmParam1)
{
    const float fTolerance = 1e-05f;
    NiSegment kRectSeg;
    NiPoint3 kPoint;
    float fMin;
    float fMin0;
    float fTmpSegParam;
    float fTmpPgmParam0;
    float fTmpPgmParam1;

    // This code first determines if the segment and parallelogram
    // are parallel.  If they are, this is a degenerate case that is handled
    // by code at the end of this function.  The condition to enter the 
    // first (determinant calculation based) case is to determine if the
    // angle between the plane normal (E0 x E1) and the segment direction (D)
    // is basically 90 degrees.
    // cos(a) = ((E0 x E1) * D) / (|(E0 x E1)||D|)
    NiPoint3 kPlaneN = kPgm.m_kEdge0.Cross(kPgm.m_kEdge1);

    if (NiAbs(kPlaneN * kSeg.m_kDirection) > (fTolerance * (kPlaneN.Length() *
        kSeg.m_kDirection.Length())))
    {
        NiPoint3 kDiff = kPgm.m_kOrigin - kSeg.m_kOrigin;
        float fA00 = kSeg.m_kDirection.Dot(kSeg.m_kDirection);
        float fA01 = -(kSeg.m_kDirection.Dot(kPgm.m_kEdge0));
        float fA02 = -(kSeg.m_kDirection.Dot(kPgm.m_kEdge1));
        float fA11 = kPgm.m_kEdge0.Dot(kPgm.m_kEdge0);
	    float fA12 = kPgm.m_kEdge0.Dot(kPgm.m_kEdge1);
        float fA22 = kPgm.m_kEdge1.Dot(kPgm.m_kEdge1);
        float fB0 = -(kDiff.Dot(kSeg.m_kDirection));
        float fB1 = kDiff.Dot(kPgm.m_kEdge0);
        float fB2 = kDiff.Dot(kPgm.m_kEdge1);
	    float fCof00 = fA11 * fA22 - fA12 * fA12;
	    float fCof01 = fA02 * fA12 - fA01 * fA22;
	    float fCof02 = fA01 * fA12 - fA02 * fA11;
        float fDet = fA00 * fCof00 + fA01 * fCof01 + fA02 * fCof02;

        if (NiAbs(fDet) >= fTolerance)
        {
            float fCof11 = fA00 * fA22 - fA02 * fA02;
	        float fCof12 = fA02 * fA01 - fA00 * fA12;
            float fCof22 = fA00 * fA11 - fA01 * fA01;
            float fInvDet = 1.0f / fDet;
            float fRhs0 = -fB0 * fInvDet;
            float fRhs1 = -fB1 * fInvDet;
            float fRhs2 = -fB2 * fInvDet;

            fSegParam = fCof00 * fRhs0 + fCof01 * fRhs1 + fCof02 * fRhs2;
            fPgmParam0 = fCof01 * fRhs0 + fCof11 * fRhs1 + fCof12 * fRhs2;
            fPgmParam1 = fCof02 * fRhs0 + fCof12 * fRhs1 + fCof22 * fRhs2;

            if (fSegParam < 0)
            {
                if (fPgmParam0 < 0)
                {
                    if (fPgmParam1 < 0)  // region 6m
                    {
                        // fMin on face fPgmParam0=0 or fPgmParam1=0 or
                        //   fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 5m
                    {
                        // fMin on face fPgmParam0=0 or fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 0;
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else  // region 4m
                    {
                        // fMin on face fPgmParam0=0 or fPgmParam1=1 or
                        //   fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                }
                else if (fPgmParam0 <= 1)
                {
                    if (fPgmParam1 < 0)  // region 7m
                    {
                        // fMin on face fPgmParam1=0 or fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam0);
                        fPgmParam1 = 0;
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 0m
                    {
                        // fMin on face fSegParam=0
                        fMin = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, 
                            fPgmParam0, fPgmParam1);
                        fSegParam = 0;
                    }
                    else  // region 3m
                    {
                        // fMin on face fPgmParam1=1 or fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam0);
                        fPgmParam1 = 1;
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                }
                else
                {
                    if (fPgmParam1 < 0)  // region 8m
                    {
                        // fMin on face fPgmParam0=1 or fPgmParam1=0 or
                        //   fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 1m
                    {
                        // fMin on face fPgmParam0=1 or fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 1;
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else  // region 2m
                    {
                        // fMin on face fPgmParam0=1 or fPgmParam1=1 or
                        //   fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                }
            }
            else if (fSegParam <= 1)
            {
                if (fPgmParam0 < 0)
                {
                    if (fPgmParam1 < 0)  // region 6
                    {
                        // fMin on face fPgmParam0=0 or fPgmParam1=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 5
                    {
                        // fMin on face fPgmParam0=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 0;
                    }
                    else // region 4
                    {
                        // fMin on face fPgmParam0=0 or fPgmParam1=1
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                }
                else if (fPgmParam0 <= 1)
                {
                    if (fPgmParam1 < 0)  // region 7
                    {
                        // fMin on face fPgmParam1=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam0);
                        fPgmParam1 = 0;
                    }
                    else if (fPgmParam1 <= 1)  // region 0
                    {
                        // global minimum is interior
                        fMin = NiAbs(fSegParam * (fA00 * fSegParam + fA01 
                            * fPgmParam0 + fA02 * fPgmParam1 + 2.0f * fB0) 
	                        + fPgmParam0 * (fA01 * fSegParam + fA11 * fPgmParam0 
	                        + fA12 * fPgmParam1 + 2.0f * fB1) + fPgmParam1 
	                        * (fA02 * fSegParam + fA12 * fPgmParam0 + fA22 
	                        * fPgmParam1 + 2.0f * fB2) + kDiff.Dot(kDiff));
                    }
                    else  // region 3
                    {
                        // fMin on face fPgmParam1=1
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam0);
                        fPgmParam1 = 1;
                    }
                }
                else
                {
                    if (fPgmParam1 < 0)  // region 8
                    {
                        // fMin on face fPgmParam0=1 or fPgmParam1=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 1
                    {
                        // fMin on face fPgmParam0=1
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 1;
                    }
                    else  // region 2
                    {
                        // fMin on face fPgmParam0=1 or fPgmParam1=1
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                }
            }
            else
            {
                if (fPgmParam0 < 0)
                {
                    if (fPgmParam1 < 0)  // region 6p
                    {
                        // fMin on face fPgmParam0=0 or fPgmParam1=0 or
                        //   fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                        kPoint = kSeg.m_kOrigin + kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 5p
                    {
                        // fMin on face fPgmParam0=0 or fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 0;
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        kPoint = kSeg.m_kOrigin + kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else  // region 4p
                    {
                        // fMin on face fPgmParam0=0 or fPgmParam1=1 or
                        //   fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                        kPoint = kSeg.m_kOrigin + kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                }
                else if (fPgmParam0 <= 1)
                {
                    if (fPgmParam1 < 0)  // region 7p
                    {
                        // fMin on face fPgmParam1=0 or fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam0);
                        fPgmParam1 = 0;
                        kPoint = kSeg.m_kOrigin + kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 0p
                    {
                        // fMin on face fSegParam=1
                        kPoint = kSeg.m_kOrigin + kSeg.m_kDirection;
                        fMin = NiSqrDistance::Compute(kPoint, kPgm, fPgmParam0, 
                            fPgmParam1);
                        fSegParam = 1;
                    }
                    else  // region 3p
                    {
                        // fMin on face fPgmParam1=1 or fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam0);
                        fPgmParam1 = 1;
                        kPoint = kSeg.m_kOrigin + kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                }
                else
                {
                    if (fPgmParam1 < 0)  // region 8p
                    {
                        // fMin on face fPgmParam0=1 or fPgmParam1=0 or
                        //   fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                        kPoint = kSeg.m_kOrigin + kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 1p
                    {
                        // fMin on face fPgmParam0=1 or fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 1;
                        kPoint = kSeg.m_kOrigin + kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                    else  // region 2p
                    {
                        // fMin on face fPgmParam0=1 or fPgmParam1=1 or
                        //   fSegParam=0
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
                            fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, 
                            fTmpSegParam, fTmpPgmParam0);
                        fTmpPgmParam1 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                        kPoint = kSeg.m_kOrigin + kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm, 
                            fTmpPgmParam0, fTmpPgmParam1);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fTmpPgmParam1;
                        }
                    }
                }
            }

            return fMin;
        }
    }

    // kSeg and rectoid are parallel
    kRectSeg.m_kOrigin = kPgm.m_kOrigin;
    kRectSeg.m_kDirection = kPgm.m_kEdge0;
    fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam, 
        fPgmParam0);
    fPgmParam1 = 0;

    kRectSeg.m_kDirection = kPgm.m_kEdge1;
    fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, fTmpSegParam, 
        fTmpPgmParam1);
    fTmpPgmParam0 = 0;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParam = fTmpSegParam;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fTmpPgmParam1;
    }

    kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge1;
    kRectSeg.m_kDirection = kPgm.m_kEdge0;
    fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, fTmpSegParam, 
        fTmpPgmParam0);
    fTmpPgmParam1 = 1;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParam = fTmpSegParam;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fTmpPgmParam1;
    }

    kRectSeg.m_kOrigin = kPgm.m_kOrigin + kPgm.m_kEdge0;
    kRectSeg.m_kDirection = kPgm.m_kEdge1;
    fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, fTmpSegParam, 
        fTmpPgmParam1);
    fTmpPgmParam0 = 1;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParam = fTmpSegParam;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fTmpPgmParam1;
    }

    fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, fTmpPgmParam0, 
        fTmpPgmParam1);
    fTmpSegParam = 0;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParam = fTmpSegParam;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fTmpPgmParam1;
    }

    kPoint = kSeg.m_kOrigin + kSeg.m_kDirection;
    fMin0 = NiSqrDistance::Compute(kPoint, kPgm, fTmpPgmParam0, 
        fTmpPgmParam1);
    fTmpSegParam = 1;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParam = fTmpSegParam;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fTmpPgmParam1;
    }

    return fMin;
}

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.cpp).
#include "BSShared/BSCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include <math.h>

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00717A40 XB1.2.1 0x8260C380 PC1.2 0x008E3420 PC1.1 0x0072C200 PC1.0 0x0072C4D0 XB1.0 ?.
void NiFrustumPlanes::Set(const NiFrustum& kFrust,
    const NiTransform& kXform)
{
    NiPoint3 kLoc = kXform.m_Translate;
    NiPoint3 kDVector, kUVector, kRVector;
    kXform.m_Rotate.GetCol(0, kDVector);
    kXform.m_Rotate.GetCol(1, kUVector);
    kXform.m_Rotate.GetCol(2, kRVector);

    NiPoint3 kPoint = kLoc + kFrust.m_fNear * kDVector;
    m_akCullingPlanes[NEAR_PLANE] = NiPlane(kDVector, kPoint);

    kPoint = kLoc + kFrust.m_fFar * kDVector;
    m_akCullingPlanes[FAR_PLANE] = NiPlane(-kDVector, kPoint);

    if (kFrust.m_bOrtho)
    {
        kPoint = kLoc + kFrust.m_fLeft * kRVector;
        m_akCullingPlanes[LEFT_PLANE] = NiPlane(kRVector, kPoint);

        kPoint = kLoc + kFrust.m_fRight * kRVector;
        m_akCullingPlanes[RIGHT_PLANE] = NiPlane(-kRVector, kPoint);

        kPoint = kLoc + kFrust.m_fTop * kUVector;
        m_akCullingPlanes[TOP_PLANE] = NiPlane(-kUVector, kPoint);

        kPoint = kLoc + kFrust.m_fBottom * kUVector;
        m_akCullingPlanes[BOTTOM_PLANE] = NiPlane(kUVector, kPoint);
    }
    else
    {
        float fTmp = kFrust.m_fLeft * kFrust.m_fLeft;
        float fInv = 1.0f / NiSqrt(1.0f + fTmp);
        float fC0 = -kFrust.m_fLeft * fInv;
        float fC1 = fInv;
        NiPoint3 kNormal = fC0 * kDVector + fC1 * kRVector;
        m_akCullingPlanes[LEFT_PLANE] = NiPlane(kNormal, kLoc);

        fTmp = kFrust.m_fRight * kFrust.m_fRight;
        fInv = 1.0f / NiSqrt(1.0f + fTmp);
        fC0 = kFrust.m_fRight * fInv;
        fC1 = -fInv;
        kNormal = fC0 * kDVector + fC1 * kRVector;
        m_akCullingPlanes[RIGHT_PLANE] = NiPlane(kNormal, kLoc);

        fTmp = kFrust.m_fTop * kFrust.m_fTop;
        fInv = 1.0f / NiSqrt(1.0f + fTmp);
        fC0 = kFrust.m_fTop * fInv;
        fC1 = -fInv;
        kNormal = fC0 * kDVector + fC1 * kUVector;
        m_akCullingPlanes[TOP_PLANE] = NiPlane(kNormal, kLoc);

        fTmp = kFrust.m_fBottom * kFrust.m_fBottom;
        fInv = 1.0f / NiSqrt(1.0f + fTmp);
        fC0 = -kFrust.m_fBottom * fInv;
        fC1 = fInv;
        kNormal = fC0 * kDVector + fC1 * kUVector;
        m_akCullingPlanes[BOTTOM_PLANE] = NiPlane(kNormal, kLoc);
    }
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00718200 XB1.2.1 ? PC1.2 0x008E3BE0 PC1.1 0x0072C880 PC1.0 0x0072CB50 XB1.0 ?.
void NiFrustumPlanes::Set(const NiCamera& kCam)
{
    Set(kCam.GetViewFrustum(), kCam.GetWorldTransform());
}

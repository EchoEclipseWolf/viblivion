// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiQuaternion_Win32.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLinColorKey.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionData.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionTraversals.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionUtils.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiOBBRoot.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticles.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSwitchNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <hkbase/baseobject/hkBaseObject.h>
#include <intrin.h>
#include <limits.h>
#include <math.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>


// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim; m_pEntry -> GetEntry).
// FUNCTION PC1.2.1 0x00710250 XB1.2.1 ? PC1.2 0x008DB8B0 PC1.1 0x00716EC0 PC1.0 0x00717120 XB1.0 ?.
NiPoint3 operator*(const NiPoint3& pt, const NiMatrix3& mat)
{
    return NiPoint3
    (
        pt.x*mat.GetEntry(0, 0)+pt.y*mat.GetEntry(1, 0)+
            pt.z*mat.GetEntry(2, 0),
        pt.x*mat.GetEntry(0, 1)+pt.y*mat.GetEntry(1, 1)+
            pt.z*mat.GetEntry(2, 1),
        pt.x*mat.GetEntry(0, 2)+pt.y*mat.GetEntry(1, 2)+
            pt.z*mat.GetEntry(2, 2)
    );
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0072F930 XB1.2.1 0x8262BB28 PC1.2 0x00902690 PC1.1 0x007736B0 PC1.0 0x00773950 XB1.0 ?.
NiQuaternion NiQuaternion::operator*(float scalar) const
{
    return NiQuaternion(m_fW * scalar, m_fX * scalar, m_fY * scalar, m_fZ * scalar);
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (c -> scalar; c -> scalar; c -> scalar; c -> scalar).
// FUNCTION PC1.2.1 0x0072F990 XB1.2.1 0x8262BB78 PC1.2 0x009026F0 PC1.1 0x007736F0 PC1.0 0x00773990 XB1.0 ?.
NiQuaternion operator*(float scalar, const NiQuaternion& q)
{
    return NiQuaternion(scalar * q.m_fW, scalar * q.m_fX, scalar * q.m_fY, scalar * q.m_fZ);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x0072F9F0 XB1.2.1 0x8262BC70 PC1.2 0x00902750 PC1.1 0x00773740 PC1.0 0x007739E0 XB1.0 ?.
NiQuaternion NiQuaternion::Exp(const NiQuaternion& q)
{
    // q = A*(x*i+y*j+z*k) where (x,y,z) is unit length
    // exp(q) = cos(A)+sin(A)*(x*i+y*j+z*k)
    float fAngle = NiSqrt(q.m_fX*q.m_fX + q.m_fY*q.m_fY + q.m_fZ*q.m_fZ);
    float sn, cs;
    NiSinCos(fAngle, sn, cs);
    float coeff = fabs(sn) < ms_fEpsilon ? 1.0f : sn / fAngle;
    NiQuaternion result(cs, coeff * q.m_fX, coeff * q.m_fY, coeff * q.m_fZ);
    return result;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072FC00 XB1.2.1 0x8262BD38 PC1.2 0x00902960 PC1.1 0x007738B0 PC1.0 0x00773B50 XB1.0 ?.
NiQuaternion NiQuaternion::Slerp(float t, const NiQuaternion& p, const NiQuaternion& q)
{
    // assert:  Dot(p,q) >= 0 (guaranteed in NiRotKey::Interpolate methods)
    // (but not necessarily true when coming from a Squad call)

    // This algorithm is Copyright (c) 2002 Jonathan Blow, from his article 
    // "Hacking Quaternions" in Game Developer Magazine, March 2002.
    
    float fCos = Dot(p, q);

    float fTPrime;
    if (t <= 0.5f) {
        fTPrime = CounterWarp(t, fCos);
    } else {
        fTPrime = 1.0f - CounterWarp(1.0f - t, fCos);
    }

    NiQuaternion kResult(
        Lerp(p.GetW(), q.GetW(), fTPrime),
        Lerp(p.GetX(), q.GetX(), fTPrime),
        Lerp(p.GetY(), q.GetY(), fTPrime),
        Lerp(p.GetZ(), q.GetZ(), fTPrime));

    kResult.FastNormalize();
    return kResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00A0A220 XB1.2.1 ? PC1.2 0x00A06580 PC1.1 0x009DF690 PC1.0 0x009CE060 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00A0A240 XB1.2.1 ? PC1.2 0x00A065A0 PC1.1 0x009DF6B0 PC1.0 0x009CE080 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004BFB80 XB1.2.1 ? PC1.2 0x004BFA70 PC1.1 0x004B5EA0 PC1.0 0x004B5FC0 XB1.0 ?.


// FUNCTION PC1.2.1 0x004BFC20 XB1.2.1 0x821FF628 PC1.2 0x004BFB10 PC1.1 0x004B5F60 PC1.0 0x004B6080 XB1.0 ?.




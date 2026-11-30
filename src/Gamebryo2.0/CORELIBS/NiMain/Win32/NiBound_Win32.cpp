// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiBound_Win32.cpp).
#include <assert.h>
#include <cstring>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphere.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072A0F0 XB1.2.1 0x8260AE08 PC1.2 0x008F5AB0 PC1.1 0x007497C0 PC1.0 0x00749860 XB1.0 ?.
void NiBound::ComputeFromData(int iQuantity, const NiPoint3* pkData)
{
    if (iQuantity <= 0)
    {
        m_kCenter = NiPoint3::ZERO;
        m_fRadius = 0.0f;
        return;
    }

    // compute the axis-aligned box containing the data
    NiPoint3 kMin = pkData[0];
    NiPoint3 kMax = kMin;
    int i;
    for (i = 1; i < iQuantity; i++) 
    {
        if (kMin.x > pkData[i].x)
            kMin.x = pkData[i].x;
        if (kMin.y > pkData[i].y)
            kMin.y = pkData[i].y;
        if (kMin.z > pkData[i].z)
            kMin.z = pkData[i].z;
        if (kMax.x < pkData[i].x)
            kMax.x = pkData[i].x;
        if (kMax.y < pkData[i].y)
            kMax.y = pkData[i].y;
        if (kMax.z < pkData[i].z)
            kMax.z = pkData[i].z;
    }

    // sphere center is the axis-aligned box center
    m_kCenter = 0.5f * (kMin + kMax);

    // compute the radius
    float fRadiusSqr = 0.0f;
    for(i = 0; i < iQuantity; i++) 
    {
        NiPoint3 diff = pkData[i] - m_kCenter;
        float fLengthSqr = diff * diff;
        if (fLengthSqr > fRadiusSqr)
            fRadiusSqr = fLengthSqr;
    }
    m_fRadius = NiSqrt(fRadiusSqr);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072A6B0 XB1.2.1 0x8260B258 PC1.2 0x008F6070 PC1.1 0x00749CA0 PC1.0 0x00749D40 XB1.0 ?.
void NiBound::Merge(const NiBound *pBound)
{
    // difference of this' and pBound's sphere center
    NiPoint3 diff = m_kCenter-pBound->m_kCenter;

    float fLengthSqr = diff*diff;
    float fDeltaRad = pBound->m_fRadius - m_fRadius;
    float fDeltaRadSqr = fDeltaRad*fDeltaRad;
    float fLength, fAlpha;

    if (fDeltaRad >= 0.0f)
    {
        if (fDeltaRadSqr >= fLengthSqr)
        {
            // pBound's sphere encloses this's sphere
            m_kCenter = pBound->m_kCenter;
            m_fRadius = pBound->m_fRadius;
        }
        else
        {
            // this' sphere does not enclose pBound's sphere
            fLength = NiSqrt(fLengthSqr);
            if (fLength > ms_fTolerance)
            {
                fAlpha = (fLength - fDeltaRad)/(2.0f*fLength);
                m_kCenter = pBound->m_kCenter + fAlpha*diff;
            }
            m_fRadius = 0.5f*(pBound->m_fRadius+fLength+m_fRadius);
        }
    }
    else if (fDeltaRadSqr < fLengthSqr)
    {
        // this' sphere does not enclose pBound's sphere
        fLength = NiSqrt(fLengthSqr);
        if (fLength > ms_fTolerance)
        {
            fAlpha = (fLength - fDeltaRad)/(2.0f*fLength);
            m_kCenter = pBound->m_kCenter + fAlpha*diff;
        }
        m_fRadius = 0.5f*(pBound->m_fRadius+fLength+m_fRadius);
    }
    // else this's sphere encloses pBound's sphere
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072A820 XB1.2.1 0x8260B360 PC1.2 0x008F61E0 PC1.1 0x00749DC0 PC1.0 0x00749E60 XB1.0 ?.
void NiBound::Update(const NiBound& bound, const NiTransform& xform)
{
    // rigid motion does not change the bounding sphere radius
    m_kCenter = xform.m_fScale * (xform.m_Rotate * bound.m_kCenter) + 
        xform.m_Translate;
    m_fRadius = xform.m_fScale * bound.m_fRadius;
}


// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0072A0A0 XB1.2.1 0x8260ADA0 PC1.2 0x008F5A60 PC1.1 0x00749770 PC1.0 0x00749810 XB1.0 ?.
bool NiBound::operator==(const NiBound& other)
{
    return m_fRadius == other.m_fRadius &&
        m_kCenter == other.m_kCenter;
}

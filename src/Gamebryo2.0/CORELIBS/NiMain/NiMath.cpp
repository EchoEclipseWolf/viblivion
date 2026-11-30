// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiMath.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include <math.h>
#include <stdlib.h>


// GLOBAL PC1.2.1 0x00A7DEB4 XB1.2.1 0x820454E8 PC1.2 0x00A99554 PC1.1 0x00A4B584 PC1.0 0x00A3A9DC XB1.0 ?. Name src: Gamebryo 1.2.2.6
const float NI_INFINITY = FLT_MAX;

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007070B0 XB1.2.1 0x825EEBC0 PC1.2 0x008D2720 PC1.1 0x006FCBA0 PC1.0 0x006FCD50 XB1.0 ?.
float NiFastATan2(float fY, float fX)
{
    if (fX == 0.0f && fY == 0.0f)
        return 0.0f;

    float fOffset = 0.0f;
    float fZ;
    if (NiAbs(fY) > NiAbs(fX))
    {
        fZ = fX / fY;
        if (fZ > 0.0f)
            fOffset = NI_HALF_PI;
        else if (fZ < 0.0f)
            fOffset = -NI_HALF_PI;
        else
        {
            return (fY > 0.0f) ? NI_HALF_PI : -NI_HALF_PI;
        }
    }
    else
    {
        fZ = fY / fX;
        if (fZ == 0.0f)
            return (fX > 0.0f) ? 0.0f : NI_PI;
    }

    float fZ2 = fZ * fZ;
    float fResult;
    fResult = 0.0208351f;
    fResult *= fZ2;
    fResult -= 0.0851330f;
    fResult *= fZ2;
    fResult += 0.1801410f;
    fResult *= fZ2;
    fResult -= 0.3302995f;
    fResult *= fZ2;
    fResult += 0.9998660f;
    fResult *= fZ;

    if (fOffset)
        fResult = fOffset - fResult;

    if (fY < 0.0f && fX < 0.0f)
        fResult -= NI_PI;
    if (fY > 0.0f && fX < 0.0f)
        fResult += NI_PI;

    return fResult;
}


// INIT PC1.2.1 0x00A09B90 XB1.2.1 ? PC1.2 0x00A05BA0 PC1.1 0x009DB9C0 PC1.0 0x009CA370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F9A4 XB1.2.1 0x82A84DB0 PC1.2 0x00BA48A4 PC1.1 0x00B61F50 PC1.0 0x00B482CC XB1.0 ?. Name src: Gamebryo 1.2.2.6
const float NI_PI = atan(1.0f) * 4.0;

// INIT PC1.2.1 0x00A09BB0 XB1.2.1 ? PC1.2 0x00A05BC0 PC1.1 0x009DB9E0 PC1.0 0x009CA390 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F99C XB1.2.1 0x82A84DB4 PC1.2 0x00BA489C PC1.1 0x00B61F48 PC1.0 0x00B482C4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const float NI_HALF_PI = NI_PI * 0.5;

// INIT PC1.2.1 0x00A09BD0 XB1.2.1 ? PC1.2 0x00A05BE0 PC1.1 0x009DBA00 PC1.0 0x009CA3B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F9A0 XB1.2.1 ? PC1.2 0x00BA48A0 PC1.1 0x00B61F4C PC1.0 0x00B482C8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const float NI_TWO_PI = NI_PI * 2.0f;

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiMath.h).
#ifndef GAMEBRYO_NIMATH_H
#define GAMEBRYO_NIMATH_H

// Gamebryo 1.2 exposes this as an external constant.
#include <math.h>
#include <stdlib.h>

extern const float NI_INFINITY;
extern const float NI_TWO_PI;
extern const float NI_HALF_PI;
extern const float NI_PI;

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007070B0 XB1.2.1 0x825EEBC0 PC1.2 0x008D2720 PC1.1 0x006FCBA0 PC1.0 0x006FCD50 XB1.0 ?.
float NiFastATan2(float fY, float fX);

// Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x821DD9C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template <class T> inline T NiMin(T a, T b)
{
    return (a < b) ? a : b;
}

  // r in [0,RAND_MAX]

#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiMath.inl"

#endif

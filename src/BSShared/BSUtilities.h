// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSUtilities.h).
#ifndef BSSHARED_BSUTILITIES_H
#define BSSHARED_BSUTILITIES_H

#include "Types.h"

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 FloatToInt(float afValue)
{
    return (SInt32)afValue;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float FloatTrim(float afValue)
{
    return (float)FloatToInt(afValue);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float FloatFloor(float afValue)
{
    float fWhole = FloatTrim(afValue);
    if (afValue - fWhole >= 0.0f)
        return fWhole;
    return fWhole - 1.0f;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float FloatCeil(float aIn)
{
    float froundToZero = FloatTrim(aIn);
    if (froundToZero - aIn >= 0.0f)
        return froundToZero;
    return froundToZero + 1.0f;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool FloatEQ(float afA, float afB, float afEpsilon)
{
    if (afA > afB)
        return afA - afB < afEpsilon;
    return afB - afA < afEpsilon;
}

namespace BSUtilities
{
extern char pLocalAppDataPath[260];
extern char pPersonalPath[260];
}

#endif

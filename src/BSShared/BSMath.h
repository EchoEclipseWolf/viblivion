// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSMath.h).
#ifndef BSSHARED_BSMATH_H
#define BSSHARED_BSMATH_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <math.h>

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool CloseTo(float afA, float afB, float afTolerance)
{
    return fabsf(afA - afB) <= afTolerance;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008904E0 XB1.2.1 ? PC1.2 0x006E88D0 PC1.1 0x00719240 PC1.0 0x00718EB0 XB1.0 ?.
bool CloseTo(const NiPoint3& arA, const NiPoint3& arB, float afTolerance);
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00897490 XB1.2.1 ? PC1.2 0x006EF8E0 PC1.1 0x0071FFB0 PC1.0 0x00718F00 XB1.0 ?.
bool CloseTo(const NiMatrix3& arA, const NiMatrix3& arB, float afTolerance);

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/vect3.hpp).
#ifndef SDK_FACEGEN_VECT3_HPP
#define SDK_FACEGEN_VECT3_HPP

#include <math.h>
#include "Types.h"

// FaceGen three component vector.
// Type location src: FNV PDB.
// CLASS FR2Vect3TC. Name src: OR PDB
template <class T>
class FR2Vect3TC
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FR2Vect3TC() : x1(0), x2(0), x3(0) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FR2Vect3TC(T a1, T a2, T a3) : x1(a1), x2(a2), x3(a3) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit FR2Vect3TC(T aVal) : x1(aVal), x2(aVal), x3(aVal) {}

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T& operator[](UInt32 auiIndex) { return (&x1)[auiIndex]; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const T& operator[](UInt32 auiIndex) const { return (&x1)[auiIndex]; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void set(T aVal) { x1 = aVal; x2 = aVal; x3 = aVal; }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const FR2Vect3TC operator-(const FR2Vect3TC& arOther) const { return FR2Vect3TC(x1 - arOther.x1, x2 - arOther.x2, x3 - arOther.x3); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const FR2Vect3TC operator-() const { return FR2Vect3TC(-x1, -x2, -x3); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void operator-=(FR2Vect3TC aOther) { x1 -= aOther.x1; x2 -= aOther.x2; x3 -= aOther.x3; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void operator+=(FR2Vect3TC aOther) { x1 += aOther.x1; x2 += aOther.x2; x3 += aOther.x3; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const FR2Vect3TC operator+(const FR2Vect3TC& arOther) const { return FR2Vect3TC(x1 + arOther.x1, x2 + arOther.x2, x3 + arOther.x3); }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const FR2Vect3TC operator*(T aScale) const { return FR2Vect3TC(x1 * aScale, x2 * aScale, x3 * aScale); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const FR2Vect3TC operator/(T aDiv) const { return FR2Vect3TC(x1 / aDiv, x2 / aDiv, x3 / aDiv); }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void operator*=(T aScale) { x1 *= aScale; x2 *= aScale; x3 *= aScale; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void operator/=(T aDiv) { x1 /= aDiv; x2 /= aDiv; x3 /= aDiv; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator==(const FR2Vect3TC& arOther) const { return x1 == arOther.x1 && x2 == arOther.x2 && x3 == arOther.x3; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator!=(const FR2Vect3TC& arOther) const { return !(*this == arOther); }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T lengthSqr() const { return x1 * x1 + x2 * x2 + x3 * x3; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T length() const { return (T)sqrt((double)lengthSqr()); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const FR2Vect3TC cross(FR2Vect3TC aOther) const
    {
        return FR2Vect3TC(x2 * aOther.x3 - x3 * aOther.x2, x3 * aOther.x1 - x1 * aOther.x3, x1 * aOther.x2 - x2 * aOther.x1);
    }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T dot(FR2Vect3TC aOther) const { return x1 * aOther.x1 + x2 * aOther.x2 + x3 * aOther.x3; }

    T x1;                               // 00. Name src: OR PDB
    T x2;                               // 04. Name src: OR PDB
    T x3;                               // 08. Name src: OR PDB
};

#endif

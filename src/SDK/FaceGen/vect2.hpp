// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/vect2.hpp).
#ifndef SDK_FACEGEN_VECT2_HPP
#define SDK_FACEGEN_VECT2_HPP

// Two component vector of the FaceGen SDK.
// CLASS FR2Vect2TC. Name src: OR PDB
#include "Types.h"
// Type location src: FNV PDB.
template <class T>
class FR2Vect2TC
{
public:
    T x1;                           // 00. Name src: OR PDB
    T x2;                           // 04. Name src: OR PDB

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FR2Vect2TC() {}
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit FR2Vect2TC(T aValue) : x1(aValue), x2(aValue) {}
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FR2Vect2TC(T aX1, T aX2) : x1(aX1), x2(aX2) {}
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FR2Vect2TC(const FR2Vect2TC& arOther) : x1(arOther.x1), x2(arOther.x2) {}

    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T& operator[](UInt32 i) { return (&x1)[i]; }
};

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/vect4.hpp).
#ifndef SDK_FACEGEN_VECT4_HPP
#define SDK_FACEGEN_VECT4_HPP

// Four component vector of the FaceGen SDK.
// Type location src: FNV PDB.
// CLASS FutVect4TC. Name src: OR PDB
template <class T>
class FutVect4TC
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FutVect4TC() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FutVect4TC(const T& a1, const T& a2, const T& a3, const T& a4) : x1(a1), x2(a2), x3(a3), x4(a4) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit FutVect4TC(T aVal) : x1(aVal), x2(aVal), x3(aVal), x4(aVal) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T& operator[](unsigned int auiIndex) { return (&x1)[auiIndex]; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const T& operator[](unsigned int auiIndex) const { return (&x1)[auiIndex]; }

    T x1;                           // 00. Name src: OR PDB
    T x2;                           // 04. Name src: OR PDB
    T x3;                           // 08. Name src: OR PDB
    T x4;                           // 0C. Name src: OR PDB
};

#endif

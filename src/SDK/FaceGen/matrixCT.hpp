// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/matrixCT.hpp).
#ifndef SDK_FACEGEN_MATRIXCT_HPP
#define SDK_FACEGEN_MATRIXCT_HPP

#include "Types.h"
#include "vect2.hpp"

// Type location src: FNV PDB.
// CLASS FR2MatrixCTC. Name src: OR PDB
template <class T, UInt32 R, UInt32 C>
class FR2MatrixCTC
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void setZero()
    {
        for (UInt32 i = 0; i < R * C; i++)
            m[i] = 0;
    }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T& operator[](UInt32 i) { return m[i]; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const T& operator[](UInt32 i) const { return m[i]; }

    T m[R * C];  // Name src: inferred
};

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
FR2Vect2TC<T> operator*(const FR2MatrixCTC<T, 2, 2>& arMatrix, const FR2Vect2TC<T>& arVector)
{
    FR2Vect2TC<T> Result;
    Result.x1 = arMatrix[0] * arVector.x1 + arMatrix[1] * arVector.x2;
    Result.x2 = arMatrix[2] * arVector.x1 + arMatrix[3] * arVector.x2;
    return Result;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
FR2MatrixCTC<T, 2, 2> futMatInverse22(const FR2MatrixCTC<T, 2, 2>& arMatrix)
{
    T fInvDet = 1.0f / (arMatrix[0] * arMatrix[3] - arMatrix[1] * arMatrix[2]);
    FR2MatrixCTC<T, 2, 2> kResult;
    kResult[0] = arMatrix[3] * fInvDet;
    kResult[1] = -arMatrix[1] * fInvDet;
    kResult[2] = -arMatrix[2] * fInvDet;
    kResult[3] = arMatrix[0] * fInvDet;
    return kResult;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
FR2MatrixCTC<T, 2, 2> futMatInverse(const FR2MatrixCTC<T, 2, 2>& arMatrix)
{
    return futMatInverse22(arMatrix);
}

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/matrixVT.hpp).
#ifndef SDK_FACEGEN_MATRIXVT_HPP
#define SDK_FACEGEN_MATRIXVT_HPP

#include <string.h>
#include "Types.h"
#include <vector>

extern "C" void __cdecl _invalid_parameter_noinfo();

// Custom STL allocator of the FaceGen tables (also used by SpeedTree's CIndexedGeometry tables): unbounded
// max_size, unchecked operator new(n * sizeof(T)) (the form heap), never-equal comparison.
// Type location src: inferred.
// CLASS FaceGenAlloc. Name src: inferred
template <class T>
struct FaceGenAlloc : public std::allocator<T>
{
    // Type location src: inferred.
    template <class U> struct rebind { typedef FaceGenAlloc<U> other; };
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FaceGenAlloc() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <class U> FaceGenAlloc(const FaceGenAlloc<U>&) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* allocate(size_t n, const void* = 0) { return (T*)operator new(n * sizeof(T)); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void deallocate(T* p, size_t) { operator delete(p); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    size_t max_size() const throw() { return (size_t)-1; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void construct(T* p, const T& v) { new ((void*)p) T(v); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void destroy(T* p) { p->~T(); }
    // Never equal, so vector::swap takes the copy-and-assign branch.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <class U> bool operator==(const FaceGenAlloc<U>&) const { return false; }
};

// Type location src: OR PDB.
// CLASS FR2MatrixVTC. Name src: OR PDB
template <class T>
class FR2MatrixVTC
{
public:
    // Name src: OR PDB
    // Type location src: FNV PDB.
    class RowT
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        RowT(T* ap, size_t an) : p(ap), n(an) {}
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T& operator[](size_t auiCol) { return p[auiCol]; }
        T* const p;    // Name src: OR PDB
        size_t n;      // Name src: OR PDB
    };
    // Type location src: FNV PDB.
    class RowConstT
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        RowConstT(const T* ap, size_t an) : p(ap), n(an) {}
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const T& operator[](size_t auiCol) const { return p[auiCol]; }
        const T* const p;    // Name src: OR PDB
        size_t n;            // Name src: OR PDB
    };

    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FR2MatrixVTC() : nrows(0), ncols(0)
    {
        data.clear();
    }
    // Zero filled nrows by ncols table.
    // FUNCTION PC1.2.1 0x00552240 XB1.2.1 0x822AB010 PC1.2 0x005526B0 PC1.1 0x00545F10 PC1.0 0x00546560 XB1.0 ?.
    FR2MatrixVTC(UInt32 auiCount, UInt32 auiStride);
    // Copy constructor.
    FR2MatrixVTC(const FR2MatrixVTC& arOther);
    // Matrix product of this table with another.
    FR2MatrixVTC operator*(const FR2MatrixVTC& m) const;
    // Transposed copy of this table.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00552730 XB1.2.1 0x822AAD08 PC1.2 0x00552BA0 PC1.1 0x005463B0 PC1.0 0x005469C0 XB1.0 ?.
    FR2MatrixVTC transpose() const;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~FR2MatrixVTC() {}
    // &data[0] with the checked iterator test.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* GetValues()
    {
        return &data[0];
    }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FR2MatrixVTC subMatrix(UInt32 auiFirstRow, UInt32 auiFirstCol, UInt32 auiNumRows, UInt32 auiNumCols) const
    {
        FR2MatrixVTC kResult(auiNumRows, auiNumCols);
        for (UInt32 i = 0; i < auiNumRows; i++)
            for (UInt32 j = 0; j < auiNumCols; j++)
                kResult.data[i * auiNumCols + j] = data[(auiFirstRow + i) * ncols + auiFirstCol + j];
        return kResult;
    }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 numRows() const { return nrows; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 numCols() const { return ncols; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RowT operator[](size_t auiRow) { return RowT(GetValues() + ncols * auiRow, ncols); }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RowConstT operator[](size_t auiRow) const { return RowConstT(&data[0] + ncols * auiRow, ncols); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* Row(UInt32 auiRow)
    {
        return GetValues() + ncols * auiRow;
    }
    // Sets the dimensions and zero-extends the data.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void resize(UInt32 auiCount, UInt32 auiStride)
    {
        nrows = auiCount;
        ncols = auiStride;
        data.resize(auiCount * auiStride, 0.0f);
    }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void setZero()
    {
        if (nrows)
            memset(GetValues(), 0, nrows * ncols * sizeof(T));
    }

    bool operator==(const FR2MatrixVTC& arOther) const;
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator!=(const FR2MatrixVTC& arOther) const { return !(*this == arOther); }
    // Copies the data of another table.
    FR2MatrixVTC& operator=(const FR2MatrixVTC& arSrc);
    // Scales every value.
    FR2MatrixVTC& operator*=(T afScale);
    // Adds another table of the same shape.
    FR2MatrixVTC& operator+=(const FR2MatrixVTC& arOther);
    // Sum of this table and another of the same shape.
    FR2MatrixVTC operator+(const FR2MatrixVTC& arOther) const;
    // Difference of this table and another of the same shape.
    FR2MatrixVTC operator-(const FR2MatrixVTC& arOther) const;
    // Scaled copy of this table.
    FR2MatrixVTC operator*(T afScale) const;
    // Copy of this table divided by a scalar.
    FR2MatrixVTC operator/(T afDivisor) const;
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FR2MatrixVTC& operator/=(T afDivisor) { return *this *= (T)1 / afDivisor; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FR2MatrixVTC& operator-=(const FR2MatrixVTC& arOther)
    {
        for (UInt32 i = 0; i < nrows * ncols; i++)
            data[i] -= arOther.data[i];
        return *this;
    }
    // Sum of the squared values.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005511D0 XB1.2.1 0x822AAE10 PC1.2 0x00551550 PC1.1 0x005459D0 PC1.0 0x00545FF0 XB1.0 ?.
    T lengthSqr() const;

    UInt32 nrows;                   // 00. Name src: OR PDB
    UInt32 ncols;                  // 04. Name src: OR PDB
    std::vector<T, FaceGenAlloc<T> > data;      // 08. Name src: OR PDB
};

// float members specialised in FanControls.cpp and BSFaceGenManager.cpp.
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::operator/(float afDivisor) const;
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::operator*(const FR2MatrixVTC<float>& m) const;
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::transpose() const;
template <> FR2MatrixVTC<float>& FR2MatrixVTC<float>::operator*=(float afScale);
template <> FR2MatrixVTC<float>& FR2MatrixVTC<float>::operator+=(const FR2MatrixVTC<float>& m);
template <> FR2MatrixVTC<float> FR2MatrixVTC<float>::operator*(float afScale) const;

#endif

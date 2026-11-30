// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/htl/hkAlgorithm.h).
#ifndef HK_BASE_HKALGORITHM_H
#define HK_BASE_HKALGORITHM_H

#include <hkbase/types/hkBaseTypes.h>

namespace hkAlgorithm
{
    /// swap the elements
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <typename T>
    HK_FORCE_INLINE void HK_CALL swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    /// swap the 16 byte aligned elements
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <typename T>
    HK_FORCE_INLINE void HK_CALL swap16(T& x, T& y)
    {
        HK_ALIGN16( T t ) = x;
        x = y;
        y = t;
    }

    // Type location src: inferred.
    template <typename T>
    struct less
    {
        HK_FORCE_INLINE bool operator()(const T& a, const T& b) { return a < b; }
    };

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <typename T, typename L>
    HK_FORCE_INLINE void quickSort(T* pArr, int numElem, L cmpLess)
    {
        if (numElem > 1)
        {
            quickSortRecursive(pArr, 0, numElem - 1, cmpLess);
        }
    }

    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <typename T>
    HK_FORCE_INLINE void quickSort(T* pArr, int numElem)
    {
        quickSort(pArr, numElem, less<T>());
    }
}

#include <hkbase/htl/hkAlgorithm.inl>

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkStream.h).
#ifndef BSHAVOK_BHKSTREAM_H
#define BSHAVOK_BHKSTREAM_H

#include <hkbase/htl/hkArray.h>
#include <hkmath/hkMath.h>
#include "Types.h"

// Stream and compare helpers for the Havok data saved in NIF files.
// NAMESPACE bhkStream. Name src: OR PDB
// ?IsEqual@bhkStream@@YA_N...)
class NiStream;
class hkMoppCode;
namespace bhkStream
{
    int LoadBinary(NiStream& arStream, hkMoppCode*& arpCode);
    int SaveBinary(NiStream& arStream, const hkMoppCode* apCode);
    int LoadBinary(NiStream& arStream, hkArray<hkVector4>& arVectors);
    int SaveBinary(NiStream& arStream, hkArray<hkVector4>& arVectors);
    int LoadBinary(NiStream& arStream, hkArray<unsigned int>& arArray);
    int SaveBinary(NiStream& arStream, hkArray<unsigned int>& arArray);
    // Whether two vectors match within a small tolerance (hkVector4::equals4).
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline bool IsEqual(const hkVector4& arVector1, const hkVector4& arVector2)
    {
        const hkQuadReal diff = _mm_and_ps(_mm_sub_ps(arVector1.getQuad(), arVector2.getQuad()), *reinterpret_cast<const hkQuadReal*>(hkVectorAbsMask));
        const hkQuadReal eps = _mm_set_ps1(1e-3f);
        return _mm_movemask_ps(_mm_cmplt_ps(eps, diff)) == 0;
    }
    bool IsEqual(hkArray<hkVector4>& arArray1, hkArray<hkVector4>& arArray2);
}

#endif

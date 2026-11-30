// File src: inferred.
// Three int arrays at +0x08/+0x14/+0x20 as walked by hkConvexPieceMeshShape::calcStatistics.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_CONVEXPIECEMESH_HKCONVEXPIECESTREAMDATA_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_CONVEXPIECEMESH_HKCONVEXPIECESTREAMDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: TDU PDB.
class hkConvexPieceStreamData : public hkReferencedObject
{
public:
    hkArray<hkUint32> m_convexPieceStream;           // +0x08. Name src: inferred
    hkArray<hkUint32> m_convexPieceOffsets;          // +0x14. Name src: inferred
    hkArray<hkUint32> m_convexPieceSingleTriangles;  // +0x20. Name src: inferred
};

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkInternal/collide/util/hkCollideTriangleUtil.h).
#ifndef HK_SDK_HKINTERNAL_COLLIDE_UTIL_HKCOLLIDETRIANGLEUTIL_H
#define HK_SDK_HKINTERNAL_COLLIDE_UTIL_HKCOLLIDETRIANGLEUTIL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>

// Type location src: FNV PDB.
class hkCollideTriangleUtil
{
public:
    static const char maskToIndex[];
    static const char vertexToEdgeLut[];
    enum { CLSLS_POINTA_START = 1, CLSLS_POINTA_END = 2, CLSLS_POINTB_START = 4, CLSLS_POINTB_END = 8 };
    // Type location src: inferred.
    enum ClosestPointTriangleStatus { HIT_TRIANGLE_FACE = 0, HIT_TRIANGLE_EDGE = 1 };
    // Type location src: inferred.
    struct ClosestLineSegLineSegResult
    {
    public:
        ClosestLineSegLineSegResult(hkCollideTriangleUtil::ClosestLineSegLineSegResult*);
        ClosestLineSegLineSegResult(const hkCollideTriangleUtil::ClosestLineSegLineSegResult&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ClosestLineSegLineSegResult() {}
        hkVector4 m_closestPointA;  // x64 +0x0. Name src: OR PDB
        hkVector4 m_closestAminusClosestB;  // x64 +0x10. Name src: OR PDB
        float m_distanceSquared;  // x64 +0x20. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ClosestPointLineSegResult
    {
    public:
        ClosestPointLineSegResult(hkCollideTriangleUtil::ClosestPointLineSegResult*);
        ClosestPointLineSegResult(const hkCollideTriangleUtil::ClosestPointLineSegResult&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ClosestPointLineSegResult() {}
        hkVector4 m_pointOnEdge;  // x64 +0x0. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ClosestPointTriangleCache
    {
    public:
        float m_QQ;  // x64 +0x0. Name src: OR PDB
        float m_RR;  // x64 +0x4. Name src: OR PDB
        float m_QR;  // x64 +0x8. Name src: OR PDB
        float m_invTriNormal;  // x64 +0xC. Name src: OR PDB
    };
    // Type location src: inferred.
    struct ClosestPointTriangleResult
    {
    public:
        void calcClosestPoint(const hkVector4&,hkVector4&);
        ClosestPointTriangleResult(hkCollideTriangleUtil::ClosestPointTriangleResult*);
        ClosestPointTriangleResult(const hkCollideTriangleUtil::ClosestPointTriangleResult&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        __forceinline ClosestPointTriangleResult() {}
        hkVector4 hitDirection;  // x64 +0x0. Name src: OR PDB
        float distance;  // x64 +0x10. Name src: OR PDB
    };
    // Type location src: inferred.
    struct PointTriangleDistanceCache
    {
    public:
        float m_invEdgeLen[3];  // x64 +0x0. Name src: OR PDB
        float m_invNormalLen;  // x64 +0xC. Name src: OR PDB
        float m_normalLen;  // x64 +0x10. Name src: OR PDB
    };
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008D1700 XB1.2.1 ? PC1.2 0x007299C0 PC1.1 0x007A5560 PC1.0 0x007A56B0 XB1.0 ?.
    static void HK_CALL calcBarycentricCoordinates(const hkVector4& pos,const hkVector4& t0,const hkVector4& t1,const hkVector4& t2,float* result);
    static int HK_CALL closestLineSegLineSeg(const hkVector4&,const hkVector4&,const hkVector4&,const hkVector4&,hkCollideTriangleUtil::ClosestLineSegLineSegResult&);
    static int HK_CALL closestPointLineSeg(const hkVector4&,const hkVector4&,const hkVector4&,hkCollideTriangleUtil::ClosestPointLineSegResult&);
    static void HK_CALL setupClosestPointTriangleCache(const hkVector4* tri,hkCollideTriangleUtil::ClosestPointTriangleCache& cache);
    static hkCollideTriangleUtil::ClosestPointTriangleStatus HK_CALL closestPointTriangle(const hkVector4&,const hkVector4*,const hkCollideTriangleUtil::ClosestPointTriangleCache&,hkCollideTriangleUtil::ClosestPointTriangleResult&);
    static void setupPointTriangleDistanceCache(const hkVector4* tri,hkCollideTriangleUtil::PointTriangleDistanceCache& cache);
protected:
};

#endif

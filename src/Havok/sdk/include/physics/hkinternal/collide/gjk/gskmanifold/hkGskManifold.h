// File src: inferred.
// The up-to-four-point GSK contact manifold.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_GJK_GSKMANIFOLD_HKGSKMANIFOLD_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_GJK_GSKMANIFOLD_HKGSKMANIFOLD_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

typedef unsigned short hkContactPointId;

// Type location src: TDU PDB.
struct hkGskManifold
{
    // Type location src: inferred.
    struct ContactPoint
    {
        hkUint8 m_dimA;  // Name src: FNV PDB
        hkUint8 m_dimB;  // Name src: FNV PDB
        hkContactPointId m_id;  // Name src: FNV PDB
        union
        {
            hkUint8 m_vert[4];  // Name src: FNV PDB
            hkUint32 m_allVerts;  // Name src: FNV PDB
        };
    };

    typedef hkUint16 VertexId;

    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE VertexId getVertexId( const ContactPoint& cp, int vertNr ) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE VertexId* getVertexIds();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const VertexId* getVertexIds() const;
    // Name src: TDU PDB; one dword store clears the three counts and the pad byte.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void init() { *reinterpret_cast<hkUint32*>(this) = 0; }
    // Name src: TDU PDB; body: 5.1 hkpGskManifold.h.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getTotalSizeInBytes() { return 4 + m_numContactPoints * sizeof(ContactPoint) + (m_numVertsA + m_numVertsB) * sizeof(VertexId); }

    hkUint8 m_numVertsA;  // Name src: inferred
    hkUint8 m_numVertsB;  // Name src: inferred
    hkUint8 m_numContactPoints;  // Name src: inferred
    ContactPoint m_contactPoints[4];  // Name src: inferred
    hkUint8 m_padding[32];  // Name src: inferred
};

// hkGskManifold.inl (5.1 hkpGskManifold.h): the vertex ids follow the used contact points
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkGskManifold::VertexId* hkGskManifold::getVertexIds()
{
    return (VertexId*)( &m_contactPoints[m_numContactPoints] );
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const hkGskManifold::VertexId* hkGskManifold::getVertexIds() const
{
    return (const VertexId*)( &m_contactPoints[m_numContactPoints] );
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkUint16 hkGskManifold::getVertexId( const ContactPoint& cp, int vertNr ) const
{
    return *reinterpret_cast<const VertexId*>( reinterpret_cast<const char*>(getVertexIds()) + (hkUint8)(cp.m_vert[vertNr] >> 3) );	// sizeof(VertexId)/sizeof(hkVector4)
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00939B00 XB1.2.1 0x828637D8 PC1.2 0x00791E20 PC1.1 0x0082CA30 PC1.0 0x0082C9B0 XB1.0 ?.
void HK_CALL hkGskManifold_removePoint(hkGskManifold* manifold, int index);

class hkContactMgr;
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00939B60 XB1.2.1 0x82863868 PC1.2 0x00791E80 PC1.1 0x0082CA90 PC1.0 0x0082CA10 XB1.0 ?.
void HK_CALL hkGskManifold_cleanup(hkGskManifold* manifold, hkContactMgr* contactMgr);

// The remaining manifold utilities ( ; the 3.1 addPoint has no output argument). Name src: TH1 PDB.
#include <hkcollide/shape/hkCdVertex.h>
class hkCdBody;
class hkGskCache;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;
struct hkProcessCdPoint;

// Name src: TH1 PDB.
// Type location src: inferred.
struct hkGskManifoldWork
{
    hkCdVertex m_vertices[16];  // Name src: inferred
    hkVector4 m_masterNormal;  // +0x100. Name src: inferred
    hkReal m_radiusA;  // +0x110. Name src: inferred
    hkReal m_radiusB;  // +0x114. Name src: inferred
    hkReal m_keepContact;  // +0x118. Name src: inferred
    hkReal m_radiusSumSqrd;  // +0x11C. Name src: inferred
};

// Type location src: inferred.
enum hkGskManifoldAddStatus
{
    HK_GSK_MANIFOLD_POINT_REPLACED0,
    HK_GSK_MANIFOLD_POINT_REPLACED1,
    HK_GSK_MANIFOLD_POINT_REPLACED2,
    HK_GSK_MANIFOLD_POINT_REPLACED3,
    HK_GSK_MANIFOLD_POINT_ADDED,
    HK_GSK_MANIFOLD_POINT_REJECTED,
    HK_GSK_MANIFOLD_TWO_POINT2_REJECTED
};

// Type location src: inferred.
enum hkGskManifoldUtilMgrHandling
{
    HK_GSK_MANIFOLD_CREATE_ID_ALWAYS,
    HK_GSK_MANIFOLD_NO_ID_FOR_POTENTIALS
};

void HK_CALL hkGskManifold_verifyAndGetPoints(hkGskManifold& manifold, const hkGskManifoldWork& work, int firstPointIndex, hkProcessCollisionOutput& processOut, hkContactMgr* mgr);
bool HK_CALL hkGskManifold_doesPointExistAndResort(hkGskManifold& manifold, const hkGskCache& newPoint);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093AB40 XB1.2.1 0x82864888 PC1.2 0x00792E60 PC1.1 0x0082DA70 PC1.0 0x0082D9F0 XB1.0 ?.
hkGskManifoldAddStatus HK_CALL hkGskManifold_addPoint(hkGskManifold& manifold, const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, const hkGskCache& newPoint, hkProcessCdPoint* newCdPointInResultArray, hkProcessCdPoint* resultPointArray, hkContactMgr* mgr, hkGskManifoldUtilMgrHandling mgrHandling);

#endif

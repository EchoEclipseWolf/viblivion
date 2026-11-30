// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGeomHull.obj).
// / hkGeomHull.
#ifndef HK_INTERNAL_PREPROCESS_CONVEXHULL_HKGEOMHULL_H
#define HK_INTERNAL_PREPROCESS_CONVEXHULL_HKGEOMHULL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: inferred.
class hkGeomEdge
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkVector4* getVertex(const hkVector4* vertexBase) const { return &vertexBase[m_vertex]; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkGeomEdge* getMirror(hkGeomEdge* edgeBase) const { return &edgeBase[m_mirror]; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkGeomEdge* getNext(hkGeomEdge* edgeBase) const { return &edgeBase[m_next]; }

    hkUint16 m_vertex;  // +0x0. Name src: inferred
    hkUint16 m_mirror;  // +0x2. Name src: inferred
    hkUint16 m_next;  // +0x4. Name src: inferred
    hkUint16 m_info;  // +0x6. Name src: inferred
};

// Type location src: TDU PDB.
class hkGeomHull
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00933D80 XB1.2.1 0x82857080 PC1.2 0x0078C0A0 PC1.1 0x00826CB0 PC1.0 0x00826C30 XB1.0 ?.
    hkGeomHull();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00933810 XB1.2.1 0x82856B90 PC1.2 0x0078BB30 PC1.1 0x00826740 PC1.0 0x008266C0 XB1.0 ?.
    void initializeWithVertex(int vertex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00933870 XB1.2.1 0x82856C10 PC1.2 0x0078BB90 PC1.1 0x008267A0 PC1.0 0x00826720 XB1.0 ?.
    void initializeWithEdge(int vertexA, int vertexB);
    void initializeWithTriangle(int vertexA, int vertexB, int vertexC);

    hkVector4* m_vertexBase;  // +0x0. Name src: inferred
    hkInplaceArray<hkGeomEdge, 128> m_edges;  // +0x4. Name src: inferred
};

#endif

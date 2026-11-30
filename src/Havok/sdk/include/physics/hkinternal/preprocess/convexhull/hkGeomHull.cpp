// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGeomHull.obj).

#include <string.h>
#include <hkbase/hkBase.h>
#include <hkinternal/preprocess/convexhull/hkGeomHull.h>
#include <hkmath/hkMath.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00933810 XB1.2.1 0x82856B90 PC1.2 0x0078BB30 PC1.1 0x00826740 PC1.0 0x008266C0 XB1.0 ?.
void hkGeomHull::initializeWithVertex(int vertex)
{
    m_edges.clear();
    hkGeomEdge edge;
    edge.m_vertex = static_cast<hkUint16>(vertex);
    edge.m_mirror = 0;
    edge.m_next = 0;
    m_edges.pushBack(edge);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00933870 XB1.2.1 0x82856C10 PC1.2 0x0078BB90 PC1.1 0x008267A0 PC1.0 0x00826720 XB1.0 ?.
void hkGeomHull::initializeWithEdge(int vertexA, int vertexB)
{
    m_edges.clear();
    hkGeomEdge a;
    a.m_vertex = static_cast<hkUint16>(vertexA);
    a.m_mirror = 1;
    a.m_next = 1;
    hkGeomEdge b;
    b.m_vertex = static_cast<hkUint16>(vertexB);
    b.m_mirror = 0;
    b.m_next = 0;
    m_edges.pushBack(a);
    m_edges.pushBack(b);
}

// Name src: TDU PDB. A degenerate (collinear) triangle collapses to its longest edge,.
// FUNCTION PC1.2.1 0x00933920 XB1.2.1 0x82856CE0 PC1.2 0x0078BC40 PC1.1 0x00826850 PC1.0 0x008267D0 XB1.0 ?.
// A degenerate (collinear) triangle collapses to its longest edge,
// otherwise six half-edges form the two faces.
void hkGeomHull::initializeWithTriangle(int vertexA, int vertexB, int vertexC)
{
    m_edges.clear();

    hkVector4 ab;
    memcpy(&ab, &m_vertexBase[vertexB], sizeof(ab));
    ab.sub4(m_vertexBase[vertexA]);
    hkReal lenAB = ab.lengthSquared4();
    hkVector4 bc;
    memcpy(&bc, &m_vertexBase[vertexC], sizeof(bc));
    bc.sub4(m_vertexBase[vertexB]);
    hkReal lenBC = bc.lengthSquared4();
    hkVector4 ca;
    memcpy(&ca, &m_vertexBase[vertexA], sizeof(ca));
    ca.sub4(m_vertexBase[vertexC]);
    hkReal lenCA = ca.lengthSquared4();

    ab.normalize3();
    bc.normalize3();
    hkVector4 diff;
    diff.setSub4(bc, ab);
    if (diff.lengthSquared3() < 1e-6f)
    {
        hkReal maxLen = (lenBC > lenCA) ? lenBC : lenCA;
        if (lenAB > maxLen)
        {
            maxLen = lenAB;
        }
        if (lenAB == maxLen)
        {
            initializeWithEdge(vertexA, vertexB);
            return;
        }
        if (lenBC == maxLen)
        {
            initializeWithEdge(vertexB, vertexC);
            return;
        }
        if (lenCA == maxLen)
        {
            initializeWithEdge(vertexC, vertexA);
        }
        return;
    }

    hkGeomEdge e0; e0.m_vertex = static_cast<hkUint16>(vertexA); e0.m_mirror = 1; e0.m_next = 2;
    hkGeomEdge e1; e1.m_vertex = static_cast<hkUint16>(vertexB); e1.m_mirror = 0; e1.m_next = 5;
    hkGeomEdge e2; e2.m_vertex = static_cast<hkUint16>(vertexB); e2.m_mirror = 3; e2.m_next = 4;
    hkGeomEdge e3; e3.m_vertex = static_cast<hkUint16>(vertexC); e3.m_mirror = 2; e3.m_next = 1;
    hkGeomEdge e4; e4.m_vertex = static_cast<hkUint16>(vertexC); e4.m_mirror = 5; e4.m_next = 0;
    hkGeomEdge e5; e5.m_vertex = static_cast<hkUint16>(vertexA); e5.m_mirror = 4; e5.m_next = 3;
    m_edges.pushBack(e0);
    m_edges.pushBack(e1);
    m_edges.pushBack(e2);
    m_edges.pushBack(e3);
    m_edges.pushBack(e4);
    m_edges.pushBack(e5);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00933D80 XB1.2.1 0x82857080 PC1.2 0x0078C0A0 PC1.1 0x00826CB0 PC1.0 0x00826C30 XB1.0 ?.
hkGeomHull::hkGeomHull()
	: m_vertexBase(HK_NULL)
{
	m_edges.setSize(0);
}

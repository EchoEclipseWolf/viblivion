// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkWingedEdge.obj).
// The 3.1 entry points differ slightly from 3.1.1/4.x: findTriangleOnNearestPlane is the 3.1 nearest-face scan, and
// the expansion steps take pointers where 3.1.1 takes references. Name src: TDU PDB.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_GJK_HKWINGEDEDGE_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_GJK_HKWINGEDEDGE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkArray.h>
#include <hkcollide/shape/hkCdVertex.h>

// Type location src: FNV PDB.
// CLASS hkWingedEdge. Name src: TDU PDB
class hkWingedEdge
{
public:
    // Type location src: inferred.
    enum WingedEdgeStatus
    {
        HK_WINGED_EDGE_OK = 0,
        HK_WINGED_EDGE_OUT_OF_MEMORY = 1,
        HK_WINGED_EDGE_FAIL = 2
    };

    struct Edge;
    struct Triangle;

    // Type location src: inferred.
    struct Vertex
    {
        Vertex& operator=(const Vertex& other);

        hkVector4 m_position;   // +0x00 (A - B, in A space). Name src: FNV PDB
        hkCdVertex m_pointAinA; // +0x10. Name src: FNV PDB
        hkCdVertex m_pointBinB; // +0x20. Name src: FNV PDB
        Edge* m_referee;        // +0x30 (boundary edge link while the polytope is expanded). Name src: FNV PDB
    };

    // Type location src: inferred.
    struct Edge
    {
        Vertex* m_vertex;       // +0x0. Name src: FNV PDB
        Edge* m_next;           // +0x4. Name src: FNV PDB
        Edge* m_neighbour;      // +0x8. Name src: FNV PDB
        Triangle* m_triangle;   // +0xC. Name src: FNV PDB
    };

    // Type location src: FNV PDB.
    struct Triangle
    {
        // Type location src: inferred.
        enum TriangleState
        {
            HK_NOT_VISITED = 0,
            HK_VISIBLE = 1,
            HK_INVISIBLE = 2,
            HK_FIND_NEAREST_TRIANGLE_VISITED = 3,
            HK_UNKNOWN = 4
        };

        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 0x00958E50 XB1.2.1 ? PC1.2 0x007B11E0 PC1.1 0x0084BE10 PC1.0 0x0084BD00 XB1.0 ?.
        void calculateTriangleData();
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 0x00958A30 XB1.2.1 ? PC1.2 0x007B0DC0 PC1.1 0x0084B9F0 PC1.0 0x0084B8E0 XB1.0 ?.
        TriangleState calcStateAndUpdateTolerance(const hkVector4& point, hkReal& toleranceBorder, hkReal& previousMinimumDistance) const;

        hkVector4 m_normal;         // +0x00. Name src: FNV PDB
        hkReal m_distanceToOrigin;  // +0x10. Name src: FNV PDB
        Edge m_edge[3];             // +0x14. Name src: FNV PDB
        TriangleState m_state;      // +0x44. Name src: FNV PDB
    };

    enum { MAX_VERTICES = 55, MAX_TRIANGLES = 100 };
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE Vertex* allocateVertex() { return &m_vertex[m_numVertices++]; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool hasFreeVertex() { return m_numVertices < MAX_VERTICES; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void initialiseVibisilityTolerance()
    {
        m_previousMinimumDistance = 3.402823466e+38F;
        m_toleranceBorder = 0.0000001f;
    }
    // Name src: TDU PDB; the exe constant is 55 (MAX_VERTICES).
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int numFreeTriangles() { return m_numFreeTriangle + MAX_VERTICES - m_numTriangles; }

    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00951BD0 XB1.2.1 0x8287F4C0 PC1.2 0x007A9F30 PC1.1 0x00844BC0 PC1.0 0x00844AC0 XB1.0 ?.
    void init(const hkCdVertex* AinA, const hkCdVertex* BinB, const hkVector4* simplex);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x009517D0 XB1.2.1 ? PC1.2 0x007A9B30 PC1.1 0x008447C0 PC1.0 0x008446C0 XB1.0 ?.
    Triangle* findTriangleOnNearestPlane();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00959410 XB1.2.1 0x828877A0 PC1.2 0x007B17A0 PC1.1 0x0084C3D0 PC1.0 0x0084C2C0 XB1.0 ?.
    WingedEdgeStatus findVisibilityBoundaryEdges(Triangle* triangle, const hkVector4& point, int& numBoundaryEdges, Edge*& lastBoundaryEdge);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00958C20 XB1.2.1 0x828871E0 PC1.2 0x007B0FB0 PC1.1 0x0084BBE0 PC1.0 0x0084BAD0 XB1.0 ?.
    WingedEdgeStatus initializePolytopeExpansion(hkArray<Triangle*>& triangles, int numBoundaryEdges, Edge* lastBoundaryEdge, Vertex*& newVertex);
    // Name src: TDU PDB. Was exact as a standalone donor port. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009595A0 XB1.2.1 0x82887958 PC1.2 0x007B1930 PC1.1 0x0084C560 PC1.0 0x0084C450 XB1.0 ?.
    WingedEdgeStatus patchInBoundaryToPointOfViewExpansion(int chainLength, Edge* edgeChain, Vertex* pointOfView);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00959480 XB1.2.1 0x82887830 PC1.2 0x007B1810 PC1.1 0x0084C440 PC1.0 0x0084C330 XB1.0 ?.
    void addTetrahedron();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00958F40 XB1.2.1 0x82887420 PC1.2 0x007B12D0 PC1.1 0x0084BF00 PC1.0 0x0084BDF0 XB1.0 ?.
    Triangle* findTriangleNearestOrigin(Triangle* triangleOnNearestPlane);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00959090 XB1.2.1 0x82887578 PC1.2 0x007B1420 PC1.1 0x0084C050 PC1.0 0x0084BF40 XB1.0 ?.
    static void find2ClosestMultiTriangles(hkWingedEdge& we0, hkWingedEdge& we1, hkVector4& directionOut, Triangle*& nearestTriangle0, Triangle*& nearestTriangle1);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x009589E0 XB1.2.1 ? PC1.2 0x007B0D70 PC1.1 0x0084B9A0 PC1.0 0x0084B890 XB1.0 ?.
    void resetTriangleAndVertexStates();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00958BA0 XB1.2.1 ? PC1.2 0x007B0F30 PC1.1 0x0084BB60 PC1.0 0x0084BA50 XB1.0 ?.
    void allocateTriangles(hkArray<Triangle*>& triangles, int numTriangles);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00958AD0 XB1.2.1 0x82887038 PC1.2 0x007B0E60 PC1.1 0x0084BA90 PC1.0 0x0084B980 XB1.0 ?.
    WingedEdgeStatus findVisibleTriangles(Triangle* initialTriangle, const hkVector4& pointOfView, int& chainLength, Edge*& edgeChain);

    hkReal m_toleranceBorder;           // +0x00. Name src: FNV PDB
    hkReal m_previousMinimumDistance;   // +0x04. Name src: FNV PDB
    int m_numVertices;                  // +0x08. Name src: FNV PDB
    int m_numFreeTriangle;              // +0x0C. Name src: FNV PDB
    int m_numTriangles;                 // +0x10. Name src: FNV PDB
    Vertex m_vertex[MAX_VERTICES];      // +0x20. Name src: FNV PDB
    Triangle* m_freeTriangle[MAX_TRIANGLES];  // +0xDE0. Name src: FNV PDB
    Triangle m_triangles[MAX_TRIANGLES];      // +0xF70. Name src: FNV PDB
};


#endif

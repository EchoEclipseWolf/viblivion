// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkGeomConvexHullBuilder.obj).
// Static hull-building helpers and their records.
#ifndef HK_INTERNAL_PREPROCESS_CONVEXHULL_HKGEOMCONVEXHULLBUILDER_H
#define HK_INTERNAL_PREPROCESS_CONVEXHULL_HKGEOMCONVEXHULLBUILDER_H
#include <hkinternal/preprocess/convexhull/hkGeomHull.h>
#include <hkinternal/preprocess/convexhull/hkGeometryUtility.h>

class hkAabb;
struct hkGeometry;

// Type location src: inferred.
struct hkGeomConvexHullTolerances
{
    hkBool m_postFilter;  // +0x00. Name src: inferred
    hkBool m_runConvertToUnitCube;  // +0x01. Name src: inferred
    hkBool m_accurateButSlow;  // +0x02. Name src: inferred
    hkReal m_weld_tolerance;  // +0x04. Name src: inferred
    hkReal m_degenerate_tolerance;  // +0x08. Name src: inferred
    hkReal m_coplanar_vertices_tolerance;  // +0x0C. Name src: inferred
    hkReal m_coplanar_plane_tolerance;  // +0x10. Name src: inferred
    hkReal m_coplanar_tolerance;  // +0x14. Name src: inferred
    hkReal m_oppositeNormal_tolerance;  // +0x18. Name src: inferred
    hkReal m__min_proj;  // +0x1C. Name src: inferred
    hkReal m__maxAngle;  // +0x20. Name src: inferred
    hkReal m__planeEqnMinLength;  // +0x24. Name src: inferred
    hkReal m__tol;  // +0x28. Name src: inferred
    hkReal m__tol2;  // +0x2C. Name src: inferred
    hkReal m__tol3;  // +0x30. Name src: inferred
};

// Type location src: inferred.
struct hkGeomConvexHullConfig
{
    hkReal m_maxAngle;  // +0x0. Name src: inferred
    hkReal m_lineLengthImportance;  // +0x4. Name src: inferred
    int m_maxIterations;  // +0x8. Name src: inferred
};

// Type location src: TDU PDB.
class hkGeomConvexHullBuilder
{
    friend class hkPlaneEquationUtil;
public:
    // Type location src: inferred.
    struct WeightedLine
    {
        hkGeomEdge* m_leftEdge;  // +0x00. Name src: inferred
        hkGeomEdge* m_rightEdge;  // +0x04. Name src: inferred
        WeightedLine* m_source;  // +0x08. Name src: inferred
        unsigned int m_lastVertex;  // +0x0C. Name src: inferred
        hkReal m_weight;  // +0x10. Name src: inferred

        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE hkBool edgesAndVertexEqual(const WeightedLine& other) const
        {
            return m_leftEdge->m_vertex == other.m_leftEdge->m_vertex && m_rightEdge->m_vertex == other.m_rightEdge->m_vertex && m_lastVertex == other.m_lastVertex;
        }
    };

    // Type location src: inferred.
    struct WeightedNeighbour
    {
        hkGeomEdge* m_edge;  // +0x0. Name src: inferred
        hkReal m_weight;  // +0x4. Name src: inferred
    };

    // Type location src: inferred.
    struct WrappingLine
    {
        hkGeomEdge* m_leftEdge;  // +0x00. Name src: inferred
        hkGeomEdge* m_rightEdge;  // +0x04. Name src: inferred
        hkUint16 m_leftVertex;  // +0x08. Name src: inferred
        hkUint16 m_rightVertex;  // +0x0A. Name src: inferred
        hkUint16 m_leftNextEdgeVertex;  // +0x0C. Name src: inferred
        hkUint16 m_rightNextEdgeVertex;  // +0x0E. Name src: inferred
    };

    /* a hull triangle: its plane and its three edges (0x20 bytes) */
    // Type location src: inferred.
    class PlaneAndPoints
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 0x0092DC50 XB1.2.1 ? PC1.2 0x00785F70 PC1.1 0x00820B80 PC1.0 0x00820B00 XB1.0 ?.
        void sort();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x0092C790 XB1.2.1 ? PC1.2 0x00784AB0 PC1.1 0x0081F6C0 PC1.0 0x0081F640 XB1.0 ?.
        static hkBool HK_CALL findPair(hkGeomEdge* edgeBase, hkGeomEdge* p11, hkGeomEdge* p21, hkGeomEdge* p12, hkGeomEdge* p22, PlaneAndPoints& p1, PlaneAndPoints& p2);

        hkVector4 m_planeEquation;  // +0x00. Name src: inferred
        hkGeomEdge* m_v0;  // +0x10. Name src: inferred
        hkGeomEdge* m_v1;  // +0x14. Name src: inferred
        hkGeomEdge* m_v2;  // +0x18. Name src: inferred
        hkUint16 m_info;  // +0x1C. Name src: inferred
    };

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092C9B0 XB1.2.1 ? PC1.2 0x00784CD0 PC1.1 0x0081F8E0 PC1.0 0x0081F860 XB1.0 ?.
    static hkBool HK_CALL vectorLessAndMergeCoordinates(hkVector4& a, hkVector4& b);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092EB50 XB1.2.1 0x82852098 PC1.2 0x00786E70 PC1.1 0x00821A80 PC1.0 0x00821A00 XB1.0 ?.
    static void HK_CALL removeFlaggedVertices(hkArray<hkVector4>& vertices);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x0092CD60 XB1.2.1 ? PC1.2 0x00785080 PC1.1 0x0081FC90 PC1.0 0x0081FC10 XB1.0 ?.
    static void HK_CALL getAabb(const hkArray<hkVector4>& vertices, hkAabb& aabbOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092D400 XB1.2.1 ? PC1.2 0x00785720 PC1.1 0x00820330 PC1.0 0x008202B0 XB1.0 ?.
    static void HK_CALL getPlaneEquationZaxis(const hkVector4& a, const hkVector4& b, hkVector4& planeOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092D6D0 XB1.2.1 0x82850F68 PC1.2 0x007859F0 PC1.1 0x00820600 PC1.0 0x00820580 XB1.0 ?.
    static void HK_CALL getCommonTangent(hkGeomHull& hullA, hkGeomHull& hullB, WeightedLine& lineOut, hkVector4& directionInOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00931A30 XB1.2.1 0x82854E18 PC1.2 0x00789D50 PC1.1 0x00824960 PC1.0 0x008248E0 XB1.0 ?.
    static void HK_CALL buildGeometry(hkGeomHull& hull, hkGeometry& geometry);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00931AF0 XB1.2.1 0x82854EF8 PC1.2 0x00789E10 PC1.1 0x00824A20 PC1.0 0x008249A0 XB1.0 ?.
    static hkBool HK_CALL buildPlaneEquations(const hkGeomConvexHullTolerances& tolerances, hkGeomHull& hull, const hkArray<hkVector4>& vertices, hkArray<hkVector4>& planeEquations);
    static hkBool HK_CALL buildPlaneEquations(const hkGeomConvexHullTolerances& tolerances, hkGeomHull& hull, const hkArray<hkVector4>& vertices, hkVector4& centre, hkBool& status, hkArray<hkVector4>& planeEquations, hkArray<PlaneAndPoints>& planes);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092E860 XB1.2.1 0x82850530 PC1.2 0x00786B80 PC1.1 0x00821790 PC1.0 0x00821710 XB1.0 ?.
    static void HK_CALL convertToUnitCube(hkArray<hkVector4>& vertices, hkVector4& extents, hkVector4& aabbCenter);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092EA40 XB1.2.1 0x82850768 PC1.2 0x00786D60 PC1.1 0x00821970 PC1.0 0x008218F0 XB1.0 ?.
    static void HK_CALL convertFromUnitCube(hkArray<hkVector4>& vertices, hkVector4& extents, hkVector4& aabbCenter);
    static hkReal HK_CALL getAngleBetweenVertexAndPlane(const hkGeomConvexHullTolerances& tolerances, const hkVector4& vertex, const hkVector4& planeEquation, const hkVector4& tangentStart, const hkVector4& tangentEnd);
    static void HK_CALL buildConvexHull(const hkGeomConvexHullTolerances& tolerances, const hkVector4* verts, int numVertices, hkGeomHull& hullOut, hkArray<hkVector4>& usedVerticesOut);
    static void HK_CALL appendAndReindexEdges(hkGeomHull& source, hkBool unused, hkGeomHull& destination, hkArray<hkUint16>& remap);

    static hkResult HK_CALL mergeHulls(const hkGeomConvexHullTolerances& tolerances, hkGeomHull& rhull, hkGeomHull& lhull, hkGeomHull& hullOut);
    static void HK_CALL generateConvexHull(const hkVector4* verts, int numVertices, hkGeomHull& hullOut, hkArray<hkVector4>& usedVerticesOut, hkGeomConvexHullMode mode);
protected:
    static void HK_CALL generateHullFromPlanarPoints(const hkVector4& planeEqn, const hkVector4* verticesin, int numverts, hkArray<hkVector4>& usedVertices, hkArray<hkVector4>& planeEquationsOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009316C0 XB1.2.1 0x82854918 PC1.2 0x007899E0 PC1.1 0x008245F0 PC1.0 0x00824570 XB1.0 ?.
    static hkBool HK_CALL isValidWrapping(hkGeomHull& hull, hkGeomEdge* otherEdgeBase, hkBool usingLeftWrapping, hkArray<WrappingLine>& wrapping);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009320F0 XB1.2.1 0x82855598 PC1.2 0x0078A410 PC1.1 0x00825020 PC1.0 0x00824FA0 XB1.0 ?.
    static void HK_CALL findWrapping(hkGeomHull& lhull, hkGeomHull& rhull, const hkArray<WeightedLine>& lastTangents, hkArray<WrappingLine>& wrappingOut);
    static void HK_CALL calculateNewNeighbours(const hkVector4* vertexBase, const hkGeomConvexHullTolerances& tolerances, hkReal lowestWeight, const hkVector4& tangentPlaneEquation, const hkGeomEdge* startPoint, const hkVector4* tangentStart, const hkVector4* tangentEnd, hkArray<WeightedNeighbour>& neighboursOut);
    static void HK_CALL validateNeighbours(const hkGeomConvexHullTolerances& tolerances, const hkVector4* vertexBase, const hkVector4& tangentPlaneEquation, hkUint16 lastVertex, WeightedLine* sourceLine, const hkVector4* tangentStart, const hkVector4* tangentEnd, hkArray<WeightedNeighbour>& leftNeighboursOut, hkArray<WeightedNeighbour>& rightNeighboursOut);
    static void HK_CALL removeCoPlanarNeighbours(const hkGeomConvexHullTolerances& tolerances, hkGeomHull& hull, const hkVector4& tangentPlaneEquation, const hkGeomEdge* startPoint, const hkVector4* tangentStart, const hkVector4* tangentEnd, hkArray<WeightedNeighbour>& neighboursOut);
    static void HK_CALL findWeightedNeighbours(const hkGeomConvexHullTolerances& tolerances, hkGeomHull& hull, const hkVector4& tangentPlaneEquation, hkUint16 lastVertex, const hkGeomEdge* startPoint, const hkVector4* tangentStart, const hkVector4* tangentEnd, hkArray<WeightedNeighbour>& neighboursOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092EF10 XB1.2.1 0x828523A0 PC1.2 0x00787230 PC1.1 0x00821E40 PC1.0 0x00821DC0 XB1.0 ?.
    static void HK_CALL addWrappingLines(const hkGeomConvexHullConfig& config, WeightedLine* sourceLine, hkArray<WeightedNeighbour>& leftN, hkArray<WeightedNeighbour>& rightN, hkArray<WeightedLine>& wrappingLinesOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00931B80 XB1.2.1 0x82854F78 PC1.2 0x00789EA0 PC1.1 0x00824AB0 PC1.0 0x00824A30 XB1.0 ?.
    static void HK_CALL stitchHulls(hkGeomHull& lhull, hkGeomHull& rhull, hkArray<WrappingLine>& wrapping, hkGeomHull& hullOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092DCA0 XB1.2.1 0x828514E8 PC1.2 0x00785FC0 PC1.1 0x00820BD0 PC1.0 0x00820B50 XB1.0 ?.
    static void HK_CALL weldXsortedVertices(hkReal weldTolerance, hkArray<hkVector4>& verts, int& numVertices);
    static void HK_CALL removeCollinearVertices(hkArray<hkVector4>& vertices, hkReal degenerateTolerance);
    static hkBool HK_CALL isSingleLine(hkReal degenerateTolerance, hkGeomHull& lhull, hkGeomHull& rhull, hkGeomHull& hullOut);
    static void HK_CALL buildConvexSubHull(const hkGeomConvexHullTolerances& tolerances, hkArray<hkVector4>& xSortedVerts, int startVertex, int endVertex, hkGeomHull& hullOut);
    static void HK_CALL removeUnusedVertices(hkGeomHull& hull, hkArray<hkVector4>& vertices);
    static void HK_CALL postFilterVertices(hkGeomHull& hull, int startVertex, int endVertex, const hkGeomConvexHullTolerances& tolerances, hkBool& vertsHaveChanged);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x0092E640 XB1.2.1 0x82851E78 PC1.2 0x00786960 PC1.1 0x00821570 PC1.0 0x008214F0 XB1.0 ?.
    static void HK_CALL createBevelPlane(const hkVector4& planeNormal, const hkVector4& vertex0, const hkVector4& vertex1, const hkVector4& vertex2, hkArray<hkVector4>& planeEquationsOut);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00931520 XB1.2.1 0x828547B8 PC1.2 0x00789840 PC1.1 0x00824450 PC1.0 0x008243D0 XB1.0 ?.
    static hkBool HK_CALL isValidEdgeCheck(hkGeomHull& hull, hkGeomEdge* startEdge, int edgeInfo);
};


#endif

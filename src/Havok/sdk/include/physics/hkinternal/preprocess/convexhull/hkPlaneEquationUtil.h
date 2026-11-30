// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkPlaneEquationUtil.obj).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_PREPROCESS_CONVEXHULL_HKPLANEEQUATIONUTIL_H
#define HK_SDK_PHYSICS_HKINTERNAL_PREPROCESS_CONVEXHULL_HKPLANEEQUATIONUTIL_H
#include <hkbase/hkBase.h>
#include <hkbase/htl/hkAlgorithm.h>
#include <hkmath/hkMath.h>
// Type location src: FNV PDB.
class hkPlaneEquationUtil
{
	public:
		// Type location src: FNV PDB.
		struct IntersectionPoint
		{
			// Name src: FNV PDB.
			// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
			HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR( HK_MEMORY_CLASS_GEOMETRY, hkPlaneEquationUtil::IntersectionPoint )
			void sort()
			{
				if (m_planeA > m_planeB)
				{
					hkAlgorithm::swap(m_planeA, m_planeB);
				}
			}
			hkVector4 m_location;  // Name src: FNV PDB
			int m_planeA;  // Name src: FNV PDB
			int m_planeB;  // Name src: FNV PDB
			int m_planeC;  // Name src: FNV PDB
		};
		// Type location src: FNV PDB.
		struct VisitedEdge
		{
			// Name src: FNV PDB.
			// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
			HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR( HK_MEMORY_CLASS_GEOMETRY, hkPlaneEquationUtil::VisitedEdge )
			hkBool operator==( const VisitedEdge& other )
			{
				return ( (( m_planeA == other.m_planeA ) &&
						 ( m_planeB == other.m_planeB ) ) ||
						 (( m_planeB == other.m_planeA  ) &&
						 ( m_planeA == other.m_planeB )) );
			}
			int m_planeA;  // Name src: FNV PDB
			int m_planeB;  // Name src: FNV PDB
			IntersectionPoint* m_fromPoint;  // Name src: FNV PDB
			hkVector4 m_intersectionLineDir;  // Name src: FNV PDB
		};
		// Type location src: inferred.
		struct hkPlaneEqnIndexPair
		{
			// Name src: TDU PDB.
			// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
			hkBool operator==( const hkPlaneEqnIndexPair& other)
			{
				return ( (m_first == other.m_first &&
					m_second == other.m_second ) );
			}
			int m_first;  // Name src: inferred
			int m_second;  // Name src: inferred
		};
	public:
		static hkResult HK_CALL getConvexVerticesFromPlaneEquations( const hkArray<hkVector4>& planeEquations, hkArray<hkVector4>& vertexCloudOut );
	public:
		// Name src: OR PDB. Body. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x0092BD20 XB1.2.1 0x8284F168 PC1.2 0x00784040 PC1.1 0x0081EC50 PC1.0 0x0081EBD0 XB1.0 ?.
		static hkResult HK_CALL getStartingPoint( const hkArray<hkVector4>& planeEquations, 
										int& nearlyParallelPlaneLower,
										int& nearlyParallelPlaneUpper,
										IntersectionPoint& lowerPoint, 
										IntersectionPoint& upperPoint );
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x0092B760 XB1.2.1 ? PC1.2 0x00783A80 PC1.1 0x0081E690 PC1.0 0x0081E610 XB1.0 ?.
		static hkResult HK_CALL findTriPlaneIntersectionPoint( const hkArray<hkVector4>& planeEquations, int m_planeAIndex, int planeBIndex, int planeCIndex, IntersectionPoint& intersectionPointOut);
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x0092B900 XB1.2.1 0x8284ED88 PC1.2 0x00783C20 PC1.1 0x0081E830 PC1.0 0x0081E7B0 XB1.0 ?.
		static hkResult HK_CALL findPlanarIntersections( const hkVector4& intersectionLineDir, const hkArray<hkVector4>& planeEquations, int planeAIndex, int planeBIndex, IntersectionPoint& upperPointOut, IntersectionPoint& lowerPointOut );
		static hkBool HK_CALL isNextIntersectionPoint( const hkVector4& intersectionLineDir, const hkArray<hkVector4>& planeEquations, int planeAIndex, int planeBIndex, hkVector4& vertex, hkArray< IntersectionPoint >& pointsOut );
		static void HK_CALL calculateIntersectionLine(const hkArray<hkVector4>& planeEquations, int m_planeAIndex, int planeBIndex, int planeCIndex, hkVector4& intersectionLineDir);
		static void HK_CALL walkAlongEdge( VisitedEdge& v, const hkArray<hkVector4>& planeEquations, hkArray<VisitedEdge>& visitedEdges, hkArray<hkVector4>& vertexCloudOut );
};
#endif

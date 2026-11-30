// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppCostFunction.obj).
// Split cost functions. (hkMoppMeshType constructor) / hkPlanesParams / hkPlaneRightParams, and
// hkMoppDefaultCostFunction with costPlaneRight / extraCostPlaneLeft / directionCost / debugCosts and the protected
// terms costNumUnBalanced / costUnbalancedPlaneRight / costUnbalancedPlaneLeft. The term-to-name mapping follows
// debugCosts, which stores each term in the hkMoppCostInfo field of the same name; the split-cost parameter weights
// follow the Havok SDK hkMoppSplitCostParams (each weight scales the term of its name). Name src: TDU PDB
// hkMoppSplitCostParams.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPCOSTFUNCTION_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPCOSTFUNCTION_H
#include <hkbase/hkBase.h>
#include <hkinternal/collide/mopp/builder/hkMoppTreeNode.h>


class hkMoppBasicNode;

// Type location src: OR PDB.
class hkMoppCostFunction : public hkReferencedObject
{
public:
	// Type location src: inferred.
	// CLASS hkMoppSplitCostParams. Name src: TDU PDB
	struct hkMoppSplitCostParams
	{
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 0x009438E0 XB1.2.1 ? PC1.2 0x0079BC60 PC1.1 0x00836870 PC1.0 0x00836770 XB1.0 ?.
		explicit hkMoppSplitCostParams(int meshType);
		float m_weightPrimitiveSplit;			// +0x00. Name src: inferred
		float m_weightPlaneDistance;			// +0x04. Name src: inferred
		float m_weightNumUnbalancedTriangles;		// +0x08. Name src: inferred
		float m_weightPlanePosition;			// +0x0C. Name src: inferred
		float m_weightPrimitiveIdSpread;		// +0x10. Name src: inferred
		float m_queryErrorTolerance;			// +0x14. Name src: inferred
	};

	// Per-candidate-plane input (0x3C bytes; field names are recovery names, by use in the cost terms). Name src: OR
	// PDB.
	// Type location src: inferred.
	struct hkPlaneRightParams
	{
		int m_minPrimitiveIndex;		// +0x00. Name src: inferred
		int m_maxPrimitiveIndex;		// +0x04. Name src: inferred
		float m_minExtent;			// +0x08. Name src: inferred
		float m_maxExtent;			// +0x0C. Name src: inferred
		float m_extentScale;			// +0x10. Name src: inferred
		int m_leftPrimitiveCount;		// +0x14. Name src: inferred
		int m_numPrimitives;			// +0x18. Name src: inferred
		float m_primitiveScale;			// +0x1C. Name src: inferred
		float m_leftBoundary;			// +0x20. Name src: inferred
		const hkMoppSplittingPlaneDirection* m_direction;	// +0x24. Name src: inferred
		int m_firstPropertyIndex;		// +0x28. Name src: inferred
		int m_lastPropertyIndex;		// +0x2C. Name src: inferred
		int m_propertyCount;			// +0x30. Name src: inferred
		int m_maxPropertyIndex;			// +0x34. Name src: inferred
		float m_rightBoundary;			// +0x38. Name src: inferred
	};
	// Type location src: inferred.
	struct hkPlanesParams : public hkPlaneRightParams
	{
	};

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkMoppCostFunction() {}
	virtual float costPlaneRight(const hkPlaneRightParams& params) = 0;
	virtual float extraCostPlaneLeft(const hkPlanesParams& params) = 0;
	virtual float directionCost(const hkPlaneRightParams& params) = 0;
	virtual void debugCosts(const hkPlanesParams& params, hkMoppBasicNode::hkMoppCostInfo& costs) = 0;
};


#endif

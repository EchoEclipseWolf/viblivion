// File src: inferred.
// Builder tree nodes. (hierarchy and member names); layouts from the game. Name src: TDU PDB hkMoppTreeNode,
// hkMoppTreeTerminal, hkMoppBasicNode, hkMoppTreeInternalNode.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPTREENODE_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPTREENODE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

struct hkMoppCompilerPrimitive;

// One of the three candidate split directions.
// Type location src: inferred.
struct hkMoppSplittingPlaneDirection
{
	hkVector4 m_direction;			// +0x00. Name src: inferred
	float m_cost;				// +0x10. Name src: inferred
	int m_index;  // +0x14. Name src: inferred
};

// hkMoppExtent. m_parent doubles as the free-list link. Name src: TH1 PDB m_maxPrimitiveId, m_numProperties,
// m_minPropertyValue[1], m_maxPropertyValue[1]}.
// Type location src: inferred.
struct hkMoppExtent
{
	float m_min;  // Name src: inferred
	float m_max;  // Name src: inferred
};

// Name src: TDU PDB.
// Type location src: inferred.
struct hkMoppAssemblerData
{
	// Name src: TH1 PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	void init();

	// Type location src: inferred.
	enum hkRescaleCommandType { HK_MOPP_NO_RESCALE = 0, HK_MOPP_RESCALE = 1 };	  // Name src: TH1 PDB.
	// Type location src: inferred.
	enum hkCutCommandType { HK_MOPP_NO_CUT = 0, HK_MOPP_CUT8 = 1, HK_MOPP_CUT24 = 2 };	  // Name src: TH1 PDB.
	hkBool m_isAssembled;			// +0x00. Name src: inferred
	hkBool m_scaleIsValid;			// +0x01 (set once a rescale is fixed). Name src: inferred
	unsigned char m_pad02[2];  // Name src: inferred
	hkEnum<hkRescaleCommandType, signed char> m_rescaleCommandType;  // +0x04
	unsigned char m_pad05[3];  // Name src: inferred
	hkEnum<hkCutCommandType, signed char> m_cutCommandType[3];  // +0x08
	int m_minCutPlanePosition[3];  // +0x0C
	int m_maxCutPlanePosition[3];  // +0x18
	int m_assembledAddress;			// +0x24 (code write offset once assembled; Name src: inferred)
	unsigned int m_reserved[22];  // +0x28. Name src: inferred
};

class hkMoppTreeInternalNode;
class hkMoppTreeTerminal;

// Type location src: inferred.
// CLASS hkMoppTreeNode. Name src: TDU PDB
class hkMoppTreeNode
{
public:
	// Type location src: inferred.
	struct hkMopp3DOPExtents
	{
		hkMoppExtent m_extent[3];  // Name src: inferred
	};

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x00956980 XB1.2.1 ? PC1.2 0x007AECE0 PC1.1 0x00849940 PC1.0 0x00849830 XB1.0 ?.
	void init();
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkMoppTreeInternalNode* toNode();
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkMoppTreeTerminal* toTerminal();

	hkMoppTreeNode* m_parent;  // +0x00. Name src: inferred
	hkBool m_isTerminal;			// +0x04 (selects the free list on release). Name src: inferred
	int m_numPrimitives;			// +0x08. Name src: inferred
	hkMopp3DOPExtents m_extents;		// +0x0C. Name src: inferred
	unsigned int m_minPrimitiveId;		// +0x24. Name src: inferred
	unsigned int m_maxPrimitiveId;		// +0x28. Name src: inferred
	int m_numProperties;			// +0x2C. Name src: inferred
	unsigned int m_minPropertyValue[1];	// +0x30. Name src: inferred
	unsigned int m_maxPropertyValue[1];	// +0x34. Name src: inferred
	hkMoppAssemblerData m_assemblerData;	// +0x38. Name src: inferred
};

// Leaf node (0xBC bytes). Name src: TDU PDB.
// Type location src: inferred.
class hkMoppTreeTerminal : public hkMoppTreeNode
{
public:
	hkMoppCompilerPrimitive* m_primitive;	// +0xB8. Name src: inferred
};

// Name src: TDU PDB m_bestOverallCost, nested hkMoppCostInfo with FNV/TDU field names.
// Type location src: inferred.
class hkMoppBasicNode : public hkMoppTreeNode
{
public:
	// Type location src: inferred.
	struct hkMoppCostInfo
	{
		float m_splitCost;  // Name src: inferred
		float m_planeRightPositionCost;  // Name src: inferred
		float m_primitiveIdSpread;  // Name src: inferred
		float m_planeLeftPositionCost;  // Name src: inferred
		float m_numUnBalancedCost;  // Name src: inferred
		float m_planeDistanceCost;  // Name src: inferred
		float m_absoluteMin;  // Name src: inferred
		float m_absoluteMax;  // Name src: inferred
		float m_directionCost;  // Name src: inferred
	};

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const hkVector4& getPlaneNormal() { return m_plane->m_direction; }

	const hkMoppSplittingPlaneDirection* m_plane;	// +0xB8. Name src: inferred
	float m_planeRightPosition;		// +0xBC. Name src: inferred
	float m_planeLeftPosition;		// +0xC0. Name src: inferred
	float m_bestOverallCost;		// +0xC4. Name src: inferred
	hkMoppCostInfo m_costInfo;		// +0xC8 (recovery name; debugCosts output). Name src: inferred
};

// Split node (0xF8 bytes). Name src: TDU PDB.
// Type location src: inferred.
class hkMoppTreeInternalNode : public hkMoppBasicNode
{
public:
	hkMoppTreeNode* m_leftBranch;		// +0xEC. Name src: inferred
	hkMoppTreeNode* m_rightBranch;		// +0xF0. Name src: inferred
	int m_numPrimitives;			// +0xF4. Name src: inferred
};

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkMoppTreeInternalNode* hkMoppTreeNode::toNode() { return static_cast<hkMoppTreeInternalNode*>(this); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkMoppTreeTerminal* hkMoppTreeNode::toTerminal() { return static_cast<hkMoppTreeTerminal*>(this); }


#endif

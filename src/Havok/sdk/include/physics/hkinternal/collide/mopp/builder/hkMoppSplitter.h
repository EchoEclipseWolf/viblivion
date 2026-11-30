// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppSplitter.obj).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPSPLITTER_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPSPLITTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/mopp/builder/hkMoppCostFunction.h>
#include <hkinternal/collide/mopp/builder/hkMoppTreeNode.h>

class hkMoppCostFunction;
class hkMoppAssembler;

// 16-byte primitive record sorted and partitioned by the compiler. ; 3.1 has no trailing m_origPrimitiveID (16
// bytes). Name src: TH1 PDB {m_primitiveID, m_primitiveID2, m_extent, operator<}.
// Type location src: inferred.
struct hkMoppCompilerPrimitive
{
	unsigned int m_primitiveID;		// +0x00. Name src: inferred
	unsigned int m_primitiveID2;	// +0x04. Name src: inferred
	hkMoppExtent m_extent;			// +0x08. Name src: inferred

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkBool operator<(const hkMoppCompilerPrimitive& other) const { return m_extent.m_min < other.m_extent.m_min; }
};

// Type location src: inferred.
class hkMoppMediator : public hkReferencedObject
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkMoppMediator() {}
	virtual int getNumPrimitives() = 0;
	virtual void getPrimitives(hkMoppCompilerPrimitive* primitives) = 0;
	virtual void projectPrimitives(const hkVector4& direction, hkMoppCompilerPrimitive* primitives, int count, float* minimum, float* maximum) = 0;
	virtual void findExtents(const hkVector4& direction, const hkMoppCompilerPrimitive* primitives, int count, float* minimum, float* maximum) = 0;
	virtual void splitPrimitive(hkMoppCompilerPrimitive* primitive, const hkVector4* direction, float minimum, int depth, hkMoppCompilerPrimitive* output) const = 0;
	virtual int getPrimitiveProperties(const hkMoppCompilerPrimitive& primitive, unsigned int* const values) = 0;
};

// Owner of the tree node pools the assembler returns released nodes to. Name src: TDU PDB.
// Type location src: inferred.
class hkMoppNodeMgr : public hkReferencedObject
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkMoppNodeMgr() {}
	virtual void releaseNode(hkMoppTreeNode* node) = 0;
	virtual int getFreeNodes() = 0;
};

// The abstract tree builder. 3.1 passes the mesh type as an int.
// Type location src: OR PDB.
class hkMoppSplitter : public hkMoppNodeMgr
{
public:
	// Member names follow the Havok SDK hkMoppSplitter.h.
	// Type location src: inferred.
	struct hkMoppSplitParams
	{
		// FUNCTION PC1.2.1 0x00943890 XB1.2.1 ? PC1.2 0x0079BC10 PC1.1 0x00836820 PC1.0 0x00836720 XB1.0 ?.
		hkMoppSplitParams(int meshType);
		float m_tolerance;			// +0x00 (0.2f / 0.05f / 0.1f). Name src: inferred
		int m_maxPrimitiveSplits;		// +0x04 (1000). Name src: inferred
		int m_maxPrimitiveSplitsPerNode;	// +0x08 (10 / 30). Name src: inferred
		int m_minRangeMaxListCheck;		// +0x0C (5). Name src: inferred
		int m_checkAllEveryN;			// +0x10 (5). Name src: inferred
	};

	/* the preallocated pools handed to buildTree (member names are recovery names) */
	// Type location src: inferred.
	struct hkMoppScratchArea
	{
		hkMoppCompilerPrimitive* m_primitiveInfos;  // Name src: inferred
		hkMoppTreeInternalNode* m_internalNodes;  // Name src: inferred
		hkMoppTreeTerminal* m_terminals;  // Name src: inferred
	};

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkMoppSplitter() {}
	virtual hkMoppTreeNode* buildTree(hkMoppMediator* mediator, hkMoppCostFunction* costFunction, hkMoppAssembler* assembler, const hkMoppSplitParams& params, hkMoppScratchArea& scratch) = 0;
};


#endif

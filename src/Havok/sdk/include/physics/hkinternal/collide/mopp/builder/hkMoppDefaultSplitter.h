// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppDefaultSplitter.obj).
// And the node/primitive types it works on. The Xbox map assigns buildTree, createNode, createTerminal, getFreeNodes,
// releaseNode, split and hkMoppMaxList to hkMoppDefaultSplitter, so this class (previously labelled hkMoppCompiler)
// is the splitter; the real hkMoppCompiler is hkMoppCompiler.h. Other names: hkMoppCompilerPrimitive (16-byte record
// with operator<), hkMoppTreeInternalNode / hkMoppTreeTerminal (pooled node kinds, ),
// hkMoppBasicNode::hkMoppCostInfo, hkMoppSplittingPlaneDirection, hkMoppAssembler and hkMoppMediator. Member names
// the Xbox map lacks (m_input, m_costFunction, ...) are historical recovery names. Layouts come from the game. Name
// src: TDU map.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPDEFAULTSPLITTER_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPDEFAULTSPLITTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/mopp/builder/hkMoppCostFunction.h>
#include <hkinternal/collide/mopp/builder/hkMoppTreeNode.h>
#include <hkinternal/collide/mopp/builder/hkMoppSplitter.h>


// Type location src: OR PDB.
class hkMoppDefaultSplitter : public hkMoppSplitter
{
public:
	// Primitive range and split budget.
	// Type location src: inferred.
	struct hkMoppPrimitiveArray
	{
		hkMoppCompilerPrimitive* m_primitives;  // Name src: Stonewall PDB
		int m_numPrimitives;  // Name src: Stonewall PDB
		int m_maxPrimitiveSplits;  // Name src: Stonewall PDB
	};

	// Type location src: inferred.
	class hkMoppMaxList
	{
	public:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		explicit hkMoppMaxList(int capacity);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 0x009569F0 XB1.2.1 ? PC1.2 0x007AED50 PC1.1 0x008499B0 PC1.0 0x008498A0 XB1.0 ?.
		void addElement(hkMoppCompilerPrimitive* element);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 0x00956B20 XB1.2.1 ? PC1.2 0x007AEE80 PC1.1 0x00849AE0 PC1.0 0x008499D0 XB1.0 ?.
		void removeElementsLessThan(float value);

		int m_size;  // Name src: inferred
		int m_capacity;  // Name src: inferred
		hkMoppCompilerPrimitive** m_entries;  // Name src: inferred
		hkMoppCompilerPrimitive* m_lastRemoved;  // Name src: inferred
	};

	// Name src: OR PDB.
	// Type location src: inferred.
	enum hkMoppDsSide { HK_MOPP_DS_LEFT = 0, HK_MOPP_DS_RIGHT = 1 };

	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_HKCLASS)
	// FUNCTION PC1.2.1 0x00957590 XB1.2.1 ? PC1.2 0x007AF8F0 PC1.1 0x0084A550 PC1.0 0x0084A440 XB1.0 ?.
	hkMoppDefaultSplitter();
	// FUNCTION PC1.2.1 0x009575C0 XB1.2.1 0x82885538 PC1.2 0x007AF920 PC1.1 0x0084A580 PC1.0 0x0084A470 XB1.0 ?.
	virtual ~hkMoppDefaultSplitter();
protected:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00957420 XB1.2.1 ? PC1.2 0x007AF780 PC1.1 0x0084A3E0 PC1.0 0x0084A2D0 XB1.0 ?.
	virtual void releaseNode(hkMoppTreeNode* node);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00957450 XB1.2.1 ? PC1.2 0x007AF7B0 PC1.1 0x0084A410 PC1.0 0x0084A300 XB1.0 ?.
	virtual int getFreeNodes();
public:

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00957C90 XB1.2.1 0x82885E28 PC1.2 0x007AFFF0 PC1.1 0x0084AC50 PC1.0 0x0084AB40 XB1.0 ?.
	virtual hkMoppTreeNode* buildTree(hkMoppMediator* mediator, hkMoppCostFunction* costFunction, hkMoppAssembler* assembler, const hkMoppSplitParams& params, hkMoppScratchArea& scratch);
private:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE float HK_CALL calcAxisLengthCost(float maxLength, float length)
	{
		const float t = (maxLength - length) / maxLength;
		return (t * t * t * 16.0f) * 0.05f;
	}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00957980 XB1.2.1 0x82885A40 PC1.2 0x007AFCE0 PC1.1 0x0084A940 PC1.0 0x0084A830 XB1.0 ?.
	hkMoppTreeNode* split(hkMoppTreeInternalNode* parent, const hkMoppPrimitiveArray& primitives, hkMoppDsSide side, int depth);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00957040 XB1.2.1 0x82884DD0 PC1.2 0x007AF3A0 PC1.1 0x0084A000 PC1.0 0x00849EF0 XB1.0 ?.
	void findSplittingPlanePositions(hkMoppBasicNode* node, const hkMoppSplittingPlaneDirection* direction, const hkMoppPrimitiveArray& primitives, const hkMoppExtent& extent, int splitLimit);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00956C30 XB1.2.1 0x82884910 PC1.2 0x007AEF90 PC1.1 0x00849BF0 PC1.0 0x00849AE0 XB1.0 ?.
	void checkplaneLeftPos(int index, hkMoppBasicNode* node, int& position, hkMoppCostFunction::hkPlanesParams& params, const hkMoppPrimitiveArray& primitives);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00956E90 XB1.2.1 0x82884BE8 PC1.2 0x007AF1F0 PC1.1 0x00849E50 PC1.0 0x00849D40 XB1.0 ?.
	void resortAxis(const hkMoppTreeInternalNode* parent, int* order, float* cost);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x009577F0 XB1.2.1 0x82885828 PC1.2 0x007AFB50 PC1.1 0x0084A7B0 PC1.0 0x0084A6A0 XB1.0 ?.
	void groupPrimitives(const hkMoppPrimitiveArray& primitives, hkMoppBasicNode* node, int depth, hkMoppPrimitiveArray& left, hkMoppPrimitiveArray& right);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00956DD0 XB1.2.1 0x82884AE8 PC1.2 0x007AF130 PC1.1 0x00849D90 PC1.0 0x00849C80 XB1.0 ?.
	void calculateMaxMinId(const hkMoppPrimitiveArray& primitives, hkMoppTreeNode* node);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x009573A0 XB1.2.1 0x82885230 PC1.2 0x007AF700 PC1.1 0x0084A360 PC1.0 0x0084A250 XB1.0 ?.
	hkMoppTreeTerminal* createTerminal(hkMoppTreeInternalNode* parent, const hkMoppPrimitiveArray& primitives);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x009571B0 XB1.2.1 0x82884F90 PC1.2 0x007AF510 PC1.1 0x0084A170 PC1.0 0x0084A060 XB1.0 ?.
	void sortLeftAndRight(int classification, hkMoppBasicNode* block, int threshold, int& leftCount, int& rightCount, hkMoppCompilerPrimitive*& current, hkMoppCompilerPrimitive*& middle, hkMoppCompilerPrimitive*& leftEnd, hkMoppCompilerPrimitive*& rightEnd);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x009575F0 XB1.2.1 0x828855A0 PC1.2 0x007AF950 PC1.1 0x0084A5B0 PC1.0 0x0084A4A0 XB1.0 ?.
	void distibuteMiddle(hkMoppCompilerPrimitive*& firstBegin, hkMoppCompilerPrimitive*& firstEnd, hkMoppCompilerPrimitive*& secondBegin, hkMoppCompilerPrimitive*& secondEnd, hkMoppCompilerPrimitive*& outputBegin, hkMoppCompilerPrimitive*& outputEnd, const hkMoppBasicNode* block);
public:

	const hkMoppSplitParams* m_input;		// +0x08. Name src: inferred
	hkMoppMaxList* m_costQueue;			// +0x0C. Name src: inferred
	hkMoppTreeInternalNode* m_freeInternalNodes;	// +0x10. Name src: inferred
	int m_numInternalNodes;				// +0x14. Name src: inferred
	hkMoppTreeTerminal* m_freeTerminals;		// +0x18. Name src: inferred
	int m_numTerminals;				// +0x1C. Name src: inferred
	hkMoppCostFunction* m_costFunction;		// +0x20. Name src: inferred
	hkMoppAssembler* m_assembler;			// +0x24. Name src: inferred
	hkMoppMediator* m_mediator;			// +0x28. Name src: inferred
	hkMoppTreeNode* m_root;				// +0x2C. Name src: inferred
	int m_numAxes;					// +0x30. Name src: inferred
	hkMoppSplittingPlaneDirection* m_axes;		// +0x34. Name src: inferred
	int m_primitiveKeyBits;				// +0x38. Name src: inferred
};


#endif

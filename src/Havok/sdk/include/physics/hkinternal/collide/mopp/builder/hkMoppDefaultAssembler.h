// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppDefaultAssembler.obj).
// Turns the finished hkMoppTreeNode tree into MOPP byte code through an hkMoppCodeGenerator. The historical Oblivion
// names were emitBranch / addTerminal / emitProperty / emitOffset. Name src: TDU map.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPDEFAULTASSEMBLER_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPDEFAULTASSEMBLER_H
#include <hkinternal/collide/mopp/builder/hkMoppAssembler.h>
#include <hkinternal/collide/mopp/builder/hkMoppCodeGenerator.h>

// Per-subtree bookkeeping handed down while assembling (0x48 bytes). (parent, hkMoppTreeNode*,
// hkMoppCode::CodeInfo&), updateExtents, updateOffsetAndSpread, calcMaxExtentsSignificantBits, calcSignificantBits,
// getMaxExtentFixedPoint). Extents are kept in the quantised integer space of the code: value = offset + (code <<
// shift). Name src: TDU PDB.
// Type location src: inferred.
class hkMoppAssemblerNodeInfo
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkMoppAssemblerNodeInfo() {}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00954D20 XB1.2.1 0x828828F0 PC1.2 0x007AD080 PC1.1 0x00847CE0 PC1.0 0x00847BE0 XB1.0 ?.
	hkMoppAssemblerNodeInfo(const hkMoppAssemblerNodeInfo& parent, const hkMoppTreeNode* node, const hkMoppCode::CodeInfo& codeInfo);
	void calcMaxExtentsSignificantBits();
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE int calcSignificantBits(unsigned int value);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00954C10 XB1.2.1 0x828827A0 PC1.2 0x007ACF70 PC1.1 0x00847BD0 PC1.0 0x00847AD0 XB1.0 ?.
	void updateExtents(const hkMoppTreeNode* node, const hkMoppCode::CodeInfo& codeInfo);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x00954710 XB1.2.1 ? PC1.2 0x007ACA60 PC1.1 0x008476D0 PC1.0 0x008475D0 XB1.0 ?.
	void updateOffsetAndSpread(const hkMoppTreeNode* node);

	int m_depth;				// +0x00 (parent depth + 1; compared against the assembler's limit by shouldAssemble). Name src: inferred
	unsigned char m_flags[4];		// +0x04 (m_flags[0]: cleared by the ctor). Name src: inferred
	int m_extentBits;			// +0x08 (bits the node's extents need). Name src: inferred
	int m_extents[3][2];			// +0x0C (min, max per axis). Name src: inferred
	int m_shift;				// +0x24. Name src: inferred
	int m_offset[3];			// +0x28. Name src: inferred
	unsigned int m_primitiveIdOffset;	// +0x34 (base subtracted from terminal keys). Name src: inferred
	int m_primitiveIdSpread;		// +0x38 (max - min primitive key of the node). Name src: inferred
	int m_numProperties;			// +0x3C. Name src: inferred
	unsigned int m_property[2];	// +0x40 ([0] offset of property 0, [1 + p] spread of property p). Name src: inferred
};

// Node info extended with the cut-plane ranges snapped to the node's grid (0x60 bytes). (hkMoppAssemblerCutInfo,
// calcPossibleCutPlanes). Name src: TDU PDB.
// Type location src: inferred.
class hkMoppAssemblerCutInfo : public hkMoppAssemblerNodeInfo
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x00954760 XB1.2.1 ? PC1.2 0x007ACAB0 PC1.1 0x00847720 PC1.0 0x00847620 XB1.0 ?.
	void calcPossibleCutPlanes();

	int m_minCutPlane[3];			// +0x48. Name src: inferred
	int m_maxCutPlane[3];			// +0x54. Name src: inferred

};


/* a rescale opcode's operands (recalcRescale fills it, addRescale emits it) */
// Type location src: inferred.
class hkMoppAssemblerRescaleCommand
{
public:
	hkBool m_doRescale;			// +0x00. Name src: inferred
	int m_shift;				// +0x04. Name src: inferred
	int m_offsets[3];			// +0x08. Name src: inferred
};


// Splitting plane directions. Name src: OR PDB.
// Type location src: inferred.
enum HK_MOPP_SPLIT_DIRECTIONS
{
	HK_MOPP_SD_X = 0,
	HK_MOPP_SD_Y = 1,
	HK_MOPP_SD_Z = 2,
	HK_MOPP_SD_YZ = 3,
	HK_MOPP_SD_YMZ = 4,
	HK_MOPP_SD_XZ = 5,
	HK_MOPP_SD_XMZ = 6,
	HK_MOPP_SD_XY = 7,
	HK_MOPP_SD_XMY = 8,
	HK_MOPP_SD_XYZ = 9,
	HK_MOPP_SD_XYMZ = 10,
	HK_MOPP_SD_XMYZ = 11,
	HK_MOPP_SD_XMYMZ = 12,
	HK_MOPP_SD_MAX = 13
};

// Type location src: OR PDB.
class hkMoppDefaultAssembler : public hkMoppAssembler
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x009554E0 XB1.2.1 ? PC1.2 0x007AD840 PC1.1 0x008484A0 PC1.0 0x008483A0 XB1.0 ?.
	hkMoppDefaultAssembler(const hkMoppAssemblerParams& params, hkMoppCodeGenerator* generator, hkMoppMediator* mediator);
	// FUNCTION PC1.2.1 F0x004BFC40 XB1.2.1 ? PC1.2 F0x0070B960 PC1.1 F0x00758160 PC1.0 F0x007A4020 XB1.0 ?.
	virtual ~hkMoppDefaultAssembler();

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00955880 XB1.2.1 0x828346E0 PC1.2 0x007ADBE0 PC1.1 0x00848840 PC1.0 0x008022D0 XB1.0 ?.
	virtual int getNumSplittingPlaneDirections() const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00955890 XB1.2.1 ? PC1.2 0x007ADBF0 PC1.1 0x00848850 PC1.0 0x00848740 XB1.0 ?.
	virtual const hkMoppSplittingPlaneDirection* getSplittingPlaneDirections() const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00955C00 XB1.2.1 0x82883440 PC1.2 0x007ADF30 PC1.1 0x00848B90 PC1.0 0x00848AB0 XB1.0 ?.
	virtual void getScaleInfo(hkMoppTreeNode* rootNode, hkMoppCode::CodeInfo* scaleInfoOut);
	virtual void assemble(hkMoppTreeNode* rootNode, hkMoppNodeMgr* mgr, int minimumNodesToFree);  // Name src: OR PDB.

protected:
	static hkMoppSplittingPlaneDirection m_directions[];  // 0x00BA9810

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00955240 XB1.2.1 0x82882EE8 PC1.2 0x007AD5A0 PC1.1 0x00848200 PC1.0 0x00848100 XB1.0 ?.
	void addSplit(int leftStart, int leftEnd, HK_MOPP_SPLIT_DIRECTIONS direction, int rightStart, int branchStart);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00954AF0 XB1.2.1 0x82882608 PC1.2 0x007ACE50 PC1.1 0x00847AB0 PC1.0 0x008479B0 XB1.0 ?.
	int addTerminals(hkMoppTreeTerminal* terminal, const hkMoppAssemblerNodeInfo& usage, const hkMoppAssemblerNodeInfo& info);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x009548D0 XB1.2.1 ? PC1.2 0x007ACC30 PC1.1 0x00847890 PC1.0 0x00847790 XB1.0 ?.
	void addProperty(int property, int value);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00954BC0 XB1.2.1 ? PC1.2 0x007ACF20 PC1.1 0x00847B80 PC1.0 0x00847A80 XB1.0 ?.
	void addJump(unsigned int targetOffset);
	void releaseNode(hkMoppTreeNode* node);
	void fixScale(hkMoppTreeNode* node);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x00954830 XB1.2.1 ? PC1.2 0x007ACB90 PC1.1 0x008477F0 PC1.0 0x008476F0 XB1.0 ?.
	hkBool shouldAssemble(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& info);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x00954940 XB1.2.1 0x82882408 PC1.2 0x007ACCA0 PC1.1 0x00847900 PC1.0 0x00847800 XB1.0 ?.
	void addRescale(const hkMoppAssemblerRescaleCommand& command);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x00954980 XB1.2.1 ? PC1.2 0x007ACCE0 PC1.1 0x00847940 PC1.0 0x00847840 XB1.0 ?.
	void addTermIdOffset(unsigned int offset);
	void addCut(const hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& info);
	void checkAndAddProperties(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& parentInfo, const hkMoppAssemblerNodeInfo& info);
	hkBool shouldRescale(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& parentInfo, hkMoppAssemblerNodeInfo& info);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x00954860 XB1.2.1 ? PC1.2 0x007ACBC0 PC1.1 0x00847820 PC1.0 0x00847720 XB1.0 ?.
	void calcReoffset(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& parentInfo, hkMoppAssemblerNodeInfo& info);
	void recalcRescale(const hkMoppAssemblerNodeInfo& parentInfo, hkMoppAssemblerNodeInfo& info, hkMoppAssemblerRescaleCommand& command);

	int preCalcScale(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& parentInfo, hkMoppAssemblerNodeInfo& info);
	void preCalcCutPositions(hkMoppTreeNode* node, const hkMoppAssemblerCutInfo& parentInfo, hkMoppAssemblerCutInfo& info);
	int assemblesubNode(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& parentInfo, hkMoppAssemblerNodeInfo& info);
	void findPlanes(hkMoppTreeInternalNode* node, const hkMoppAssemblerNodeInfo& info, int& maxPlane, int& minPlane);
	HK_MOPP_SPLIT_DIRECTIONS getSplitCode(const hkVector4& direction);  // Name src: OR PDB.
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x00955150 XB1.2.1 0x82882E20 PC1.2 0x007AD4B0 PC1.1 0x00848110 PC1.0 0x00848010 XB1.0 ?.
	void calcTermCut(hkMoppTreeNode* node, hkMoppAssemblerCutInfo& info);
public:

	hkMoppMediator* m_mediator;		// +0x08. Name src: inferred
	hkMoppNodeMgr* m_nodeMgr;	// +0x0C (returns released subtrees to its pools). Name src: inferred
	hkMoppCodeGenerator* m_codeGenerator;	// +0x10. Name src: inferred
	int m_codeLimit;			// +0x14 (maximum node depth; generateCode derives it from the primitive id bits). Name src: inferred
	int m_halfDepth;			// +0x18 (rescales are only considered above this depth). Name src: inferred
	int m_pad1C;  // Name src: inferred
	int m_maxNodes;				// +0x20 (generateCode codeLimit argument). Name src: inferred
	int m_numNodesAssembled;		// +0x24. Name src: inferred
	hkMoppCode::CodeInfo m_codeInfo;	// +0x30 (filled by the slot 5 scale setup). Name src: inferred
	hkMoppAssemblerParams m_params;		// +0x40. Name src: inferred
};


#endif

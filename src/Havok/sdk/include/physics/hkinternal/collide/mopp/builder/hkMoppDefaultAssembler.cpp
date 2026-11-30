// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppDefaultAssembler.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/hkBase.h>
#include <hkinternal/collide/mopp/builder/hkMoppDefaultAssembler.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkMoppAssemblerNodeInfo::calcSignificantBits(unsigned int value)
{
	int bits = 0;
	while (value)
	{
		value >>= 1;
		bits++;
	}
	return bits;
}

// Name src: TDU PDB. Bits needed by the largest extent after.
// FUNCTION PC1.2.1 0x00954CA0 XB1.2.1 ? PC1.2 0x007AD000 PC1.1 0x00847C60 PC1.0 0x00847B60 XB1.0 ?.
// Bits needed by the largest extent after
// rounding it up by its fourth significant bit, capped at 24.
void hkMoppAssemblerNodeInfo::calcMaxExtentsSignificantBits()
{
	int maxExtent = m_extents[0][1] - m_extents[0][0];
	if (!(maxExtent > m_extents[1][1] - m_extents[1][0])) maxExtent = m_extents[1][1] - m_extents[1][0];
	if (!(maxExtent > m_extents[2][1] - m_extents[2][0])) maxExtent = m_extents[2][1] - m_extents[2][0];
	int maxBits = calcSignificantBits(maxExtent);
	int bits = -1;
	for (int axis = 0; axis < 3; axis++)
	{
		const int b = calcSignificantBits(maxExtent + (1 << (maxBits - 4)));
		if (b > bits)
		{
			bits = b;
		}
	}
	m_extentBits = (bits > 24) ? 24 : bits;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00954760 XB1.2.1 ? PC1.2 0x007ACAB0 PC1.1 0x00847720 PC1.0 0x00847620 XB1.0 ?.
void hkMoppAssemblerCutInfo::calcPossibleCutPlanes()
{
	for (int axis = 0; axis < 3; axis++)
	{
		const int shift = m_shift;
		m_minCutPlane[axis] = (m_extents[axis][0] >> shift) << shift;
		m_maxCutPlane[axis] = ((m_extents[axis][1] >> shift) + 1) << shift;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00954D20 XB1.2.1 0x828828F0 PC1.2 0x007AD080 PC1.1 0x00847CE0 PC1.0 0x00847BE0 XB1.0 ?.
hkMoppAssemblerNodeInfo::hkMoppAssemblerNodeInfo(const hkMoppAssemblerNodeInfo& parent, const hkMoppTreeNode* node, const hkMoppCode::CodeInfo& codeInfo)
{
	*this = parent;
	updateOffsetAndSpread(node);
	updateExtents(node, codeInfo);
	m_depth = parent.m_depth + 1;
	m_flags[0] = 0;
	calcMaxExtentsSignificantBits();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00954C10 XB1.2.1 0x828827A0 PC1.2 0x007ACF70 PC1.1 0x00847BD0 PC1.0 0x00847AD0 XB1.0 ?.
void hkMoppAssemblerNodeInfo::updateExtents(const hkMoppTreeNode* node, const hkMoppCode::CodeInfo& codeInfo)
{
	int largestExtent = 0;
	int extent = 0;
	for (int axis = 0; axis < 3; ++axis)
	{
		m_extents[axis][0] = hkMath::hkFloatToInt(hkMath::hkFloor(codeInfo.getScale() * (node->m_extents.m_extent[axis].m_min - codeInfo.m_offset(axis))));
		m_extents[axis][1] = hkMath::hkFloatToInt(hkMath::hkFloor(codeInfo.getScale() * (node->m_extents.m_extent[axis].m_max - codeInfo.m_offset(axis)))) + 1;
		extent = m_extents[axis][1] - m_extents[axis][0];
		if (largestExtent <= extent)
		{
			largestExtent = extent;
		}
	}
}

hkMoppSplittingPlaneDirection hkMoppDefaultAssembler::m_directions[13];

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00954860 XB1.2.1 ? PC1.2 0x007ACBC0 PC1.1 0x00847820 PC1.0 0x00847720 XB1.0 ?.
void hkMoppDefaultAssembler::calcReoffset(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& parentInfo, hkMoppAssemblerNodeInfo& info)
{
	info.m_primitiveIdOffset = parentInfo.m_primitiveIdOffset;
	const hkUint32 minKey = node->m_minPrimitiveId;
	const hkUint32 spread = info.m_primitiveIdSpread;
	const hkUint32 total = spread - parentInfo.m_primitiveIdOffset + minKey;
	if (total >= 0x20 && (spread > 2 || total >= 0x100)
		&& ((spread < 0x20 && (hkUint32)parentInfo.m_primitiveIdSpread >= 0x20)
			|| (spread < 0x100 && (hkUint32)parentInfo.m_primitiveIdSpread >= 0x100)
			|| (spread < 0x10000 && (hkUint32)parentInfo.m_primitiveIdSpread >= 0x10000)))
	{
		info.m_primitiveIdOffset = minKey;
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00954710 XB1.2.1 ? PC1.2 0x007ACA60 PC1.1 0x008476D0 PC1.0 0x008475D0 XB1.0 ?.
void hkMoppAssemblerNodeInfo::updateOffsetAndSpread(const hkMoppTreeNode* node)
{
	m_primitiveIdSpread = node->m_maxPrimitiveId - node->m_minPrimitiveId;
	m_numProperties = node->m_numProperties;
	for (int i = 0; i < node->m_numProperties; ++i)
	{
		m_property[i] = node->m_minPropertyValue[i];
		m_property[i + 1] = node->m_maxPropertyValue[i] - node->m_minPropertyValue[i];
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00955880 XB1.2.1 0x828346E0 PC1.2 0x007ADBE0 PC1.1 0x00848840 PC1.0 0x008022D0 XB1.0 ?.
int hkMoppDefaultAssembler::getNumSplittingPlaneDirections() const
{
	return 13;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00955890 XB1.2.1 ? PC1.2 0x007ADBF0 PC1.1 0x00848850 PC1.0 0x00848740 XB1.0 ?.
const hkMoppSplittingPlaneDirection* hkMoppDefaultAssembler::getSplittingPlaneDirections() const
{
	return m_directions;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009554E0 XB1.2.1 ? PC1.2 0x007AD840 PC1.1 0x008484A0 PC1.0 0x008483A0 XB1.0 ?.
hkMoppDefaultAssembler::hkMoppDefaultAssembler(const hkMoppAssemblerParams& params, hkMoppCodeGenerator* generator, hkMoppMediator* mediator)
{
	m_directions[0].m_direction.set(1, 0, 0, 0);
	m_directions[1].m_direction.set(0, 1, 0, 0);
	m_directions[2].m_direction.set(0, 0, 1, 0);
	m_directions[0].m_cost = 0.0f;
	m_directions[1].m_cost = 0.0f;
	m_directions[2].m_cost = 0.0f;
	m_directions[3].m_direction.set(0, 1, 1, 0);
	m_directions[4].m_direction.set(1, 0, 1, 0);
	m_directions[5].m_direction.set(1, 1, 0, 0);
	m_directions[3].m_cost = 0.2f;
	m_directions[4].m_cost = 0.2f;
	m_directions[5].m_cost = 0.2f;
	m_directions[6].m_direction.set(0, 1, -1, 0);
	m_directions[7].m_direction.set(1, 0, -1, 0);
	m_directions[8].m_direction.set(1, -1, 0, 0);
	m_directions[6].m_cost = 0.25f;
	m_directions[7].m_cost = 0.25f;
	m_directions[8].m_cost = 0.25f;
	m_directions[9].m_direction.set(1, 1, 1, 0);
	m_directions[10].m_direction.set(1, 1, -1, 0);
	m_directions[11].m_direction.set(1, -1, -1, 0);
	m_directions[12].m_direction.set(1, -1, -1, 0);
	m_directions[9].m_cost = 0.3f;
	m_directions[10].m_cost = 0.32f;
	m_directions[11].m_cost = 0.32f;
	m_directions[12].m_cost = 0.34f;
	for (int i = 0; i < 13; ++i)
	{
		m_directions[i].m_direction.normalize3();
		m_directions[i].m_index = i;
	}
	m_params.m_relativeFitToleranceOfInternalNodes = params.m_relativeFitToleranceOfInternalNodes;
	m_params.m_absoluteFitToleranceOfTriangles = params.m_absoluteFitToleranceOfTriangles;
	m_params.m_relativeFitToleranceOfTriangles = params.m_relativeFitToleranceOfTriangles;
	m_params.m_absoluteFitToleranceOfAxisAlignedTriangles = params.m_absoluteFitToleranceOfAxisAlignedTriangles;
	m_params.m_absoluteFitToleranceOfInternalNodes = params.m_absoluteFitToleranceOfInternalNodes;
	m_codeGenerator = generator;
	m_mediator = mediator;
	m_nodeMgr = HK_NULL;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00955150 XB1.2.1 0x82882E20 PC1.2 0x007AD4B0 PC1.1 0x00848110 PC1.0 0x00848010 XB1.0 ?.
void hkMoppDefaultAssembler::calcTermCut(hkMoppTreeNode* node, hkMoppAssemblerCutInfo& info)
{
	hkMoppAssemblerData& data = node->m_assemblerData;
	for (int axis = 0; axis < 3; axis++)
	{
		const float extent = node->m_extents.m_extent[axis].m_max - node->m_extents.m_extent[axis].m_min;
		float tolerance = float(1 << info.m_shift) / m_codeInfo.getScale();
		tolerance = hkMath::max2(tolerance, m_params.m_relativeFitToleranceOfTriangles);
		const float axisTolerance = m_params.m_absoluteFitToleranceOfAxisAlignedTriangles(axis);
		if (extent < axisTolerance)
		{
			tolerance = hkMath::min2(tolerance, axisTolerance);
		}
		int delta = hkMath::hkFloatToInt(m_codeInfo.getScale() * tolerance);
		const int hi = info.m_extents[axis][1];
		const int minPosition = info.m_extents[axis][0] - delta;
		delta = hi + delta + 1;
		data.m_minCutPlanePosition[axis] = minPosition;
		data.m_maxCutPlanePosition[axis] = delta;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00955240 XB1.2.1 0x82882EE8 PC1.2 0x007AD5A0 PC1.1 0x00848200 PC1.0 0x00848100 XB1.0 ?.
void hkMoppDefaultAssembler::addSplit(int leftStart, int leftEnd, HK_MOPP_SPLIT_DIRECTIONS direction, int rightStart, int branchStart)
{
	int rightOffset = m_codeGenerator->getPos() - branchStart;
	if (direction < HK_MOPP_SD_YZ)
	{
		int leftOffset = m_codeGenerator->getPos() - rightStart;
		if ((leftOffset > 0 || rightOffset > 0xf8) && leftOffset < 0x10000 && rightOffset < 0x10000)
		{
			m_codeGenerator->addCode(rightOffset & 0xff);
			m_codeGenerator->addCode((rightOffset >> 8) & 0xff);
			m_codeGenerator->addCode(leftOffset & 0xff);
			m_codeGenerator->addCode((leftOffset >> 8) & 0xff);
			m_codeGenerator->addCode(leftStart);
			m_codeGenerator->addCode(leftEnd);
			m_codeGenerator->addCode(direction + 0x23);
			return;
		}
		if (leftEnd - leftStart == 1)
		{
			if (rightOffset > 0xfb)
			{
				addJump(branchStart);
				branchStart = m_codeGenerator->getPos();
			}
			addJump(rightStart);
			m_codeGenerator->addCode(m_codeGenerator->getPos() - branchStart);
			m_codeGenerator->addCode(leftStart);
			m_codeGenerator->addCode(direction + 0x20);
			return;
		}
	}
	if (rightOffset > 0xfb)
	{
		addJump(branchStart);
		branchStart = m_codeGenerator->getPos();
	}
	addJump(rightStart);
	m_codeGenerator->addCode(m_codeGenerator->getPos() - branchStart);
	m_codeGenerator->addCode(leftStart);
	m_codeGenerator->addCode(leftEnd);
	m_codeGenerator->addCode(direction + 0x10);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00954AF0 XB1.2.1 0x82882608 PC1.2 0x007ACE50 PC1.1 0x00847AB0 PC1.0 0x008479B0 XB1.0 ?.
int hkMoppDefaultAssembler::addTerminals(hkMoppTreeTerminal* terminal, const hkMoppAssemblerNodeInfo& usage, const hkMoppAssemblerNodeInfo& info)
{
	const int start = m_codeGenerator->getPos();
	const unsigned int key = terminal->m_primitive->m_primitiveID - info.m_primitiveIdOffset;
	if (key < 0x20)
		m_codeGenerator->addCommand4(0x30, key);
	else if (key < 0x100)
		m_codeGenerator->addCommand8(0x50, key);
	else if (key < 0x10000)
		m_codeGenerator->addCommand16(0x51, key);
	else if (key < 0x1000000)
		m_codeGenerator->addCommand24(0x52, key);
	else
		m_codeGenerator->addCommand32(0x53, key);
	for (int property = 0; property < terminal->m_numProperties; ++property)
	{
		if (terminal->m_minPropertyValue[property] && usage.m_property[1 + property])
			addProperty(property, terminal->m_minPropertyValue[property]);
	}
	return m_codeGenerator->getPos() - start;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009548D0 XB1.2.1 ? PC1.2 0x007ACC30 PC1.1 0x00847890 PC1.0 0x00847790 XB1.0 ?.
void hkMoppDefaultAssembler::addProperty(int property, int value)
{
	if (value < 0)
	{
		m_codeGenerator->addCommand32(property + 0x68, value);
	}
	else if (value < 0x100)
	{
		m_codeGenerator->addCommand8(property + 0x60, value);
	}
	else if (value < 0x10000)
	{
		m_codeGenerator->addCommand16(property + 0x64, value);
	}
	else
	{
		m_codeGenerator->addCommand32(property + 0x68, value);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00954BC0 XB1.2.1 ? PC1.2 0x007ACF20 PC1.1 0x00847B80 PC1.0 0x00847A80 XB1.0 ?.
void hkMoppDefaultAssembler::addJump(unsigned int targetOffset)
{
	int offset = m_codeGenerator->getPos() - targetOffset;
	if (offset > 0)
	{
		if (offset < 0xff)
		{
			m_codeGenerator->addCommand8(5, offset);
		}
		else if (offset < 0xffff)
		{
			m_codeGenerator->addCommand16(6, offset);
		}
		else if (offset < 0xffffff)
		{
			m_codeGenerator->addCommand24(7, offset);
		}
		else
		{
			m_codeGenerator->addCommand32(8, offset);
		}
	}
}

// Name src: TDU PDB. Hands an assembled split node's children back to the node pools.
// FUNCTION PC1.2.1 0x009547B0 XB1.2.1 0x828822F8 PC1.2 0x007ACB10 PC1.1 0x00847770 PC1.0 0x00847670 XB1.0 ?.
// Hands an assembled split node's children back to the node pools.
void hkMoppDefaultAssembler::releaseNode(hkMoppTreeNode* node)
{
	if (!node->m_isTerminal)
	{
		hkMoppTreeInternalNode* internalNode = node->toNode();
		m_nodeMgr->releaseNode(internalNode->m_leftBranch);
		m_nodeMgr->releaseNode(internalNode->m_rightBranch);
		internalNode->m_leftBranch = HK_NULL;
		internalNode->m_rightBranch = HK_NULL;
	}
}

// Name src: TDU PDB. Marks the node and its ancestors until one is already marked.
// FUNCTION PC1.2.1 0x00954800 XB1.2.1 ? PC1.2 0x007ACB60 PC1.1 0x008477C0 PC1.0 0x008476C0 XB1.0 ?.
// Marks the node and its ancestors until one is already marked.
void hkMoppDefaultAssembler::fixScale(hkMoppTreeNode* node)
{
	while (node && !node->m_assemblerData.m_scaleIsValid)
	{
		node->m_assemblerData.m_scaleIsValid = true;
		node = node->m_parent;
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00954830 XB1.2.1 ? PC1.2 0x007ACB90 PC1.1 0x008477F0 PC1.0 0x008476F0 XB1.0 ?.
hkBool hkMoppDefaultAssembler::shouldAssemble(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& info)
{
	if (node->m_numPrimitives < 22)
	{
		return true;
	}
	if (info.m_depth > m_codeLimit)
	{
		return true;
	}
	return false;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00954940 XB1.2.1 0x82882408 PC1.2 0x007ACCA0 PC1.1 0x00847900 PC1.0 0x00847800 XB1.0 ?.
void hkMoppDefaultAssembler::addRescale(const hkMoppAssemblerRescaleCommand& command)
{
	m_codeGenerator->addCode(command.m_offsets[2]);
	m_codeGenerator->addCode(command.m_offsets[1]);
	m_codeGenerator->addCode(command.m_offsets[0]);
	m_codeGenerator->addCode(command.m_shift);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00954980 XB1.2.1 ? PC1.2 0x007ACCE0 PC1.1 0x00847940 PC1.0 0x00847840 XB1.0 ?.
void hkMoppDefaultAssembler::addTermIdOffset(unsigned int offset)
{
	if (offset < 0x100)
	{
		m_codeGenerator->addCommand8(9, offset);
	}
	else if (offset < 0x10000)
	{
		m_codeGenerator->addCommand16(10, offset);
	}
	else
	{
		m_codeGenerator->addCommand32(11, offset);
	}
}

// Name src: TDU PDB. Emits one bound opcode per axis the node is cut on.
// FUNCTION PC1.2.1 0x009549C0 XB1.2.1 0x82882470 PC1.2 0x007ACD20 PC1.1 0x00847980 PC1.0 0x00847880 XB1.0 ?.
// Emits one bound opcode per axis the node is cut on.
void hkMoppDefaultAssembler::addCut(const hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& info)
{
	const hkMoppAssemblerData& data = node->m_assemblerData;
	for (int axis = 0; axis < 3; axis++)
	{
		if (data.m_cutCommandType[axis] == hkMoppAssemblerData::HK_MOPP_CUT8)
		{
			const int offset = info.m_offset[axis];
			const int maximum = (info.m_extents[axis][1] - offset) >> info.m_shift;
			const int minimum = (info.m_extents[axis][0] - offset) >> info.m_shift;
			m_codeGenerator->addCode(maximum + 1);
			m_codeGenerator->addCode(minimum);
			m_codeGenerator->addCode(0x26 + axis);
		}
		if (data.m_cutCommandType[axis] == hkMoppAssemblerData::HK_MOPP_CUT24)
		{
			const int minimum = info.m_extents[axis][0];
			m_codeGenerator->addParam24(info.m_extents[axis][1] + 1);
			m_codeGenerator->addParam24(minimum);
			m_codeGenerator->addCode(0x29 + axis);
		}
	}
}

// Name src: TDU PDB. Re-emits property 0 where the subtree stops using it.
// FUNCTION PC1.2.1 0x00954AA0 XB1.2.1 ? PC1.2 0x007ACE00 PC1.1 0x00847A60 PC1.0 0x00847960 XB1.0 ?.
// Re-emits property 0 where the subtree stops using it.
void hkMoppDefaultAssembler::checkAndAddProperties(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& parentInfo, const hkMoppAssemblerNodeInfo& info)
{
	if (node->m_parent)
	{
		if (!info.m_property[1] && parentInfo.m_property[1])
		{
			addProperty(0, info.m_property[0]);
		}
	}
	else
	{
		if (!info.m_property[1] && info.m_property[0])
		{
			addProperty(0, info.m_property[0]);
		}
	}
}

// Name src: TDU PDB. Worth it when the shift can drop by more than two bits.
// FUNCTION PC1.2.1 0x00954D70 XB1.2.1 ? PC1.2 0x007AD0D0 PC1.1 0x00847D30 PC1.0 0x00847C30 XB1.0 ?.
// Worth it when the shift can drop by more than two bits.
hkBool hkMoppDefaultAssembler::shouldRescale(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& parentInfo, hkMoppAssemblerNodeInfo& info)
{
	int extraBits = info.m_extentBits - 8;
	if (extraBits <= 0)
	{
		extraBits = 0;
	}
	int rescale = parentInfo.m_shift - extraBits;
	if (rescale > parentInfo.m_shift)
	{
		rescale = parentInfo.m_shift;
	}
	if (rescale > 2)
	{
		return true;
	}
	return false;
}

// Name src: TDU PDB. Picks the largest shift reduction (at most 4 bits) for which every.
// FUNCTION PC1.2.1 0x00954DB0 XB1.2.1 0x828829F0 PC1.2 0x007AD110 PC1.1 0x00847D70 PC1.0 0x00847C70 XB1.0 ?.
// Picks the largest shift reduction (at most 4 bits) for which every
// axis still fits in a byte, re-anchoring the child's offsets on the parent's grid; without a reduction the child inherits the parent's.
void hkMoppDefaultAssembler::recalcRescale(const hkMoppAssemblerNodeInfo& parentInfo, hkMoppAssemblerNodeInfo& info, hkMoppAssemblerRescaleCommand& command)
{
	int extraBits = info.m_extentBits - 8;
	if (extraBits <= 0)
	{
		extraBits = 0;
	}
	int maxRescale = parentInfo.m_shift - extraBits;
	if (maxRescale > parentInfo.m_shift)
	{
		maxRescale = parentInfo.m_shift;
	}
	int rescale = maxRescale;
	command.m_doRescale = false;
	if (maxRescale > 0)
	{
		if (maxRescale >= 4)
		{
			rescale = 4;
		}
	retry:
		info.m_shift = parentInfo.m_shift - rescale;
		for (int axis = 0; axis < 3; axis++)
		{
			const int parentOffset = parentInfo.m_offset[axis];
			const int code = (info.m_extents[axis][0] - parentOffset) >> parentInfo.m_shift;
			info.m_offset[axis] = (code << parentInfo.m_shift) + parentOffset;
			command.m_offsets[axis] = code;
			const int extent = (info.m_extents[axis][1] - info.m_offset[axis]) >> info.m_shift;
			if (extent >= 0xff)
			{
				rescale--;
				goto retry;
			}
		}
		command.m_shift = rescale;
		command.m_doRescale = true;
	}
	else
	{
		info.m_shift = parentInfo.m_shift;
		info.m_offset[0] = parentInfo.m_offset[0];
		info.m_offset[1] = parentInfo.m_offset[1];
		info.m_offset[2] = parentInfo.m_offset[2];
	}
}

// Name src: OR PDB. Maps a direction onto the matching splitting plane.
// FUNCTION PC1.2.1 0x009553B0 XB1.2.1 0x82883058 PC1.2 0x007AD710 PC1.1 0x00848370 PC1.0 0x00848270 XB1.0 ?.
/* Maps a direction onto the index of the matching splitting plane
   direction (0..12) using a +-0.1 tolerance per component; called by the two plane-selection loops. */
HK_MOPP_SPLIT_DIRECTIONS hkMoppDefaultAssembler::getSplitCode(const hkVector4& d)
{
	HK_MOPP_SPLIT_DIRECTIONS direction;
	if (d(0) > 0.1f)
	{
		direction = HK_MOPP_SD_X;
		if (d(2) > 0.1f)
		{
			direction = HK_MOPP_SD_XZ;
			if (d(1) > 0.1f) direction = HK_MOPP_SD_XYZ;
			else if (d(1) < -0.1f) direction = HK_MOPP_SD_XMYZ;
		}
		else if (d(2) < -0.1f)
		{
			direction = HK_MOPP_SD_XMZ;
			if (d(1) > 0.1f) direction = HK_MOPP_SD_XYMZ;
			else if (d(1) < -0.1f) direction = HK_MOPP_SD_XMYMZ;
		}
		else if (d(1) > 0.1f) direction = HK_MOPP_SD_XY;
		else if (d(1) < -0.1f) direction = HK_MOPP_SD_XMY;
	}
	else if (d(1) > 0.1f)
	{
		direction = HK_MOPP_SD_Y;
		if (d(2) > 0.1f) direction = HK_MOPP_SD_YZ;
		else if (d(2) < -0.1f) direction = HK_MOPP_SD_YMZ;
	}
	else
	{
		direction = HK_MOPP_SD_Z;
	}
	return direction;
}

// Name src: TDU map. Converts the split boundaries into the node's byte grid: directly for.
// FUNCTION PC1.2.1 0x009558D0 XB1.2.1 0x82883148 PC1.2 0x007ADC00 PC1.1 0x00848860 PC1.0 0x00848780 XB1.0 ?.
// Converts the split boundaries into the node's byte grid: directly for
// an axis-aligned plane, otherwise projected onto the diagonal (normalised by 1/n, stretched by sqrt(n), shifted by 255 per negative axis).
void hkMoppDefaultAssembler::findPlanes(hkMoppTreeInternalNode* node, const hkMoppAssemblerNodeInfo& info, int& maxPlane, int& minPlane)
{
	const hkVector4& dir = node->getPlaneNormal();
	int numNegative = 0;
	int numAxes = 0;
	int axis = 0;
	const hkReal d0 = dir(0);
	if (d0 != 0.0f)
	{
		numAxes = 1;
		if (d0 < 0.0f) numNegative = 1;
	}
	const hkReal d1 = dir(1);
	if (d1 != 0.0f)
	{
		numAxes++;
		axis = 1;
		if (d1 < 0.0f) numNegative++;
	}
	const hkReal d2 = dir(2);
	if (d2 != 0.0f)
	{
		numAxes++;
		axis = 2;
		if (d2 < 0.0f) numNegative++;
	}
	const double leftBoundary = node->m_planeRightPosition;
	double hi = node->m_planeLeftPosition;
	if (numAxes == 1)
	{
		const int lo = hkMath::hkFloatToInt(hkMath::hkFloor((leftBoundary - m_codeInfo.m_offset(axis)) * m_codeInfo.getScale()));
		const int hiPlane = hkMath::hkFloatToInt(hkMath::hkFloor((hi - m_codeInfo.m_offset(axis)) * m_codeInfo.getScale()));
		const int offset = info.m_offset[axis];
		int minimum = (lo - offset) >> info.m_shift;
		int maximum = ((hiPlane - offset) >> info.m_shift) + 1;
		if (minimum <= 0) minimum = 0;
		else if (minimum >= 255) minimum = 255;
		if (maximum <= 0) maximum = 0;
		else if (maximum >= 255) maximum = 255;
		minPlane = minimum;
		maxPlane = maximum;
		if (minPlane < 0)
		{
			minPlane = 0;
		}
	}
	else
	{
		hkVector4 gridOffset;
		gridOffset.set(hkReal(info.m_offset[0]), hkReal(info.m_offset[1]), hkReal(info.m_offset[2]), 0.0f);
		hkVector4 origin = m_codeInfo.m_offset;
		origin.addMul4(1.0f / m_codeInfo.getScale(), gridOffset);
		const double planeOffset = dir.dot3(origin);
		const double invGrid = 1.0 / double(1 << info.m_shift);
		const double scale = m_codeInfo.getScale();
		double lo = (leftBoundary - planeOffset) * scale * invGrid;
		hi = (hi - planeOffset) * scale * invGrid;
		double stretch = 1.0;
		double normalize = 1.0;
		if (numAxes == 2)
		{
			stretch = 1.4142135f;
			normalize = 0.5;
		}
		else if (numAxes == 3)
		{
			stretch = 1.7320508f;
			normalize = 1.0 / 3.0;
		}
		lo *= stretch;
		hi *= stretch;
		if (numNegative)
		{
			lo += double(numNegative * 255);
			hi += double(numNegative * 255);
		}
		int minimum = hkMath::hkFloatToInt(hkMath::hkFloor((hkReal)(normalize * lo)));
		int maximum = hkMath::hkFloatToInt(hkMath::hkFloor((hkReal)(normalize * hi))) + 1;
		if (minimum <= 0) minimum = 0;
		else if (minimum >= 255) minimum = 255;
		if (maximum <= 0) maximum = 0;
		else if (maximum >= 255) maximum = 255;
		minPlane = minimum;
		maxPlane = maximum;
	}
}

// Name src: TDU map. Bottom-up pass returning the bits a subtree needs; marks the children.
// FUNCTION PC1.2.1 0x00954EC0 XB1.2.1 0x82882B08 PC1.2 0x007AD220 PC1.1 0x00847E80 PC1.0 0x00847D80 XB1.0 ?.
// Bottom-up pass returning the bits a subtree needs; marks the children
// whose precision demand differs enough from the parent's for a rescale, and for terminals picks the cut kind per axis.
int hkMoppDefaultAssembler::preCalcScale(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& parentInfo, hkMoppAssemblerNodeInfo& info)
{
	const int extentBits = info.m_extentBits;
	hkMoppAssemblerData& data = node->m_assemblerData;
	int result;
	if (node->m_isTerminal)
	{
		hkReal maxExtent = m_params.m_relativeFitToleranceOfTriangles;
		for (int axis = 0; axis < 3; axis++)
		{
			if (!data.m_scaleIsValid)
			{
				data.m_cutCommandType[axis] = hkMoppAssemblerData::HK_MOPP_CUT8;
			}
			const hkReal tolerance = m_params.m_absoluteFitToleranceOfAxisAlignedTriangles(axis);
			if (node->m_extents.m_extent[axis].m_max - node->m_extents.m_extent[axis].m_min < tolerance && tolerance < maxExtent)
			{
				if (hkMath::hkFloatToInt(m_codeInfo.getScale() * tolerance) * 128 >= (1 << extentBits))
				{
					maxExtent = tolerance;
				}
				else if (!data.m_scaleIsValid)
				{
					data.m_cutCommandType[axis] = hkMoppAssemblerData::HK_MOPP_CUT24;
				}
			}
		}
		unsigned int v = hkMath::hkFloatToInt(maxExtent * (m_codeInfo.getScale() * 0.9f));
		int bits = 0;
		while (v)
		{
			v >>= 1;
			bits++;
		}
		result = bits + 6;
		if (result <= extentBits)
		{
			return extentBits;
		}
	}
	else
	{
		if (!data.m_scaleIsValid && info.m_depth < m_halfDepth)
		{
			if (shouldRescale(node, parentInfo, info))
			{
				data.m_rescaleCommandType = hkMoppAssemblerData::HK_MOPP_RESCALE;
			}
		}
		if (data.m_rescaleCommandType == hkMoppAssemblerData::HK_MOPP_RESCALE)
		{
			hkMoppAssemblerRescaleCommand command;
			recalcRescale(parentInfo, info, command);
		}
		hkMoppTreeInternalNode* internalNode = node->toNode();
		int childBits[2] = { -1, -1 };
		int minBits = 0x7fffffff;
		hkMoppTreeNode* children[2] = { internalNode->m_leftBranch, internalNode->m_rightBranch };
		for (int i = 1; i >= 0; i--)
		{
			hkMoppTreeNode* child = children[i];
			if (child)
			{
				hkMoppAssemblerNodeInfo childInfo(info, child, m_codeInfo);
				childBits[i] = preCalcScale(child, info, childInfo);
				if (minBits >= childInfo.m_extentBits)
				{
					minBits = childInfo.m_extentBits;
				}
			}
		}
		result = minBits + 2;
		if (extentBits + 2 < result)
		{
			result = extentBits + 2;
		}
		for (int c = 0; c < 2; c++)
		{
			hkMoppTreeNode* child = children[c];
			if (child)
			{
				hkMoppAssemblerData& childData = child->m_assemblerData;
				if (data.m_scaleIsValid)
				{
					if (!childData.m_scaleIsValid && childBits[c] < result)
					{
						childData.m_rescaleCommandType = hkMoppAssemblerData::HK_MOPP_RESCALE;
					}
				}
				else if (childBits[c] < extentBits)
				{
					childData.m_rescaleCommandType = hkMoppAssemblerData::HK_MOPP_RESCALE;
				}
				if (childData.m_rescaleCommandType == hkMoppAssemblerData::HK_MOPP_NO_RESCALE && result >= childBits[c])
				{
					result = childBits[c];
				}
			}
		}
	}
	return result;
}

// Name src: TDU map. Pushes the children's cut commands up to their parent when the.
// FUNCTION PC1.2.1 0x00955CA0 XB1.2.1 0x82883800 PC1.2 0x007ADFD0 PC1.1 0x00848C30 PC1.0 0x00848B50 XB1.0 ?.
// Pushes the children's cut commands up to their parent when the
// parent's cut planes already enclose them, intersecting the remaining cut windows.
void hkMoppDefaultAssembler::preCalcCutPositions(hkMoppTreeNode* node, const hkMoppAssemblerCutInfo& parentInfo, hkMoppAssemblerCutInfo& info)
{
	hkMoppAssemblerData& data = node->m_assemblerData;
	if (data.m_isAssembled)
	{
		return;
	}
	if (node->m_isTerminal)
	{
		info.calcPossibleCutPlanes();
		calcTermCut(node, info);
		return;
	}
	if (data.m_rescaleCommandType == hkMoppAssemblerData::HK_MOPP_RESCALE)
	{
		hkMoppAssemblerRescaleCommand command;
		recalcRescale(parentInfo, info, command);
	}
	info.calcPossibleCutPlanes();
	hkMoppTreeInternalNode* internalNode = node->toNode();
	const HK_MOPP_SPLIT_DIRECTIONS splitDirection = getSplitCode(internalNode->getPlaneNormal());
	int maxPlane;
	int minPlane;
	findPlanes(internalNode, info, maxPlane, minPlane);
	hkMoppTreeNode* children[2];
	hkMoppTreeNode* right = internalNode->m_rightBranch;
	children[0] = right;
	children[1] = internalNode->m_leftBranch;
	for (int axis = 0; axis < 3; axis++)
	{
		hkMath::hkFloatToInt(m_codeInfo.getScale() * m_params.m_absoluteFitToleranceOfTriangles);
		data.m_minCutPlanePosition[axis] = 0;
		data.m_maxCutPlanePosition[axis] = 0x7fffffff;
	}
	for (int i = 0; i < 2; i++)
	{
		hkMoppTreeNode* child = children[i];
		hkMoppAssemblerData& childData = child->m_assemblerData;
		if (!child)
		{
			continue;
		}
		hkMoppAssemblerCutInfo childInfo;
		static_cast<hkMoppAssemblerNodeInfo&>(childInfo) = info;
		childInfo.updateOffsetAndSpread(child);
		childInfo.updateExtents(child, m_codeInfo);
		childInfo.m_depth = info.m_depth + 1;
		childInfo.m_flags[0] = 0;
		childInfo.calcMaxExtentsSignificantBits();
		preCalcCutPositions(child, info, childInfo);
		if (child == right)
		{
			if (splitDirection <= HK_MOPP_SD_Z) child->m_assemblerData.m_minCutPlanePosition[splitDirection] = 0;
		}
		else if (splitDirection <= HK_MOPP_SD_Z)
		{
			child->m_assemblerData.m_maxCutPlanePosition[splitDirection] = 0x7fffffff;
		}
		for (int axis = 0; axis < 3; axis++)
		{
			const int cut = childData.m_cutCommandType[axis];
			if (cut == hkMoppAssemblerData::HK_MOPP_CUT8)
			{
				if (childData.m_minCutPlanePosition[axis] <= info.m_minCutPlane[axis] && childData.m_maxCutPlanePosition[axis] >= info.m_maxCutPlane[axis])
				{
					const int current = data.m_cutCommandType[axis];
					data.m_cutCommandType[axis] = hkMoppAssemblerData::hkCutCommandType((current < hkMoppAssemblerData::HK_MOPP_CUT8) ? hkMoppAssemblerData::HK_MOPP_CUT8 : current);
					childData.m_cutCommandType[axis] = hkMoppAssemblerData::HK_MOPP_NO_CUT;
				}
			}
			else if (cut == hkMoppAssemblerData::HK_MOPP_CUT24 && childData.m_minCutPlanePosition[axis] <= info.m_extents[axis][0] && childData.m_maxCutPlanePosition[axis] >= info.m_extents[axis][1])
			{
				data.m_cutCommandType[axis] = hkMoppAssemblerData::HK_MOPP_CUT24;
				childData.m_cutCommandType[axis] = hkMoppAssemblerData::HK_MOPP_NO_CUT;
			}
			if (childData.m_cutCommandType[axis] == hkMoppAssemblerData::HK_MOPP_NO_CUT)
			{
				data.m_minCutPlanePosition[axis] = hkMath::max2(data.m_minCutPlanePosition[axis], childData.m_minCutPlanePosition[axis]);
				data.m_maxCutPlanePosition[axis] = hkMath::min2(data.m_maxCutPlanePosition[axis], childData.m_maxCutPlanePosition[axis]);
			}
		}
	}
}

// Name src: TDU map. Emits a subtree bottom-up (right child, left child, then the split.
// FUNCTION PC1.2.1 0x00955F50 XB1.2.1 0x82883B18 PC1.2 0x007AE280 PC1.1 0x00848EE0 PC1.0 0x00848E00 XB1.0 ?.
// Emits a subtree bottom-up (right child, left child, then the split
// and its prefix commands, which the virtual machine reads backwards); returns the bytes written or -1 when it must wait. At every
// depth step boundary it retries with a shrinking depth limit until the subtree fits.
int hkMoppDefaultAssembler::assemblesubNode(hkMoppTreeNode* node, const hkMoppAssemblerNodeInfo& parentInfo, hkMoppAssemblerNodeInfo& info)
{
	hkMoppAssemblerData& data = node->m_assemblerData;
	if (data.m_isAssembled)
	{
		return 3;
	}
	if (info.m_depth <= m_codeLimit && !info.m_flags[0] && info.m_depth % m_params.m_absoluteFitToleranceOfInternalNodes == 0)
	{
		info.m_flags[0] = 1;
		int result = -1;
		const int savedLimit = m_codeLimit;
		while (!data.m_isAssembled)
		{
			const int start = m_codeGenerator->getPos();
			hkMoppAssemblerNodeInfo retryInfo = info;
			result = assemblesubNode(node, parentInfo, retryInfo);
			if (m_numNodesAssembled > m_maxNodes)
			{
				break;
			}
			if (start == m_codeGenerator->getPos())
			{
				if (m_codeLimit < 0)
				{
					break;
				}
				m_codeLimit -= m_params.m_absoluteFitToleranceOfInternalNodes;
			}
		}
		m_codeLimit = savedLimit;
		info.m_flags[0] = 0;
		return result;
	}
	if (node->m_isTerminal)
	{
		fixScale(node);
		if (node->m_numPrimitives < 22 || info.m_depth > m_codeLimit)
		{
			m_numNodesAssembled++;
			const int start = m_codeGenerator->getPos();
			addTerminals(node->toTerminal(), parentInfo, info);
			addCut(node, info);
			data.m_assembledAddress = m_codeGenerator->getPos();
			const int end = m_codeGenerator->getPos();
			data.m_isAssembled = true;
			return end - start;
		}
	}
	else
	{
		hkMoppAssemblerRescaleCommand rescale;
		rescale.m_doRescale = false;
		if (data.m_rescaleCommandType == hkMoppAssemblerData::HK_MOPP_RESCALE)
		{
			recalcRescale(parentInfo, info, rescale);
		}
		calcReoffset(node, parentInfo, info);
		hkMoppTreeInternalNode* internalNode = node->toNode();
		const HK_MOPP_SPLIT_DIRECTIONS splitDirection = getSplitCode(internalNode->getPlaneNormal());
		int maxPlane;
		int minPlane;
		findPlanes(internalNode, info, maxPlane, minPlane);
		int rightAddress = -1;
		int rightSize = -1;
		hkMoppTreeNode* right = internalNode->m_rightBranch;
		if (right)
		{
			hkMoppAssemblerNodeInfo childInfo(info, right, m_codeInfo);
			rightSize = assemblesubNode(right, info, childInfo);
			if (rightSize >= 0)
			{
				rightAddress = right->m_assemblerData.m_assembledAddress;
				releaseNode(right);
			}
		}
		hkMoppTreeNode* left = internalNode->m_leftBranch;
		if (left)
		{
			hkMoppAssemblerNodeInfo childInfo(info, left, m_codeInfo);
			const int leftSize = assemblesubNode(left, info, childInfo);
			if (leftSize >= 0)
			{
				const int leftAddress = left->m_assemblerData.m_assembledAddress;
				releaseNode(left);
				if (rightSize >= 0 && shouldAssemble(node, info))
				{
					fixScale(node);
					m_numNodesAssembled++;
					const int start = m_codeGenerator->getPos();
					addSplit(minPlane, maxPlane, splitDirection, leftAddress, rightAddress);
					const unsigned int idOffset = info.m_primitiveIdOffset - parentInfo.m_primitiveIdOffset;
					if (idOffset)
					{
						addTermIdOffset(idOffset);
					}
					checkAndAddProperties(node, parentInfo, info);
					addCut(node, info);
					if (rescale.m_doRescale)
					{
						addRescale(rescale);
					}
					data.m_assembledAddress = m_codeGenerator->getPos();
					data.m_isAssembled = true;
					return m_codeGenerator->getPos() - start + leftSize + rightSize;
				}
			}
		}
	}
	return -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00956260 XB1.2.1 0x82883FE8 PC1.2 0x007AE590 PC1.1 0x008491F0 PC1.0 0x00849110 XB1.0 ?.
// Sets the scale, derives the depth limit from the primitive id bits, then runs the three passes over the tree:
// preCalcScale, preCalcCutPositions, assemblesubNode.
void hkMoppDefaultAssembler::assemble(hkMoppTreeNode* root, hkMoppNodeMgr* mgr, int minimumNodesToFree)
{
	m_nodeMgr = mgr;
	m_maxNodes = minimumNodesToFree;
	m_numNodesAssembled = 0;
	getScaleInfo(root, &m_codeInfo);
	if (!root)
	{
		return;
	}
	m_codeLimit = 0;
	unsigned int maxId = root->m_maxPrimitiveId;
	if (maxId)
	{
		int bits = 0;
		do
		{
			maxId >>= 1;
			bits++;
		}
		while (maxId);
		m_codeLimit = bits;
	}
	m_halfDepth = m_codeLimit >> 1;
	m_codeLimit = (m_codeLimit / m_params.m_absoluteFitToleranceOfInternalNodes + 2) * m_params.m_absoluteFitToleranceOfInternalNodes - 1;

	hkMoppAssemblerNodeInfo rootInfo;
	rootInfo.updateExtents(root, m_codeInfo);
	rootInfo.m_shift = 16;
	rootInfo.m_offset[2] = 0;
	rootInfo.m_offset[1] = 0;
	rootInfo.m_offset[0] = 0;
	rootInfo.m_depth = -1;
	rootInfo.m_primitiveIdOffset = 0;
	rootInfo.m_flags[0] = 0;
	rootInfo.updateOffsetAndSpread(root);
	rootInfo.calcMaxExtentsSignificantBits();
	{
		hkMoppAssemblerNodeInfo info(rootInfo, root, m_codeInfo);
		preCalcScale(root, rootInfo, info);
	}
	{
		hkMoppAssemblerCutInfo parentCut;
		parentCut.updateExtents(root, m_codeInfo);
		parentCut.m_shift = 16;
		parentCut.m_offset[2] = 0;
		parentCut.m_offset[1] = 0;
		parentCut.m_offset[0] = 0;
		parentCut.m_depth = -1;
		parentCut.m_primitiveIdOffset = 0;
		parentCut.m_flags[0] = 0;
		parentCut.updateOffsetAndSpread(root);
		parentCut.calcMaxExtentsSignificantBits();
		hkMoppAssemblerCutInfo cutInfo;
		static_cast<hkMoppAssemblerNodeInfo&>(cutInfo) = parentCut;
		cutInfo.updateOffsetAndSpread(root);
		cutInfo.updateExtents(root, m_codeInfo);
		cutInfo.m_depth = parentCut.m_depth + 1;
		cutInfo.m_flags[0] = 0;
		cutInfo.calcMaxExtentsSignificantBits();
		preCalcCutPositions(root, parentCut, cutInfo);
	}
	{
		hkMoppAssemblerNodeInfo info(rootInfo, root, m_codeInfo);
		assemblesubNode(root, rootInfo, info);
	}
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00955C00 XB1.2.1 0x82883440 PC1.2 0x007ADF30 PC1.1 0x00848B90 PC1.0 0x00848AB0 XB1.0 ?.
void hkMoppDefaultAssembler::getScaleInfo(hkMoppTreeNode* rootNode, hkMoppCode::CodeInfo* scaleInfoOut)
{
    const hkMoppTreeNode::hkMopp3DOPExtents& extents = rootNode->m_extents;
    scaleInfoOut->m_offset.set(extents.m_extent[0].m_min, extents.m_extent[1].m_min, extents.m_extent[2].m_min, 0.0f);
    float maximumExtent = 0.0f;
    maximumExtent = (maximumExtent > (extents.m_extent[0].m_max - extents.m_extent[0].m_min) ? maximumExtent : (extents.m_extent[0].m_max - extents.m_extent[0].m_min));
    maximumExtent = (maximumExtent > (extents.m_extent[1].m_max - extents.m_extent[1].m_min) ? maximumExtent : (extents.m_extent[1].m_max - extents.m_extent[1].m_min));
    maximumExtent = (maximumExtent > (extents.m_extent[2].m_max - extents.m_extent[2].m_min) ? maximumExtent : (extents.m_extent[2].m_max - extents.m_extent[2].m_min));
    scaleInfoOut->m_offset(3) = 65536.0f * (254.0f / maximumExtent);  /* order per fnv_decomp hkpMoppDefaultAssembler.cpp: 254/extent first, then *65536 */
}

// FUNCTION PC1.2.1 F0x004BFC40 XB1.2.1 ? PC1.2 F0x0070B960 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkMoppDefaultAssembler::~hkMoppDefaultAssembler()
{
}

// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppDefaultSplitter.obj).

#include <hkbase/htl/hkAlgorithm.h>
#include <hkinternal/collide/mopp/builder/hkMoppAssembler.h>
#include <hkinternal/collide/mopp/builder/hkMoppCostFunction.h>
#include <hkinternal/collide/mopp/builder/hkMoppDefaultSplitter.h>

// FUNCTION PC1.2.1 0x00957590 XB1.2.1 ? PC1.2 0x007AF8F0 PC1.1 0x0084A550 PC1.0 0x0084A440 XB1.0 ?.
hkMoppDefaultSplitter::hkMoppDefaultSplitter()
{
	m_freeInternalNodes = 0;
	m_numInternalNodes = 0;
	m_freeTerminals = 0;
	m_numTerminals = 0;
	m_input = 0;
	m_costQueue = 0;
}

// FUNCTION PC1.2.1 0x009575C0 XB1.2.1 0x82885538 PC1.2 0x007AF920 PC1.1 0x0084A580 PC1.0 0x0084A470 XB1.0 ?.
hkMoppDefaultSplitter::~hkMoppDefaultSplitter()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00957420 XB1.2.1 ? PC1.2 0x007AF780 PC1.1 0x0084A3E0 PC1.0 0x0084A2D0 XB1.0 ?.
void hkMoppDefaultSplitter::releaseNode(hkMoppTreeNode* block)
{
	if (block)
	{
		if (block->m_isTerminal)
		{
			block->m_parent = m_freeTerminals;
			m_freeTerminals = block->toTerminal();
			++m_numTerminals;
		}
		else
		{
			block->m_parent = m_freeInternalNodes;
			m_freeInternalNodes = block->toNode();
			++m_numInternalNodes;
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00957450 XB1.2.1 ? PC1.2 0x007AF7B0 PC1.1 0x0084A410 PC1.0 0x0084A300 XB1.0 ?.
int hkMoppDefaultSplitter::getFreeNodes()
{
	return m_numTerminals + m_numInternalNodes;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00956980 XB1.2.1 ? PC1.2 0x007AECE0 PC1.1 0x00849940 PC1.0 0x00849830 XB1.0 ?.
void hkMoppTreeNode::init()
{
	m_assemblerData.init();
}

// 3.1 clears the whole 0x80-byte record as dwords.
// Name src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkMoppAssemblerData::init()
{
	unsigned int* words = reinterpret_cast<unsigned int*>(this);
	for (int i = 0; i < 32; ++i)
	{
		words[i] = 0;
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009569F0 XB1.2.1 ? PC1.2 0x007AED50 PC1.1 0x008499B0 PC1.0 0x008498A0 XB1.0 ?.
void hkMoppDefaultSplitter::hkMoppMaxList::addElement(hkMoppCompilerPrimitive* entry)
{
	const float cost = entry->m_extent.m_max;
	int index;
	for (index = m_size - 1; index >= 0; --index)
	{
		if (m_entries[index])
		{
			if (m_entries[index]->m_extent.m_max < cost)
			{
				m_entries[index + 1] = m_entries[index];
				continue;
			}
		}
		break;
	}
	m_entries[index + 1] = entry;
	++m_size;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00956B20 XB1.2.1 ? PC1.2 0x007AEE80 PC1.1 0x00849AE0 PC1.0 0x008499D0 XB1.0 ?.
void hkMoppDefaultSplitter::hkMoppMaxList::removeElementsLessThan(float cost)
{
	for (int index = m_size - 1; index >= 0; --index)
	{
		if (!m_entries[index])
		{
			return;
		}
		if (m_entries[index]->m_extent.m_max < cost)
		{
			m_lastRemoved = m_entries[index];
			m_entries[index] = 0;
			--m_size;
		}
		else
		{
			return;
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00956C30 XB1.2.1 0x82884910 PC1.2 0x007AEF90 PC1.1 0x00849BF0 PC1.0 0x00849AE0 XB1.0 ?.
void hkMoppDefaultSplitter::checkplaneLeftPos(int index, hkMoppBasicNode* node, int& position, hkMoppCostFunction::hkPlanesParams& params, const hkMoppPrimitiveArray& primitives)
{
	hkMoppCostFunction* costFunction = m_costFunction;
	int range = m_input->m_minRangeMaxListCheck;
	int checkAll = m_input->m_checkAllEveryN;
	float rightCost = costFunction->costPlaneRight(params);
	float bestCost = 1e7f;
	int j = 0;
	int low = 0;
	int halfRange = range >> 1;
	int size = m_costQueue->m_size;
	if (size == 0)
	{
		if (!m_costQueue->m_lastRemoved)
			goto addElement;
		params.m_rightBoundary = m_costQueue->m_lastRemoved->m_extent.m_max;
		goto evaluate;
	}
	if (rightCost > node->m_bestOverallCost)
		goto addElement;
	if (checkAll > 0)
	{
		int pos = position;
		j = (pos + halfRange > size) ? size : pos + halfRange;
		low = pos - halfRange;
		if (low < 0)
			low = 0;
	}
	else
		j = size;
	for (j--; j >= low; j--)
	{
		{
			hkMoppCompilerPrimitive* element = (j <= m_costQueue->m_size) ? m_costQueue->m_entries[j] : HK_NULL;
			params.m_rightBoundary = element->m_extent.m_max;
		}
evaluate:
		params.m_propertyCount = j;
		params.m_maxPropertyIndex = primitives.m_numPrimitives - index + j;
		{
			float cost = costFunction->extraCostPlaneLeft(params) + rightCost;
			if (cost < bestCost)
			{
				bestCost = cost;
				position = j;
				if (cost < node->m_bestOverallCost)
				{
					node->m_bestOverallCost = cost;
					node->m_plane = params.m_direction;
					node->m_planeRightPosition = params.m_leftBoundary;
					node->m_planeLeftPosition = params.m_rightBoundary;
					int newLow = j - halfRange;
					if (newLow < low)
					{
						low = newLow;
						if (low < 0)
							low = 0;
					}
					costFunction->debugCosts(params, node->m_costInfo);
				}
			}
		}
	}
	position--;
addElement:
	m_costQueue->addElement(&primitives.m_primitives[index]);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00956DD0 XB1.2.1 0x82884AE8 PC1.2 0x007AF130 PC1.1 0x00849D90 PC1.0 0x00849C80 XB1.0 ?.
void hkMoppDefaultSplitter::calculateMaxMinId(const hkMoppPrimitiveArray& primitives, hkMoppTreeNode* block)
{
	hkMoppCompilerPrimitive* primitive = primitives.m_primitives;
	unsigned int minimumKey = primitive->m_primitiveID;
	unsigned int maximumKey = minimumKey;
	block->m_numProperties = 0;
	block->m_maxPropertyValue[0] = 0;
	block->m_minPropertyValue[0] = static_cast<unsigned int>(-1);
	for (int remaining = primitives.m_numPrimitives - 1; remaining >= 0; --remaining)
	{
		const unsigned int key = primitive->m_primitiveID;
		if (key > maximumKey)
		{
			maximumKey = key;
		}
		if (key < minimumKey)
		{
			minimumKey = key;
		}
		unsigned int propertyValues[1];
		const int propertyCount = m_mediator->getPrimitiveProperties(*primitive, propertyValues);
		if (propertyCount > block->m_numProperties)
		{
			block->m_numProperties = propertyCount;
		}
		for (int property = 0; property < propertyCount; ++property)
		{
			const unsigned int value = propertyValues[property];
			if (value < block->m_minPropertyValue[property])
			{
				block->m_minPropertyValue[property] = value;
			}
			if (value > block->m_maxPropertyValue[property])
			{
				block->m_maxPropertyValue[property] = value;
			}
		}
		++primitive;
	}
	block->m_numPrimitives = primitives.m_numPrimitives;
	block->m_minPrimitiveId = minimumKey;
	block->m_maxPrimitiveId = maximumKey;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009573A0 XB1.2.1 0x82885230 PC1.2 0x007AF700 PC1.1 0x0084A360 PC1.0 0x0084A250 XB1.0 ?.
hkMoppTreeTerminal* hkMoppDefaultSplitter::createTerminal(hkMoppTreeInternalNode* parent, const hkMoppPrimitiveArray& primitives)
{
	hkMoppTreeTerminal* block = m_freeTerminals;
	m_freeTerminals = block->m_parent->toTerminal();
	--m_numTerminals;
	block->init();
	block->m_isTerminal = true;
	block->m_parent = parent;
	block->m_primitive = primitives.m_primitives;
	calculateMaxMinId(primitives, block);
	for (int axis = 0; axis < 3; ++axis)
	{
		m_mediator->findExtents(m_axes[axis].m_direction, primitives.m_primitives, primitives.m_numPrimitives, &block->m_extents.m_extent[axis].m_min, &block->m_extents.m_extent[axis].m_max);
	}
	return block;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00956E90 XB1.2.1 0x82884BE8 PC1.2 0x007AF1F0 PC1.1 0x00849E50 PC1.0 0x00849D40 XB1.0 ?.
void hkMoppDefaultSplitter::resortAxis(const hkMoppTreeInternalNode* parent, int* order, float* cost)
{
	if (parent)
	{
		float length[3];
		float best = 0.0f;
		int bestAxis = 0;
		const hkMoppSplittingPlaneDirection* axes = m_axes;
		for (int i = 0; i < 3; i++)
		{
			length[i] = parent->m_extents.m_extent[i].m_max - parent->m_extents.m_extent[i].m_min;
			if (parent->m_plane == &axes[i])
				length[i] *= 0.66f;
			if (length[i] > best)
			{
				best = length[i];
				bestAxis = i;
			}
		}
		int a = (bestAxis + 1) % 3;
		int b = (bestAxis + 2) % 3;
		order[0] = bestAxis;
		cost[0] = 0;
		if (length[a] < length[b])
		{
			order[1] = b;
			cost[1] = calcAxisLengthCost(best, length[b]);
			order[2] = a;
			cost[2] = calcAxisLengthCost(best, length[a]);
		}
		else
		{
			order[1] = a;
			cost[1] = calcAxisLengthCost(best, length[a]);
			order[2] = b;
			cost[2] = calcAxisLengthCost(best, length[b]);
		}
	}
	else
	{
		order[0] = 0;
		order[1] = 1;
		order[2] = 2;
		cost[0] = 0;
		cost[1] = 0;
		cost[2] = 0;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00957040 XB1.2.1 0x82884DD0 PC1.2 0x007AF3A0 PC1.1 0x0084A000 PC1.0 0x00849EF0 XB1.0 ?.
void hkMoppDefaultSplitter::findSplittingPlanePositions(hkMoppBasicNode* node, const hkMoppSplittingPlaneDirection* direction, const hkMoppPrimitiveArray& primitives, const hkMoppExtent& extent, int splitLimit)
{
	int position = 0;
	int maxEntries = primitives.m_maxPrimitiveSplits;
	hkMoppCostFunction::hkPlanesParams params;
	params.m_minPrimitiveIndex = splitLimit;
	params.m_maxPrimitiveIndex = m_primitiveKeyBits;
	params.m_minExtent = extent.m_min;
	params.m_maxExtent = extent.m_max;
	params.m_numPrimitives = primitives.m_numPrimitives;
	params.m_primitiveScale = 1.0f / primitives.m_numPrimitives;
	params.m_direction = direction;
	params.m_firstPropertyIndex = primitives.m_primitives->m_primitiveID;
	params.m_lastPropertyIndex = primitives.m_primitives->m_primitiveID;
	float length = extent.m_max - extent.m_min;
	if (length < 0.001f)
		params.m_extentScale = 1.0f;
	else
		params.m_extentScale = 1.0f / length;
	if (maxEntries > m_input->m_maxPrimitiveSplitsPerNode)
		maxEntries = m_input->m_maxPrimitiveSplitsPerNode;
	for (int i = 0; i < primitives.m_numPrimitives; i++)
	{
		const hkMoppCompilerPrimitive* primitive = &primitives.m_primitives[i];
		params.m_leftPrimitiveCount = i;
		params.m_leftBoundary = primitive->m_extent.m_min;
		params.m_firstPropertyIndex = hkMath::min2<unsigned int>(params.m_firstPropertyIndex, primitive->m_primitiveID);
		params.m_lastPropertyIndex = hkMath::max2<unsigned int>(params.m_lastPropertyIndex, primitive->m_primitiveID);
		m_costQueue->removeElementsLessThan(params.m_leftBoundary);
		hkMoppMaxList* queue = m_costQueue;
		for (int j = queue->m_size - 1; j > maxEntries; j--)
		{
			queue->m_lastRemoved = queue->m_entries[j];
			queue->m_entries[j] = HK_NULL;
			queue->m_size--;
		}
		checkplaneLeftPos(i, node, position, params, primitives);
	}
	hkMoppMaxList* queue = m_costQueue;
	for (int j = queue->m_size - 1; j > 0; j--)
		queue->m_entries[j] = HK_NULL;
	queue->m_lastRemoved = HK_NULL;
	queue->m_size = 0;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009571B0 XB1.2.1 0x82884F90 PC1.2 0x007AF510 PC1.1 0x0084A170 PC1.0 0x0084A060 XB1.0 ?.
void hkMoppDefaultSplitter::sortLeftAndRight(int classification, hkMoppBasicNode* block, int threshold, int& leftCount, int& rightCount,
	hkMoppCompilerPrimitive*& current, hkMoppCompilerPrimitive*& middle, hkMoppCompilerPrimitive*& leftEnd, hkMoppCompilerPrimitive*& rightEnd)
{
	switch (classification)
	{
	case 1:
		++current;
		break;
	case 2:
	{
		--leftEnd;
		--middle;
		if (current != leftEnd)
		{
			hkMoppCompilerPrimitive middleValue = *middle;
			*leftEnd = *current;
			*current = middleValue;
		}
		break;
	}
	case 3:
	{
		--leftCount;
		++rightCount;
		--leftEnd;
		const hkMoppSplittingPlaneDirection* axis = block->m_plane;
		const float center = (block->m_planeLeftPosition + block->m_planeRightPosition) * 0.5f;
		m_mediator->splitPrimitive(current, &axis->m_direction, center, threshold, leftEnd);
		hkVector4 opposite;
		opposite.setNeg4(axis->m_direction);
		m_mediator->splitPrimitive(current, &opposite, -center, threshold, current);
		++current;
		break;
	}
	case 0:
	{
		--leftEnd;
		--rightEnd;
		--middle;
		hkMoppCompilerPrimitive currentValue = *current;
		hkMoppCompilerPrimitive middleValue = *middle;
		*leftEnd = *rightEnd;
		*rightEnd = currentValue;
		if (current != middle)
		{
			*current = middleValue;
		}
		break;
	}
	}
}

namespace hkAlgorithm
{
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00957460 XB1.2.1 0x82885398 PC1.2 0x007AF7C0 PC1.1 0x0084A420 PC1.0 0x0084A310 XB1.0 ?.
template void hkAlgorithm::quickSortRecursive<hkMoppCompilerPrimitive, hkAlgorithm::less<hkMoppCompilerPrimitive> >(hkMoppCompilerPrimitive*, int, int, hkAlgorithm::less<hkMoppCompilerPrimitive>);


// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009575F0 XB1.2.1 0x828855A0 PC1.2 0x007AF950 PC1.1 0x0084A5B0 PC1.0 0x0084A4A0 XB1.0 ?.
void hkMoppDefaultSplitter::distibuteMiddle(hkMoppCompilerPrimitive*& firstBegin, hkMoppCompilerPrimitive*& firstEnd,
	hkMoppCompilerPrimitive*& secondBegin, hkMoppCompilerPrimitive*& secondEnd,
	hkMoppCompilerPrimitive*& outputBegin, hkMoppCompilerPrimitive*& outputEnd, const hkMoppBasicNode* block)
{
	int axisIndex = 0;
	float largestWidth = 0.0f;
	const int selectedAxis = block->m_plane->m_index;

	if (selectedAxis != 0)
	{
		const float width = block->m_extents.m_extent[0].m_max - block->m_extents.m_extent[0].m_min;
		if (width > 0.0f)
		{
			axisIndex = 0;
			largestWidth = width;
		}
	}
	if (selectedAxis != 1)
	{
		const float width = block->m_extents.m_extent[1].m_max - block->m_extents.m_extent[1].m_min;
		if (width > largestWidth)
		{
			axisIndex = 1;
			largestWidth = width;
		}
	}
	if (selectedAxis != 2)
	{
		const float width = block->m_extents.m_extent[2].m_max - block->m_extents.m_extent[2].m_min;
		if (width > largestWidth)
		{
			axisIndex = 2;
		}
	}

	{
		const int outputCount = static_cast<int>(outputEnd - outputBegin);
		float projectedRange[2];
		m_mediator->projectPrimitives(m_axes[axisIndex].m_direction, outputBegin, outputCount, &projectedRange[0], &projectedRange[1]);
		hkAlgorithm::quickSort(outputBegin, outputCount);
	}

	const int firstBytes = reinterpret_cast<int>(firstEnd) - reinterpret_cast<int>(firstBegin);
	const int secondBytes = reinterpret_cast<int>(secondEnd) - reinterpret_cast<int>(secondBegin);
	bool takeSecond = (firstBytes & -16) < (secondBytes & -16);

	while (outputBegin < outputEnd)
	{
		int firstCount = static_cast<int>(firstEnd - firstBegin);
		int secondCount = static_cast<int>(secondEnd - secondBegin);
		if (takeSecond)
		{
			secondCount *= 4;
		}
		else
		{
			firstCount *= 4;
		}

		if (firstCount < secondCount)
		{
			hkMoppCompilerPrimitive tail = outputEnd[-1];
			outputEnd[-1] = *outputBegin;
			hkMoppCompilerPrimitive second = *secondBegin;
			*firstEnd = tail;
			*outputBegin = second;
			++firstEnd;
			++secondBegin;
			++outputBegin;
			++secondEnd;
			takeSecond = true;
		}
		else
		{
			++secondEnd;
			++outputBegin;
			takeSecond = false;
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkMoppDefaultSplitter::hkMoppMaxList::hkMoppMaxList(int capacity)
{
	m_entries = static_cast<hkMoppCompilerPrimitive**>(hkMemory::getInstance().allocate(capacity * sizeof(hkMoppCompilerPrimitive*), HK_MEMORY_CLASS_MOPP));
	m_capacity = capacity;
	m_size = 0;
	m_lastRemoved = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009577F0 XB1.2.1 0x82885828 PC1.2 0x007AFB50 PC1.1 0x0084A7B0 PC1.0 0x0084A6A0 XB1.0 ?.
void hkMoppDefaultSplitter::groupPrimitives(const hkMoppPrimitiveArray& primitives, hkMoppBasicNode* node, int depth, hkMoppPrimitiveArray& left, hkMoppPrimitiveArray& right)
{
	int numSplits = primitives.m_maxPrimitiveSplits;
	int numRight = 0;
	hkMoppCompilerPrimitive* middle = primitives.m_primitives + primitives.m_numPrimitives;
	hkMoppCompilerPrimitive* begin = primitives.m_primitives;
	hkMoppCompilerPrimitive* top = middle + numSplits;
	hkMoppCompilerPrimitive* leftEnd = top;
	hkMoppCompilerPrimitive* rightEnd = top;
	hkMoppCompilerPrimitive* outputEnd = top;
	hkMoppCompilerPrimitive* current = begin;
	while (current < middle)
	{
		int classification = 0;
		if (current->m_extent.m_min < node->m_planeRightPosition)
		{
			if (current->m_extent.m_max <= node->m_planeLeftPosition)
				classification = 1;
			else
				classification = 3;
		}
		else if (current->m_extent.m_max > node->m_planeLeftPosition)
			classification = 2;
		sortLeftAndRight(classification, node, depth, numSplits, numRight, current, middle, leftEnd, rightEnd);
	}
	hkMoppCompilerPrimitive* secondEnd = rightEnd;
	distibuteMiddle(begin, middle, leftEnd, secondEnd, rightEnd, outputEnd, node);
	hkMoppCompilerPrimitive* pMid = middle;
	left.m_numPrimitives = int(pMid - begin);
	left.m_maxPrimitiveSplits = hkMath::hkFloatToInt(float(left.m_numPrimitives) * numSplits / primitives.m_numPrimitives);
	right.m_numPrimitives = int(secondEnd - leftEnd);
	right.m_maxPrimitiveSplits = numSplits - left.m_maxPrimitiveSplits;
	left.m_primitives = begin;
	right.m_primitives = pMid + left.m_maxPrimitiveSplits;
	if (right.m_maxPrimitiveSplits)
	{
		hkMoppCompilerPrimitive* dest = right.m_primitives;
		hkMoppCompilerPrimitive* last = secondEnd;
		for (; leftEnd < last; ++leftEnd)
			*dest++ = *leftEnd;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00957980 XB1.2.1 0x82885A40 PC1.2 0x007AFCE0 PC1.1 0x0084A940 PC1.0 0x0084A830 XB1.0 ?.
hkMoppTreeNode* hkMoppDefaultSplitter::split(hkMoppTreeInternalNode* parent, const hkMoppPrimitiveArray& primitives, hkMoppDsSide side, int depth)
{
	if (primitives.m_numPrimitives == 1)
	{
		if (!m_numTerminals)
			m_assembler->assemble(m_root, this, 0x800);
		return createTerminal(parent, primitives);
	}
	if (!m_numInternalNodes)
		m_assembler->assemble(m_root, this, 0x800);
	hkMoppTreeInternalNode* node = m_freeInternalNodes;
	m_freeInternalNodes = (hkMoppTreeInternalNode*)node->m_parent;
	m_numInternalNodes--;
	node->init();
	node->m_isTerminal = false;
	node->m_bestOverallCost = 1000000.0f;
	node->m_planeRightPosition = 1e10f;
	node->m_leftBranch = HK_NULL;
	node->m_rightBranch = HK_NULL;
	node->m_numPrimitives = primitives.m_numPrimitives;
	node->m_parent = parent;
	if (!parent)
		m_root = node;
	else
	{
		if (side == HK_MOPP_DS_LEFT)
			parent->m_leftBranch = node;
		else
			parent->m_rightBranch = node;
		node->m_extents = parent->m_extents;
	}

	const hkMoppSplittingPlaneDirection* lastAxis = HK_NULL;
	int order[3];
	float cost[3];
	resortAxis(parent, order, cost);
	int i;
	for (i = 0; i < 3; i++)
	{
		const hkMoppSplittingPlaneDirection* axis = &m_axes[order[i]];
		if (cost[i] + axis->m_cost > node->m_bestOverallCost)
			break;
		hkMoppExtent* extent = &node->m_extents.m_extent[order[i]];
		m_mediator->projectPrimitives(axis->m_direction, primitives.m_primitives, primitives.m_numPrimitives, &extent->m_min, &extent->m_max);
		hkAlgorithm::quickSort(primitives.m_primitives, primitives.m_numPrimitives);
		lastAxis = axis;
		findSplittingPlanePositions(node, axis, primitives, *extent, depth);
	}
	for (; i < 3; i++)
	{
		hkMoppExtent* extent = &node->m_extents.m_extent[order[i]];
		m_mediator->findExtents(m_axes[order[i]].m_direction, primitives.m_primitives, primitives.m_numPrimitives, &extent->m_min, &extent->m_max);
	}
	for (int j = 3; j < m_numAxes; j++)
	{
		const hkMoppSplittingPlaneDirection* axis = &m_axes[j];
		if (axis->m_cost > node->m_bestOverallCost)
			break;
		hkMoppExtent extent;
		m_mediator->projectPrimitives(axis->m_direction, primitives.m_primitives, primitives.m_numPrimitives, &extent.m_min, &extent.m_max);
		hkAlgorithm::quickSort(primitives.m_primitives, primitives.m_numPrimitives);
		lastAxis = axis;
		findSplittingPlanePositions(node, axis, primitives, extent, depth);
	}
	calculateMaxMinId(primitives, node);
	if (lastAxis != node->m_plane)
	{
		float minimum;
		float maximum;
		m_mediator->projectPrimitives(node->getPlaneNormal(), primitives.m_primitives, primitives.m_numPrimitives, &minimum, &maximum);
	}
	hkMoppPrimitiveArray left;
	hkMoppPrimitiveArray right;
	groupPrimitives(primitives, node, depth, left, right);
	node->m_rightBranch = split(node, right, HK_MOPP_DS_RIGHT, depth + 1);
	node->m_leftBranch = split(node, left, HK_MOPP_DS_LEFT, depth + 1);
	return node;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00957C90 XB1.2.1 0x82885E28 PC1.2 0x007AFFF0 PC1.1 0x0084AC50 PC1.0 0x0084AB40 XB1.0 ?.
hkMoppTreeNode* hkMoppDefaultSplitter::buildTree(hkMoppMediator* mediator, hkMoppCostFunction* costFunction, hkMoppAssembler* assembler,
	const hkMoppSplitParams& params, hkMoppScratchArea& scratchArea)
{
	const hkMoppSplitParams* input = &params;
	hkMoppScratchArea* scratch = &scratchArea;
	m_input = input;
	m_mediator = mediator;
	m_costFunction = costFunction;
	m_assembler = assembler;

	const int numPrimitives = mediator->getNumPrimitives();
	hkMoppPrimitiveArray primitives;
	primitives.m_maxPrimitiveSplits = input->m_maxPrimitiveSplits;
	primitives.m_numPrimitives = numPrimitives;
	primitives.m_primitives = scratch->m_primitiveInfos;

	m_primitiveKeyBits = 0;
	int remainingKey = numPrimitives;
	while (remainingKey)
	{
		remainingKey >>= 1;
		++m_primitiveKeyBits;
	}

	m_freeInternalNodes = 0;
	m_numInternalNodes = 0;
	hkMoppTreeInternalNode* internal = scratch->m_internalNodes;
	for (int poolIndex = 0; poolIndex < 0x1000; ++poolIndex)
	{
		internal->m_parent = m_freeInternalNodes;
		m_freeInternalNodes = internal;
		++m_numInternalNodes;
		++internal;
	}

	m_freeTerminals = 0;
	m_numTerminals = 0;
	hkMoppTreeTerminal* terminal = scratch->m_terminals;
	for (int poolIndex = 0; poolIndex < 0x1000; ++poolIndex)
	{
		terminal->m_parent = m_freeTerminals;
		m_freeTerminals = terminal;
		++m_numTerminals;
		++terminal;
	}

	m_numAxes = assembler->getNumSplittingPlaneDirections();
	m_axes = const_cast<hkMoppSplittingPlaneDirection*>(assembler->getSplittingPlaneDirections());

	hkMoppMaxList queue(m_input->m_maxPrimitiveSplitsPerNode + 2);
	m_costQueue = &queue;

	hkMoppTreeNode* root = split(HK_NULL, primitives, HK_MOPP_DS_LEFT, 0);
	assembler->assemble(root, this, 0x2000);
	m_costQueue = 0;
	hkMemory::getInstance().deallocate(queue.m_entries);
	return root;
}

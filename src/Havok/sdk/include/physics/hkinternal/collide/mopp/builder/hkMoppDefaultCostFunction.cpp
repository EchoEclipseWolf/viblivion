// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppDefaultCostFunction.obj).

#include <hkinternal/collide/mopp/builder/hkMoppCostFunction.h>
#include <hkinternal/collide/mopp/builder/hkMoppDefaultCostFunction.h>
#include <math.h>


// FUNCTION PC1.2.1 0x00957FD0 XB1.2.1 0x828861E0 PC1.2 0x007B0330 PC1.1 0x0084AF90 PC1.0 0x0084AE80 XB1.0 ?.
hkMoppDefaultCostFunction::hkMoppDefaultCostFunction(const hkMoppSplitCostParams& input)
	: m_params(0)
{
	m_params = input;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE float hkMoppDefaultCostFunction::costPrimitiveSplits(const hkPlanesParams& input)
{
	return static_cast<float>(input.m_propertyCount) * input.m_primitiveScale * m_params.m_weightPrimitiveSplit * 5.0f;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE float hkMoppDefaultCostFunction::costPlaneDistance(const hkPlanesParams& input)
{
	return (input.m_rightBoundary - input.m_leftBoundary) * input.m_extentScale * m_params.m_weightPlaneDistance;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE float hkMoppDefaultCostFunction::costprimitiveIdSpread(const hkPlaneRightParams& input)
{
	if (input.m_lastPropertyIndex - input.m_firstPropertyIndex < 16)
	{
		return m_params.m_weightPrimitiveIdSpread * -0.03f;
	}
	return 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00958020 XB1.2.1 0x828862A8 PC1.2 0x007B0380 PC1.1 0x0084AFE0 PC1.0 0x0084AED0 XB1.0 ?.
float hkMoppDefaultCostFunction::costPlaneRight(const hkPlaneRightParams& input)
{
	hkMoppBasicNode::hkMoppCostInfo costs;
	costs.m_planeRightPositionCost = costUnbalancedPlaneRight(input);
	const float cost = directionCost(input);
	costs.m_primitiveIdSpread = costprimitiveIdSpread(input);
	return (cost + costs.m_primitiveIdSpread) + costs.m_planeRightPositionCost;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00958080 XB1.2.1 0x82886340 PC1.2 0x007B03E0 PC1.1 0x0084B040 PC1.0 0x0084AF30 XB1.0 ?.
float hkMoppDefaultCostFunction::extraCostPlaneLeft(const hkPlanesParams& input)
{
	hkMoppBasicNode::hkMoppCostInfo costs;
	// The right-boundary penalty is the left partition's plane-position cost.
	costs.m_planeLeftPositionCost = costUnbalancedPlaneLeft(input);
	costs.m_numUnBalancedCost = costNumUnBalanced(input);
	costs.m_splitCost = costPrimitiveSplits(input);
	costs.m_planeDistanceCost = costPlaneDistance(input);

	return costs.m_numUnBalancedCost + costs.m_splitCost + costs.m_planeDistanceCost + costs.m_planeLeftPositionCost;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00957E20 XB1.2.1 ? PC1.2 0x007B0180 PC1.1 0x0084ADE0 PC1.0 0x0084ACD0 XB1.0 ?.
inline float hkMoppDefaultCostFunction::directionCost(const hkPlaneRightParams& input)
{
	return input.m_direction->m_cost;
}

// Name src: TDU PDB. Fills every cost term extraCostPlaneLeft sums, for display.
// FUNCTION PC1.2.1 0x009580D0 XB1.2.1 0x828863E8 PC1.2 0x007B0430 PC1.1 0x0084B090 PC1.0 0x0084AF80 XB1.0 ?.
// Vtable slot 5. Fills every cost term extraCostPlaneLeft sums, for display.
void hkMoppDefaultCostFunction::debugCosts(const hkPlanesParams& input, hkMoppBasicNode::hkMoppCostInfo& costs)
{
	costs.m_planeRightPositionCost = costUnbalancedPlaneRight(input);
	costs.m_planeLeftPositionCost = costUnbalancedPlaneLeft(input);
	costs.m_numUnBalancedCost = costNumUnBalanced(input);
	costs.m_splitCost = costPrimitiveSplits(input);
	costs.m_planeDistanceCost = costPlaneDistance(input);
	costs.m_absoluteMin = input.m_minExtent;
	costs.m_absoluteMax = input.m_maxExtent;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00957E30 XB1.2.1 0x82885FE8 PC1.2 0x007B0190 PC1.1 0x0084ADF0 PC1.0 0x0084ACE0 XB1.0 ?.
inline float hkMoppDefaultCostFunction::costNumUnBalanced(const hkPlanesParams& input)
{
	float cost = static_cast<float>(input.m_leftPrimitiveCount - input.m_maxPropertyIndex);
	cost = static_cast<float>(fabs(cost)) * input.m_primitiveScale;

	if (input.m_minPrimitiveIndex < input.m_maxPrimitiveIndex)
	{
		cost = (cost - 0.75f) * 6.0f;
		if (cost < 0.0f)
		{
			return 0.0f;
		}
	}
	else
	{
		cost *= cost;
	}

	cost = cost * cost * cost * cost;
	return cost * m_params.m_weightNumUnbalancedTriangles;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00957E90 XB1.2.1 0x82886070 PC1.2 0x007B01F0 PC1.1 0x0084AE50 PC1.0 0x0084AD40 XB1.0 ?.
inline float hkMoppDefaultCostFunction::costUnbalancedPlaneRight(const hkPlaneRightParams& input)
{
	float extent = input.m_maxExtent;
	extent += input.m_minExtent;
	extent *= 0.5f;
	extent = input.m_leftBoundary - extent;
	float scale;
	if (input.m_minPrimitiveIndex < input.m_maxPrimitiveIndex)
	{
		const float gap = input.m_maxExtent - input.m_minExtent;
		const float tolerance = m_params.m_queryErrorTolerance;
		const float denominator = gap + (tolerance < gap ? tolerance : gap);
		scale = denominator > 0.0f ? 1.0f / denominator : 3.402823466e+37f;
	}
	else
	{
		scale = input.m_extentScale;
	}
	const float value = extent * scale;
	if (value < 0.0f) return 0.0f;
	const float square = value * value;
	const float fourthPower = square * square;
	const float eighthPower = fourthPower * fourthPower;
	return (1500.0f * eighthPower + 3.0f * fourthPower + 2.9f * square) * m_params.m_weightPlanePosition;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00957F30 XB1.2.1 0x82886128 PC1.2 0x007B0290 PC1.1 0x0084AEF0 PC1.0 0x0084ADE0 XB1.0 ?.
inline float hkMoppDefaultCostFunction::costUnbalancedPlaneLeft(const hkPlanesParams& input)
{
	float extent = input.m_maxExtent;
	extent += input.m_minExtent;
	extent *= 0.5f;
	extent = input.m_rightBoundary - extent;
	float scale;
	if (input.m_minPrimitiveIndex < input.m_maxPrimitiveIndex)
	{
		const float gap = input.m_maxExtent - input.m_minExtent;
		const float tolerance = m_params.m_queryErrorTolerance;
		const float denominator = gap + (tolerance < gap ? tolerance : gap);
		scale = denominator > 0.0f ? 1.0f / denominator : 3.402823466e+37f;
	}
	else
	{
		scale = input.m_extentScale;
	}
	const float value = extent * scale;
	if (value > 0.0f) return 0.0f;
	const float square = value * value;
	const float fourthPower = square * square;
	const float eighthPower = fourthPower * fourthPower;
	return (1500.0f * eighthPower + 3.0f * fourthPower + 2.9f * square) * m_params.m_weightPlanePosition;
}


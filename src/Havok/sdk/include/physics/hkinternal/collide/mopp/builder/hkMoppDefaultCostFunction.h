// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppDefaultCostFunction.obj).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPDEFAULTCOSTFUNCTION_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_BUILDER_HKMOPPDEFAULTCOSTFUNCTION_H
#include <hkinternal/collide/mopp/builder/hkMoppCostFunction.h>

// Type location src: OR PDB.
class hkMoppDefaultCostFunction : public hkMoppCostFunction
{
public:
	// FUNCTION PC1.2.1 0x00957FD0 XB1.2.1 0x828861E0 PC1.2 0x007B0330 PC1.1 0x0084AF90 PC1.0 0x0084AE80 XB1.0 ?.
	explicit hkMoppDefaultCostFunction(const hkMoppSplitCostParams& params);
	// FUNCTION PC1.2.1 F0x009558A0 XB1.2.1 ? PC1.2 F0x007AE800 PC1.1 F0x00849460 PC1.0 F0x00848750 XB1.0 ?.
	virtual __forceinline ~hkMoppDefaultCostFunction() {}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00958020 XB1.2.1 0x828862A8 PC1.2 0x007B0380 PC1.1 0x0084AFE0 PC1.0 0x0084AED0 XB1.0 ?.
	virtual float costPlaneRight(const hkPlaneRightParams& params);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00958080 XB1.2.1 0x82886340 PC1.2 0x007B03E0 PC1.1 0x0084B040 PC1.0 0x0084AF30 XB1.0 ?.
	virtual float extraCostPlaneLeft(const hkPlanesParams& params);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00957E20 XB1.2.1 ? PC1.2 0x007B0180 PC1.1 0x0084ADE0 PC1.0 0x0084ACD0 XB1.0 ?.
	virtual float directionCost(const hkPlaneRightParams& params);
	virtual void debugCosts(const hkPlanesParams& params, hkMoppBasicNode::hkMoppCostInfo& costs);  /* slot 5 */

protected:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x00957E30 XB1.2.1 0x82885FE8 PC1.2 0x007B0190 PC1.1 0x0084ADF0 PC1.0 0x0084ACE0 XB1.0 ?.
	float costNumUnBalanced(const hkPlanesParams& params);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00957E90 XB1.2.1 0x82886070 PC1.2 0x007B01F0 PC1.1 0x0084AE50 PC1.0 0x0084AD40 XB1.0 ?.
	float costUnbalancedPlaneRight(const hkPlaneRightParams& params);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00957F30 XB1.2.1 0x82886128 PC1.2 0x007B0290 PC1.1 0x0084AEF0 PC1.0 0x0084ADE0 XB1.0 ?.
	float costUnbalancedPlaneLeft(const hkPlanesParams& params);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE float costPrimitiveSplits(const hkPlanesParams& params);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE float costPlaneDistance(const hkPlanesParams& params);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE float costprimitiveIdSpread(const hkPlaneRightParams& params);

public:
	hkMoppSplitCostParams m_params;	// +0x08. Name src: inferred
};


#endif

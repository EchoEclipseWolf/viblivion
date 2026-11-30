// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkLinearParametricCurve.obj).
// The destructor is compiler-generated.
#ifndef HK_DYNAMICS_LINEAR_PARAMETRIC_CURVE_H
#define HK_DYNAMICS_LINEAR_PARAMETRIC_CURVE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/constraint/bilateral/pointtopath/hkParametricCurve.h>

// FUNCTION PC1.2.1 0x009294E0 XB1.2.1 ? PC1.2 0x00781850 PC1.1 0x00816040 PC1.0 0x00816010 XB1.0 ?.
// Type location src: TDU PDB.
class hkLinearParametricCurve : public hkParametricCurve
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkLinearParametricCurve(hkFinishLoadedObjectFlag);  // Reflection finish ctor.
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONSTRAINT)
	hkLinearParametricCurve();
	virtual void getPoint(hkReal t, hkVector4& pointOnCurve) const;
	virtual hkReal getNearestPoint(hkReal t, const hkVector4& nearPoint, hkVector4& pointOnCurve) const;
	virtual void getTangent(hkReal t, hkVector4& tangent) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00928A90 XB1.2.1 ? PC1.2 0x00780E00 PC1.1 F0x006EFB20 PC1.0 0x008155C0 XB1.0 ?.
	virtual hkReal getStart() const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00929280 XB1.2.1 ? PC1.2 0x007815F0 PC1.1 0x00815DE0 PC1.0 0x00815DB0 XB1.0 ?.
	virtual hkReal getEnd() const;
	virtual hkReal getLengthFromStart(hkReal t) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00929310 XB1.2.1 ? PC1.2 0x00781680 PC1.1 0x00815E70 PC1.0 0x00815E40 XB1.0 ?.
	virtual void getBinormal(hkReal t, hkVector4& up) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00928A80 XB1.2.1 ? PC1.2 0x00780DF0 PC1.1 0x008155F0 PC1.0 0x008155B0 XB1.0 ?.
	virtual hkBool isClosedLoop() const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00929560 XB1.2.1 ? PC1.2 0x007818D0 PC1.1 0x008160C0 PC1.0 0x00816090 XB1.0 ?.
	virtual void getPointsToDraw(hkArray<hkVector4>& pathPoints) const;

	hkReal m_smoothingFactor;  // +0x8. Name src: inferred
	hkBool m_closedLoop;  // +0xC. Name src: inferred
	hkVector4 m_dirNotParallelToTangentAlongWholePath;  // +0x10. Name src: inferred
	hkArray<hkVector4> m_points;  // +0x20. Name src: inferred
	hkArray<hkReal> m_distance;  // +0x2C. Name src: inferred
};


#endif

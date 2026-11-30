// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/constraint/bilateral/pointtopath/hkParametricCurve.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_POINTTOPATH_HKPARAMETRICCURVE_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_BILATERAL_POINTTOPATH_HKPARAMETRICCURVE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkInternalClassMember;

// Type location src: TDU PDB.
// CLASS hkParametricCurve. Name src: TDU PDB
class hkParametricCurve : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkParametricCurve(hkFinishLoadedObjectFlag);  // Reflection finish ctor.
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CONSTRAINT)
    virtual void getPoint(float, hkVector4&) const = 0;
    virtual float getNearestPoint(float, const hkVector4&, hkVector4&) const = 0;
    virtual void getTangent(float, hkVector4&) const = 0;
    virtual float getStart() const = 0;
    virtual float getEnd() const = 0;
    virtual float getLengthFromStart(float) const = 0;
    virtual void getBinormal(float, hkVector4&) const = 0;
    virtual hkBool isClosedLoop() const = 0;
    virtual void getPointsToDraw(hkArray<hkVector4>&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkParametricCurve() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkParametricCurve() {}
};


#endif

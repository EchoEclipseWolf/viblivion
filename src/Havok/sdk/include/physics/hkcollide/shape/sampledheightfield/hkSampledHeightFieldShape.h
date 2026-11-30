// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/sampledheightfield/hkSampledHeightFieldShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_SAMPLEDHEIGHTFIELD_HKSAMPLEDHEIGHTFIELDSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_SAMPLEDHEIGHTFIELD_HKSAMPLEDHEIGHTFIELDSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/heightfield/hkHeightFieldShape.h>
class hkCdBody;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkRayHitCollector;
class hkSampledHeightFieldBaseCinfo;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
#include <hkcollide/shape/hkShapeType.h>

// Type location src: TDU PDB.
// CLASS hkSampledHeightFieldShape. Name src: TDU PDB
class hkSampledHeightFieldShape : public hkHeightFieldShape
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSampledHeightFieldShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSampledHeightFieldShape();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F01A0 XB1.2.1 0x82806A30 PC1.2 0x007483D0 PC1.1 0x007D6BF0 PC1.0 0x007D6BB0 XB1.0 ?.
    hkSampledHeightFieldShape(const hkSampledHeightFieldBaseCinfo&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F02A0 XB1.2.1 0x82808EB0 PC1.2 0x007484D0 PC1.1 0x007D6CF0 PC1.0 0x007D6CB0 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    virtual void collideSpheres(const hkHeightFieldShape::CollideSpheresInput&, hkVector4*) const = 0;
    virtual void castSphere(const hkHeightFieldShape::hkSphereCastInput&, const hkCdBody&, hkRayHitCollector&) const;
    virtual float getHeightAt(int, int) const = 0;
    virtual hkBool getTriangleFlip() const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED7F0 XB1.2.1 ? PC1.2 0x00745A00 PC1.1 F0x008ACB30 PC1.0 F0x008ABFC0 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED800 XB1.2.1 0x828069B8 PC1.2 0x00745A10 PC1.1 0x007D4250 PC1.0 0x007D4210 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    void castRay(const hkShapeRayCastInput&, const hkCdBody&, hkBool, float, hkRayHitCollector&) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput&, const hkCdBody&, hkRayHitCollector&) const;
    // FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
    virtual ~hkSampledHeightFieldShape() {}
    int m_xRes;  // +0xC. Name src: OR PDB
    int m_zRes;  // +0x10. Name src: OR PDB
    mutable float m_heightCenter;  // +0x14. Name src: OR PDB
    hkVector4 m_intToFloatScale;  // +0x20. Name src: OR PDB
    hkVector4 m_floatToIntScale;  // +0x30. Name src: OR PDB
    hkVector4 m_floatToIntOffsetFloorCorrected;  // +0x40. Name src: OR PDB
    mutable hkVector4 m_extents;  // +0x50. Name src: OR PDB
};


#endif

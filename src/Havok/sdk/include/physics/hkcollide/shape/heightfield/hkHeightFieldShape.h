// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/heightfield/hkHeightFieldShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HEIGHTFIELD_HKHEIGHTFIELDSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HEIGHTFIELD_HKHEIGHTFIELDSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
class hkCdBody;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkRayHitCollector;
#include <hkcollide/shape/hkShapeType.h>
class hkSphere;

// Type location src: TDU PDB.
// CLASS hkHeightFieldShape. Name src: TDU PDB
class hkHeightFieldShape : public hkShape
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    typedef hkVector4 SphereCollisionOutput;  // Name src: OR PDB.
    // Type location src: inferred.
    struct CollideSpheresInput
    {
    public:
        hkSphere* m_spheres;  // +0x0. Name src: OR PDB
        int m_numSpheres;  // +0x4. Name src: OR PDB
        float m_tolerance;  // +0x8. Name src: OR PDB
    };
    // Type location src: inferred.
    struct hkSphereCastInput : public hkShapeRayCastInput
    {
    public:
        hkSphereCastInput(const hkHeightFieldShape::hkSphereCastInput&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE hkSphereCastInput() {}
        hkHeightFieldShape::hkSphereCastInput& operator=(const hkHeightFieldShape::hkSphereCastInput&);
        float m_radius;  // +0x30. Name src: OR PDB
        float m_maxExtraPenetration;  // +0x34. Name src: OR PDB
    };
    virtual void collideSpheres(const CollideSpheresInput& input, SphereCollisionOutput* outputArray) const = 0;
    virtual void castSphere(const hkHeightFieldShape::hkSphereCastInput&, const hkCdBody&, hkRayHitCollector&) const = 0;
    virtual hkShapeType getType() const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkHeightFieldShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkHeightFieldShape() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkHeightFieldShape() {}
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkHeightFieldShape::hkHeightFieldShape(hkFinishLoadedObjectFlag flag) : hkShape(flag)
{
}

#endif

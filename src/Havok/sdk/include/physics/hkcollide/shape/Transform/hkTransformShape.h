// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/Transform/hkTransformShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_TRANSFORM_HKTRANSFORMSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_TRANSFORM_HKTRANSFORMSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShape.h>
class hkCdBody;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkRayHitCollector;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
#include <hkcollide/shape/hkShapeType.h>
class hkStatisticsCollector;

// Type location src: OR PDB.
// CLASS hkTransformShape. Name src: TDU PDB
class hkTransformShape : public hkShape
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class NiTreeCtrl;
	friend class bhkTransformShape;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkTransformShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8B50 XB1.2.1 ? PC1.2 0x00740D30 PC1.1 0x007B62B0 PC1.0 0x007B6200 XB1.0 ?.
    hkTransformShape(const hkShape*, const hkTransform&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkTransformShape() { const_cast<hkShape*>(m_childShape)->removeReference(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkShape* getChildShape() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkTransform& getTransform() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkQuaternion& getRotation() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setTransform(const hkTransform& v) { m_transform = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8BB0 XB1.2.1 0x828111F8 PC1.2 0x00740D90 PC1.1 0x007B6310 PC1.0 0x007B6260 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8BF0 XB1.2.1 0x82811268 PC1.2 0x00740DD0 PC1.1 0x007B6350 PC1.0 0x007B62A0 XB1.0 ?.
    virtual float getMaximumProjection(const hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8A90 XB1.2.1 ? PC1.2 0x00740C70 PC1.1 F0x00887340 PC1.0 F0x00888E80 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8AA0 XB1.2.1 0x82810FA8 PC1.2 0x00740C80 PC1.1 0x007B6200 PC1.0 0x007B6150 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8CF0 XB1.2.1 ? PC1.2 0x00740ED0 PC1.1 0x007B6450 PC1.0 0x007B63A0 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8ED0 XB1.2.1 0x82811568 PC1.2 0x007410B0 PC1.1 0x007B6630 PC1.0 0x007B6580 XB1.0 ?.
    virtual void castRayWithCollector(const hkShapeRayCastInput&, const hkCdBody&, hkRayHitCollector&) const;
protected:
    const hkShape* m_childShape;  // +0xC. Name src: OR PDB
    hkQuaternion m_rotation;  // +0x10. Name src: OR PDB
    hkTransform m_transform;  // +0x20. Name src: OR PDB
};


#include <hkcollide/shape/Transform/hkTransformShape.inl>

#endif

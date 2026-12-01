// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/hkShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HKSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HKSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCdBody;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkRayHitCollector;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
#include <hkcollide/shape/hkShapeType.h>

typedef hkUint32 hkShapeKey;
#define HK_INVALID_SHAPE_KEY 0xffffffff

// Type location src: OR PDB.
// CLASS hkShape. Name src: TDU PDB
class hkShape : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkShape(hkFinishLoadedObjectFlag flag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkShape();
    virtual hkShapeType getType() const = 0;
    virtual void getAabb(const hkTransform&, float, hkAabb&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F0430 XB1.2.1 0x82809058 PC1.2 0x00748660 PC1.1 0x007D6E80 PC1.0 0x007D6E40 XB1.0 ?.
    virtual float getMaximumProjection(const hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkUserDataInt getUserData() const { return m_userData; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setUserData(hkUserDataInt v) { m_userData = v; }
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009147F0 XB1.2.1 0x82838BA0 PC1.2 0x0076CB00 PC1.1 0x008065D0 PC1.0 0x008064B0 XB1.0 ?.
    virtual void castRayWithCollector(const hkShapeRayCastInput&, const hkCdBody&, hkRayHitCollector&) const;
    hkUserDataInt m_userData;  // +0x8. Name src: OR PDB
};


#include <hkcollide/shape/hkShape.inl>

#endif

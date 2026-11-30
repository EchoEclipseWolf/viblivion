// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/Convex/hkConvexShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_CONVEX_HKCONVEXSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_CONVEX_HKCONVEXSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/sphererep/hkSphereRepShape.h>
class hkCdBody;
class hkCdVertex;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkRayHitCollector;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
#include <hkcollide/shape/hkShapeType.h>

// GLOBAL PC1.2.1 0x00B2FFE4 XB1.2.1 0x82A51984 PC1.2 0x00B25DF4 PC1.1 0x00AE6F0C PC1.0 0x00AD18FC XB1.0 ?. Name src: OR PDB
extern hkReal hkConvexShapeDefaultRadius;

// Type location src: TDU PDB.
// CLASS hkConvexShape. Name src: TDU PDB
class hkConvexShape : public hkSphereRepShape
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkMultiSphereTriangleAgent;
	friend class bhkCharControllerShape;
	friend class bhkTriangleShape;
public:
    virtual void getSupportingVertex(const hkVector4&, hkCdVertex&) const = 0;
    virtual void convertVertexIdsToVertices(const hkUint16*, int, hkCdVertex*) const = 0;
    virtual void getFirstVertex(hkVector4&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getRadius() const { return m_radius; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setRadius(float v) { m_radius = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7030 XB1.2.1 ? PC1.2 F0x007F14D0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
    virtual int getNumVertices() const;
    virtual hkShapeType getType() const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914790 XB1.2.1 0x82838B30 PC1.2 0x0076CAA0 PC1.1 0x00806570 PC1.0 0x00806450 XB1.0 ?.
    virtual float getMaximumProjection(const hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009147F0 XB1.2.1 ? PC1.2 F0x0076CB00 PC1.1 F0x008065D0 PC1.0 F0x008064B0 XB1.0 ?.
    virtual void castRayWithCollector(const hkShapeRayCastInput&, const hkCdBody&, hkRayHitCollector&) const;
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConvexShape(hkFinishLoadedObjectFlag);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkConvexShape(hkReal radius);
public:
protected:
    float m_radius;  // +0xC. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkConvexShape::hkConvexShape(hkFinishLoadedObjectFlag flag) : hkSphereRepShape(flag)
{
}

#include <hkcollide/shape/Convex/hkConvexShape.inl>

#endif

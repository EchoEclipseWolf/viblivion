// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/bvTree/hkBvTreeShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_BVTREE_HKBVTREESHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_BVTREE_HKBVTREESHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkShapeCollection;
#include <hkcollide/shape/hkShapeType.h>
class hkSphere;
class hkStatisticsCollector;

// Type location src: TDU PDB.
// CLASS hkBvTreeShape. Name src: TDU PDB
class hkBvTreeShape : public hkShape
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    virtual void querySphere(const hkSphere&, hkArray<unsigned int>&) const = 0;
    virtual void queryObb(const hkTransform&, const hkVector4&, float, hkArray<unsigned int>&) const = 0;
    virtual void queryAabb(const hkAabb&, hkArray<unsigned int>&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkShapeCollection* getShapeCollection() const { return m_shapeCollection; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092B530 XB1.2.1 ? PC1.2 0x00780880 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB; exe hkBvTreeShape vtable slot 1.
    // FUNCTION PC1.2.1 0x0092B540 XB1.2.1 0x8284E270 PC1.2 0x00783860 PC1.1 0x0081E470 PC1.0 0x0081E3F0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody& cdBody, hkRayHitCollector& collector) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBvTreeShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBvTreeShape(const hkShapeCollection* c);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkBvTreeShape() { m_shapeCollection->removeReference(); }
    const hkShapeCollection* m_shapeCollection;  // +0xC. Name src: OR PDB
};


#include <hkcollide/shape/bvtree/hkBvTreeShape.inl>

#endif

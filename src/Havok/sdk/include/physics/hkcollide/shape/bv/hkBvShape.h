// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/bv/hkbvshape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MISC_BV_HKBVSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MISC_BV_HKBVSHAPE_H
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

// Type location src: TDU PDB.
// CLASS hkBvShape. Name src: TDU PDB
class hkBvShape : public hkShape
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBvShape(hkFinishLoadedObjectFlag);
    hkBvShape(const hkShape*, const hkShape*);
    // FUNCTION PC1.2.1 0x0092B420 XB1.2.1 ? PC1.2 0x00783750 PC1.1 0x00817F50 PC1.0 0x00817EF0 XB1.0 ?.
    virtual ~hkBvShape();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkShape* getBoundingVolumeShape();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkShape* getChildShape();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092B270 XB1.2.1 ? PC1.2 0x007835A0 PC1.1 0x00817DA0 PC1.0 0x00817D40 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092B330 XB1.2.1 ? PC1.2 0x00783660 PC1.1 0x00817E60 PC1.0 0x00817E00 XB1.0 ?.
    virtual void castRayWithCollector(const hkShapeRayCastInput&, const hkCdBody&, hkRayHitCollector&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092B1F0 XB1.2.1 ? PC1.2 0x00783520 PC1.1 0x00817D20 PC1.0 0x00817CD0 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092B200 XB1.2.1 0x8285C818 PC1.2 0x00783530 PC1.1 0x00817D30 PC1.0 F0x00852C00 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092B210 XB1.2.1 0x8285C820 PC1.2 0x00783540 PC1.1 0x00817D40 PC1.0 0x00817CE0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    const hkShape* m_boundingVolumeShape;  // +0xC. Name src: TDU PDB
    const hkShape* m_childShape;  // +0x10. Name src: TDU PDB
};


// FUNCTION PC1.2.1 0x0092B3F0 XB1.2.1 ? PC1.2 0x00783720 PC1.1 0x00817F20 PC1.0 0x00817EC0 XB1.0 ?.

#include <hkcollide/shape/bv/hkBvShape.inl>

#endif

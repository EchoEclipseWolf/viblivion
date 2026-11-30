// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/phantomcallback/hkphantomcallbackshape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MISC_PHANTOMCALLBACK_HKPHANTOMCALLBACKSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MISC_PHANTOMCALLBACK_HKPHANTOMCALLBACKSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShape.h>
class hkCdBody;
class hkCollidable;
struct hkCollisionInput;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkRayHitCollector;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
#include <hkcollide/shape/hkShapeType.h>
class hkStatisticsCollector;

// Type location src: TDU PDB.
// CLASS hkPhantomCallbackShape. Name src: TDU PDB
class hkPhantomCallbackShape : public hkShape
{
public:
    virtual void phantomEnterEvent(const hkCollidable*, const hkCollidable*, const hkCollisionInput&);
    virtual void phantomLeaveEvent(const hkCollidable*, const hkCollidable*);
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput&, const hkCdBody&, hkRayHitCollector&) const;
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    virtual hkShapeType getType() const;
    virtual void calcStatistics(hkStatisticsCollector*) const;
    hkPhantomCallbackShape(hkFinishLoadedObjectFlag);
    hkPhantomCallbackShape();
    virtual ~hkPhantomCallbackShape();
};


#endif

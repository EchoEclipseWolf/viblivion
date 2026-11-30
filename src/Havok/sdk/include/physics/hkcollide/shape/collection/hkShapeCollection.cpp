// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/collection/hkshapecollection.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkRayShapeCollectionFilter.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0092AA60 XB1.2.1 ? PC1.2 0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
hkShapeType hkShapeCollection::getType() const { return HK_SHAPE_COLLECTION; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009156A0 XB1.2.1 0x82839C10 PC1.2 0x0076D9C0 PC1.1 0x008074E0 PC1.0 0x008073A0 XB1.0 ?.
void hkShapeCollection::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject(
        "Collection", hkStatisticsCollector::MEMORY_SHARED, this);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009156E0 XB1.2.1 0x82839C98 PC1.2 0x0076DA00 PC1.1 0x00807520 PC1.0 0x008073E0 XB1.0 ?.
hkBool hkShapeCollection::castRay(const hkShapeRayCastInput& input,
                                  hkShapeRayCastOutput& output) const
{
    HK_TIMER_BEGIN("rcCollColl", HK_NULL);
    hkBool hit(false);
    if (input.m_rayShapeCollectionFilter == 0)
    {
        for (hkShapeKey key = getFirstKey(); key != 0xffffffff;
             key = getNextKey(key))
        {
            hkShapeCollection::ShapeBuffer buffer;
            const hkShape* child = getChildShape(key, buffer);
            if (child->castRay(input, output))
            {
                hit = true;
                output.m_shapeKey = key;
            }
        }
    }
    else
    {
        for (hkShapeKey key = getFirstKey(); key != 0xffffffff;
             key = getNextKey(key))
        {
            if (input.m_rayShapeCollectionFilter->isCollisionEnabled(
                    input, *this, key))
            {
                hkShapeCollection::ShapeBuffer buffer;
                const hkShape* child = getChildShape(key, buffer);
                if (child->castRay(input, output))
                {
                    hit = true;
                    output.m_shapeKey = key;
                }
            }
        }
    }
    HK_TIMER_END();
    return hit;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00915880 XB1.2.1 0x82839F10 PC1.2 0x0076DBA0 PC1.1 0x008076C0 PC1.0 0x00807580 XB1.0 ?.
void hkShapeCollection::getAabb(const hkTransform& transform, float tolerance, hkAabb& output) const
{
    HK_TIMER_BEGIN("getAabbColl", HK_NULL);
    output.m_min.setZero4();
    output.m_max.setZero4();
    ShapeBuffer buffer;
    hkShapeKey key = getFirstKey();
    if (key != 0xffffffffu)
    {
        const hkShape* first = getChildShape(key, buffer);
        first->getAabb(transform, tolerance, output);
        for (; key != 0xffffffffu; key = getNextKey(key))
        {
            hkAabb childAabb;
            const hkShape* child = getChildShape(key, buffer);
            child->getAabb(transform, tolerance, childAabb);
            output.m_min.setMin4(output.m_min, childAabb.m_min);
            output.m_max.setMax4(output.m_max, childAabb.m_max);
        }
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009159D0 XB1.2.1 0x8283A100 PC1.2 0x0076DCF0 PC1.1 0x00807810 PC1.0 0x008076D0 XB1.0 ?.
float hkShapeCollection::getMaximumProjection(
    const hkVector4& direction) const
{
    HK_TIMER_BEGIN("getMaxProj", HK_NULL);
    float maximum = -3.402823466e+38F;
    for (hkShapeKey key = getFirstKey(); key != 0xffffffff;
         key = getNextKey(key))
    {
        hkShapeCollection::ShapeBuffer buffer;
        const hkShape* child = getChildShape(key, buffer);
        maximum = hkMath::max2(maximum,
                         child->getMaximumProjection(direction));
    }
    HK_TIMER_END();
    return maximum;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009156C0 XB1.2.1 0x82839C70 PC1.2 0x0076D9E0 PC1.1 0x00807500 PC1.0 0x008073C0 XB1.0 ?.
hkShapeCollection::hkShapeCollection()
{
    m_disableWelding = false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00915AE0 XB1.2.1 0x8283A270 PC1.2 0x0076DE00 PC1.1 0x00807920 PC1.0 0x008077E0 XB1.0 ?.
void hkShapeCollection::castRayWithCollector(
    const hkShapeRayCastInput& input, const hkCdBody& body,
    hkRayHitCollector& collector) const
{
    HK_TIMER_BEGIN("rcCollColl", HK_NULL);
    if (input.m_rayShapeCollectionFilter == 0)
    {
        for (hkShapeKey key = getFirstKey(); key != 0xffffffff;
             key = getNextKey(key))
        {
            hkShapeCollection::ShapeBuffer buffer;
            const hkShape* child = getChildShape(key, buffer);
            hkCdBody childBody;
            childBody.m_parent = &body;
            childBody.setMotionState(body.getMotionState());
            childBody.setShape(child);
            childBody.m_shapeKey = key;
            child->castRayWithCollector(input, childBody, collector);
        }
    }
    else
    {
        for (hkShapeKey key = getFirstKey(); key != 0xffffffff;
             key = getNextKey(key))
        {
            if (input.m_rayShapeCollectionFilter->isCollisionEnabled(
                    input, *this, key))
            {
                hkShapeCollection::ShapeBuffer buffer;
                const hkShape* child = getChildShape(key, buffer);
                hkCdBody childBody;
                childBody.m_parent = &body;
                childBody.setMotionState(body.getMotionState());
                childBody.setShape(child);
                childBody.m_shapeKey = key;
                child->castRayWithCollector(input, childBody, collector);
            }
        }
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00915670 XB1.2.1 0x82839BA0 PC1.2 0x0076D990 PC1.1 0x008074B0 PC1.0 0x00807370 XB1.0 ?.
int hkShapeCollection::getNumChildShapes() const
{
    int numChildShapes = 0;
    for (hkShapeKey key = getFirstKey(); key != 0xffffffffU; key = getNextKey(key))
    {
        ++numChildShapes;
    }
    return numChildShapes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DB120 XB1.2.1 ? PC1.2 0x00733370 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
unsigned int hkShapeCollection::getCollisionFilterInfo(unsigned int) const
{
    return 0;
}

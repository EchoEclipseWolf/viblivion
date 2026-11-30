// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/phantom/hkcachingshapephantom.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/Phantom/hkCachingShapePhantom.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkPhantomOverlapListener.h>
#include <hkdynamics/Phantom/hkPhantomType.h>
#include <hkdynamics/world/hkWorld.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
hkPhantomType hkCachingShapePhantom::getType() const
{
    return HK_PHANTOM_CACHING_SHAPE;
}

// Builds the world collision input on the stack (the 0x2C world copy, quality info at +0x28 = dispatcher + 0x1A50)
// and creates the cached agent through the dispatcher's 32x32 agent2 type table.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F7E0 XB1.2.1 0x82832CA0 PC1.2 0x00767A60 PC1.1 0x00801710 PC1.0 0x00801590 XB1.0 ?.
void hkCachingShapePhantom::addOverlappingCollidable(hkCollidable* collidable)
{
    if (collidable->getShape() != 0 && fireCollidableAdded(collidable) == 0)
    {
        hkCachingShapePhantom::hkCollisionDetail& detail = m_collisionDetails.expandOne();
        hkProcessCollisionInput input = *m_world->getCollisionInput();
        input.m_collisionQualityInfo = input.m_dispatcher->getCollisionQualityInfo(hkCollisionDispatcher::COLLISION_QUALITY_PSI);
        input.m_createPredictiveAgents = false;
        detail.m_agent = input.m_dispatcher->getNewCollisionAgent(m_collidable, *collidable, input, HK_NULL);
        detail.m_collidable = collidable;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F410 XB1.2.1 0x828327E8 PC1.2 0x00767690 PC1.1 0x00801340 PC1.0 0x008011C0 XB1.0 ?.
hkBool hkCachingShapePhantom::isOverlappingCollidableAdded(
    hkCollidable* collidable)
{
    for (int i = 0; i < m_collisionDetails.m_size; ++i)
    {
        if (m_collisionDetails.m_data[i].m_collidable == collidable)
        {
            hkBool result(true);
            return result;
        }
    }
    hkBool result(false);
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F460 XB1.2.1 0x82832830 PC1.2 0x007676E0 PC1.1 0x00801390 PC1.0 0x00801210 XB1.0 ?.
void hkCachingShapePhantom::removeOverlappingCollidable(hkCollidable* collidable)
{
    if (collidable->getShape() != 0)
    {
        for (int i = m_collisionDetails.m_size - 1; i >= 0; i--)
        {
            if (m_collisionDetails.m_data[i].m_collidable == collidable)
            {
                fireCollidableRemoved(collidable, true);
                hkCollisionAgent* agent = m_collisionDetails.m_data[i].m_agent;
                if (agent)
                {
                    agent->cleanup();
                }
                m_collisionDetails.m_size--;
                m_collisionDetails.m_data[i] = m_collisionDetails.m_data[m_collisionDetails.m_size];
                return;
            }
        }
        hkCollidableRemovedEvent event;
        event.m_collidable = collidable;
        event.m_phantom = this;
        event.m_collidableWasAdded = false;
        for (int j = m_overlapListeners.m_size - 1; j >= 0; j--)
        {
            hkPhantomOverlapListener* listener = m_overlapListeners.m_data[j];
            if (listener)
            {
                listener->collidableRemovedCallback(event);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F320 XB1.2.1 0x828326A0 PC1.2 0x007675A0 PC1.1 0x00801250 PC1.0 0x008010D0 XB1.0 ?.
void hkCachingShapePhantom::getClosestPoints(hkCdPointCollector& collector)
{
    const hkCollisionInput& world = *m_world->m_collisionInput;
    hkCollisionInput input = world;
    for (int i = m_collisionDetails.m_size - 1; i >= 0; i--)
    {
        m_collisionDetails.m_data[i].m_agent->getClosestPoints(m_collidable, *m_collisionDetails.m_data[i].m_collidable, input, collector);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F390 XB1.2.1 0x82832738 PC1.2 0x00767610 PC1.1 0x008012C0 PC1.0 0x00801140 XB1.0 ?.
void hkCachingShapePhantom::getPenetrations(hkCdBodyPairCollector& collector)
{
    const hkCollisionInput& world = *m_world->m_collisionInput;
    hkCollisionInput input = world;
    for (int i = m_collisionDetails.m_size - 1; i >= 0; i--)
    {
        m_collisionDetails.m_data[i].m_agent->getPenetrations(m_collidable, *m_collisionDetails.m_data[i].m_collidable, input, collector);
        if (collector.m_earlyOut)
        {
            return;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F510 XB1.2.1 0x82832920 PC1.2 0x00767790 PC1.1 0x00801440 PC1.0 0x008012C0 XB1.0 ?.
void hkCachingShapePhantom::updateShapeCollectionFilter()
{
    const hkCollisionInput& world = *m_world->m_collisionInput;
    hkCollisionInput input = world;
    for (int i = 0; i < m_collisionDetails.m_size; i++)
    {
        m_collisionDetails.m_data[i].m_agent->updateShapeCollectionFilter(m_collidable, *m_collisionDetails.m_data[i].m_collidable, input);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F8C0 XB1.2.1 0x82832DE8 PC1.2 0x00767B40 PC1.1 0x008017F0 PC1.0 0x00801670 XB1.0 ?.
void hkCachingShapePhantom::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("CachngPhantm", hkStatisticsCollector::MEMORY_INSTANCE, this);
    hkPhantom::calcStatistics(collector);
    collector->addArray("AgentPtr", hkStatisticsCollector::MEMORY_RUNTIME, m_collisionDetails);
    for (int i = 0; i < m_collisionDetails.m_size; ++i)
    {
        collector->addChildObject("Agent", hkStatisticsCollector::MEMORY_RUNTIME, m_collisionDetails.m_data[i].m_agent);
    }
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F580 XB1.2.1 0x828329B8 PC1.2 0x00767800 PC1.1 0x008014B0 PC1.0 0x00801330 XB1.0 ?.
hkCachingShapePhantom::hkCachingShapePhantom(
    const hkShape* shape,
    const hkTransform& transform,
    unsigned int collisionFilterInfo)
    : hkShapePhantom(shape, transform), m_collisionDetails()
{
    m_collidable.getBroadPhaseHandle()->m_collisionFilterInfo = collisionFilterInfo;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F640 XB1.2.1 0x82832AC0 PC1.2 0x007678C0 PC1.1 0x00801570 PC1.0 0x008013F0 XB1.0 ?.
hkPhantom* hkCachingShapePhantom::clone()
{
    hkCachingShapePhantom* phantom = new hkCachingShapePhantom(
        m_collidable.getShape(), m_motionState.getTransform(), m_collidable.getCollisionFilterInfo());
    phantom->m_overlapListeners = m_overlapListeners;
    phantom->m_phantomListeners = m_phantomListeners;
    phantom->copyProperties(this);
    return phantom;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F200 XB1.2.1 0x828324F0 PC1.2 0x00767480 PC1.1 0x00801130 PC1.0 0x00800FB0 XB1.0 ?.
void hkCachingShapePhantom::setPositionAndLinearCast(
    const hkVector4& position, const hkLinearCastInput& input,
    hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
    m_motionState.getTransform().getTranslation() = position;
    hkAabb aabb;
    hkVector4 path;
    {
        const float halfTolerance = 0.5f * m_world->m_collisionInput->m_tolerance;
        m_collidable.getShape()->getAabb(m_motionState.getTransform(), halfTolerance + input.m_startPointTolerance, aabb);
        path.setSub4(input.m_to, position);
        hkVector4 zero; zero.setZero4();
        hkVector4 pathMin; pathMin.setMin4(zero, path);
        aabb.m_min.add4(pathMin);
        hkVector4 pathMax; pathMax.setMax4(zero, path);
        aabb.m_max.add4(pathMax);
    }
    updateBroadPhase(aabb);
    hkLinearCastCollisionInput castInput;
    castInput.set(*m_world->m_collisionInput);
    castInput.setPathAndTolerance(path, input.m_startPointTolerance);
    castInput.m_maxExtraPenetration = input.m_maxExtraPenetration;
    for (int i = m_collisionDetails.m_size - 1; i >= 0; i--)
    {
        m_collisionDetails.m_data[i].m_agent->linearCast(m_collidable, *m_collisionDetails.m_data[i].m_collidable, castInput, castCollector, startCollector);
    }
}

// FUNCTION PC1.2.1 0x0090F5C0 XB1.2.1 0x82832A18 PC1.2 0x00767840 PC1.1 0x008014F0 PC1.0 0x00801370 XB1.0 ?.
hkCachingShapePhantom::~hkCachingShapePhantom()
{
    for (int i = m_collisionDetails.getSize() - 1; i >= 0; --i)
    {
        hkCachingShapePhantom::hkCollisionDetail& d = m_collisionDetails[i];
        d.m_agent->cleanup();
    }
    m_collisionDetails.m_size = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F950 XB1.2.1 0x82832ED8 PC1.2 0x00767BD0 PC1.1 0x00801880 PC1.0 0x00801700 XB1.0 ?.
void hkCachingShapePhantom::deallocateInternalArrays()
{
    if (m_collisionDetails.getSize() == 0)
    {
        m_collisionDetails.clearAndDeallocate();
    }
    hkShapePhantom::deallocateInternalArrays();
}

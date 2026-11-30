// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/phantom/hkaabbphantom.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/castutil/hkWorldRayCastOutput.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkdynamics/Phantom/hkAabbPhantom.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkMotionState.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CD9B0 XB1.2.1 ? PC1.2 0x00725C80 PC1.1 0x0079EB30 PC1.0 0x0079ED90 XB1.0 ?.
void hkAabbPhantom::calcAabb(hkAabb& aabb)
{
    aabb = m_aabb;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CD9F0 XB1.2.1 0x827E3208 PC1.2 0x00725CC0 PC1.1 0x0079EB70 PC1.0 0x0079EDD0 XB1.0 ?.
hkBool hkAabbPhantom::isOverlappingCollidableAdded(hkCollidable* collidable)
{
    for (int i = 0; i < m_overlappingCollidables.m_size; ++i)
    {
        if (m_overlappingCollidables.m_data[i] == collidable)
        {
            hkBool result(true);
            return result;
        }
    }
    hkBool result(false);
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CDA30 XB1.2.1 0x827E3250 PC1.2 0x00725D00 PC1.1 0x0079EBB0 PC1.0 0x0079EE10 XB1.0 ?.
void hkAabbPhantom::removeOverlappingCollidable(hkCollidable* collidable)
{
    const int index = m_overlappingCollidables.indexOf(collidable);
    fireCollidableRemoved(collidable, index >= 0);
    if (index >= 0)
    {
        m_overlappingCollidables.removeAt(index);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CDB00 XB1.2.1 0x827E3380 PC1.2 0x00725DD0 PC1.1 0x0079EC80 PC1.0 0x0079EEE0 XB1.0 ?.
void hkAabbPhantom::addOverlappingCollidable(hkCollidable* collidable)
{
    if (fireCollidableAdded(collidable) == 0)
    {
        m_overlappingCollidables.pushBack(collidable);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CD9D0 XB1.2.1 ? PC1.2 0x00725CA0 PC1.1 0x0079EB50 PC1.0 0x0079EDB0 XB1.0 ?.
void hkAabbPhantom::setAabb(const hkAabb& aabb)
{
    m_aabb = aabb;
    updateBroadPhase(m_aabb);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CDB50 XB1.2.1 0x827E3400 PC1.2 0x00725E20 PC1.1 0x0079ECD0 PC1.0 0x0079EF30 XB1.0 ?.
void hkAabbPhantom::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("AabbPhantom", hkStatisticsCollector::MEMORY_INSTANCE, this);
    hkPhantom::calcStatistics(collector);
    collector->addArray("OvrlpCollPtr", hkStatisticsCollector::MEMORY_RUNTIME, m_overlappingCollidables);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CDCB0 XB1.2.1 0x827E3628 PC1.2 0x00725F80 PC1.1 0x0079EE30 PC1.0 0x0079F090 XB1.0 ?.
hkAabbPhantom::hkAabbPhantom(const hkAabb& aabb, unsigned int collisionFilterInfo)
    : hkPhantom(HK_NULL)
{
    m_aabb = aabb;
    m_collidable.setCollisionFilterInfo(collisionFilterInfo);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CDD20 XB1.2.1 0x827E3698 PC1.2 0x00725FF0 PC1.1 0x0079EEA0 PC1.0 0x0079F100 XB1.0 ?.
hkPhantom* hkAabbPhantom::clone()
{
    const hkCollidable* collidable = getCollidable();
    hkAabbPhantom* phantom = new hkAabbPhantom(m_aabb, collidable->getCollisionFilterInfo());
    phantom->m_overlapListeners = m_overlapListeners;
    phantom->m_phantomListeners = m_phantomListeners;
    phantom->copyProperties(this);
    return phantom;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CDAA0 XB1.2.1 0x827E3300 PC1.2 0x00725D70 PC1.1 0x0079EC20 PC1.0 0x0079EE80 XB1.0 ?.
hkAabbPhantom::~hkAabbPhantom()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CDBB0 XB1.2.1 0x827E34B8 PC1.2 0x00725E80 PC1.1 0x0079ED30 PC1.0 0x0079EF90 XB1.0 ?.
void hkAabbPhantom::deallocateInternalArrays()
{
    if (m_overlappingCollidables.m_size == 0)
    {
        m_overlappingCollidables.clearAndDeallocate();
    }
    hkPhantom::deallocateInternalArrays();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
enum hkPhantomType hkAabbPhantom::getType(void) const
{
    return (hkPhantomType)0;
}

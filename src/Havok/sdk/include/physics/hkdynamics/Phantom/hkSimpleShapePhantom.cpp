// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/phantom/hksimpleshapephantom.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkPhantomOverlapListener.h>
#include <hkdynamics/Phantom/hkPhantomType.h>
#include <hkdynamics/Phantom/hkSimpleShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkmath/basetypes/hkAabb.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ECEF0 XB1.2.1 0x82804E48 PC1.2 0x007450F0 PC1.1 0x007D3790 PC1.0 0x007D3750 XB1.0 ?.
hkBool hkSimpleShapePhantom::isOverlappingCollidableAdded(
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
// FUNCTION PC1.2.1 F0x008ECC50 XB1.2.1 ? PC1.2 F0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
hkPhantomType hkSimpleShapePhantom::getType() const
{
    return HK_PHANTOM_SIMPLE_SHAPE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ECFC0 XB1.2.1 0x82804F48 PC1.2 0x007451C0 PC1.1 0x007D3860 PC1.0 0x007D3820 XB1.0 ?.
hkSimpleShapePhantom::hkSimpleShapePhantom(
    const hkShape* shape,
    const hkTransform& transform,
    hkUint32 collisionFilterInfo)
    : hkShapePhantom(shape, transform), m_collisionDetails()
{
    m_collidable.getBroadPhaseHandle()->m_collisionFilterInfo = collisionFilterInfo;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED200 XB1.2.1 0x82805208 PC1.2 0x00745400 PC1.1 0x007D3AA0 PC1.0 0x007D3A60 XB1.0 ?.
void hkSimpleShapePhantom::addOverlappingCollidable(hkCollidable* collidable)
{
    if (collidable->getShape() != 0 &&
        fireCollidableAdded(collidable) == 0)
    {
        hkSimpleShapePhantom::hkCollisionDetail& detail =
            m_collisionDetails.expandOne();
        detail.m_collidable = collidable;
    }
}

// FUNCTION PC1.2.1 0x008ED330 XB1.2.1 0x828053F0 PC1.2 0x00745530 PC1.1 0x007D3BD0 PC1.0 0x007D3B90 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ECF30 XB1.2.1 0x82804E90 PC1.2 0x00745130 PC1.1 0x007D37D0 PC1.0 0x007D3790 XB1.0 ?.
void hkSimpleShapePhantom::removeOverlappingCollidable(
    hkCollidable* collidable)
{
    if (collidable->getShape() != 0)
    {
        for (int i = m_collisionDetails.m_size - 1; i >= 0; --i)
        {
            if (m_collisionDetails.m_data[i].m_collidable == collidable)
            {
                fireCollidableRemoved(collidable, true);
                m_collisionDetails.removeAt(i);
                return;
            }
        }
        hkCollidableRemovedEvent event;
        event.m_collidable = collidable;
        event.m_phantom = this;
        event.m_collidableWasAdded = false;
        for (int i = m_overlapListeners.m_size - 1; i >= 0; --i)
        {
            if (m_overlapListeners[i] != 0)
            {
                m_overlapListeners[i]->collidableRemovedCallback(event);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED250 XB1.2.1 0x82805290 PC1.2 0x00745450 PC1.1 0x007D3AF0 PC1.0 0x007D3AB0 XB1.0 ?.
void hkSimpleShapePhantom::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("SimplePhantm", hkStatisticsCollector::MEMORY_INSTANCE, this);
    hkPhantom::calcStatistics(collector);
    collector->addArray("OverlapPtr", hkStatisticsCollector::MEMORY_RUNTIME, m_collisionDetails);
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ECC60 XB1.2.1 0x82804AA8 PC1.2 0x00744E60 PC1.1 0x007D3500 PC1.0 0x007D34C0 XB1.0 ?.
void hkSimpleShapePhantom::setPositionAndLinearCast(
    const hkVector4& position, const hkLinearCastInput& input,
    hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
    const hkCollidable* collidable = &m_collidable;
    m_motionState.getTransform().getTranslation() = position;

    hkAabb aabb;
    hkVector4 path;

    {
        hkReal halfTolerance = 0.5f * m_world->m_collisionInput->m_tolerance;
        m_collidable.getShape()->getAabb(m_motionState.getTransform(), halfTolerance + input.m_startPointTolerance, aabb);

        path.setSub4(input.m_to, position);
        hkVector4 zero; zero.setZero4();
        hkVector4 pathMin; pathMin.setMin4(zero, path);
        hkVector4 pathMax; pathMax.setMax4(zero, path);

        aabb.m_min.add4(pathMin);
        aabb.m_max.add4(pathMax);
        updateBroadPhase(aabb);
    }

    hkLinearCastCollisionInput lcInput;
    {
        lcInput.set(*m_world->m_collisionInput);
        lcInput.setPathAndTolerance(path, input.m_startPointTolerance);
        lcInput.m_maxExtraPenetration = input.m_maxExtraPenetration;
    }

    {
        hkCollisionDispatcher* dispatcher = m_world->m_collisionDispatcher;
        for (int i = m_collisionDetails.getSize() - 1; i >= 0; i--)
        {
            hkCollisionDetail& det = m_collisionDetails[i];
            hkShapeType typeB = det.m_collidable->getShape()->getType();
            // Bethesda: collidables with filter bit 13 cast as plain bv trees.
            if (typeB == HK_SHAPE_MOPP && (det.m_collidable->getCollisionFilterInfo() & 0x2000))
                typeB = HK_SHAPE_BV_TREE;

            hkCollisionDispatcher::LinearCastFunc linearCast = dispatcher->getLinearCastFunc(collidable->getShape()->getType(), typeB);
            linearCast(*collidable, *det.m_collidable, lcInput, castCollector, startCollector);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ECDD0 XB1.2.1 0x82804CB8 PC1.2 0x00744FD0 PC1.1 0x007D3670 PC1.0 0x007D3630 XB1.0 ?.
void hkSimpleShapePhantom::getClosestPoints(hkCdPointCollector& collector)
{
    hkCollisionInput* input = m_world->getCollisionInput();
    hkCollisionDispatcher* dispatcher = input->m_dispatcher;
    for (int i = m_collisionDetails.m_size - 1; i >= 0; i--)
    {
        hkCollisionDetail& detail = m_collisionDetails.m_data[i];
        hkShapeType typeB = detail.m_collidable->getShape()->getType();
        hkShapeType typeA = m_collidable.getShape()->getType();
        hkCollisionDispatcher::GetClosestPointsFunc func = dispatcher->getGetClosestPointsFunc(typeA, typeB);
        func(m_collidable, *detail.m_collidable, *input, collector);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ECE60 XB1.2.1 0x82804D70 PC1.2 0x00745060 PC1.1 0x007D3700 PC1.0 0x007D36C0 XB1.0 ?.
void hkSimpleShapePhantom::getPenetrations(hkCdBodyPairCollector& collector)
{
    hkCollisionInput* input = m_world->getCollisionInput();
    hkCollisionDispatcher* dispatcher = input->m_dispatcher;
    for (int i = m_collisionDetails.m_size - 1; i >= 0; i--)
    {
        hkCollisionDetail& detail = m_collisionDetails.m_data[i];
        hkShapeType typeB = detail.m_collidable->getShape()->getType();
        hkShapeType typeA = m_collidable.getShape()->getType();
        hkCollisionDispatcher::GetPenetrationsFunc func = dispatcher->getGetPenetrationsFunc(typeA, typeB);
        func(m_collidable, *detail.m_collidable, *input, collector);
        if (collector.getEarlyOut())
            break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED060 XB1.2.1 0x82805028 PC1.2 0x00745260 PC1.1 0x007D3900 PC1.0 0x007D38C0 XB1.0 ?.
hkPhantom* hkSimpleShapePhantom::clone()
{
    hkSimpleShapePhantom* phantom = new hkSimpleShapePhantom(
        m_collidable.getShape(), m_motionState.getTransform(), m_collidable.getCollisionFilterInfo());
    phantom->m_overlapListeners = m_overlapListeners;
    phantom->m_phantomListeners = m_phantomListeners;
    phantom->copyProperties(this);
    return phantom;
}

// FUNCTION PC1.2.1 0x008ED000 XB1.2.1 0x82804FA8 PC1.2 0x00745200 PC1.1 0x007D38A0 PC1.0 0x007D3860 XB1.0 ?.
hkSimpleShapePhantom::~hkSimpleShapePhantom()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ED2B0 XB1.2.1 0x82805348 PC1.2 0x007454B0 PC1.1 0x007D3B50 PC1.0 0x007D3B10 XB1.0 ?.
void hkSimpleShapePhantom::deallocateInternalArrays()
{
    if (m_collisionDetails.getSize() == 0)
    {
        m_collisionDetails.clearAndDeallocate();
    }
    hkShapePhantom::deallocateInternalArrays();
}

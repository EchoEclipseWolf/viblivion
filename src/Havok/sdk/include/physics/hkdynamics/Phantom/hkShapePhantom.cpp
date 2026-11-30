// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/phantom/hkshapephantom.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkdynamics/world/util/hkWorldOperationQueue.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009492D0 XB1.2.1 ? PC1.2 0x007A1670 PC1.1 0x0083C310 PC1.0 0x00753440 XB1.0 ?.
hkMotionState* hkShapePhantom::getMotionState()
{
    return &m_motionState;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ABB20 XB1.2.1 ? PC1.2 0x00703EE0 PC1.1 0x00753580 PC1.0 0x00753540 XB1.0 ?.
void hkShapePhantom::calcAabb(hkAabb& aabbOut)
{
    hkShape* shape = (hkShape*)m_collidable.getShape();
    shape->getAabb(m_motionState.getTransform(), m_world->m_collisionInput->m_tolerance * 0.5f, aabbOut);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ABA30 XB1.2.1 0x827BC5E0 PC1.2 0x00703DF0 PC1.1 0x00753490 PC1.0 0x00753450 XB1.0 ?.
void hkShapePhantom::deallocateInternalArrays()
{
	hkPhantom::deallocateInternalArrays();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ABC40 XB1.2.1 0x827BC7B8 PC1.2 0x00704000 PC1.1 0x007536A0 PC1.0 0x00753690 XB1.0 ?.
hkShapePhantom::hkShapePhantom(const hkShape* shape, const hkTransform& transform)
    : hkPhantom(shape)
{
    m_collidable.setMotionState(&m_motionState);
    m_motionState.getTransform() = transform;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ABB50 XB1.2.1 0x827BC5E8 PC1.2 0x00703F10 PC1.1 0x007535B0 PC1.0 0x00753570 XB1.0 ?.
hkWorldOperation::Result hkShapePhantom::setShape(hkShape* shape)
{
    if (m_world && m_world->areCriticalOperationsLocked())
    {
        hkWorldOperation::SetWorldObjectShape op;
        op.m_worldObject = this;
        op.m_shape = shape;
        m_world->queueOperation(op);
        return hkWorldOperation::POSTPONED;
    }
    if (m_world)
    {
        m_world->lockCriticalOperations();
        hkWorldOperationUtil::removePhantomBP(m_world, this);
    }
    if (m_collidable.m_shape)
    {
        m_collidable.m_shape->removeReference();
    }
    m_collidable.m_shape = shape;
    shape->addReference();
    if (m_world)
    {
        hkWorldCallbackUtil::firePhantomShapeSet(m_world, this);
    }
    firePhantomShapeSet();
    if (m_world)
    {
        hkWorldOperationUtil::addPhantomBP(m_world, this);
        m_world->unlockAndAttemptToExecutePendingOperations();
    }
    return hkWorldOperation::DONE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ABA40 XB1.2.1 0x827BC480 PC1.2 0x00703E00 PC1.1 0x007534A0 PC1.0 0x00753460 XB1.0 ?.
void hkShapePhantom::setTransform(const hkTransform& transform)
{
    m_motionState.getTransform() = transform;
    if (m_world)
    {
        hkAabb aabb;
        m_collidable.getShape()->getAabb(transform, m_world->m_collisionInput->m_tolerance * 0.5f, aabb);
        updateBroadPhase(aabb);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ABAC0 XB1.2.1 0x827BC528 PC1.2 0x00703E80 PC1.1 0x00753520 PC1.0 0x007534E0 XB1.0 ?.
void hkShapePhantom::setPosition(const hkVector4& position, float extraTolerance)
{
    m_motionState.getTransform().getTranslation() = position;
    if (m_world)
    {
        hkAabb aabb;
        m_collidable.getShape()->getAabb(m_motionState.getTransform(), m_world->m_collisionInput->m_tolerance * 0.5f + extraTolerance, aabb);
        updateBroadPhase(aabb);
    }
}

// FUNCTION PC1.2.1 F0x008DE8B0 XB1.2.1 ? PC1.2 F0x00736AF0 PC1.1 F0x007C6DA0 PC1.0 F0x007C6D00 XB1.0 ?.
hkShapePhantom::~hkShapePhantom()
{
}

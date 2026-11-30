// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/entity/hkrigidbody.h).

#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/entity/hkFakeRigidBodyDeactivator.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/entity/hkRigidBodyCinfo.h>
#include <hkdynamics/entity/hkSpatialRigidBodyDeactivator.h>
#include <hkdynamics/entity/util/hkEntityCallbackUtil.h>
#include <hkdynamics/motion/rigid/hkBoxMotion.h>
#include <hkdynamics/motion/rigid/hkFixedRigidMotion.h>
#include <hkdynamics/motion/rigid/hkKeyframedRigidMotion.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/motion/rigid/hkSphereMotion.h>
#include <hkdynamics/motion/rigid/hkStabilizedBoxMotion.h>
#include <hkdynamics/motion/rigid/hkStabilizedSphereMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/simulation/discrete/hkDiscreteSimulation.h>
#include <hkdynamics/world/simulation/hkSimulation.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkdynamics/world/util/hkWorldOperationQueue.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <new>


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9900 XB1.2.1 ? PC1.2 0x00701D40 PC1.1 0x007511E0 PC1.0 0x007511C0 XB1.0 ?.
void hkRigidBody::setMass(float m)
{
    getRigidMotion()->setMass(m);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9AB0 XB1.2.1 0x827B6258 PC1.2 0x00701EC0 PC1.1 0x00751360 PC1.0 0x00751370 XB1.0 ?.
void hkRigidBody::setMotionType(hkMotion::MotionType newState, hkEntityActivation preferredActivationState, hkUpdateCollisionFilterOnEntityMode collisionFilterUpdateMode)
{
    if (m_world && m_world->areCriticalOperationsLocked())
    {
        hkWorldOperation::SetRigidBodyMotionType op;
        op.m_rigidBody = this;
        op.m_motionType = newState;
        op.m_activation = preferredActivationState;
        op.m_collisionFilterUpdateMode = collisionFilterUpdateMode;
        m_world->queueOperation(op);
        return;
    }
    hkWorldOperationUtil::setRigidBodyMotionType(this, newState, preferredActivationState, collisionFilterUpdateMode);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9DE0 XB1.2.1 0x827B6718 PC1.2 0x007021F0 PC1.1 0x00751690 PC1.0 0x007516A0 XB1.0 ?.
void hkRigidBody::setPosition(const hkVector4& position)
{
    getRigidMotion()->setPosition(position);
    hkRigidBody::updateBroadphaseAndResetCollisionInformationOfWarpedBody(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9E00 XB1.2.1 0x827B6760 PC1.2 0x00702210 PC1.1 0x007516B0 PC1.0 0x007516C0 XB1.0 ?.
void hkRigidBody::setRotation(const hkQuaternion& rotation)
{
    getRigidMotion()->setRotation(rotation);
    hkRigidBody::updateBroadphaseAndResetCollisionInformationOfWarpedBody(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9E20 XB1.2.1 0x827B67A8 PC1.2 0x00702230 PC1.1 0x007516D0 PC1.0 0x007516E0 XB1.0 ?.
void hkRigidBody::setPositionAndRotation(const hkVector4& position, const hkQuaternion& rotation)
{
    getRigidMotion()->setPositionAndRotation(position, rotation);
    hkRigidBody::updateBroadphaseAndResetCollisionInformationOfWarpedBody(this);
}

// FUNCTION PC1.2.1 0x008A9830 XB1.2.1 0x827B5E48 PC1.2 0x00701C70 PC1.1 0x00751110 PC1.0 0x007510F0 XB1.0 ?.
hkRigidBody::~hkRigidBody()
{
    hkKeyframedRigidMotion* motion = static_cast<hkKeyframedRigidMotion*>(getRigidMotion());
    if (getMotionType() == hkMotion::MOTION_KEYFRAMED && motion->m_savedMotion)
        motion->m_savedMotion->removeReference();
    if (getMotionType() == hkMotion::MOTION_FIXED && motion->m_savedMotion)
        motion->m_savedMotion->removeReference();
    motion->removeReference();
}

// FUNCTION PC1.2.1 0x008A9910 XB1.2.1 0x827B6068 PC1.2 0x00701D50 PC1.1 0x007511F0 PC1.0 0x007511D0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A98D0 XB1.2.1 0x827B5FE0 PC1.2 0x00701D10 PC1.1 0x007511B0 PC1.0 0x00751190 XB1.0 ?.
hkRigidMotion* hkRigidBody::getStoredDynamicMotion()
{
    if (getMotionType() == hkMotion::MOTION_KEYFRAMED || getMotionType() == hkMotion::MOTION_FIXED)
        return static_cast<hkKeyframedRigidMotion*>(getRigidMotion())->m_savedMotion;
    return HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9C90 XB1.2.1 0x827B64C8 PC1.2 0x007020A0 PC1.1 0x00751540 PC1.0 0x00751550 XB1.0 ?.
void hkRigidBody::setDeactivator(hkRigidBodyDeactivator::DeactivatorType type)
{
    hkRigidBodyDeactivator* current = getDeactivator();
    if (current != 0 && current->getRigidBodyDeactivatorType() == type)
        return;
    switch (type)
    {
    case hkRigidBodyDeactivator::DEACTIVATOR_SPATIAL:
    {
        hkSpatialRigidBodyDeactivator* deactivator = new hkSpatialRigidBodyDeactivator();
        hkEntity::setDeactivator(deactivator);
        deactivator->removeReference();
        break;
    }
    case hkRigidBodyDeactivator::DEACTIVATOR_NEVER:
        hkEntity::setDeactivator(hkFakeRigidBodyDeactivator::getFakeRigidBodyDeactivator());
        break;
    default:
        break;
    }
}

// Bounding radius of the body: half the diagonal of the shape's local AABB plus the AABB centre's distance from the
// centre of mass.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008A9970 XB1.2.1 0x827B5AD8 PC1.2 0x00701D80 PC1.1 0x00751220 PC1.0 0x00751230 XB1.0 ?.
static void updateCachedShapeInfo(const hkShape* shape, hkRigidBody* body, hkVector4* extentOut)
{
    hkAabb aabb;
    shape->getAabb(hkTransform::getIdentity(), 0.0f, aabb);
    extentOut->setSub4(aabb.m_max, aabb.m_min);
    float radius = extentOut->length3() * 0.5f;
    hkVector4 center;
    center.setAdd4(aabb.m_min, aabb.m_max);
    center.mul4(0.5f);
    center.sub4(body->getRigidMotion()->m_motionState.getSweptTransform().m_centerOfMassLocal);
    body->getRigidMotion()->m_motionState.m_objectRadius = radius + center.length3();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9C60 XB1.2.1 0x827B5F90 PC1.2 0x00702070 PC1.1 0x00751510 PC1.0 0x00751520 XB1.0 ?.
void hkRigidBody::setCenterOfMassLocal(const hkVector4& centerOfMassLocal)
{
    getRigidMotion()->setCenterOfMassInLocal(centerOfMassLocal);
    hkVector4 extent;
    updateCachedShapeInfo(m_collidable.getShape(), this, &extent);
}

// Default allowed penetration depth from the shape's extent.
// Name src: TDU map.
// FUNCTION PC1.2.1 0x008A9A60 XB1.2.1 ? PC1.2 0x00701E70 PC1.1 0x00751310 PC1.0 0x00751320 XB1.0 ?.
static void estimateAllowedPenetrationDepth(hkCollidable* collidable, const hkVector4* extent)
{
    float minimum = hkMath::min2((*extent)(0), (*extent)(1));
    minimum = hkMath::min2(minimum, (*extent)(2));
    if (minimum < 0.5f)
    {
        collidable->m_allowedPenetrationDepth = minimum * 0.2f;
    }
    else
    {
        collidable->m_allowedPenetrationDepth = 0.1f;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9B20 XB1.2.1 0x827B62C8 PC1.2 0x00701F30 PC1.1 0x007513D0 PC1.0 0x007513E0 XB1.0 ?.
hkWorldOperation::Result hkRigidBody::setShape(hkShape* shape)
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
        hkWorldOperationUtil::removeEntityBP(m_world, this);
    }

    hkBool hadShape = m_collidable.m_shape != HK_NULL;
    if (m_collidable.m_shape)
    {
        m_collidable.m_shape->removeReference();
    }
    m_collidable.m_shape = shape;
    shape->addReference();

    hkVector4 extent;
    updateCachedShapeInfo(shape, this, &extent);
    if (hadShape && *reinterpret_cast<const int*>(&m_collidable.m_allowedPenetrationDepth) != 0x7f7fffff)
    {
        m_collidable.m_allowedPenetrationDepth = -1.0f;
    }
    if (m_collidable.m_allowedPenetrationDepth <= 0.0f)
    {
        estimateAllowedPenetrationDepth(&m_collidable, &extent);
    }

    if (m_world)
    {
        hkWorldCallbackUtil::fireEntityShapeSet(m_world, this);
    }
    hkEntityCallbackUtil::fireEntityShapeSet(this);
    if (m_world)
    {
        hkWorldOperationUtil::addEntityBP(m_world, this);
        m_world->unlockAndAttemptToExecutePendingOperations();
    }
    return hkWorldOperation::DONE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A98C0 XB1.2.1 0x827B5F80 PC1.2 0x00701D00 PC1.1 0x007511A0 PC1.0 0x00751180 XB1.0 ?.
hkMotionState* hkRigidBody::getMotionState()
{
    return getRigidMotion()->getMotionState();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9F50 XB1.2.1 0x827B6930 PC1.2 0x00702360 PC1.1 0x00751800 PC1.0 0x00751810 XB1.0 ?.
// Fixed bodies share a hkFixedRigidMotion; the others
// get the motion matching their type, then the collidable quality defaults from the motion type.
hkRigidBody::hkRigidBody(const hkRigidBodyCinfo& info) : hkEntity(info.m_shape)
{
    m_material.m_responseType = info.m_collisionResponse;
    m_processContactCallbackDelay = info.m_processContactCallbackDelay;
    m_collidable.getBroadPhaseHandle()->m_collisionFilterInfo = info.m_collisionFilterInfo;
    m_fixed = (info.m_motionType == hkMotion::MOTION_FIXED);
    if (m_fixed)
    {
        hkRigidMotion* motion = new hkFixedRigidMotion(info.m_position, info.m_rotation);
        m_motion = motion;
        motion->m_motionState.m_maxLinearVelocity = info.m_maxLinearVelocity;
        motion->m_motionState.m_maxAngularVelocity = info.m_maxAngularVelocity;
        motion->setDeactivationClass(hkRigidBodyCinfo::SOLVER_DEACTIVATION_OFF);
        m_collidable.setMotionState(&getRigidMotion()->m_motionState);
        if (info.m_allowedPenetrationDepth <= 0.0f)
        {
            m_collidable.m_allowedPenetrationDepth = HK_REAL_MAX;
        }
        else
        {
            m_collidable.m_allowedPenetrationDepth = info.m_allowedPenetrationDepth;
        }
    }
    else
    {
        hkRigidMotion* motion = hkRigidBody::createDynamicRigidMotion(info.m_motionType, info.m_position, info.m_rotation, info.m_mass, info.m_inertiaTensor, info.m_centerOfMass, info.m_maxLinearVelocity, info.m_maxAngularVelocity);
        motion->setDeactivationClass(info.m_solverDeactivation);
        m_motion = motion;
        activate();
        getRigidMotion()->setLinearVelocity(info.m_linearVelocity);
        activate();
        getRigidMotion()->setAngularVelocity(info.m_angularVelocity);
        m_collidable.setMotionState(&getRigidMotion()->m_motionState);
        setDeactivator(info.m_rigidBodyDeactivatorType);
        m_collidable.m_allowedPenetrationDepth = info.m_allowedPenetrationDepth;
    }
    getRigidMotion()->m_linearDamping = info.m_linearDamping;
    getRigidMotion()->m_angularDamping = info.m_angularDamping;
    if (m_collidable.getShape())
    {
        hkVector4 extent;
        updateCachedShapeInfo(m_collidable.getShape(), this, &extent);
        if (m_collidable.m_allowedPenetrationDepth <= 0.0f)
        {
            estimateAllowedPenetrationDepth(&m_collidable, &extent);
        }
    }
    if (info.m_qualityType != HK_COLLIDABLE_QUALITY_INVALID)
    {
        m_collidable.setQualityType(info.m_qualityType);
    }
    else if (m_fixed)
    {
        m_collidable.setQualityType(HK_COLLIDABLE_QUALITY_FIXED);
    }
    else
    {
        m_collidable.setQualityType((info.m_motionType == hkMotion::MOTION_KEYFRAMED) ? HK_COLLIDABLE_QUALITY_KEYFRAMED : HK_COLLIDABLE_QUALITY_DEBRIS);
    }
    m_autoRemoveLevel = info.m_autoRemoveLevel;
    m_material.m_friction = info.m_friction;
    m_material.m_restitution = info.m_restitution;
    m_isFixedOrKeyframed = m_fixed || m_motion->getType() == hkMotion::MOTION_KEYFRAMED;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkRigidBodyDeactivator::DeactivatorType hkRigidBody::getDeactivatorType() const
{
    const hkRigidBodyDeactivator* deactivator = static_cast<hkRigidBodyDeactivator*>(m_deactivator);
    if (deactivator)
    {
        return deactivator->getRigidBodyDeactivatorType();
    }
    return hkRigidBodyDeactivator::DEACTIVATOR_NEVER;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AA1A0 XB1.2.1 0x827B60D0 PC1.2 0x007025B0 PC1.1 0x00751A50 PC1.0 0x00751A60 XB1.0 ?.
void hkRigidBody::getCinfo(hkRigidBodyCinfo& info) const
{
    info.m_autoRemoveLevel = m_autoRemoveLevel;
    info.m_processContactCallbackDelay = m_processContactCallbackDelay;
    info.m_rigidBodyDeactivatorType.m_storage = static_cast<signed char>(getDeactivatorType());
    info.m_friction = m_material.m_friction;
    info.m_collisionResponse = m_material.m_responseType;
    info.m_restitution = m_material.m_restitution;
    info.m_linearDamping = getRigidMotion()->m_linearDamping;
    info.m_angularDamping = getRigidMotion()->m_angularDamping;
    info.m_linearVelocity = getRigidMotion()->m_linearVelocity;
    info.m_angularVelocity = getRigidMotion()->m_angularVelocity;
    info.m_mass = getRigidMotion()->getMass();
    getRigidMotion()->getInertiaLocal(info.m_inertiaTensor);
    info.m_motionType = getRigidMotion()->getType();
    info.m_solverDeactivation.m_storage = static_cast<signed char>(getRigidMotion()->m_motionState.m_deactivationClass);
    info.m_maxLinearVelocity = getRigidMotion()->m_motionState.m_maxLinearVelocity;
    info.m_maxAngularVelocity = getRigidMotion()->m_motionState.m_maxAngularVelocity;
    info.m_position = getRigidMotion()->m_motionState.getTransform().getTranslation();
    info.m_rotation = getRigidMotion()->m_motionState.getSweptTransform().m_rotation1;
    info.m_centerOfMass = getRigidMotion()->m_motionState.getSweptTransform().m_centerOfMassLocal;
    info.m_shape = m_collidable.getShape();
    info.m_collisionFilterInfo = m_collidable.m_broadPhaseHandle.m_collisionFilterInfo;
    info.m_allowedPenetrationDepth = m_collidable.m_allowedPenetrationDepth;
    info.m_qualityType.m_storage = static_cast<signed char>(m_collidable.m_broadPhaseHandle.m_objectQualityType);
}

// FUNCTION PC1.2.1 0x008ABCB0 XB1.2.1 0x827BC840 PC1.2 0x00704070 PC1.1 0x00753710 PC1.0 0x00753660 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9D10 XB1.2.1 0x827B65B8 PC1.2 0x00702120 PC1.1 0x007515C0 PC1.0 0x007515D0 XB1.0 ?.
void HK_CALL hkRigidBody::updateBroadphaseAndResetCollisionInformationOfWarpedBody(hkEntity* entity)
{
    hkWorld* world = entity->getWorld();
    if (!world)
    {
        return;
    }
    if (world->m_lockCount)
    {
        hkWorldOperation::UpdateMovedBodyInfo op;
        op.m_entity = entity;
        world->queueOperation(op);
        return;
    }
    world->m_lockCount = 1;
    hkEntity* entities[1];
    entities[0] = entity;
    if (entity->getCollidable()->getShape())
    {
        hkDiscreteSimulation::collideEntitiesBroadPhaseDiscrete(entities, 1, world);
    }
    world->m_simulation->resetCollisionInformationForEntities(entities, 1, world);
    if (!entity->isActive())
    {
        if (world->m_shouldActivateOnRigidBodyTransformChange && !entity->m_fixed)
        {
            entity->activate();
        }
        hkWorldCallbackUtil::fireInactiveEntityMoved(world, entity);
    }
    world->unlockAndAttemptToExecutePendingOperations();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9630 XB1.2.1 0x827B5BE8 PC1.2 0x00701A70 PC1.1 0x00750F10 PC1.0 0x00750EF0 XB1.0 ?.
hkRigidMotion* HK_CALL hkRigidBody::createDynamicRigidMotion(hkMotion::MotionType type, const hkVector4& position, const hkQuaternion& rotation, float mass, const hkMatrix3& inertia, const hkVector4& centerOfMass, float maxLinearVelocity, float maxAngularVelocity)
{
    hkRigidMotion* motion;
    switch (type)
    {
    case hkMotion::MOTION_SPHERE_INERTIA:
        motion = new hkSphereMotion(position, rotation);
        break;
    case hkMotion::MOTION_BOX_INERTIA:
        motion = new hkBoxMotion(position, rotation);
        break;
    case hkMotion::MOTION_STABILIZED_SPHERE_INERTIA:
        motion = new hkStabilizedSphereMotion(position, rotation);
        break;
    case hkMotion::MOTION_STABILIZED_BOX_INERTIA:
        motion = new hkStabilizedBoxMotion(position, rotation);
        break;
    case hkMotion::MOTION_DYNAMIC:
        {
            float ix = inertia(0, 0);
            float iy = inertia(1, 1);
            float iz = inertia(2, 2);
            float a = hkMath::fabs(iy - iz);
            float b = hkMath::fabs(ix - iz);
            float c = hkMath::fabs(ix - iy);
            if (a + b + c < (iz + iy + ix) * 0.1f)
                motion = new hkSphereMotion(position, rotation);
            else
                motion = new hkBoxMotion(position, rotation);
        }
        break;
    case hkMotion::MOTION_KEYFRAMED:
        motion = new hkKeyframedRigidMotion(position, rotation);
        break;
    default:
        motion = new hkFixedRigidMotion(position, rotation);
        break;
    }
    if (type != hkMotion::MOTION_KEYFRAMED)
    {
        motion->setInertiaLocal(inertia);
        motion->setCenterOfMassInLocal(centerOfMass);
        motion->setMass(mass);
    }
    motion->m_motionState.m_deactivationCounter = 20;
    motion->m_motionState.m_maxLinearVelocity = maxLinearVelocity;
    motion->m_motionState.m_maxAngularVelocity = maxAngularVelocity;
    return motion;
}

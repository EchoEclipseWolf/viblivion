// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSphereBoxAgent.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/spherebox/hkSphereBoxAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/Box/hkBoxShape.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008FA150 XB1.2.1 ? PC1.2 F0x0075A2B0 PC1.1 F0x007EDFD0 PC1.0 F0x007EDEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FA9D0 XB1.2.1 0x82817958 PC1.2 0x00752BA0 PC1.1 0x007EC870 PC1.0 0x007EC780 XB1.0 ?.
hkCollisionAgent* HK_CALL hkSphereBoxAgent::createSphereBoxAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSphereBoxAgent(mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FAA00 XB1.2.1 0x82817AB0 PC1.2 0x00752BD0 PC1.1 0x007EC8A0 PC1.0 0x007EC7B0 XB1.0 ?.
hkCollisionAgent* HK_CALL hkSphereBoxAgent::createBoxSphereAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgent<hkSphereBoxAgent>(mgr);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FB320 XB1.2.1 0x82818720 PC1.2 0x007534F0 PC1.1 0x007ED1C0 PC1.0 0x007ED0D0 XB1.0 ?.
void HK_CALL hkSphereBoxAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("SphereBox", HK_NULL);
    const hkVector4* spherePosition = &bodyA.getTransform().getTranslation();
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.getShape());
    const hkBoxShape* box = static_cast<const hkBoxShape*>(bodyB.getShape());
    hkVector4 local;
    local.setTransformedInversePos(bodyB.getTransform(), *spherePosition);
    hkVector4 magnitude; magnitude.setAbs4(local);
    hkVector4 clamped; clamped.setMin4(magnitude, box->getHalfExtents()); hkVector4Util::mulSigns4(clamped, local);
    hkVector4 closestWorld;
    closestWorld._setTransformedPos(bodyB.getTransform(), clamped);
    hkVector4 delta; delta.setSub4(closestWorld, *spherePosition);
    const float d2 = delta.lengthSquared3();
    const float radiusSum = box->getRadius() + sphere->getRadius();
    if (d2 < radiusSum * radiusSum)
    {
        collector.addCdBodyPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FB490 XB1.2.1 0x828188F8 PC1.2 0x00753660 PC1.1 0x007ED330 PC1.0 0x007ED240 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FB4B0 XB1.2.1 0x82818910 PC1.2 0x00753680 PC1.1 0x007ED350 PC1.0 0x007ED260 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FB530 XB1.2.1 0x828189A8 PC1.2 0x00753700 PC1.1 0x007ED3D0 PC1.0 0x007ED2E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FB5B0 XB1.2.1 0x82818A48 PC1.2 0x00753780 PC1.1 0x007ED450 PC1.0 0x007ED360 XB1.0 ?.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008FB4F0 XB1.2.1 0x82818958 PC1.2 0x007536C0 PC1.1 0x007ED390 PC1.0 0x007ED2A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008FB570 XB1.2.1 0x828189F8 PC1.2 0x00753740 PC1.1 0x007ED410 PC1.0 0x007ED320 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FB650 XB1.2.1 0x82818B08 PC1.2 0x00753820 PC1.1 0x007ED4F0 PC1.0 0x007ED400 XB1.0 ?.
void HK_CALL hkSphereBoxAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createBoxSphereAgent;
    af.m_getPenetrationsFunc = hkSymmetricAgent<hkSphereBoxAgent>::staticGetPenetrations;
    af.m_getClosestPointFunc = hkSymmetricAgent<hkSphereBoxAgent>::staticGetClosestPoints;
    af.m_linearCastFunc = hkSymmetricAgent<hkSphereBoxAgent>::staticLinearCast;
    af.m_isFlipped = true;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_BOX, HK_SHAPE_SPHERE);

    af.m_createFunc = createSphereBoxAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = false;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_SPHERE, HK_SHAPE_BOX);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBool hkSphereBoxAgent::getClosestPoint(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactPoint& contactOut)
{
    const hkVector4* spherePosition = &bodyA.getTransform().getTranslation();
    hkVector4 local;
    local.setTransformedInversePos(bodyB.getTransform(), *spherePosition);
    const hkBoxShape* box = static_cast<const hkBoxShape*>(bodyB.getShape());
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.getShape());
    hkVector4 localAbs; localAbs.setAbs4(local);
    hkVector4 delta; delta.setMin4(localAbs, box->getHalfExtents()); delta.sub4(localAbs);
    float distance;
    if (_mm_movemask_ps(delta.getQuad()) & 7)
    {
        const float radiusSum = box->getRadius() + sphere->getRadius();
        hkVector4 nv = delta;
        const hkReal length = nv.normalizeWithLength3();
        distance = length - radiusSum;
        if (distance > input.m_tolerance)
        {
            return false;
        }
        hkVector4Util::mulSigns4(nv, local);
        nv.setNeg4(nv);
        contactOut.getSeparatingNormal()._setRotatedDir(bodyB.getTransform().getRotation(), nv);
    }
    else
    {
        const hkTransform& tb = bodyB.getTransform();
        const float dx = localAbs(0) - box->m_halfExtents(0);
        const float dy = localAbs(1) - box->m_halfExtents(1);
        const float dz = localAbs(2) - box->m_halfExtents(2);
        int axis;
        float depth;
        if (dx > dy)
        {
            if (dx > dz)
            {
                { const hkReal w = contactOut.m_separatingNormal(3); contactOut.setSeparatingNormal(tb.getRotation().getColumn(0)); contactOut.m_separatingNormal(3) = w; }
                axis = 0;
                depth = dx;
            }
            else
            {
                { const hkReal w = contactOut.m_separatingNormal(3); contactOut.setSeparatingNormal(tb.getRotation().getColumn(2)); contactOut.m_separatingNormal(3) = w; }
                axis = 2;
                depth = dz;
            }
        }
        else
        {
            if (dy > dz)
            {
                { const hkReal w = contactOut.m_separatingNormal(3); contactOut.setSeparatingNormal(tb.getRotation().getColumn(1)); contactOut.m_separatingNormal(3) = w; }
                axis = 1;
                depth = dy;
            }
            else
            {
                { const hkReal w = contactOut.m_separatingNormal(3); contactOut.setSeparatingNormal(tb.getRotation().getColumn(2)); contactOut.m_separatingNormal(3) = w; }
                axis = 2;
                depth = dz;
            }
        }
        if (local(axis) < 0.0f)
        {
            contactOut.getSeparatingNormal().setNeg4(contactOut.getSeparatingNormal());
        }
        distance = depth - box->getRadius() - sphere->getRadius();
    }
    const float t = -distance - sphere->getRadius();
    contactOut.getPosition().setAddMul4(*spherePosition, contactOut.getSeparatingNormal(), t);
    contactOut.m_separatingNormal(3) = distance;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FAD60 XB1.2.1 0x82817F50 PC1.2 0x00752F30 PC1.1 0x007ECC00 PC1.0 0x007ECB10 XB1.0 ?.
void hkSphereBoxAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereBox", HK_NULL);
    hkCdPoint event(bodyA, bodyB);
    if (hkSphereBoxAgent::getClosestPoint(bodyA, bodyB, input, event.m_contact))
    {
        collector.addCdPoint(event);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FB040 XB1.2.1 0x82818338 PC1.2 0x00753210 PC1.1 0x007ECEE0 PC1.0 0x007ECDF0 XB1.0 ?.
void HK_CALL hkSphereBoxAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereBox", HK_NULL);
    hkCdPoint event(bodyA, bodyB);
    if (hkSphereBoxAgent::getClosestPoint(bodyA, bodyB, input, event.m_contact))
    {
        collector.addCdPoint(event);
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008FAA30 XB1.2.1 0x82817B20 PC1.2 0x00752C00 PC1.1 0x007EC8D0 PC1.0 0x007EC7E0 XB1.0 ?.
void hkSphereBoxAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
    HK_TIMER_BEGIN("SphereBox", HK_NULL);
    hkProcessCdPoint* point = result.m_firstFreeContactPoint;
    if (hkSphereBoxAgent::getClosestPoint(bodyA, bodyB, input, point->m_contact))
    {
        if (m_contactPointId == HK_INVALID_CONTACT_POINT)
        {
            m_contactPointId = m_contactMgr->addContactPoint(bodyA, bodyB, input, point->m_contact);
        }
        if (m_contactPointId != HK_INVALID_CONTACT_POINT)
        {
            point->m_contactPointId = m_contactPointId;
            result.m_firstFreeContactPoint++;
        }
    }
    else if (m_contactPointId != HK_INVALID_CONTACT_POINT)
    {
        m_contactMgr->removeContactPoint(m_contactPointId);
        m_contactPointId = HK_INVALID_CONTACT_POINT;
    }
    HK_TIMER_END();
}


// Name src: EXE.
// FUNCTION PC1.2.1 F0x008FA9A0 XB1.2.1 ? PC1.2 F0x00752B70 PC1.1 F0x007EC840 PC1.0 F0x007EC750 XB1.0 ?.
void hkSphereBoxAgent::cleanup()
{
    if (m_contactPointId != HK_INVALID_CONTACT_POINT)
        m_contactMgr->removeContactPoint(m_contactPointId);
    delete this;
}

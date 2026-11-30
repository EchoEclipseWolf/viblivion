// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkutilities/charactercontrol/characterproxy/hkcharacterproxy.h).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkconstraintsolver/simplex/hkSimplexSolver.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxyCinfo.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxyListener.h>
#include <hkutilities/charactercontrol/hkCharacterControl.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AC0A0 XB1.2.1 0x828102A8 PC1.2 0x00704460 PC1.1 F0x00429C30 PC1.0 F0x00429D10 XB1.0 ?.
const hkVector4& hkCharacterProxy::getLinearVelocity() const
{
    return m_velocity;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AC0B0 XB1.2.1 0x827B93A0 PC1.2 0x00704470 PC1.1 0x00753B00 PC1.0 0x00753AC0 XB1.0 ?.
void hkCharacterProxy::setLinearVelocity(const hkVector4& velocity)
{
    m_velocity.getQuad() = velocity.getQuad();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkCharacterProxy::extractSurfaceVelocity(const hkRootCdPoint& hit, hkVector4& velocityOut) const
{
    velocityOut.setZero4();
    hkRigidBody* body = hkGetRigidBody(hit.m_rootCollidableB);
    if (body)
    {
        body->getPointVelocity(hit.m_contact.getPosition(), velocityOut);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ABF70 XB1.2.1 0x827B9280 PC1.2 0x00704330 PC1.1 0x007539D0 PC1.0 0x00753990 XB1.0 ?.
float hkCharacterProxy::surfaceDistance(const hkRootCdPoint& p1, const hkRootCdPoint& p2) const
{
    float angleSquared = 1.0f - p1.m_contact.getNormal().dot3(p2.m_contact.getNormal());
    angleSquared *= m_characterRadius * m_characterRadius;
    float planeDistanceSqrd = p1.m_contact.getDistance() - p2.m_contact.getDistance();
    planeDistanceSqrd *= planeDistanceSqrd;

    hkVector4 p1Vel;
    hkVector4 p2Vel;
    extractSurfaceVelocity(p1, p1Vel);
    extractSurfaceVelocity(p2, p2Vel);

    p1Vel.sub4(p2Vel);
    float velocityDiffSqrd = p1Vel.lengthSquared3();

    return velocityDiffSqrd * 0.1f + angleSquared * 10.0f + planeDistanceSqrd;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AC640 XB1.2.1 0x827B9900 PC1.2 0x00704A00 PC1.1 0x00754080 PC1.0 0x00754020 XB1.0 ?.
int hkCharacterProxy::findSurface(const hkRootCdPoint& info) const
{
    int bestIndex = -1;
    float minDistance = 0.1f;
    const int manifoldSize = m_manifold.getSize();
    int i = 0;

    if (manifoldSize > 0)
    {
        const hkRootCdPoint* current = m_manifold.m_data;
        do
        {
            const float distance = surfaceDistance(info, *current);
            if (distance < minDistance)
            {
                minDistance = distance;
                bestIndex = i;
            }
            ++i;
            ++current;
        } while (i < manifoldSize);
    }
    return bestIndex;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ACAC0 XB1.2.1 0x827B9E00 PC1.2 0x00704E80 PC1.1 0x00754500 PC1.0 0x007544A0 XB1.0 ?.
void hkCharacterProxy::removeCharacterProxyListener(
    hkCharacterProxyListener* listener)
{
    int i = m_listeners.indexOf(listener);
    m_listeners.removeAt(i);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ACD60 XB1.2.1 0x827BA220 PC1.2 0x00705120 PC1.1 0x007547A0 PC1.0 0x00754740 XB1.0 ?.
void hkCharacterProxy::addCharacterProxyListener(
    hkCharacterProxyListener* listener)
{
    m_listeners.pushBack(listener);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ABDB0 XB1.2.1 ? PC1.2 0x00704170 PC1.1 0x00753810 PC1.0 0x007537D0 XB1.0 ?.
const hkArray<hkRootCdPoint>& hkCharacterProxy::getManifold() const
{
	return m_manifold;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AC070 XB1.2.1 0x827B9368 PC1.2 0x00704430 PC1.1 0x00753AD0 PC1.0 0x00753A90 XB1.0 ?.
const hkVector4& hkCharacterProxy::getPosition() const
{
	return m_shapePhantom->getCollidable()->getTransform().getTranslation();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AC080 XB1.2.1 ? PC1.2 0x00704440 PC1.1 0x00753AE0 PC1.0 0x00753AA0 XB1.0 ?.
void hkCharacterProxy::setPosition(const hkVector4& position)
{
	if (m_shapePhantom)
	{
		m_shapePhantom->setPosition(position, m_keepDistance + m_keepContactTolerance);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AC0C0 XB1.2.1 0x82286980 PC1.2 0x00704480 PC1.1 0x0061B940 PC1.0 0x0061BBC0 XB1.0 ?.
hkShapePhantom* hkCharacterProxy::getShapePhantom()
{
	return m_shapePhantom;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ABD40 XB1.2.1 ? PC1.2 0x00704100 PC1.1 0x007537A0 PC1.0 0x00753760 XB1.0 ?.
void hkCharacterProxy::convertFractionToDistance(
    const hkRootCdPoint* cHit,
    int numHits,
    const hkVector4& displacement) const
{
    hkRootCdPoint* hit = const_cast<hkRootCdPoint*>(cHit);
    for (int i = numHits - 1; i >= 0; i--)
    {
        hkReal fraction = hit->m_contact.getDistance();
        const __m128 normal = hit->m_contact.getNormal().getQuad();
        hit->m_contact.getPosition()(3) = fraction;
        hkVector4 normalVector;
        normalVector.getQuad() = normal;
        hkReal projLength = displacement.dot3(normalVector);
        hit->m_contact.setDistance(fraction * -projLength);
        hit++;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ACE80 XB1.2.1 ? PC1.2 0x00705240 PC1.1 0x007548C0 PC1.0 0x00754860 XB1.0 ?.
void hkCharacterProxy::phantomRemovedCallback(hkPhantom* phantom)
{
    phantom->removePhantomListener(this);

    const int size = m_manifold.getSize();
    for (int p1 = size - 1; p1 >= 0; --p1)
    {
        hkPhantom* manifoldPhantom =
            hkGetPhantom(m_manifold[p1].m_rootCollidableB);
        if (manifoldPhantom == phantom)
        {
            m_manifold.removeAt(p1);
        }
    }

    hkPhantom* oldPhantom = phantom;
    m_phantoms.removeAt(m_phantoms.indexOf(oldPhantom));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ACF60 XB1.2.1 0x827BA520 PC1.2 0x00705320 PC1.1 0x007549A0 PC1.0 0x00754940 XB1.0 ?.
void hkCharacterProxy::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->addArray("Manifold", collector->MEMORY_RUNTIME, m_manifold);
    collector->addArray("OverlapsPntr", collector->MEMORY_RUNTIME, m_bodies);
    collector->addArray("Manifold", collector->MEMORY_RUNTIME, m_phantoms);
    collector->addArray("ListnrPntr", collector->MEMORY_RUNTIME, m_listeners);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ACDA0 XB1.2.1 ? PC1.2 0x00705160 PC1.1 0x007547E0 PC1.0 0x00754780 XB1.0 ?.
void hkCharacterProxy::entityRemovedCallback(hkEntity* entity)
{
	entity->removeEntityListener(this);

	const int size = m_manifold.getSize();
	for (int p1 = size - 1; p1 >= 0; p1--)
	{
		hkEntity* body = hkGetRigidBody(m_manifold[p1].m_rootCollidableB);
		if (body == entity)
		{
			m_manifold.removeAt(p1);
		}
	}

	hkRigidBody* oldBody = static_cast<hkRigidBody*>(entity);
	m_bodies.removeAt(m_bodies.indexOf(oldBody));
}

/* the shape phantom carries a back pointer to its proxy under this key */
#define HK_PROPERTY_CHARACTER_PROXY 0x1300

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ACBC0 XB1.2.1 0x827BA030 PC1.2 0x00704F80 PC1.1 0x00754600 PC1.0 0x007545A0 XB1.0 ?.
hkCharacterProxy::~hkCharacterProxy()
{
	for (int i = 0; i < m_bodies.getSize(); i++)
	{
		m_bodies[i]->removeEntityListener(this);
	}
	m_bodies.clear();

	for (int j = 0; j < m_phantoms.getSize(); j++)
	{
		m_phantoms[j]->removePhantomListener(this);
	}
	m_phantoms.clear();

	m_shapePhantom->removeProperty(HK_PROPERTY_CHARACTER_PROXY);
	m_shapePhantom->removeReference();
}

/* compiler-generated: deleting destructor and the two this-adjusting thunks (hkEntityListener at +8,
   hkPhantomListener at +0xC) */
// FUNCTION PC1.2.1 0x008AD040 XB1.2.1 0x827BA630 PC1.2 0x00705400 PC1.1 0x00754A80 PC1.0 0x00754A20 XB1.0 ?.
// FUNCTION PC1.2.1 0x008ACBA0 XB1.2.1 0x827BA020 PC1.2 0x00704F60 PC1.1 0x007545E0 PC1.0 0x00754580 XB1.0 ?.
// FUNCTION PC1.2.1 0x008ACBB0 XB1.2.1 0x827BA028 PC1.2 0x00704F70 PC1.1 0x007545F0 PC1.0 0x00754590 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AC0F0 XB1.2.1 0x827B93B8 PC1.2 0x007044B0 PC1.1 0x00753B30 PC1.0 0x00753AD0 XB1.0 ?.
void hkCharacterProxy::getCinfo(hkCharacterProxyCinfo& info) const
{
	info.m_position.getQuad() = getPosition().getQuad();
	info.m_velocity.getQuad() = m_velocity.getQuad();
	info.m_shapePhantom = m_shapePhantom;
	info.m_dynamicFriction = m_dynamicFriction;
	info.m_staticFriction = m_staticFriction;
	info.m_keepContactTolerance = m_keepContactTolerance;
	info.m_up.getQuad() = m_up.getQuad();
	info.m_extraUpStaticFriction = m_extraUpStaticFriction;
	info.m_extraDownStaticFriction = m_extraDownStaticFriction;
	info.m_keepDistance = m_keepDistance;
	info.m_characterRadius = m_characterRadius;
	info.m_userPlanes = m_userPlanes;
	info.m_maxCharacterSpeedForSolver = m_maxCharacterSpeedForSolver;
	info.m_characterStrength = m_characterStrength;
	info.m_characterMass = m_characterMass;
	info.m_maxSlope = hkMath::acos(m_maxSlopeCosine);
	info.m_penetrationRecoverySpeed = m_penetrationRecoverySpeed;
}

// Name src: OR PDB. Takes the new phantom,.
// FUNCTION PC1.2.1 0x008AC1E0 XB1.2.1 0x827B9498 PC1.2 0x007045A0 PC1.1 0x00753C20 PC1.0 0x00753BC0 XB1.0 ?.
// Takes the new phantom, copies the parameters, drops all tracked bodies/phantoms and tags the phantom with the
// character-proxy property (0x1300).
void hkCharacterProxy::updateFromCinfo(const hkCharacterProxyCinfo& cpci)
{
	cpci.m_shapePhantom->addReference();
	if (m_shapePhantom)
	{
		m_shapePhantom->removeReference();
	}
	m_velocity = cpci.m_velocity;
	m_dynamicFriction = cpci.m_dynamicFriction;
	m_staticFriction = cpci.m_staticFriction;
	m_keepContactTolerance = cpci.m_keepContactTolerance;
	m_extraUpStaticFriction = cpci.m_extraUpStaticFriction;
	m_extraDownStaticFriction = cpci.m_extraDownStaticFriction;
	m_keepDistance = cpci.m_keepDistance;
	m_shapePhantom = cpci.m_shapePhantom;
	m_characterRadius = cpci.m_characterRadius;
	m_userPlanes = cpci.m_userPlanes;
	m_maxCharacterSpeedForSolver = cpci.m_maxCharacterSpeedForSolver;
	m_characterStrength = cpci.m_characterStrength;
	m_characterMass = cpci.m_characterMass;
	m_maxSlopeCosine = hkMath::cos(cpci.m_maxSlope);
	m_penetrationRecoverySpeed = cpci.m_penetrationRecoverySpeed;
	m_up = cpci.m_up;
	m_up.normalize3();

	if (m_shapePhantom->getWorld() && m_shapePhantom)
	{
		m_shapePhantom->setPosition(cpci.m_position, m_keepDistance + m_keepContactTolerance);
	}

	m_oldDisplacement.setZero4();
	for (int i = 0; i < m_bodies.getSize(); i++)
	{
		m_bodies[i]->removeEntityListener(this);
	}
	m_bodies.clear();
	for (int j = 0; j < m_phantoms.getSize(); j++)
	{
		m_phantoms[j]->removePhantomListener(this);
	}
	m_phantoms.clear();
	m_manifold.clear();

	if (!m_shapePhantom->hasProperty(HK_PROPERTY_CHARACTER_PROXY))
	{
		m_shapePhantom->addProperty(HK_PROPERTY_CHARACTER_PROXY, this);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ACB10 XB1.2.1 0x827B9F70 PC1.2 0x00704ED0 PC1.1 0x00754550 PC1.0 0x007544F0 XB1.0 ?.
hkCharacterProxy::hkCharacterProxy(const hkCharacterProxyCinfo& info)
	: m_shapePhantom(HK_NULL)
{
	updateFromCinfo(info);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AC530 XB1.2.1 0x827B9818 PC1.2 0x007048F0 PC1.1 0x00753F70 PC1.0 0x00753F10 XB1.0 ?.
float hkCharacterProxy::moveToLinearCastHitPosition(
    const hkSimplexSolverOutput& output,
    const hkAllCdPointCollector& castCollector,
    const hkLinearCastInput& castInput,
    hkVector4& position)
{
    const hkVector4& displacement = output.m_position;
    const float displacementLength = displacement.length3();
    const hkContactPoint& firstContact = castCollector.getHits()[0].m_contact;

    const float angleBetweenMovementAndSurface =
        (float)displacement.dot3(firstContact.getNormal()) /
        displacementLength;
    const float keepDistanceAlongMovement =
        m_keepDistance / -angleBetweenMovementAndSurface;
    float fraction = firstContact.getPosition()(3) -
        (keepDistanceAlongMovement / displacementLength);
    fraction = hkMath::max2(0.0f, hkMath::min2(fraction, 1.0f));

    position.setInterpolate4(position, castInput.m_to, fraction);

    const float timeTravelled = output.m_deltaTime * fraction;
    return timeTravelled;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AE890 XB1.2.1 0x827BC418 PC1.2 0x00706C50 PC1.1 0x007562D0 PC1.0 0x00756270 XB1.0 ?.
void hkCharacterProxy::checkSupport(
    const hkVector4& direction,
    hkSurfaceInfo& ground)
{
    hkAllCdPointCollector startPointCollector;
    checkSupportWithCollector(direction, ground, startPointCollector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AD070 XB1.2.1 0x827BA698 PC1.2 0x00705430 PC1.1 0x00754AB0 PC1.0 0x00754A50 XB1.0 ?.
void hkCharacterProxy::refreshManifold(hkAllCdPointCollector& startPointCollector)
{
    startPointCollector.reset();
    hkProcessCollisionInput* collisionInput = m_shapePhantom->getWorld()->m_collisionInput;
    float oldTolerance = collisionInput->m_tolerance;
    float extraTolerance = m_keepContactTolerance + m_keepDistance;
    collisionInput->m_tolerance = extraTolerance + collisionInput->m_tolerance;
    m_shapePhantom->getClosestPoints(startPointCollector);
    collisionInput->m_tolerance = oldTolerance;
    hkAllCdPointCollector castCollector;
    updateManifold(startPointCollector, castCollector);
}

// The interaction event/result are plain stack records in the game (no constructor call; applySurfaceInteractions
// fills what it needs).
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkCharacterObjectInteractionEvent::hkCharacterObjectInteractionEvent() {}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkCharacterObjectInteractionResult::hkCharacterObjectInteractionResult() {}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AC6A0 XB1.2.1 0x827B9980 PC1.2 0x00704A60 PC1.1 0x007540E0 PC1.0 0x00754080 XB1.0 ?.
// Its callee findSurface/callers are in this file.
void hkCharacterProxy::applySurfaceInteractions(const hkStepInfo& stepInfo, const hkVector4& worldGravity)
{
	hkCharacterObjectInteractionEvent input;
	input.m_timestep = stepInfo.m_deltaTime;

	for (int s=0; s < m_manifold.getSize(); s++)
	{
		hkWorldObject* object = hkGetWorldObject(m_manifold[s].m_rootCollidableB);

		if (object->hasProperty(HK_PROPERTY_CHARACTER_PROXY))
		{
			hkPropertyValue val = object->getProperty(HK_PROPERTY_CHARACTER_PROXY);

			hkCharacterProxy* otherChar = reinterpret_cast<hkCharacterProxy*>( val.getPtr()) ;

			{
				for ( int i = m_listeners.getSize()-1; i >= 0; i-- )
				{
					if (m_listeners[i] != HK_NULL)
					{
						m_listeners[i]->characterInteractionCallback( this, otherChar, m_manifold[s].m_contact );
					}
				}
			}
		}

		hkRigidBody* body = hkGetRigidBody(m_manifold[s].m_rootCollidableB);

		if ( ( body != HK_NULL ) && ( !body->isFixedOrKeyframed() ) )
		{
			const hkReal recoveryTau = 0.4f;
			const hkReal dampFactor = 0.9f;
			input.m_position = m_manifold[s].m_contact.getPosition();
			input.m_position(3) = m_manifold[s].m_contact.getDistance();
			input.m_normal  = m_manifold[s].m_contact.getNormal();
			input.m_body = body;

			hkReal deltaVelocity;
			{
				hkVector4 pointVel; body->getPointVelocity( input.m_position, pointVel );
				pointVel.sub4( m_velocity );

				input.m_projectedVelocity = pointVel.dot3( input.m_normal );

				deltaVelocity = - input.m_projectedVelocity * dampFactor;

				if ( input.m_position(3) < 0)
				{
					deltaVelocity += input.m_position(3) * stepInfo.m_invDeltaTime * recoveryTau;
				}
			}

			hkCharacterObjectInteractionResult output;
			output.m_impulsePosition = input.m_position;
			output.m_objectImpulse.setZero4();

			if (deltaVelocity < 0.0f)
			{
				{
					hkMatrix3 inertiaInv;
					body->getInertiaInvWorld(inertiaInv);

					hkVector4 r; r.setSub4( input.m_position, body->getCenterOfMassInWorld() );
					hkVector4 jacAng; jacAng.setCross( r, input.m_normal );
					hkVector4 rc; rc.setMul3( inertiaInv, jacAng );

					input.m_objectMassInv = rc.dot3( jacAng );
					input.m_objectMassInv += body->getMassInv();
					input.m_objectImpulse = deltaVelocity / input.m_objectMassInv;
				}

				hkReal maxPushImpulse = - m_characterStrength * stepInfo.m_deltaTime;
				if (input.m_objectImpulse < maxPushImpulse)
				{
					input.m_objectImpulse = maxPushImpulse;
				}

				output.m_objectImpulse.setMul4( input.m_objectImpulse, input.m_normal );
			}
			else
			{
				input.m_objectImpulse = 0.0f;
				input.m_objectMassInv = body->getMassInv();
			}

			{
				hkReal deltaTime = stepInfo.m_deltaTime;
				hkVector4 charVelDown; charVelDown.setMul4(deltaTime, worldGravity);

				hkReal relVel = charVelDown.dot3(input.m_normal);

				if (input.m_projectedVelocity < 0 )
				{
					relVel -= input.m_projectedVelocity;
				}

				if (relVel < -HK_REAL_EPSILON)
				{
					output.m_objectImpulse.addMul4(relVel * m_characterMass, input.m_normal);
				}
			}

			{
				for ( int i = m_listeners.getSize()-1; i >= 0; i-- )
				{
					if (m_listeners[i] != HK_NULL)
					{
						m_listeners[i]->objectInteractionCallback( this, input, output );
					}
				}
			}

			{
				body->applyPointImpulse( output.m_objectImpulse, output.m_impulsePosition );
			}
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkCharacterProxy::fireContactAdded(const hkRootCdPoint& point) const
{
    for (int i = m_listeners.getSize() - 1; i >= 0; i--)
    {
        m_listeners[i]->contactPointAddedCallback(point);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkCharacterProxy::fireContactRemoved(const hkRootCdPoint& point) const
{
    for (int i = m_listeners.getSize() - 1; i >= 0; i--)
    {
        m_listeners[i]->contactPointRemovedCallback(point);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkCharacterProxy::fireConstraintsProcessed(const hkArray<hkRootCdPoint>& manifold, hkSimplexSolverInput& input) const
{
    for (int i = m_listeners.getSize() - 1; i >= 0; i--)
    {
        m_listeners[i]->processConstraintsCallback(manifold, input);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AD150 XB1.2.1 0x827BA760 PC1.2 0x00705510 PC1.1 0x00754B90 PC1.0 0x00754B30 XB1.0 ?.
// Virtual; the vtable slot 2 of hkCharacterProxy, called from integrate.
// hkpCharacterProxy::updateManifold: drop the old body/phantom listener registrations, merge the start-point hits into the manifold by surfaceDistance,
// add the closest new hits and the cast hit, remove near-duplicates, then register as listener on every body/phantom that is in the manifold.
void hkCharacterProxy::updateManifold(const hkAllCdPointCollector& startPointCollector, const hkAllCdPointCollector& castCollector)
{
    {
        for (int i = 0; i < m_bodies.getSize(); i++)
        {
            m_bodies[i]->removeEntityListener(this);
        }
        m_bodies.clear();

        for (int j = 0; j < m_phantoms.getSize(); j++)
        {
            m_phantoms[j]->removePhantomListener(this);
        }
        m_phantoms.clear();
    }

    hkReal minimumPenetration = HK_REAL_MAX;

    hkLocalArray<hkRootCdPoint> startPointHits(startPointCollector.getHits().getSize());
    startPointHits.m_size = startPointCollector.getHits().getSize();

    for (int i = 0; i < startPointHits.getSize(); i++)
    {
        startPointHits[i] = startPointCollector.getHits()[i];

        if (startPointHits[i].m_contact.getDistance() < minimumPenetration)
        {
            minimumPenetration = startPointHits[i].m_contact.getDistance();
        }
    }

    {
        for (int s = m_manifold.getSize() - 1; s >= 0; s--)
        {
            int bestIndex = -1;
            hkReal minDistance = 1.1f;
            hkRootCdPoint& current = m_manifold[s];

            for (int h = 0; h < startPointHits.getSize(); h++)
            {
                hkRootCdPoint& surface = startPointHits[h];

                hkReal distance = surfaceDistance(surface, current);
                if (distance < minDistance)
                {
                    minDistance = distance;
                    bestIndex = h;
                }
            }

            if (bestIndex >= 0)
            {
                hkRootCdPoint& surface = startPointHits[bestIndex];
                if (surface.m_rootCollidableB != current.m_rootCollidableB)
                {
                    fireContactRemoved(current);
                    fireContactAdded(surface);
                }

                current = surface;
                startPointHits.removeAt(bestIndex);
            }
            else
            {
                fireContactRemoved(m_manifold[s]);
                m_manifold.removeAt(s);
            }
        }
    }

    {
        for (int h = 0; h < startPointHits.getSize(); h++)
        {
            hkRootCdPoint& surface = startPointHits[h];
            if ((surface.m_contact.getDistance()) == minimumPenetration)
            {
                int index = findSurface(surface);
                if (index < 0)
                {
                    fireContactAdded(startPointHits[h]);
                    m_manifold.pushBack(startPointHits[h]);
                }
            }
        }
    }

    if (castCollector.getHits().getSize() > 0)
    {
        const hkRootCdPoint& surface = castCollector.getHits()[0];
        int index = findSurface(surface);
        if (index == -1)
        {
            fireContactAdded(surface);
            m_manifold.pushBack(surface);
        }
    }

    {
        for (int p1 = m_manifold.getSize() - 1; p1 > 0; p1--)
        {
            hkBool remove = false;
            for (int p2 = p1 - 1; p2 >= 0; p2--)
            {
                const hkReal minDistance = 0.1f;
                hkReal distance = surfaceDistance(m_manifold[p1], m_manifold[p2]);
                if (distance < minDistance)
                {
                    remove = true;
                    break;
                }
            }
            if (remove)
            {
                fireContactRemoved(m_manifold[p1]);
                m_manifold.removeAt(p1);
            }
        }
    }

    {
        for (int i = 0; i < m_manifold.getSize(); i++)
        {
            hkRigidBody* body = hkGetRigidBody(m_manifold[i].m_rootCollidableB);
            if (body && (m_bodies.indexOf(body) == -1))
            {
                body->addEntityListener(this);
                m_bodies.pushBack(body);
            }

            hkPhantom* phantom = hkGetPhantom(m_manifold[i].m_rootCollidableB);
            if (phantom && (m_phantoms.indexOf(phantom) == -1))
            {
                phantom->addPhantomListener(this);
                m_phantoms.pushBack(phantom);
            }
        }
    }
}

extern "C" void HK_CALL hkSimplexSolverSolve(const hkSimplexSolverInput& input, hkSimplexSolverOutput& output);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ABDC0 XB1.2.1 ? PC1.2 0x00704180 PC1.1 0x00753820 PC1.0 0x007537E0 XB1.0 ?.
void hkCharacterProxy::extractSurfaceConstraintInfo(const hkRootCdPoint& hit, hkSurfaceConstraintInfo& surface, hkReal timeTravelled) const
{
    surface.m_plane = hit.m_contact.getSeparatingNormal();
    surface.m_plane(3) -= m_keepDistance;
    surface.m_staticFriction = m_staticFriction;
    surface.m_dynamicFriction = m_dynamicFriction;
    surface.m_extraUpStaticFriction = m_extraUpStaticFriction;
    surface.m_extraDownStaticFriction = m_extraDownStaticFriction;
    surface.m_velocity.setZero4();
    surface.m_priority = 0;

    hkRigidBody* body = hkGetRigidBody(hit.m_rootCollidableB);
    if (body)
    {
        if (body->m_isFixedOrKeyframed)
        {
            body->getPointVelocity(hit.m_contact.getPosition(), surface.m_velocity);
        }
        else
        {
            const hkMotionState& ms = *body->getRigidMotion()->getMotionState();
            hkVector4 linVel;
            hkVector4 angVel;
            hkSweptTransformUtil::getVelocity(ms, linVel, angVel);
            hkVector4 relPos;
            relPos.setSub4(hit.m_contact.getPosition(), body->getCenterOfMassInWorld());
            surface.m_velocity.setCross(angVel, relPos);
            surface.m_velocity.add4(linVel);
        }
        surface.m_plane(3) -= hkReal(surface.m_velocity.dot3(surface.m_plane)) * timeTravelled;

        if (body->getMotion()->getType() == hkMotion::MOTION_FIXED)
        {
            surface.m_priority = 2;
        }
        if (body->getMotion()->getType() == hkMotion::MOTION_KEYFRAMED)
        {
            surface.m_priority = 1;
        }
    }

    if (surface.m_plane(3) < -HK_REAL_EPSILON)
    {
        surface.m_velocity.addMul4(-surface.m_plane(3) * m_penetrationRecoverySpeed, hit.m_contact.getNormal());
        surface.m_plane(3) = 0.0f;
    }
}

// Name src: Havok 4. A surface.
// FUNCTION PC1.2.1 0x008AC3C0 XB1.2.1 0x827B96D8 PC1.2 0x00704780 PC1.1 0x00753E00 PC1.0 0x00753DA0 XB1.0 ?.
// A surface
// steeper than the max slope gets an extra vertical plane appended (its normal with the up component removed).
static bool addMaxSlopePlane(hkReal maxSlopeCos, const hkVector4& up, int index, hkArray<hkSurfaceConstraintInfo>& constraints)
{
    const hkReal surfaceVerticalComponent = constraints[index].m_plane.dot3(up);
    if (surfaceVerticalComponent > 0.01f && surfaceVerticalComponent < maxSlopeCos)
    {
        hkSurfaceConstraintInfo& newConstraint = constraints.expandOne();
        newConstraint = constraints[index];
        newConstraint.m_plane.addMul4(-surfaceVerticalComponent, up);
        newConstraint.m_plane.normalize3();
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AE100 XB1.2.1 0x827BBB30 PC1.2 0x007064C0 PC1.1 0x00755B40 PC1.0 0x00755AE0 XB1.0 ?.
// Solves the simplex for a unit move along direction against the
// refreshed manifold (velocities removed); an unchanged result means unsupported, a blocked one supported, otherwise sliding when
// steeper than the max slope. The touched planes facing the direction give the ground normal and the mean surface velocity.
void hkCharacterProxy::checkSupportWithCollector(const hkVector4& direction, hkSurfaceInfo& ground, hkAllCdPointCollector& startPointCollector)
{
    HK_TIMER_BEGIN("checkSupport", HK_NULL);
    refreshManifold(startPointCollector);

    hkLocalArray<hkSurfaceConstraintInfo> constraints(m_userPlanes + m_manifold.getSize() + 10);
    constraints.m_size = m_manifold.getSize();
    for (int i = 0; i < m_manifold.getSize(); i++)
    {
        extractSurfaceConstraintInfo(m_manifold[i], constraints[i], 0.0f);
        addMaxSlopePlane(m_maxSlopeCosine, m_up, i, constraints);
    }
    if (constraints.getCapacity() - constraints.getSize() < m_userPlanes)
    {
        constraints.reserve(constraints.getSize() + m_userPlanes);
    }

    hkLocalArray<hkSurfaceConstraintInteraction> interactions(constraints.getSize() + m_userPlanes);
    hkLocalArray<hkVector4> storedVelocities(constraints.getSize() + m_userPlanes);

    hkVector4 zero; zero.setZero4();
    hkSimplexSolverInput input;
    hkSimplexSolverOutput output;
    {
        input.m_position = zero;
        input.m_numConstraints = constraints.getSize();
        input.m_constraints = constraints.begin();
        input.m_velocity = direction;
        input.m_upVector = m_up;
        input.m_deltaTime = 1.0f / 60.0f;
        input.m_minDeltaTime = 1.0f / 60.0f;
        input.m_maxSurfaceVelocity.setAll(m_maxCharacterSpeedForSolver);
        output.m_planeInteractions = interactions.begin();

        fireConstraintsProcessed(m_manifold, input);

        storedVelocities.setSize(input.m_numConstraints);
        interactions.setSize(input.m_numConstraints);
        constraints.setSize(input.m_numConstraints);

        for (int i = 0; i < input.m_numConstraints; i++)
        {
            storedVelocities[i] = constraints[i].m_velocity;
            constraints[i].m_velocity = zero;
        }
        hkSimplexSolverSolve(input, output);
    }

    ground.m_surfaceVelocity = zero;
    ground.m_surfaceNormal = zero;
    if (!output.m_velocity.equals3(direction, 0.001f))
    {
        if (output.m_velocity.lengthSquared3() < 0.001f)
        {
            ground.m_supportedState = hkSurfaceInfo::SUPPORTED;
        }
        else
        {
            output.m_velocity.normalize3();
            const hkReal angleSin = output.m_velocity.dot3(direction);
            const hkReal cosSqr = 1.0f - angleSin * angleSin;
            if (cosSqr < m_maxSlopeCosine * m_maxSlopeCosine)
            {
                ground.m_supportedState = hkSurfaceInfo::SLIDING;
            }
            else
            {
                ground.m_supportedState = hkSurfaceInfo::SUPPORTED;
            }
        }

        int numTouching = 0;
        for (int i = 0; i < input.m_numConstraints; i++)
        {
            if (interactions[i].m_touched && hkReal(constraints[i].m_plane.dot3(direction)) < -0.08f)
            {
                ground.m_surfaceNormal.add4(constraints[i].m_plane);
                ground.m_surfaceVelocity.add4(storedVelocities[i]);
                numTouching++;
            }
        }
        if (numTouching > 0)
        {
            ground.m_surfaceNormal.normalize3();
            ground.m_surfaceVelocity.mul4(1.0f / numTouching);
            goto done;
        }
    }
    ground.m_supportedState = hkSurfaceInfo::UNSUPPORTED;
done:
    HK_TIMER_END();
}

// GLOBAL PC1.2.1 0x00B2EFB8 XB1.2.1 ? PC1.2 0x00B24DD0 PC1.1 0x00AE68D0 PC1.0 0x00AD12C0 XB1.0 ? hkCharacterProxy_maxCastIterations. Name src: Havok 3.1
int hkCharacterProxy_maxCastIterations = 10;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AD7D0 XB1.2.1 0x827BAF00 PC1.2 0x00705B90 PC1.1 0x00755210 PC1.0 0x007551B0 XB1.0 ?.
// Repeats cast / manifold update / simplex solve / surface
// interaction until the step time is used up: a solver move that differs from the cast is re-cast and stops at the first new
// surface; the final velocity and position are written back to the proxy and its phantom.
void hkCharacterProxy::integrateWithCollectors(const hkStepInfo& stepInfo, const hkVector4& worldGravity, hkAllCdPointCollector& castCollector, hkAllCdPointCollector& startPointCollector)
{
    HK_TIMER_BEGIN_LIST("updateCharacter", "Cast");
    hkVector4 position; position = m_shapePhantom->getCollidable()->getTransform().getTranslation();
    hkReal remainingTime = stepInfo.m_deltaTime;
    hkLinearCastInput castInput;
    {
        castInput.m_startPointTolerance = m_keepDistance + m_keepContactTolerance;
        castInput.m_maxExtraPenetration = 0.01f;
    }
    hkSimplexSolverOutput output;

    for (int iterations = 0; remainingTime > HK_REAL_EPSILON && iterations < hkCharacterProxy_maxCastIterations; iterations++)
    {
        HK_TIMER_SPLIT_LIST("InitialCast");
        castInput.m_to.setAdd4(position, m_oldDisplacement);
        castCollector.reset();
        startPointCollector.reset();
        m_shapePhantom->setPositionAndLinearCast(position, castInput, castCollector, &startPointCollector);
        if (castCollector.getHits().getSize() > 0)
        {
            castCollector.sortHits();
            convertFractionToDistance(castCollector.getHits().begin(), castCollector.getHits().getSize(), m_oldDisplacement);
        }

        HK_TIMER_SPLIT_LIST("UpdateManifold");
        updateManifold(startPointCollector, castCollector);

        hkLocalArray<hkSurfaceConstraintInfo> surfaceConstraints(m_userPlanes + m_manifold.getSize() + 10);
        surfaceConstraints.m_size = m_manifold.getSize();
        for (int i = 0; i < m_manifold.getSize(); i++)
        {
            extractSurfaceConstraintInfo(m_manifold[i], surfaceConstraints[i], stepInfo.m_deltaTime - remainingTime);
            addMaxSlopePlane(m_maxSlopeCosine, m_up, i, surfaceConstraints);
        }
        if (surfaceConstraints.getCapacity() - surfaceConstraints.getSize() < m_userPlanes)
        {
            surfaceConstraints.reserve(surfaceConstraints.getSize() + m_userPlanes);
        }

        HK_TIMER_SPLIT_LIST("SlexMove");
        hkSimplexSolverInput input;
        hkLocalArray<hkSurfaceConstraintInteraction> surfaceInteractions(surfaceConstraints.getSize() + m_userPlanes);
        input.m_constraints = surfaceConstraints.begin();
        input.m_numConstraints = surfaceConstraints.getSize();
        input.m_velocity = m_velocity;
        input.m_deltaTime = remainingTime;
        if (m_velocity.lengthSquared3() == 0.0f)
        {
            input.m_minDeltaTime = 0.0f;
        }
        else
        {
            input.m_minDeltaTime = hkReal(m_velocity.lengthInverse3()) * m_keepDistance * 0.5f;
        }
        input.m_position.setZero4();
        input.m_upVector = m_up;
        input.m_maxSurfaceVelocity.setAll(m_maxCharacterSpeedForSolver);
        fireConstraintsProcessed(m_manifold, input);
        output.m_planeInteractions = surfaceInteractions.begin();
        hkSimplexSolverSolve(input, output);

        HK_TIMER_SPLIT_LIST("ApplySurf");
        applySurfaceInteractions(stepInfo, worldGravity);

        HK_TIMER_SPLIT_LIST("CastMove");
        {
            bool simplexResultOk = m_oldDisplacement.equals3(output.m_position, 0.001f);
            if (simplexResultOk == false)
            {
                castCollector.reset();
                castInput.m_to.setAdd4(position, output.m_position);
                m_shapePhantom->setPositionAndLinearCast(position, castInput, castCollector, HK_NULL);
                if (castCollector.getHits().getSize() > 0)
                {
                    castCollector.sortHits();
                    convertFractionToDistance(castCollector.getHits().begin(), castCollector.getHits().getSize(), output.m_position);
                    const hkRootCdPoint& firstHit = castCollector.getHits()[0];
                    if (findSurface(firstHit) == -1)
                    {
                        fireContactAdded(firstHit);
                        m_manifold.pushBack(firstHit);
                    }
                    while (findSurface(castCollector.getHits()[0]) != -1)
                    {
                        castCollector.getHits().removeAtAndCopy(0);
                        if (castCollector.getHits().getSize() <= 0)
                        {
                            simplexResultOk = true;
                            break;
                        }
                    }
                }
                else
                {
                    simplexResultOk = true;
                }
            }
            if (simplexResultOk)
            {
                position.add4(output.m_position);
                remainingTime -= output.m_deltaTime;
            }
            else
            {
                remainingTime -= moveToLinearCastHitPosition(output, castCollector, castInput, position);
            }
            m_oldDisplacement = output.m_position;
        }
    }
    m_velocity = output.m_velocity;
    m_shapePhantom->setPosition(position, castInput.m_startPointTolerance);
    HK_TIMER_END_LIST();
}

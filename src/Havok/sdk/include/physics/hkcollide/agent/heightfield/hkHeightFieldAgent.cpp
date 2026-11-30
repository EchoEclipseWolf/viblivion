// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkHeightFieldAgent.obj).
// Agent for a height field.

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/heightfield/hkHeightFieldAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/heightfield/hkHeightFieldShape.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/sphererep/hkSphereRepShape.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009003C0 XB1.2.1 0x8281E908 PC1.2 0x00758590 PC1.1 0x007F2290 PC1.0 0x007F21A0 XB1.0 ?.
void hkHeightFieldAgent::cleanup()
{
    if (m_contactMgr)
    {
        for (int i = 0; i < m_contactPointId.getSize(); i++)
        {
            if (m_contactPointId[i] != 0xffff)
            {
                m_contactMgr->removeContactPoint(m_contactPointId[i]);
            }
        }
    }
    delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901690 XB1.2.1 0x82820020 PC1.2 0x00759840 PC1.1 0x007F3560 PC1.0 0x007F3470 XB1.0 ?.
hkHeightFieldAgent::hkHeightFieldAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
:   hkCollisionAgent(mgr)
{
    if (mgr)
    {
        hkSphereRepShape::hkCollisionSpheresInfo info;
        static_cast<const hkSphereRepShape*>(bodyA.getShape())->getCollisionSpheresInfo(info);
        m_contactPointId.setSize(info.m_numSpheres, 0xffff);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901770 XB1.2.1 0x82820160 PC1.2 0x00759920 PC1.1 0x007F3640 PC1.0 0x007F3550 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901790 XB1.2.1 0x82820178 PC1.2 0x00759940 PC1.1 0x007F3660 PC1.0 0x007F3570 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901030 XB1.2.1 0x8281F8B0 PC1.2 0x007591E0 PC1.1 0x007F2F00 PC1.0 0x007F2E10 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009017B0 XB1.2.1 ? PC1.2 0x00759960 PC1.1 0x007F3680 PC1.0 0x007F3590 XB1.0 ?.
hkHeightFieldAgent::~hkHeightFieldAgent()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901730 XB1.2.1 0x82820100 PC1.2 0x007598E0 PC1.1 0x007F3600 PC1.0 0x007F3510 XB1.0 ?.
hkCollisionAgent* HK_CALL hkHeightFieldAgent::createHeightFieldAAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkHeightFieldAgent(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901A40 XB1.2.1 0x82820420 PC1.2 0x00759BF0 PC1.1 0x007F3910 PC1.0 0x007F3820 XB1.0 ?.
hkCollisionAgent* HK_CALL hkHeightFieldAgent::createHeightFieldBAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgent<hkHeightFieldAgent>(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00901A80 XB1.2.1 0x82820498 PC1.2 0x00759C30 PC1.1 0x007F3950 PC1.0 0x007F3860 XB1.0 ?.
void HK_CALL hkHeightFieldAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createHeightFieldBAgent;
    af.m_getPenetrationsFunc = hkSymmetricAgent<hkHeightFieldAgent>::staticGetPenetrations;
    af.m_getClosestPointFunc = hkSymmetricAgent<hkHeightFieldAgent>::staticGetClosestPoints;
    af.m_linearCastFunc = hkSymmetricAgent<hkHeightFieldAgent>::staticLinearCast;
    af.m_isFlipped = true;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_HEIGHT_FIELD, HK_SHAPE_SPHERE_REP);

    af.m_createFunc = createHeightFieldAAgent;
    af.m_getPenetrationsFunc = staticGetPenetrations;
    af.m_getClosestPointFunc = staticGetClosestPoints;
    af.m_linearCastFunc = staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_SPHERE_REP, HK_SHAPE_HEIGHT_FIELD);
}

// Used by hkHeightFieldAgent::staticLinearCast: turns the sphere-cast ray hits against the height field into
// world-space cd points, pulled back by the sphere radius, and forwards them. Name src: Havok 4.
// Type location src: inferred.
class hkHeightFieldRayForwardingCollector : public hkRayHitCollector
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkHeightFieldRayForwardingCollector(const hkCdBody& body, const hkVector4& path, hkCdPointCollector& collector) : m_path(path), m_heightFieldBody(body), m_collector(collector) {}
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 F0x00900400 XB1.2.1 ? PC1.2 F0x00745A50 PC1.1 F0x007F22D0 PC1.0 F0x007F21E0 XB1.0 ?.
	virtual void addRayHit(const hkCdBody& cdBody, const hkShapeRayCastOutput& hitInfo);
	hkVector4 m_currentFrom;  // +0x10. Name src: FNV PDB
	hkReal m_currentRadius;  // +0x20. Name src: FNV PDB
	hkVector4 m_path;  // +0x30. Name src: FNV PDB
	const hkCdBody& m_heightFieldBody;  // +0x40. Name src: inferred
	hkCdPointCollector& m_collector;  // +0x44. Name src: FNV PDB
};

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00900400 XB1.2.1 ? PC1.2 F0x00745A50 PC1.1 F0x007F22D0 PC1.0 F0x007F21E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00900BB0 XB1.2.1 0x8281F378 PC1.2 0x00758D60 PC1.1 0x007F2A80 PC1.0 0x007F2990 XB1.0 ?.
void hkHeightFieldRayForwardingCollector::addRayHit(const hkCdBody& cdBody, const hkShapeRayCastOutput& hitInfo)
{
	hkCdPoint point(m_heightFieldBody, cdBody);
	point.m_contact.getPosition().setAddMul4(m_currentFrom, m_path, hitInfo.m_hitFraction);
	point.m_contact.getSeparatingNormal()._setRotatedDir(cdBody.getTransform().getRotation(), hitInfo.m_normal);
	point.m_contact.getPosition().addMul4(-m_currentRadius, point.m_contact.getSeparatingNormal());
	point.m_contact.m_separatingNormal(3) = hitInfo.m_hitFraction;
	m_collector.addCdPoint(point);
	float v = m_collector.m_earlyOutDistance;
	float e = m_earlyOutHitFraction;
	m_earlyOutHitFraction = v < e ? v : e;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00900420 XB1.2.1 0x8281E990 PC1.2 0x007585D0 PC1.1 0x007F22F0 PC1.0 0x007F2200 XB1.0 ?.
void HK_CALL hkHeightFieldAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	HK_TIMER_BEGIN_LIST("HeightField", "GetSpheres");
	const hkSphereRepShape* sphereRep = static_cast<const hkSphereRepShape*>(bodyA.getShape());
	const hkHeightFieldShape* heightField = static_cast<const hkHeightFieldShape*>(bodyB.getShape());
	hkTransform bTa;
	bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
	hkSphereRepShape::hkCollisionSpheresInfo info;
	sphereRep->getCollisionSpheresInfo(info);
	const int numSpheres = info.m_numSpheres;
	hkSphere* sphereBuffer = hkAllocateStack<hkSphere>(numSpheres);
	HK_TIMER_SPLIT_LIST("getSpheres");
	const hkSphere* spheres = sphereRep->getCollisionSpheres(sphereBuffer);
	HK_TIMER_SPLIT_LIST("transform");
	hkVector4Util::transformSpheres(bTa, &spheres->getPositionAndRadius(), numSpheres, &sphereBuffer->getPositionAndRadius());
	HK_TIMER_SPLIT_LIST("Collide");
	{
		hkVector4* outputs = hkAllocateStack<hkVector4>(numSpheres);
		hkHeightFieldShape::CollideSpheresInput collideInput;
		collideInput.m_spheres = sphereBuffer;
		collideInput.m_numSpheres = numSpheres;
		collideInput.m_tolerance = input.m_tolerance;
		heightField->collideSpheres(collideInput, outputs);
		HK_TIMER_SPLIT_LIST("Examine");
		int i = numSpheres - 1;
		const hkVector4* output = outputs;
		while (i >= 0)
		{
			if ((*output)(3) < 0.0f)
			{
				collector.addCdBodyPair(bodyA, bodyB);
				break;
			}
			++output;
			--i;
		}
		hkDeallocateStack(outputs);
		hkDeallocateStack(sphereBuffer);
		HK_TIMER_END_LIST();
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00900770 XB1.2.1 0x8281EE20 PC1.2 0x00758920 PC1.1 0x007F2640 PC1.0 0x007F2550 XB1.0 ?.
void HK_CALL hkHeightFieldAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN_LIST("HeightField", "bTA");
	const hkSphereRepShape* sphereRep = static_cast<const hkSphereRepShape*>(bodyA.getShape());
	const hkHeightFieldShape* heightField = static_cast<const hkHeightFieldShape*>(bodyB.getShape());
	hkTransform bTa;
	bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
	hkSphereRepShape::hkCollisionSpheresInfo info;
	sphereRep->getCollisionSpheresInfo(info);
	const int numSpheres = info.m_numSpheres;
	hkSphere* sphereBuffer = hkAllocateStack<hkSphere>(numSpheres);
	HK_TIMER_SPLIT_LIST("getSpheres");
	const hkSphere* spheres = sphereRep->getCollisionSpheres(sphereBuffer);
	HK_TIMER_SPLIT_LIST("transform");
	hkVector4Util::transformSpheres(bTa, &spheres->getPositionAndRadius(), numSpheres, &sphereBuffer->getPositionAndRadius());
	HK_TIMER_SPLIT_LIST("collide");
	{
		hkVector4* outputs = hkAllocateStack<hkVector4>(numSpheres);
		hkHeightFieldShape::CollideSpheresInput collideInput;
		collideInput.m_spheres = sphereBuffer;
		collideInput.m_numSpheres = numSpheres;
		collideInput.m_tolerance = input.m_tolerance;
		heightField->collideSpheres(collideInput, outputs);
		HK_TIMER_SPLIT_LIST("examine");
		const hkReal tolerance = input.m_tolerance;
		const hkVector4* output = outputs;
		const hkSphere* sphereIt = sphereBuffer;
		for (int i = numSpheres - 1; i >= 0; i--)
		{
			if ((*output)(3) <= tolerance)
			{
				hkCdPoint point(bodyA, bodyB);
				const hkVector4& sphere = sphereIt->getPositionAndRadius();
				const hkReal t = -sphere(3) - (*output)(3);
				hkVector4 positionInB;
				positionInB.setAddMul4(sphere, *output, t);
				point.m_contact.getPosition()._setTransformedPos(bodyB.getTransform(), positionInB);
				point.m_contact.getSeparatingNormal()._setRotatedDir(bodyB.getTransform().getRotation(), *output);
				point.m_contact.m_separatingNormal(3) = (*output)(3);
				collector.addCdPoint(point);
			}
			output++;
			sphereIt++;
		}
		hkDeallocateStack(outputs);
		hkDeallocateStack(sphereBuffer);
		HK_TIMER_END_LIST();
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00900CA0 XB1.2.1 0x8281F470 PC1.2 0x00758E50 PC1.1 0x007F2B70 PC1.0 0x007F2A80 XB1.0 ?.
void HK_CALL hkHeightFieldAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
	HK_TIMER_BEGIN_LIST("HeightField", "ClosestPoints");
	if (startCollector)
	{
		staticGetClosestPoints(bodyA, bodyB, input, *startCollector);
	}
	HK_TIMER_SPLIT_LIST("GetSpheres");
	const hkSphereRepShape* sphereRep = static_cast<const hkSphereRepShape*>(bodyA.getShape());
	const hkHeightFieldShape* heightField = static_cast<const hkHeightFieldShape*>(bodyB.getShape());
	hkTransform bTa;
	bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
	hkSphereRepShape::hkCollisionSpheresInfo info;
	sphereRep->getCollisionSpheresInfo(info);
	const int numSpheres = info.m_numSpheres;
	hkSphere* sphereBuffer = hkAllocateStack<hkSphere>(numSpheres);
	hkVector4 pathInB;
	pathInB._setRotatedInverseDir(bodyB.getTransform().getRotation(), input.m_path);
	const hkSphere* spheres = sphereRep->getCollisionSpheres(sphereBuffer);
	HK_TIMER_SPLIT_LIST("CastSpheres");
	{
		hkHeightFieldShape::hkSphereCastInput castInput;
		castInput.m_maxExtraPenetration = input.m_maxExtraPenetration;
		hkHeightFieldRayForwardingCollector collector(bodyA, input.m_path, castCollector);
		for (int i = 0; i < numSpheres; i++)
		{
			castInput.m_from._setTransformedPos(bTa, spheres->getPosition());
			castInput.m_to.setAdd4(castInput.m_from, pathInB);
			castInput.m_radius = spheres->getRadius();
			collector.m_currentFrom._setTransformedPos(bodyA.getTransform(), spheres->getPosition());
			collector.m_currentRadius = spheres->getRadius();
			heightField->castSphere(castInput, bodyB, collector);
			spheres++;
		}
		hkDeallocateStack(sphereBuffer);
		HK_TIMER_END_LIST();
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009011D0 XB1.2.1 0x8281FAD0 PC1.2 0x00759380 PC1.1 0x007F30A0 PC1.0 0x007F2FB0 XB1.0 ?.
void hkHeightFieldAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
	HK_TIMER_BEGIN_LIST("HeightField", "bTA");
	const hkSphereRepShape* sphereRep = static_cast<const hkSphereRepShape*>(bodyA.getShape());
	const hkHeightFieldShape* heightField = static_cast<const hkHeightFieldShape*>(bodyB.getShape());
	hkTransform bTa;
	bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
	const int numSpheres = m_contactPointId.getSize();
	hkSphere* sphereBuffer = hkAllocateStack<hkSphere>(numSpheres);
	hkContactPointId* id = m_contactPointId.begin();
	HK_TIMER_SPLIT_LIST("getSpheres");
	const hkSphere* spheres = sphereRep->getCollisionSpheres(sphereBuffer);
	hkVector4Util::transformSpheres(bTa, &spheres->getPositionAndRadius(), numSpheres, &sphereBuffer->getPositionAndRadius());
	hkVector4* outputs = hkAllocateStack<hkVector4>(numSpheres);
	HK_TIMER_SPLIT_LIST("collide");
	hkHeightFieldShape::CollideSpheresInput collideInput;
	collideInput.m_spheres = sphereBuffer;
	collideInput.m_numSpheres = numSpheres;
	collideInput.m_tolerance = input.m_tolerance;
	heightField->collideSpheres(collideInput, outputs);
	HK_TIMER_SPLIT_LIST("examine");
	const hkVector4* output = outputs;
	const hkSphere* sphereIt = sphereBuffer;
	const hkReal tolerance = input.m_tolerance;
	for (int i = numSpheres - 1; i >= 0; output++, sphereIt++, id++, i--)
	{
		if ((*output)(3) > tolerance)
		{
			if (*id != 0xffff)
			{
				m_contactMgr->removeContactPoint(*id);
				*id = 0xffff;
			}
		}
		else
		{
			hkProcessCdPoint* point = result.m_firstFreeContactPoint;
			const hkVector4& sphere = sphereIt->getPositionAndRadius();
			const hkReal t = -sphere(3);
			hkVector4 positionInB;
			positionInB.setAddMul4(sphere, *output, t);
			point->m_contact.getPosition()._setTransformedPos(bodyB.getTransform(), positionInB);
			point->m_contact.getSeparatingNormal()._setRotatedDir(bodyB.getTransform().getRotation(), *output);
			point->m_contact.m_separatingNormal(3) = (*output)(3);
			if (*id == 0xffff)
			{
				*id = m_contactMgr->addContactPoint(bodyA, bodyB, input, point->m_contact);
				if (*id != 0xffff)
				{
					result.m_firstFreeContactPoint += 1;
				}
			}
			else
			{
				result.m_firstFreeContactPoint += 1;
			}
			point->m_contactPointId = *id;
		}
	}
	hkDeallocateStack(outputs);
	hkDeallocateStack(sphereBuffer);
	HK_TIMER_END_LIST();
}

// FUNCTION PC1.2.1 0x00901620 XB1.2.1 ? PC1.2 0x007597D0 PC1.1 0x007F34F0 PC1.0 0x007F3400 XB1.0 ?.

// FUNCTION PC1.2.1 0x00900400 XB1.2.1 ? PC1.2 0x00745A50 PC1.1 0x007F22D0 PC1.0 0x007F21E0 XB1.0 ?.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00901060 XB1.2.1 0x8281F8C8 PC1.2 0x00759210 PC1.1 0x007F2F30 PC1.0 0x007F2E40 XB1.0 ?.
// FUNCTION PC1.2.1 0x009010A0 XB1.2.1 0x8281F918 PC1.2 0x00759250 PC1.1 0x007F2F70 PC1.0 0x007F2E80 XB1.0 ?.
// FUNCTION PC1.2.1 0x009010E0 XB1.2.1 0x8281F968 PC1.2 0x00759290 PC1.1 0x007F2FB0 PC1.0 0x007F2EC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x009018A0 XB1.2.1 0x82820250 PC1.2 F0x00759920 PC1.1 0x007F3770 PC1.0 0x007F3680 XB1.0 ?.
// FUNCTION PC1.2.1 0x009018E0 XB1.2.1 0x82820298 PC1.2 F0x00759940 PC1.1 0x007F37B0 PC1.0 0x007F36C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00901920 XB1.2.1 0x828202E0 PC1.2 0x00759AD0 PC1.1 0x007F37F0 PC1.0 0x007F3700 XB1.0 ?.
// FUNCTION PC1.2.1 0x00901800 XB1.2.1 0x82820190 PC1.2 F0x00759380 PC1.1 0x007F36D0 PC1.0 0x007F35E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00901A10 XB1.2.1 0x828203B8 PC1.2 0x00759BC0 PC1.1 0x007F38E0 PC1.0 0x007F37F0 XB1.0 ?.

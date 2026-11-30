// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkForcedContactPointViewer.obj).

#include <hkmath/linear/hkVector4Util.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkutilities/visualdebugger/viewer/collide/hkForcedContactPointViewer.h>
#include <hkvisualize/hkProcessFactory.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkcollide/agent/hkProcessCollisionData.h>
#include <math.h>

// Name src: inferred.
// FUNCTION PC1.2.1 0x0091D530 XB1.2.1 0x82844368 PC1.2 0x007758D0 PC1.1 0x0080F270 PC1.0 0x0080F140 XB1.0 ?.
static void hkForcedContactPointViewer_displayArrow(hkDebugDisplayHandler* handler, const hkVector4& from, const hkVector4& dir, int color, int tag)
{
	if (dir.lengthSquared3() < HK_REAL_EPSILON)
		return;
	hkVector4 to;
	to.setAdd4(from, dir);
	hkVector4 ort;
	hkVector4Util::calculatePerpendicularVector(dir, ort);
	ort.normalize3();
	hkVector4 ort2;
	ort2.setCross(dir, ort);
	ort.mul4(dir.length3());
	const hkReal c = 0.85f;
	hkVector4 p;
	p.setInterpolate4(from, to, c);
	hkVector4 p0;
	p0.setAddMul4(p, ort, 1.0f - c);
	hkVector4 p1;
	p1.setAddMul4(p, ort, c - 1.0f);
	hkVector4 p2;
	p2.setAddMul4(p, ort2, 1.0f - c);
	hkVector4 p3;
	p3.setAddMul4(p, ort2, c - 1.0f);
	handler->displayLine(from, to, color, tag);
	handler->displayLine(to, p0, color, tag);
	handler->displayLine(to, p1, color, tag);
	handler->displayLine(to, p2, color, tag);
	handler->displayLine(to, p3, color, tag);
}

// GLOBAL PC1.2.1 0x00BA8454 XB1.2.1 0x82AEC8FC PC1.2 0x00B9CE54 PC1.1 0x00B674D4 PC1.0 0x00B4D854 XB1.0 ?. Name src: OR PDB
int hkForcedContactPointViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091D7E0 XB1.2.1 0x82844620 PC1.2 0x00775B80 PC1.1 0x0080F520 PC1.0 0x0080F3F0 XB1.0 ?.
void hkForcedContactPointViewer::contactProcessCallback(hkContactProcessEvent& event)
{
	hkProcessCollisionData& data = event.m_collisionData;
	const int numPoints = data.m_firstFreeContactPoint - data.m_contactPoints;
	for (int i = 0; i < numPoints; ++i)
	{
		hkProcessCdPoint& point = data.m_contactPoints[i];
		hkForcedContactPointViewer_displayArrow(m_displayHandler, point.m_contact.getPosition(), point.m_contact.getSeparatingNormal(), 0xff008000, m_tag);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091D9D0 XB1.2.1 0x82844200 PC1.2 0x00775D70 PC1.1 0x0080F750 PC1.0 0x0080F620 XB1.0 ?.
void hkForcedContactPointViewer::contactPointAddedCallback(hkContactPointAddedEvent& event)
{
	{
		int i = 0;
		const hkContactPoint* contactPoint = event.m_contactPoint;
		for (; i < 20; ++i)
		{
			hkVector4 offset;
			offset.set(hkReal(sin(hkReal(i))), hkReal(cos(hkReal(i))), hkReal(sin(hkReal(i) * 5.0f)));
			hkVector4 endpoint;
			endpoint.setAdd4(contactPoint->getPosition(), offset);
			m_displayHandler->displayLine(contactPoint->getPosition(), endpoint, 0xffff0000, m_tag);
		}
	}
	hkEntity* entity = hkGetRigidBody(event.m_bodyA.getRootCollidable());
	if (entity) entity->setProcessContactCallbackDelay(0);
	hkVector4 normalEndpoint;
	normalEndpoint.setAdd4(event.m_contactPoint->getPosition(), event.m_contactPoint->getSeparatingNormal());
	m_displayHandler->displayLine(event.m_contactPoint->getPosition(), normalEndpoint, 0xffff0000, m_tag);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091D900 XB1.2.1 ? PC1.2 0x00775CA0 PC1.1 0x0080F680 PC1.0 0x0080F550 XB1.0 ?.
void hkForcedContactPointViewer::contactPointConfirmedCallback(hkContactPointConfirmedEvent& event)
{
	{
		int i = 0;
		const hkContactPoint* contactPoint = event.m_contactPoint;
		for (; i < 20; ++i)
		{
			hkVector4 offset;
			offset.set(hkReal(sin(hkReal(i))), hkReal(cos(hkReal(i))), hkReal(sin(hkReal(i) * 5.0f)));
			hkVector4 endpoint;
			endpoint.setAdd4(contactPoint->getPosition(), offset);
			m_displayHandler->displayLine(contactPoint->getPosition(), endpoint, 0xff008000, m_tag);
		}
	}
	hkEntity* entity = hkGetRigidBody(&event.m_collidableA);
	if (entity) entity->setProcessContactCallbackDelay(0);
	hkVector4 normalEndpoint;
	normalEndpoint.setAdd4(event.m_contactPoint->getPosition(), event.m_contactPoint->getSeparatingNormal());
	m_displayHandler->displayLine(event.m_contactPoint->getPosition(), normalEndpoint, 0xffff0000, m_tag);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82844688 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
hkForcedContactPointViewer::hkForcedContactPointViewer(const hkArray<hkProcessContext*>& contexts)
	: hkWorldViewerBase(contexts)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0091DF60 XB1.2.1 ? PC1.2 F0x00771060 PC1.1 0x0080F5D0 PC1.0 0x0080F4A0 XB1.0 ?.
void hkForcedContactPointViewer::init()
{
	if (m_context)
	{
		for (int i = 0; i < m_context->m_worlds.getSize(); i++)
		{
			worldAddedCallback(m_context->m_worlds[i]);
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkForcedContactPointViewer::worldAddedCallback(hkWorld* world)
{
	world->addCollisionListener(this);
}

// FUNCTION PC1.2.1 0x0091D890 XB1.2.1 0x82844718 PC1.2 0x00775C30 PC1.1 0x0080F610 PC1.0 0x0080F4E0 XB1.0 ?.
hkForcedContactPointViewer::~hkForcedContactPointViewer()
{
	if (m_context)
	{
		for (int i = 0; i < m_context->m_worlds.getSize(); i++)
		{
			worldRemovedCallback(m_context->m_worlds[i]);
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091DB00 XB1.2.1 0x82844840 PC1.2 0x00775EA0 PC1.1 0x0080F880 PC1.0 0x0080F750 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091DAB0 XB1.2.1 0x828447D8 PC1.2 0x00775E50 PC1.1 0x0080F830 PC1.0 0x0080F700 XB1.0 ?.
hkProcess* HK_CALL hkForcedContactPointViewer::create(const hkArray<hkProcessContext*>& contexts)
{
	return new hkForcedContactPointViewer(contexts);
}

// FUNCTION PC1.2.1 0x0091D870 XB1.2.1 0x82844708 PC1.2 0x00775C10 PC1.1 0x0080F5B0 PC1.0 0x0080F480 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091D880 XB1.2.1 0x82844710 PC1.2 0x00775C20 PC1.1 0x0080F5C0 PC1.0 0x0080F490 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091D860 XB1.2.1 ? PC1.2 0x00775C00 PC1.1 0x0080F5A0 PC1.0 0x0080F470 XB1.0 ?.
int hkForcedContactPointViewer::getProcessTag()
{
	return m_tag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091DB30 XB1.2.1 0x828448A8 PC1.2 0x00775ED0 PC1.1 0x0080F8B0 PC1.0 0x0080F780 XB1.0 ?.
void HK_CALL hkForcedContactPointViewer::registerViewer()
{
	m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkForcedContactPointViewer::contactPointRemovedCallback(hkContactPointRemovedEvent& event)
{
}

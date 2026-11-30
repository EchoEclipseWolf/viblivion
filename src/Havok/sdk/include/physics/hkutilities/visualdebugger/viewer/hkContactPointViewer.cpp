// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkContactPointViewer.obj).

#include <hkmath/linear/hkVector4Util.h>
#include <hkcollide/agent/hkProcessCollisionData.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkutilities/visualdebugger/viewer/hkContactPointViewer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/hkProcessFactory.h>
#include <math.h>

// GLOBAL PC1.2.1 0x00BA8458 XB1.2.1 0x82AEC900 PC1.2 0x00B9CE58 PC1.1 0x00B674D8 PC1.0 0x00B4D858 XB1.0 ?. Name src: OR PDB
int hkContactPointViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091DF30 XB1.2.1 ? PC1.2 0x00770FF0 PC1.1 0x0080FC50 PC1.0 0x0080FB80 XB1.0 ?.
int hkContactPointViewer::getProcessTag()
{
	return m_tag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091DF60 XB1.2.1 0x82844D18 PC1.2 0x00771060 PC1.1 F0x0080F5D0 PC1.0 F0x0080F4A0 XB1.0 ?.
void hkContactPointViewer::init()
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
// FUNCTION PC1.2.1 0x0091DB50 XB1.2.1 ? PC1.2 0x007758A0 PC1.1 0x0080F210 PC1.0 0x0080F7A0 XB1.0 ?.
void hkContactPointViewer::worldAddedCallback(hkWorld* world)
{
	world->addCollisionListener(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091DB80 XB1.2.1 ? PC1.2 0x00775EF0 PC1.1 0x0080F240 PC1.0 0x0080F7D0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091DBB0 XB1.2.1 0x82844908 PC1.2 0x00775F20 PC1.1 0x0080F8D0 PC1.0 0x0080F800 XB1.0 ?.
void hkContactPointViewer::contactPointAddedCallback(hkContactPointAddedEvent& event)
{
	hkVector4 end;
	end.setAdd4(event.m_contactPoint->getPosition(), event.m_contactPoint->getSeparatingNormal());
	m_displayHandler->displayLine(event.m_contactPoint->getPosition(), end, 0xffff0000, m_tag);
}

// FUNCTION PC1.2.1 0x0091DFA0 XB1.2.1 0x82844D88 PC1.2 0x007762D0 PC1.1 0x0080FC80 PC1.0 0x0080FBB0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E060 XB1.2.1 0x82844EB0 PC1.2 0x00776390 PC1.1 0x0080FD40 PC1.0 0x0080FC70 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091E010 XB1.2.1 0x82844E48 PC1.2 0x00776340 PC1.1 0x0080FCF0 PC1.0 0x0080FC20 XB1.0 ?.
hkProcess* HK_CALL hkContactPointViewer::create(const hkArray<hkProcessContext*>& contexts)
{
	return new hkContactPointViewer(contexts);
}

// FUNCTION PC1.2.1 0x0091DF40 XB1.2.1 0x82844D08 PC1.2 0x00771000 PC1.1 0x0080FC60 PC1.0 0x0080FB90 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091DF50 XB1.2.1 0x82844D10 PC1.2 0x007762C0 PC1.1 0x0080FC70 PC1.0 0x0080FBA0 XB1.0 ?.
// Name src: TH1 PDB.
// FUNCTION PC1.2.1 0x0091DC00 XB1.2.1 0x82844968 PC1.2 0x00775F70 PC1.1 0x0080F920 PC1.0 0x0080F850 XB1.0 ?.
static void hkContactPointViewer_displayArrow(hkDebugDisplayHandler* handler, const hkVector4& from, const hkVector4& dir, int color, int tag)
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091DEB0 XB1.2.1 0x82844C20 PC1.2 0x00776220 PC1.1 0x0080FBD0 PC1.0 0x0080FB00 XB1.0 ?.
void hkContactPointViewer::contactProcessCallback(hkContactProcessEvent& event)
{
	hkProcessCollisionData& data = event.m_collisionData;
	const int numPoints = data.m_firstFreeContactPoint - data.m_contactPoints;
	for (int i = 0; i < numPoints; ++i)
	{
		hkProcessCdPoint& point = data.m_contactPoints[i];
		hkContactPointViewer_displayArrow(m_displayHandler, point.m_contact.getPosition(), point.m_contact.getSeparatingNormal(), 0xff008000, m_tag);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E090 XB1.2.1 0x82844F18 PC1.2 0x007763C0 PC1.1 0x0080FD70 PC1.0 0x0080FCA0 XB1.0 ?.
void HK_CALL hkContactPointViewer::registerViewer()
{
	m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkContactPointViewer::contactPointConfirmedCallback(hkContactPointConfirmedEvent& event)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkContactPointViewer::contactPointRemovedCallback(hkContactPointRemovedEvent& event)
{
}

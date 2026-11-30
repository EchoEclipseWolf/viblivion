// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkBroadphaseViewer.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkbase/htl/hkObjectArray.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkutilities/visualdebugger/hkPhysicsContext.h>
#include <hkutilities/visualdebugger/viewer/hkBroadphaseViewer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/hkProcessFactory.h>

// GLOBAL PC1.2.1 0x00BA8460 XB1.2.1 0x82AEC908 PC1.2 0x00B9CE60 PC1.1 0x00B674E0 PC1.0 0x00B4D860 XB1.0 ?. Name src: OR PDB
int hkBroadphaseViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E9A0 XB1.2.1 0x82845AD0 PC1.2 0x00776CA0 PC1.1 0x008106B0 PC1.0 0x008105E0 XB1.0 ?.
void hkBroadphaseViewer::postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo)
{
	HK_TIMER_BEGIN("hkBroadphaseViewer", HK_NULL);

	hkInplaceArray<hkAabb, 1024> aabbs;
	world->getBroadPhase()->getAllAabbs(aabbs);

	if (aabbs.getSize() > m_broadPhaseDisplayGeometries.getSize())
	{
		m_broadPhaseDisplayGeometries.setSize(aabbs.getSize());
	}

	hkArray<hkDisplayGeometry*> geometries;
	geometries.setSize(aabbs.getSize());
	for (int i = aabbs.getSize() - 1; i >= 0; i--)
	{
		m_broadPhaseDisplayGeometries[i].setExtents(aabbs[i].m_min, aabbs[i].m_max);
		geometries[i] = &m_broadPhaseDisplayGeometries[i];
	}

	m_displayHandler->displayGeometry(geometries, 0xFFFF0000, m_tag);

	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E830 XB1.2.1 0x82845878 PC1.2 0x00776B30 PC1.1 0x00810540 PC1.0 0x00810470 XB1.0 ?.
int hkBroadphaseViewer::getProcessTag()
{
	return m_tag;
}

// FUNCTION PC1.2.1 0x0091E7B0 XB1.2.1 0x828457B8 PC1.2 0x00776AB0 PC1.1 0x008104C0 PC1.0 0x008103F0 XB1.0 ?.
hkBroadphaseViewer::hkBroadphaseViewer(const hkArray<hkProcessContext*>& contexts)
	: hkWorldViewerBase(contexts)
{
	if (m_context)
	{
		for (int i = 0; i < m_context->m_worlds.getSize(); i++)
		{
			m_context->m_worlds[i]->addWorldPostSimulationListener(this);
		}
	}
}

// FUNCTION PC1.2.1 0x0091E860 XB1.2.1 0x82845898 PC1.2 0x00776B60 PC1.1 0x00810570 PC1.0 0x008104A0 XB1.0 ?.
hkBroadphaseViewer::~hkBroadphaseViewer()
{
	if (m_context)
	{
		for (int i = 0; i < m_context->m_worlds.getSize(); i++)
		{
			m_context->m_worlds[i]->removeWorldPostSimulationListener(this);
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E950 XB1.2.1 0x82845A28 PC1.2 0x00776C50 PC1.1 0x00810660 PC1.0 0x00810590 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091E920 XB1.2.1 0x828459C0 PC1.2 0x00776C20 PC1.1 0x00810630 PC1.0 0x00810560 XB1.0 ?.
hkProcess* HK_CALL hkBroadphaseViewer::create(const hkArray<hkProcessContext*>& contexts)
{
	return new hkBroadphaseViewer(contexts);
}

// FUNCTION PC1.2.1 0x0091E840 XB1.2.1 0x82845888 PC1.2 0x00776B40 PC1.1 0x00810550 PC1.0 0x00810480 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091E850 XB1.2.1 0x82845890 PC1.2 0x00776B50 PC1.1 0x00810560 PC1.0 0x00810490 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091E980 XB1.2.1 0x82845A90 PC1.2 0x00776C80 PC1.1 0x00810690 PC1.0 0x008105C0 XB1.0 ?.
void HK_CALL hkBroadphaseViewer::registerViewer()
{
	m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

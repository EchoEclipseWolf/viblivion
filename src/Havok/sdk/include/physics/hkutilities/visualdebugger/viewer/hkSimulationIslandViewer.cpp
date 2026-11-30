// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSimulationIslandViewer.obj).
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/htl/hkObjectArray.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkutilities/visualdebugger/viewer/hkSimulationIslandViewer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/hkProcessFactory.h>

// GLOBAL PC1.2.1 0x00BA8418 XB1.2.1 0x82AEC8C0 PC1.2 0x00B9CE18 PC1.1 0x00B67498 PC1.0 0x00B4D818 XB1.0 ?. Name src: OR PDB
int hkSimulationIslandViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919490 XB1.2.1 0x8283E918 PC1.2 0x00771800 PC1.1 0x0080B170 PC1.0 0x0080B0A0 XB1.0 ?.
void hkSimulationIslandViewer::postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo)
{
    HK_TIMER_BEGIN("hkSimulationIslandViewer", HK_NULL);

    if (m_showActiveIslands)
    {
        const hkArray<hkSimulationIsland*>& islands = world->getActiveSimulationIslands();
        if (islands.getSize() > m_activeIslandDisplayGeometries.getSize())
        {
            m_activeIslandDisplayGeometries.setSize(islands.getSize());
        }

        hkArray<hkDisplayGeometry*> displayGeometries;
        displayGeometries.setSize(islands.getSize());
        hkArray<hkAabb> islandAabbs;
        islandAabbs.setSize(islands.getSize());

        for (int i = 0; i < islands.getSize(); ++i)
        {
            const hkArray<hkEntity*>& entities = islands[i]->getEntities();
            islandAabbs[i].m_max.setAll(-HK_REAL_MAX);
            islandAabbs[i].m_min.setAll(HK_REAL_MAX);
            hkAabb aabb;
            hkVector4 minExtent;
            hkVector4 maxExtent;
            maxExtent.setAll(-HK_REAL_MAX);
            minExtent.setAll(HK_REAL_MAX);
            for (int j = 0; j < entities.getSize(); ++j)
            {
                hkCollidable* c = entities[j]->getCollidable();
                if (c->getShape())
                {
                    world->getBroadPhase()->getAabb(c->getBroadPhaseHandle(), aabb);
                    maxExtent.setMax4(maxExtent, aabb.m_max);
                    minExtent.setMin4(minExtent, aabb.m_min);
                }
            }
            m_activeIslandDisplayGeometries[i].setExtents(minExtent, maxExtent);
            displayGeometries[i] = &m_activeIslandDisplayGeometries[i];
        }
        m_displayHandler->displayGeometry(displayGeometries, 0xff0000ff, m_tag);
    }

    if (m_showInactiveIslands)
    {
        const hkArray<hkSimulationIsland*>& islands = world->getInactiveSimulationIslands();
        if (islands.getSize() > m_inactiveIslandDisplayGeometries.getSize())
        {
            m_inactiveIslandDisplayGeometries.setSize(islands.getSize());
        }
        hkArray<hkDisplayGeometry*> displayGeometries;
        displayGeometries.setSize(islands.getSize());
        for (int i = 0; i < islands.getSize(); ++i)
        {
            const hkArray<hkEntity*>& entities = islands[i]->getEntities();
            hkAabb aabb;
            hkVector4 minExtent;
            hkVector4 maxExtent;
            const float tolerance = world->getCollisionInput()->getTolerance() * 0.5f;
            maxExtent.setAll(-HK_REAL_MAX);
            minExtent.setAll(HK_REAL_MAX);
            for (int j = 0; j < entities.getSize(); ++j)
            {
                const hkCollidable* c = entities[j]->getCollidable();
                if (c->getShape())
                {
                    c->getShape()->getAabb(c->getTransform(), tolerance, aabb);
                    maxExtent.setMax4(maxExtent, aabb.m_max);
                    minExtent.setMin4(minExtent, aabb.m_min);
                }
            }
            m_inactiveIslandDisplayGeometries[i].setExtents(minExtent, maxExtent);
            displayGeometries[i] = &m_inactiveIslandDisplayGeometries[i];
        }
        m_displayHandler->displayGeometry(displayGeometries, 0xff008000, m_tag);
    }

    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919260 XB1.2.1 0x8283E5A0 PC1.2 0x007715D0 PC1.1 0x0080AF40 PC1.0 0x0080AE40 XB1.0 ?.
int hkSimulationIslandViewer::getProcessTag()
{
    return m_tag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919440 XB1.2.1 0x8283E870 PC1.2 0x007717B0 PC1.1 0x0080B120 PC1.0 0x0080B050 XB1.0 ?.
void hkSimulationIslandViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919410 XB1.2.1 0x8283E808 PC1.2 0x00771780 PC1.1 0x0080B0F0 PC1.0 0x0080B020 XB1.0 ?.
hkProcess* hkSimulationIslandViewer::create(const hkArray<hkProcessContext*>& contexts)
{
    return new hkSimulationIslandViewer(contexts);
}

// FUNCTION PC1.2.1 0x00919180 XB1.2.1 ? PC1.2 0x007714C0 PC1.1 0x0080AE90 PC1.0 0x0080AD90 XB1.0 ?.
// (base scalar deleting destructor, emitted here through the base vtable the constructor below stores)
// FUNCTION PC1.2.1 0x009191D0 XB1.2.1 0x8283E4C8 PC1.2 0x00771540 PC1.1 0x0080AEB0 PC1.0 0x0080ADB0 XB1.0 ?.
hkSimulationIslandViewer::hkSimulationIslandViewer(const hkArray<hkProcessContext*>& contexts)
    : hkWorldViewerBase(contexts), m_showActiveIslands(true), m_showInactiveIslands(true)
{
    if (m_context)
    {
        for (int i = 0; i < m_context->m_worlds.getSize(); i++)
        {
            hkWorld* world = m_context->m_worlds[i];
            world->addWorldPostSimulationListener(this);
        }
    }
}

// FUNCTION PC1.2.1 0x00919290 XB1.2.1 0x8283E5C0 PC1.2 0x00771600 PC1.1 0x0080AF70 PC1.0 0x0080AE70 XB1.0 ?.
hkSimulationIslandViewer::~hkSimulationIslandViewer()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->m_worlds.getSize(); ++i)
        {
            hkWorld* world = m_context->m_worlds[i];
            world->removeWorldPostSimulationListener(this);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0091E780 XB1.2.1 ? PC1.2 F0x007714E0 PC1.1 F0x0080FD90 PC1.0 F0x00810390 XB1.0 ?.
void hkSimulationIslandViewer::worldAddedCallback(hkWorld* world)
{
    world->addWorldPostSimulationListener(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkSimulationIslandViewer::worldRemovedCallback(hkWorld* world)
{
    world->removeWorldPostSimulationListener(this);
}

// FUNCTION PC1.2.1 0x00919460 XB1.2.1 0x8283E8B0 PC1.2 0x007717D0 PC1.1 0x0080B140 PC1.0 0x0080B070 XB1.0 ?.
// FUNCTION PC1.2.1 0x00919270 XB1.2.1 0x8283E5B0 PC1.2 0x007715E0 PC1.1 0x0080AF50 PC1.0 0x0080AE50 XB1.0 ?.
// FUNCTION PC1.2.1 0x00919280 XB1.2.1 0x8283E5B8 PC1.2 0x007715F0 PC1.1 0x0080AF60 PC1.0 0x0080AE60 XB1.0 ?.


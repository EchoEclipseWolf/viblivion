// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkRigidBodyInertiaViewer.obj).
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/htl/hkObjectArray.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkutilities/visualdebugger/viewer/hkRigidBodyInertiaViewer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/hkProcessFactory.h>

// GLOBAL PC1.2.1 0x00BA841C XB1.2.1 0x82AEC8C4 PC1.2 0x00B9CE1C PC1.1 0x00B6749C PC1.0 0x00B4D81C XB1.0 ?. Name src: OR PDB
int hkRigidBodyInertiaViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091A000 XB1.2.1 0x8283F6C0 PC1.2 0x007722A0 PC1.1 0x0080BCD0 PC1.0 0x0080BC60 XB1.0 ?.
void hkRigidBodyInertiaViewer::postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo)
{
    HK_TIMER_BEGIN("hkRigidBodyInertiaViewer", HK_NULL);
    HK_TIMER_BEGIN("getProps", HK_NULL);

    m_displayBoxes.setSize(m_entitiesCreated.getSize());
    int displayBoxCount = 0;
    for (int i = 0; i < m_entitiesCreated.getSize(); i++)
    {
        const hkReal mass = m_entitiesCreated[i]->getRigidMotion()->getMass();
        if (mass != 0.0f)
        {
            hkMatrix3 m;
            m_entitiesCreated[i]->getInertiaLocal(m);
            const hkReal invMass = 1.0f / mass;
            hkReal betaSqrd = (m(0, 0) - m(1, 1) + m(2, 2)) * invMass * 6;
            hkReal beta = ((betaSqrd < 0.0f) ? 0.0f : hkMath::sqrt(betaSqrd));
            hkReal gammaSqrd = m(0, 0) * invMass * 12 - betaSqrd;
            hkReal gamma = ((gammaSqrd < 0.0f) ? 0.0f : hkMath::sqrt(gammaSqrd));
            hkReal alphaSqrd = m(2, 2) * invMass * 12 - betaSqrd;
            hkReal alpha = ((alphaSqrd < 0.0f) ? 0.0f : hkMath::sqrt(alphaSqrd));

            hkReal scale = 1.01f;
            hkVector4 halfExtents;
            halfExtents.set(scale * alpha * 0.5f, scale * beta * 0.5f, scale * gamma * 0.5f);

            hkTransform t = m_entitiesCreated[i]->getTransform();

            hkVector4 centre = m_entitiesCreated[i]->getCenterOfMassLocal();
            hkVector4 offset;
            offset.setRotatedDir(t.getRotation(), centre);
            offset.add4(t.getTranslation());
            t.setTranslation(offset);

            m_displayBoxes[displayBoxCount++].setParameters(halfExtents, t);
        }
    }
    HK_TIMER_END();
    HK_TIMER_BEGIN("sendProps", HK_NULL);
    m_displayBoxes.setSize(displayBoxCount);

    hkArray<hkDisplayGeometry*> geometries;
    geometries.setSize(m_displayBoxes.getSize());
    for (int j = m_displayBoxes.getSize() - 1; j >= 0; j--)
    {
        geometries[j] = &m_displayBoxes[j];
    }

    m_displayHandler->displayGeometry(geometries, 0xffff00ff, m_tag);
    HK_TIMER_END();
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919DF0 XB1.2.1 0x8283F378 PC1.2 0x00772090 PC1.1 0x0080BAC0 PC1.0 0x0080BA50 XB1.0 ?.
int hkRigidBodyInertiaViewer::getProcessTag()
{
    return m_tag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919FB0 XB1.2.1 0x8283F618 PC1.2 0x00772250 PC1.1 0x0080BC80 PC1.0 0x0080BC10 XB1.0 ?.
void hkRigidBodyInertiaViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919F80 XB1.2.1 0x8283F5B0 PC1.2 0x00772220 PC1.1 0x0080BC50 PC1.0 0x0080BBE0 XB1.0 ?.
hkProcess* hkRigidBodyInertiaViewer::create(const hkArray<hkProcessContext*>& contexts)
{
    return new hkRigidBodyInertiaViewer(contexts);
}

// FUNCTION PC1.2.1 0x00919D90 XB1.2.1 0x8283F2D8 PC1.2 0x00772030 PC1.1 0x0080BA60 PC1.0 0x0080B9F0 XB1.0 ?.
hkRigidBodyInertiaViewer::hkRigidBodyInertiaViewer(const hkArray<hkProcessContext*>& contexts)
    : hkWorldViewerBase(contexts)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919D40 XB1.2.1 0x8283F210 PC1.2 0x00771FB0 PC1.1 0x0080BA20 PC1.0 0x0080B990 XB1.0 ?.
void hkRigidBodyInertiaViewer::init()
{
    if (m_context)
    {
        int nw = m_context->m_worlds.getSize();
        for (int i = 0; i < nw; ++i)
        {
            addWorld(m_context->m_worlds[i]);
        }
    }
}

// FUNCTION PC1.2.1 0x00919E30 XB1.2.1 0x8283F3A0 PC1.2 0x007720D0 PC1.1 0x0080BB00 PC1.0 0x0080BA90 XB1.0 ?.
hkRigidBodyInertiaViewer::~hkRigidBodyInertiaViewer()
{
    if (m_context)
    {
        int nw = m_context->m_worlds.getSize();
        for (int i = 0; i < nw; ++i)
        {
            removeWorld(m_context->m_worlds[i]);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0091C620 XB1.2.1 ? PC1.2 F0x007749C0 PC1.1 F0x0080B920 PC1.0 F0x0080B850 XB1.0 ?.
void hkRigidBodyInertiaViewer::addWorld(hkWorld* world)
{
    world->addEntityListener(this);
    world->addWorldPostSimulationListener(this);

    const hkArray<hkSimulationIsland*>& activeIslands = world->getActiveSimulationIslands();
    for (int i = 0; i < activeIslands.getSize(); ++i)
    {
        const hkArray<hkEntity*>& entities = activeIslands[i]->m_entities;
        for (int j = 0; j < entities.getSize(); ++j)
        {
            entityAddedCallback(entities[j]);
        }
    }

    const hkArray<hkSimulationIsland*>& inactiveIslands = world->getInactiveSimulationIslands();
    for (int i = 0; i < inactiveIslands.getSize(); ++i)
    {
        const hkArray<hkEntity*>& entities = inactiveIslands[i]->m_entities;
        for (int j = 0; j < entities.getSize(); ++j)
        {
            entityAddedCallback(entities[j]);
        }
    }

    if (world->m_fixedIsland)
    {
        const hkArray<hkEntity*>& fixedEntities = world->m_fixedIsland->m_entities;
        for (int j = 0; j < fixedEntities.getSize(); ++j)
        {
            entityAddedCallback(fixedEntities[j]);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkRigidBodyInertiaViewer::removeWorld(hkWorld* world)
{
    world->removeEntityListener(this);
    world->removeWorldPostSimulationListener(this);

    const hkArray<hkSimulationIsland*>& activeIslands = world->getActiveSimulationIslands();
    for (int i = 0; i < activeIslands.getSize(); ++i)
    {
        const hkArray<hkEntity*>& entities = activeIslands[i]->m_entities;
        for (int j = 0; j < entities.getSize(); ++j)
        {
            entityRemovedCallback(entities[j]);
        }
    }

    const hkArray<hkSimulationIsland*>& inactiveIslands = world->getInactiveSimulationIslands();
    for (int i = 0; i < inactiveIslands.getSize(); ++i)
    {
        const hkArray<hkEntity*>& entities = inactiveIslands[i]->m_entities;
        for (int j = 0; j < entities.getSize(); ++j)
        {
            entityRemovedCallback(entities[j]);
        }
    }

    if (world->m_fixedIsland)
    {
        const hkArray<hkEntity*>& fixedEntities = world->m_fixedIsland->m_entities;
        for (int j = 0; j < fixedEntities.getSize(); ++j)
        {
            entityRemovedCallback(fixedEntities[j]);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkRigidBodyInertiaViewer::worldAddedCallback(hkWorld* world)
{
    addWorld(world);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkRigidBodyInertiaViewer::worldRemovedCallback(hkWorld* world)
{
    removeWorld(world);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkRigidBodyInertiaViewer::entityAddedCallback(hkEntity* entity)
{
    m_entitiesCreated.pushBack(static_cast<hkRigidBody*>(entity));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkRigidBodyInertiaViewer::entityRemovedCallback(hkEntity* entity)
{
    const int index = m_entitiesCreated.indexOf(static_cast<hkRigidBody*>(entity));
    if (index >= 0)
    {
        m_entitiesCreated.removeAt(index);
    }
}

// FUNCTION PC1.2.1 0x00919FD0 XB1.2.1 0x8283F658 PC1.2 0x00772270 PC1.1 0x0080BCA0 PC1.0 0x0080BC30 XB1.0 ?.
// FUNCTION PC1.2.1 0x00919E00 XB1.2.1 0x8283F388 PC1.2 0x007720A0 PC1.1 0x0080BAD0 PC1.0 0x0080BA60 XB1.0 ?.
// FUNCTION PC1.2.1 0x00919E10 XB1.2.1 0x8283F390 PC1.2 0x007720B0 PC1.1 0x0080BAE0 PC1.0 0x0080BA70 XB1.0 ?.
// FUNCTION PC1.2.1 0x00919E20 XB1.2.1 0x8283F398 PC1.2 0x007720C0 PC1.1 0x0080BAF0 PC1.0 0x0080BA80 XB1.0 ?.


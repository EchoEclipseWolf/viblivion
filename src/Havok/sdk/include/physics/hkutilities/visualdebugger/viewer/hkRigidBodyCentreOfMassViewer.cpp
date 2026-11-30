// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkRigidBodyCentreOfMassViewer.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkutilities/visualdebugger/viewer/hkRigidBodyCentreOfMassViewer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/hkProcessFactory.h>


// GLOBAL PC1.2.1 0x00BA8444 XB1.2.1 0x82AEC8EC PC1.2 0x00B9CE44 PC1.1 0x00B674C4 PC1.0 0x00B4D844 XB1.0 ?. Name src: OR PDB
int hkRigidBodyCentreOfMassViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091C760 XB1.2.1 0x82842D38 PC1.2 0x00774B00 PC1.1 0x0080E430 PC1.0 0x0080E380 XB1.0 ?.
void hkRigidBodyCentreOfMassViewer::postSimulationCallback(hkWorld*, const hkStepInfo&)
{
    HK_TIMER_BEGIN("hkRigidBodyCentreOfMassViewer", HK_NULL);

    const hkArray<hkRigidBody*>& entities = m_entitiesCreated;
    for (int i = 0; i < entities.getSize(); ++i)
    {
        hkRigidMotion* motion = entities[i]->getRigidMotion();
        const hkReal mass = motion->getMass();
        if (0.0f != mass)
        {
            HK_TIMER_BEGIN("getMassAndLines", HK_NULL);

            hkVector4 centreOfMass;
            centreOfMass.getQuad() = entities[i]->getRigidMotion()->m_motionState.getSweptTransform().m_centerOfMass1.getQuad();
            hkVector4 xAxis;
            hkVector4 yAxis;
            hkVector4 zAxis;
            xAxis.setAdd4(centreOfMass, entities[i]->getRigidMotion()->m_motionState.getTransform().getRotation().getColumn(0));
            yAxis.setAdd4(centreOfMass, entities[i]->getRigidMotion()->m_motionState.getTransform().getRotation().getColumn(1));
            zAxis.setAdd4(centreOfMass, entities[i]->getRigidMotion()->m_motionState.getTransform().getRotation().getColumn(2));

            HK_TIMER_END();
            HK_TIMER_BEGIN("display3lines", HK_NULL);

            m_displayHandler->displayLine(centreOfMass, xAxis, 0xffff0000, m_tag);
            m_displayHandler->displayLine(centreOfMass, yAxis, 0xff008000, m_tag);
            m_displayHandler->displayLine(centreOfMass, zAxis, 0xff0000ff, m_tag);

            HK_TIMER_END();
        }
    }

    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091CA30 XB1.2.1 0x82843148 PC1.2 F0x00772090 PC1.1 0x0080E700 PC1.0 0x0080E650 XB1.0 ?.
int hkRigidBodyCentreOfMassViewer::getProcessTag()
{
    return m_tag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091CBE0 XB1.2.1 0x82843350 PC1.2 0x00774F50 PC1.1 0x0080E8C0 PC1.0 0x0080E7F0 XB1.0 ?.
void hkRigidBodyCentreOfMassViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091CBB0 XB1.2.1 0x828432E8 PC1.2 0x00774F20 PC1.1 0x0080E890 PC1.0 0x0080E7C0 XB1.0 ?.
hkProcess* hkRigidBodyCentreOfMassViewer::create(const hkArray<hkProcessContext*>& contexts)
{
    return new hkRigidBodyCentreOfMassViewer(contexts);
}

// FUNCTION PC1.2.1 0x0091C9D0 XB1.2.1 0x828430A8 PC1.2 0x00774D70 PC1.1 0x0080E6A0 PC1.0 0x0080E5F0 XB1.0 ?.
hkRigidBodyCentreOfMassViewer::hkRigidBodyCentreOfMassViewer(const hkArray<hkProcessContext*>& contexts)
    : hkWorldViewerBase(contexts)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091CA70 XB1.2.1 0x82843170 PC1.2 0x00774E10 PC1.1 0x0080E740 PC1.0 0x0080E690 XB1.0 ?.
void hkRigidBodyCentreOfMassViewer::init()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->m_worlds.getSize(); ++i)
        {
            addWorld(m_context->m_worlds[i]);
        }
    }
}

// FUNCTION PC1.2.1 0x0091CAB0 XB1.2.1 0x828431D8 PC1.2 0x00774E50 PC1.1 0x0080E780 PC1.0 0x0080E6D0 XB1.0 ?.
hkRigidBodyCentreOfMassViewer::~hkRigidBodyCentreOfMassViewer()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->m_worlds.getSize(); ++i)
        {
            removeWorld(m_context->m_worlds[i]);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091C620 XB1.2.1 0x82842B90 PC1.2 0x007749C0 PC1.1 0x0080B920 PC1.0 0x0080B850 XB1.0 ?.
void hkRigidBodyCentreOfMassViewer::addWorld(hkWorld* world)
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
// FUNCTION PC1.2.1 0x00919C40 XB1.2.1 0x828429E8 PC1.2 0x007748C0 PC1.1 0x0080E2F0 PC1.0 0x0080E280 XB1.0 ?.
void hkRigidBodyCentreOfMassViewer::removeWorld(hkWorld* world)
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
// FUNCTION PC1.2.1 0x0091CB60 XB1.2.1 ? PC1.2 0x00774F10 PC1.1 0x0080E840 PC1.0 0x0080B9E0 XB1.0 ?.
void hkRigidBodyCentreOfMassViewer::worldAddedCallback(hkWorld* world)
{
    addWorld(world);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919D80 XB1.2.1 ? PC1.2 0x00774F00 PC1.1 0x0080E830 PC1.0 0x0080B9D0 XB1.0 ?.
void hkRigidBodyCentreOfMassViewer::worldRemovedCallback(hkWorld* world)
{
    removeWorld(world);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091CB70 XB1.2.1 ? PC1.2 0x00771FF0 PC1.1 0x0080E850 PC1.0 0x0080E780 XB1.0 ?.
void hkRigidBodyCentreOfMassViewer::entityAddedCallback(hkEntity* entity)
{
    m_entitiesCreated.pushBack(static_cast<hkRigidBody*>(entity));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091C720 XB1.2.1 ? PC1.2 0x00774AC0 PC1.1 0x0080E3F0 PC1.0 0x0080B950 XB1.0 ?.
void hkRigidBodyCentreOfMassViewer::entityRemovedCallback(hkEntity* entity)
{
    const int index = m_entitiesCreated.indexOf(static_cast<hkRigidBody*>(entity));
    if (index >= 0)
    {
        m_entitiesCreated.removeAt(index);
    }
}

// FUNCTION PC1.2.1 0x0091CC00 XB1.2.1 0x82843390 PC1.2 0x00774F70 PC1.1 0x0080E8E0 PC1.0 0x0080E810 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091CA40 XB1.2.1 0x82843158 PC1.2 0x00774DE0 PC1.1 0x0080E710 PC1.0 0x0080E660 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091CA50 XB1.2.1 0x82843160 PC1.2 F0x007720B0 PC1.1 0x0080E720 PC1.0 0x0080E670 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091CA60 XB1.2.1 0x82843168 PC1.2 0x00774E00 PC1.1 0x0080E730 PC1.0 0x0080E680 XB1.0 ?.

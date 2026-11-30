// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkConvexRadiusViewer.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkmath/linear/hkSweptTransform.h>
#include <hkutilities/visualdebugger/viewer/hkConvexRadiusBuilder.h>
#include <hkutilities/visualdebugger/viewer/hkConvexRadiusViewer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/hkProcessFactory.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>
#include <hkvisualize/type/hkColor.h>

// GLOBAL PC1.2.1 0x00BA842C XB1.2.1 0x82AEC8D4 PC1.2 0x00B9CE2C PC1.1 0x00B674AC PC1.0 0x00B4D82C XB1.0 ?. Name src: OR PDB
int hkConvexRadiusViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091B550 XB1.2.1 0x82841110 PC1.2 0x007737F0 PC1.1 0x0080D220 PC1.0 0x0080D1B0 XB1.0 ?.
void hkConvexRadiusViewer::entityRemovedCallback(hkEntity* entity)
{
    if (entity->getCollidable()->getShape() == HK_NULL)
    {
        return;
    }

    hkWorld* world = entity->getWorld();
    int worldIndex = findWorld(world);
    if (worldIndex >= 0)
    {
        WorldToEntityData* wed = m_worldEntities[worldIndex];

        hkUlong id = (hkUlong)entity->getCollidable() + 3;

        m_displayHandler->removeGeometry(id, m_tag);
        int idx = wed->entitiesCreated.indexOf(id);
        if (idx >= 0)
        {
            wed->entitiesCreated.removeAt(idx);
        }
    }
}

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A13BA0 XB1.2.1 0x82A122D8 PC1.2 0x00A03B20 PC1.1 0x009EB380 PC1.0 0x009D9D30 XB1.0 ?.
static const unsigned int HK_DEFAULT_OBJECT_COLOR = hkColor::rgbFromChars( 140, 240, 140, 140 );
// Name src: Havok.
// FUNCTION PC1.2.1 0x00A13BD0 XB1.2.1 0x82A12310 PC1.2 0x00A03FF0 PC1.1 0x009EB360 PC1.0 0x009D9D10 XB1.0 ?.
static const unsigned int HK_DEFAULT_FIXED_OBJECT_COLOR = hkColor::rgbFromChars( 70, 200, 70, 140 );

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091B6A0 XB1.2.1 0x82841598 PC1.2 0x00773A90 PC1.1 0x0080D370 PC1.0 0x0080D450 XB1.0 ?.
void hkConvexRadiusViewer::entityAddedCallback(hkEntity* entity)
{
    if (!entity->getCollidable()->getShape())
    {
        return;
    }

    hkWorld* world = entity->getWorld();
    int worldIndex = findWorld(world);
    if (worldIndex >= 0)
    {
        WorldToEntityData* worldData = m_worldEntities[worldIndex];

        hkArray<hkDisplayGeometry*> displayGeometries;
        {
            hkConvexRadiusBuilder::hkConvexRadiusBuilderEnvironment environment;
            hkConvexRadiusBuilder builder(environment);
            builder.buildDisplayGeometries(entity->getCollidable()->getShape(), displayGeometries);

            for (int i = displayGeometries.getSize() - 1; i >= 0; --i)
            {
                if (displayGeometries[i]->getType() == HK_DISPLAY_CONVEX && displayGeometries[i]->getGeometry() == HK_NULL)
                {
                    {
                        char reportBuffer[512];
                        hkOstream stream(reportBuffer, sizeof(reportBuffer), true);
                        stream << "Unable to build display geometry from hkShape geometry data";
                        hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\visualdebugger\\viewer\\hkConvexRadiusViewer.cpp", 166);
                    }
                    displayGeometries.removeAt(i);
                }
            }
        }

        if (displayGeometries.getSize() > 0)
        {
            const hkUlong displayId = (hkUlong)entity->getCollidable() + 3;
            worldData->entitiesCreated.pushBack(displayId);
            m_displayHandler->addGeometry(displayGeometries, static_cast<hkRigidMotion*>(entity->getMotion())->getTransform(), displayId, m_tag);
            if (entity->m_fixed)
            {
                m_displayHandler->setGeometryColor(HK_DEFAULT_FIXED_OBJECT_COLOR, displayId, m_tag);
            }
            else
            {
                m_displayHandler->setGeometryColor(HK_DEFAULT_OBJECT_COLOR, displayId, m_tag);
            }
        }

        for (int i = 0; i < displayGeometries.getSize(); ++i)
        {
            delete displayGeometries[i];
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091B340 XB1.2.1 0x82840EA0 PC1.2 0x007735E0 PC1.1 0x0080D010 PC1.0 0x0080CFA0 XB1.0 ?.
void hkConvexRadiusViewer::postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo)
{
    HK_TIMER_BEGIN("hkConvexRadiusViewer", HK_NULL);

    const hkReal currentTime = world->getCurrentTime();
    const hkArray<hkSimulationIsland*>& activeIslands = world->getActiveSimulationIslands();
    for (int i = 0; i < activeIslands.getSize(); ++i)
    {
        const hkArray<hkEntity*>& activeEntities = activeIslands[i]->m_entities;
        for (int j = 0; j < activeEntities.getSize(); ++j)
        {
            hkEntity* rigidBody = activeEntities[j];
            const hkUlong displayId = reinterpret_cast<hkUlong>(rigidBody) + 0x17;
            hkRigidMotion* motion = static_cast<hkRigidMotion*>(rigidBody->getMotion());
            if (currentTime == motion->getMotionState()->getSweptTransform().getBaseTime())
            {
                m_displayHandler->updateGeometry(motion->getTransform(), displayId, m_tag);
            }
            else
            {
                hkTransform transform;
                motion->approxTransformAt(currentTime, transform);
                m_displayHandler->updateGeometry(transform, displayId, m_tag);
            }
        }
    }

    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091B510 XB1.2.1 0x828410E8 PC1.2 0x007737B0 PC1.1 0x0080D1E0 PC1.0 0x0080D170 XB1.0 ?.
int hkConvexRadiusViewer::getProcessTag()
{
    return m_tag;
}

// FUNCTION PC1.2.1 0x0091B4B0 XB1.2.1 0x82841048 PC1.2 0x00773750 PC1.1 0x0080D180 PC1.0 0x0080D110 XB1.0 ?.
hkConvexRadiusViewer::hkConvexRadiusViewer(const hkArray<hkProcessContext*>& contexts)
    : hkWorldViewerBase(contexts)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091B650 XB1.2.1 0x828412C0 PC1.2 0x007738F0 PC1.1 0x0080D320 PC1.0 0x0080D2B0 XB1.0 ?.
hkProcess* hkConvexRadiusViewer::create(const hkArray<hkProcessContext*>& contexts)
{
    return new hkConvexRadiusViewer(contexts);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091B680 XB1.2.1 0x82841328 PC1.2 0x00773920 PC1.1 0x0080D350 PC1.0 0x0080D2E0 XB1.0 ?.
void hkConvexRadiusViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0091B5E0 XB1.2.1 0x82841220 PC1.2 0x00773880 PC1.1 0x0080D2B0 PC1.0 0x0080D240 XB1.0 ?.
void hkConvexRadiusViewer::removeAllGeometries(int worldIndex)
{
    WorldToEntityData* worldData = m_worldEntities[worldIndex];
    for (int i = 0; i < worldData->entitiesCreated.getSize(); i++)
    {
        m_displayHandler->removeGeometry(worldData->entitiesCreated[i], m_tag);
    }
    worldData->entitiesCreated.setSize(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091B8C0 XB1.2.1 0x82840C38 PC1.2 0x00773CC0 PC1.1 0x0080D5D0 PC1.0 0x0080D680 XB1.0 ?.
void hkConvexRadiusViewer::removeWorld(int worldIndex)
{
    m_worldEntities[worldIndex]->world->removeEntityListener(this);
    m_worldEntities[worldIndex]->world->removeWorldPostSimulationListener(this);
    removeAllGeometries(worldIndex);
    delete m_worldEntities[worldIndex];
    m_worldEntities.removeAt(worldIndex);
}

// FUNCTION PC1.2.1 0x0091B970 XB1.2.1 0x82841A20 PC1.2 0x00773D70 PC1.1 0x0080D680 PC1.0 0x0080D730 XB1.0 ?.
hkConvexRadiusViewer::~hkConvexRadiusViewer()
{
    for (int i = m_worldEntities.getSize() - 1; i >= 0; i--)
    {
        removeWorld(i);
    }
}

// FUNCTION PC1.2.1 0x0091BA40 XB1.2.1 0x82841B60 PC1.2 0x00773E40 PC1.1 0x0080D750 PC1.0 0x0080D800 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091B520 XB1.2.1 0x828410F8 PC1.2 0x007737C0 PC1.1 0x0080D1F0 PC1.0 0x0080D180 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091B530 XB1.2.1 0x82841100 PC1.2 0x007737D0 PC1.1 0x0080D200 PC1.0 0x0080D190 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091B540 XB1.2.1 0x82841108 PC1.2 0x007737E0 PC1.1 0x0080D210 PC1.0 0x0080D1A0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091BA00 XB1.2.1 0x82841B10 PC1.2 0x00773E00 PC1.1 0x0080D710 PC1.0 0x0080D7C0 XB1.0 ?.
void hkConvexRadiusViewer::worldRemovedCallback(hkWorld* world)
{
    int index = findWorld(world);
    if (index >= 0)
    {
        removeWorld(index);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091B310 XB1.2.1 ? PC1.2 0x007735B0 PC1.1 0x0080CFE0 PC1.0 0x0080CF70 XB1.0 ?.
void hkConvexRadiusViewer::inactiveEntityMovedCallback(hkEntity* entity)
{
    m_displayHandler->updateGeometry(static_cast<hkRigidMotion*>(entity->getMotion())->getTransform(), (hkUlong)entity->getCollidable() + 3, m_tag);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0091BFB0 XB1.2.1 ? PC1.2 F0x00773940 PC1.1 F0x0080DCC0 PC1.0 F0x0080D300 XB1.0 ?.
void hkConvexRadiusViewer::addWorld(hkWorld* world)
{
    world->addEntityListener(this);
    world->addWorldPostSimulationListener(this);

    WorldToEntityData* worldData = new WorldToEntityData;
    worldData->world = world;
    m_worldEntities.pushBack(worldData);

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
void hkConvexRadiusViewer::init()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->m_worlds.getSize(); ++i)
        {
            addWorld(m_context->m_worlds[i]);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkConvexRadiusViewer::worldAddedCallback(hkWorld* world)
{
    addWorld(world);
}

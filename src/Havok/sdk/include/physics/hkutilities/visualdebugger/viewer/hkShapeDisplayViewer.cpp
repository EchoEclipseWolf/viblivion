// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkShapeDisplayViewer.obj).
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkbase/string/hkString.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkutilities/visualdebugger/viewer/hkShapeDisplayViewer.h>
#include <hkutilities/visualdebugger/viewer/hkShapeDisplayBuilder.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/hkProcessFactory.h>
#include <hkvisualize/shape/hkDisplayConvex.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>
#include <hkvisualize/type/hkColor.h>

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A13BF0 XB1.2.1 0x82A12348 PC1.2 0x00A03B20 PC1.1 0x009EB330 PC1.0 0x009D9CE0 XB1.0 ?.
static const unsigned int HK_DEFAULT_OBJECT_COLOR = hkColor::rgbFromChars( 240, 240, 240, 255 );
// Name src: Havok.
// FUNCTION PC1.2.1 0x00A13C20 XB1.2.1 0x82A12380 PC1.2 0x00A03FF0 PC1.1 0x009EB3B0 PC1.0 0x009D9D60 XB1.0 ?.
static const unsigned int HK_DEFAULT_FIXED_OBJECT_COLOR = hkColor::rgbFromChars( 120, 120, 120, 255 );

// GLOBAL PC1.2.1 0x00BA8438 XB1.2.1 0x82AEC8E0 PC1.2 0x00B9CE38 PC1.1 0x00B674B8 PC1.0 0x00B4D838 XB1.0 ?. Name src: OR PDB
int hkShapeDisplayViewer::m_tag;

// static helper called by postSimulationCallback: pushes the interpolated transform of every active entity to the display handler
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091BAC0 XB1.2.1 0x82841C70 PC1.2 0x00773EC0 PC1.1 0x0080D7D0 PC1.0 0x0080D880 XB1.0 ?.
void HK_CALL hkShapeDisplayViewer::synchronizeTransforms(hkDebugDisplayHandler* displayHandler, hkWorld* world, float time)
{
    if (time < 0.0f)
    {
        time = world->getCurrentTime();
    }
    const hkArray<hkSimulationIsland*>& islands = world->getActiveSimulationIslands();
    for (int i = 0; i < islands.getSize(); ++i)
    {
        const hkArray<hkEntity*>& entities = islands[i]->m_entities;
        for (int j = 0; j < entities.getSize(); ++j)
        {
            hkEntity* entity = entities[j];
            hkUint32 id = getId(entity);
            hkRigidMotion* motion = static_cast<hkRigidMotion*>(entity->getMotion());
            const hkReal t = motion->getMotionState()->getSweptTransform().getInterpolationValue(time);
            if (hkMath::fabs(t - 1.0f) < 1.0e-5f || hkMath::fabs(hkReal(t > 10.0f)) != 0.0f)
            {
                displayHandler->updateGeometry(motion->getTransform(), id, hkShapeDisplayViewer::m_tag);
            }
            else
            {
                hkTransform transform;
                motion->approxTransformAt(time, transform);
                displayHandler->updateGeometry(transform, id, hkShapeDisplayViewer::m_tag);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091BC60 XB1.2.1 0x82841DF8 PC1.2 0x00774060 PC1.1 0x0080D970 PC1.0 0x0080DA20 XB1.0 ?.
void hkShapeDisplayViewer::postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo)
{
    HK_TIMER_BEGIN("hkShapeDisplayViewer", HK_NULL);

    if (!m_enableShapeTransformUpdate)
    {
        HK_TIMER_END();
        return;
    }

    synchronizeTransforms(m_displayHandler, world, -1.0f);

    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091BD40 XB1.2.1 0x82841F00 PC1.2 0x00774140 PC1.1 0x0080DA50 PC1.0 0x0080DB00 XB1.0 ?.
void hkShapeDisplayViewer::inactiveEntityMovedCallback(hkEntity* entity)
{
    hkUint32 id = getId(entity);
    m_displayHandler->updateGeometry(static_cast<hkRigidMotion*>(entity->getMotion())->getMotionState()->getTransform(), id, m_tag);
}

// FUNCTION PC1.2.1 0x0091BD70 XB1.2.1 0x82841F68 PC1.2 0x00774170 PC1.1 0x0080DA80 PC1.0 0x0080DB30 XB1.0 ?.
hkShapeDisplayViewer::hkShapeDisplayViewer(const hkArray<hkProcessContext*>& contexts)
    : hkWorldViewerBase(contexts), m_enableShapeTransformUpdate(true)
{
    for (int i = 0, n = contexts.getSize(); i < n; i++)
    {
        if (hkString::strCmp("ShapeDisplayViewerOptions", contexts[i]->getType()) == 0)
        {
            m_enableShapeTransformUpdate = static_cast<ShapeDisplayViewerOptions*>(contexts[i])->m_enableShapeTransformUpdate;
            break;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091BE10 XB1.2.1 0x82842070 PC1.2 0x00774210 PC1.1 0x0080DB20 PC1.0 0x0080DBD0 XB1.0 ?.
int hkShapeDisplayViewer::getProcessTag()
{
    return m_tag;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0091BEF0 XB1.2.1 0x828421B8 PC1.2 0x007742F0 PC1.1 0x0080DC00 PC1.0 0x0080DCB0 XB1.0 ?.
void hkShapeDisplayViewer::removeAllGeometries(int worldIndex)
{
    WorldToEntityData* worldData = m_worldEntities[worldIndex];
    for (int i = 0; i < worldData->entitiesCreated.getSize(); i++)
    {
        m_displayHandler->removeGeometry(worldData->entitiesCreated[i], m_tag);
    }
    worldData->entitiesCreated.setSize(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091BF60 XB1.2.1 0x82842258 PC1.2 0x00774360 PC1.1 0x0080DC70 PC1.0 0x0080DD20 XB1.0 ?.
hkProcess* hkShapeDisplayViewer::create(const hkArray<hkProcessContext*>& contexts)
{
    return new hkShapeDisplayViewer(contexts);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091BF90 XB1.2.1 0x828422C0 PC1.2 0x00774390 PC1.1 0x0080DCA0 PC1.0 0x0080DD50 XB1.0 ?.
void hkShapeDisplayViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091BFB0 XB1.2.1 0x82841368 PC1.2 0x00773940 PC1.1 0x0080DCC0 PC1.0 0x0080D300 XB1.0 ?.
void hkShapeDisplayViewer::addWorld(hkWorld* world)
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
// FUNCTION PC1.2.1 0x0091C100 XB1.2.1 ? PC1.2 0x007743B0 PC1.1 0x0080D590 PC1.0 0x0080DD70 XB1.0 ?.
void hkShapeDisplayViewer::init()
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
// FUNCTION PC1.2.1 0x0091C140 XB1.2.1 ? PC1.2 0x00773CB0 PC1.1 0x0080DE10 PC1.0 0x0080D670 XB1.0 ?.
void hkShapeDisplayViewer::worldAddedCallback(hkWorld* world)
{
    addWorld(world);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091C150 XB1.2.1 0x82842300 PC1.2 0x007743F0 PC1.1 0x0080DE20 PC1.0 0x0080DDB0 XB1.0 ?.
void hkShapeDisplayViewer::entityAddedCallback(hkEntity* entity)
{
    if (entity->getCollidable()->getShape() == HK_NULL)
    {
        return;
    }

    if (m_inStream == HK_NULL && m_outStream == HK_NULL)
    {
        const hkPropertyValue visibilityProperty = entity->getProperty(0x1234);
        if (visibilityProperty.getPtr() != HK_NULL)
        {
            return;
        }
    }

    hkWorld* world = entity->getWorld();
    int worldIndex = findWorld(world);
    if (worldIndex >= 0)
    {
        WorldToEntityData* worldData = m_worldEntities[worldIndex];

        hkInplaceArray<hkDisplayGeometry*, 8> displayGeometries;

        hkGeometry* overrideGeometry = static_cast<hkGeometry*>(entity->getProperty(0x1131).getPtr());
        if (overrideGeometry)
        {
            entity->removeProperty(0x1131);
            hkDisplayConvex* convex = new hkDisplayConvex(overrideGeometry);
            convex->getTransform().setIdentity();
            displayGeometries.pushBackUnchecked(convex);
        }
        else
        {
            hkShapeDisplayBuilder::hkShapeDisplayBuilderEnvironment environment;
            hkShapeDisplayBuilder builder(environment);
            builder.buildDisplayGeometries(entity->getCollidable()->getShape(), displayGeometries);

            for (int i = displayGeometries.getSize() - 1; i >= 0; --i)
            {
                if (displayGeometries[i]->getType() == HK_DISPLAY_CONVEX && displayGeometries[i]->getGeometry() == HK_NULL)
                {
                    {
                        char reportBuffer[512];
                        hkOstream stream(reportBuffer, sizeof(reportBuffer), true);
                        stream << "Unable to build display geometry from hkShape geometry data";
                        hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\visualdebugger\\viewer\\hkShapeDisplayViewer.cpp", 196);
                    }
                    displayGeometries.removeAt(i);
                }
            }
        }

        if (displayGeometries.getSize() > 0)
        {
            hkUint32 id = getId(entity);
            worldData->entitiesCreated.pushBack(id);

            m_displayHandler->addGeometry(displayGeometries, static_cast<hkRigidMotion*>(entity->getMotion())->getMotionState()->getTransform(), id, m_tag);

            int color = entity->getProperty(0x1130).getInt();
            if (color == 0)
            {
                color = entity->m_fixed ? HK_DEFAULT_FIXED_OBJECT_COLOR : HK_DEFAULT_OBJECT_COLOR;
            }
            m_displayHandler->setGeometryColor(color, id, m_tag);
        }

        for (int i = 0; i < displayGeometries.getSize(); ++i)
        {
            delete displayGeometries[i];
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091C470 XB1.2.1 0x828427A8 PC1.2 0x00774710 PC1.1 0x0080E140 PC1.0 0x0080E0D0 XB1.0 ?.
void hkShapeDisplayViewer::removeWorld(int worldIndex)
{
    m_worldEntities[worldIndex]->world->removeEntityListener(this);
    m_worldEntities[worldIndex]->world->removeWorldPostSimulationListener(this);
    removeAllGeometries(worldIndex);
    delete m_worldEntities[worldIndex];
    m_worldEntities.removeAt(worldIndex);
}

// FUNCTION PC1.2.1 0x0091C520 XB1.2.1 0x82842840 PC1.2 0x007747C0 PC1.1 0x0080E1F0 PC1.0 0x0080E180 XB1.0 ?.
hkShapeDisplayViewer::~hkShapeDisplayViewer()
{
    for (int i = m_worldEntities.getSize() - 1; i >= 0; i--)
    {
        removeWorld(i);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091C5B0 XB1.2.1 0x82842930 PC1.2 0x00774850 PC1.1 0x0080E280 PC1.0 0x0080E210 XB1.0 ?.
void hkShapeDisplayViewer::worldRemovedCallback(hkWorld* world)
{
    int index = findWorld(world);
    if (index >= 0)
    {
        removeWorld(index);
    }
}

// FUNCTION PC1.2.1 0x0091C5F0 XB1.2.1 0x82842980 PC1.2 0x00774890 PC1.1 0x0080E2C0 PC1.0 0x0080E250 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091BE20 XB1.2.1 0x82842080 PC1.2 0x00774220 PC1.1 0x0080DB30 PC1.0 0x0080DBE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091BE30 XB1.2.1 0x82842088 PC1.2 0x00774230 PC1.1 0x0080DB40 PC1.0 0x0080DBF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091BE40 XB1.2.1 0x82842090 PC1.2 0x00774240 PC1.1 0x0080DB50 PC1.0 0x0080DC00 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091BE50 XB1.2.1 0x82842098 PC1.2 0x00774250 PC1.1 0x0080DB60 PC1.0 0x0080DC10 XB1.0 ?.
void hkShapeDisplayViewer::entityRemovedCallback(hkEntity* entity)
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

        hkUint32 id = getId(entity);

        m_displayHandler->removeGeometry(id, m_tag);

        const int index = wed->entitiesCreated.indexOf(id);
        if (index >= 0)
        {
            wed->entitiesCreated.removeAt(index);
        }
    }
}

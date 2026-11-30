// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSweptTransformDisplayViewer.obj).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkmath/linear/hkSweptTransform.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkutilities/visualdebugger/viewer/hkSweptTransformDisplayViewer.h>
#include <hkutilities/visualdebugger/viewer/hkShapeDisplayBuilder.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/hkProcessFactory.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>
#include <hkvisualize/type/hkColor.h>

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A13B50 XB1.2.1 0x82A12268 PC1.2 0x00A03B20 PC1.1 0x009EB2E0 PC1.0 0x009D9C90 XB1.0 ?.
static const unsigned int HK_DEFAULT_SWEPT_TRANSFORM_COLOR_T0 = hkColor::rgbFromChars( 200, 200, 255,  80 );
// Name src: Havok.
// FUNCTION PC1.2.1 0x00A13B70 XB1.2.1 0x82A122A0 PC1.2 0x00A03FF0 PC1.1 0x009EB300 PC1.0 0x009D9CB0 XB1.0 ?.
static const unsigned int HK_DEFAULT_SWEPT_TRANSFORM_COLOR_T1 = hkColor::rgbFromChars( 200, 255, 200, 150 );

// GLOBAL PC1.2.1 0x00BA8420 XB1.2.1 0x82AEC8C8 PC1.2 0x00B9CE20 PC1.1 0x00B674A0 PC1.0 0x00B4D820 XB1.0 ?. Name src: OR PDB
int hkSweptTransformDisplayViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091A720 XB1.2.1 0x8283FE98 PC1.2 0x007729C0 PC1.1 0x0080C3F0 PC1.0 0x0080C380 XB1.0 ?.
// HkWorldPostSimulationListener slot.
void hkSweptTransformDisplayViewer::postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo)
{
	HK_TIMER_BEGIN("hkSweptTransformDisplayViewer", HK_NULL);

	{
		const hkArray<hkSimulationIsland*>& activeIslands = world->getActiveSimulationIslands();

		for(int i = 0; i < activeIslands.getSize(); i++)
		{
			const hkArray<hkEntity*>& activeEntities = activeIslands[i]->getEntities();
			for(int j = 0; j < activeEntities.getSize(); j++)
			{
				hkRigidBody* rigidBody = static_cast<hkRigidBody*>(activeEntities[j]);
				{
					hkTransform t0; hkSweptTransformUtil::calcTransAtT0( rigidBody->getRigidMotion()->getMotionState()->getSweptTransform(), t0 );
					hkUlong id = hkUlong( rigidBody->getCollidable() ) + 1;
					m_displayHandler->updateGeometry(t0, id, m_tag);
				}
				{
					hkTransform t1; hkSweptTransformUtil::calcTransAtT1( rigidBody->getRigidMotion()->getMotionState()->getSweptTransform(), t1 );
					hkUlong id = hkUlong( rigidBody->getCollidable() ) + 2;
					m_displayHandler->updateGeometry(t1, id, m_tag);
				}
			}
		}
	}

	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091AA70 XB1.2.1 0x828402A8 PC1.2 0x00772D10 PC1.1 0x0080C740 PC1.0 0x0080C6D0 XB1.0 ?.
int hkSweptTransformDisplayViewer::getProcessTag()
{
    return m_tag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091AAB0 XB1.2.1 0x828402D0 PC1.2 0x00772D50 PC1.1 0x0080C780 PC1.0 0x0080C710 XB1.0 ?.
void hkSweptTransformDisplayViewer::entityRemovedCallback(hkEntity* entity)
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

        hkUlong id = (hkUlong)entity->getCollidable() + 1;

        m_displayHandler->removeGeometry(id, m_tag);

        const int index = wed->entitiesCreated.indexOf(id);
        if (index >= 0)
        {
            wed->entitiesCreated.removeAt(index);
        }

        id = (hkUlong)entity->getCollidable() + 2;

        m_displayHandler->removeGeometry(id, m_tag);

        const int index2 = wed->entitiesCreated.indexOf(id);
        if (index2 >= 0)
        {
            wed->entitiesCreated.removeAt(index2);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091AC40 XB1.2.1 0x82840550 PC1.2 0x00772EE0 PC1.1 0x0080C910 PC1.0 0x0080C8A0 XB1.0 ?.
void hkSweptTransformDisplayViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091AC60 XB1.2.1 0x82840590 PC1.2 0x00772F00 PC1.1 0x0080C930 PC1.0 0x0080C8C0 XB1.0 ?.
void hkSweptTransformDisplayViewer::addWorld(hkWorld* world)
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

    const hkArray<hkEntity*>& fixedEntities = world->m_fixedIsland->m_entities;
    for (int j = 0; j < fixedEntities.getSize(); ++j)
    {
        entityAddedCallback(fixedEntities[j]);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091ADB0 XB1.2.1 0x828407B8 PC1.2 0x00773050 PC1.1 0x0080CA80 PC1.0 0x0080CA10 XB1.0 ?.
void hkSweptTransformDisplayViewer::entityAddedCallback(hkEntity* entity)
{
    if (entity->getCollidable()->getShape() == HK_NULL)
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
                        hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\visualdebugger\\viewer\\hkSweptTransformDisplayViewer.cpp", 168);
                    }
                    displayGeometries.removeAt(i);
                }
            }
        }

        if (displayGeometries.getSize() > 0 && !entity->m_fixed)
        {
            const hkUlong id0 = (hkUlong)entity->getCollidable() + 1;
            worldData->entitiesCreated.pushBack(id0);

            hkTransform t0;
            hkSweptTransformUtil::calcTransAtT0(static_cast<hkRigidMotion*>(entity->getMotion())->getMotionState()->getSweptTransform(), t0);
            hkTransform t1;
            hkSweptTransformUtil::calcTransAtT1(static_cast<hkRigidMotion*>(entity->getMotion())->getMotionState()->getSweptTransform(), t1);

            m_displayHandler->addGeometry(displayGeometries, t0, id0, m_tag);
            m_displayHandler->setGeometryColor(HK_DEFAULT_SWEPT_TRANSFORM_COLOR_T0, id0, m_tag);

            const hkUlong id1 = (hkUlong)entity->getCollidable() + 2;
            worldData->entitiesCreated.pushBack(id1);
            m_displayHandler->addGeometry(displayGeometries, t1, id1, m_tag);
            m_displayHandler->setGeometryColor(HK_DEFAULT_SWEPT_TRANSFORM_COLOR_T1, id1, m_tag);
        }

        for (int i = 0; i < displayGeometries.getSize(); ++i)
        {
            delete displayGeometries[i];
        }
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0091ABA0 XB1.2.1 0x82840448 PC1.2 0x00772E40 PC1.1 0x0080C870 PC1.0 0x0080C800 XB1.0 ?.
void hkSweptTransformDisplayViewer::removeAllGeometries(int worldIndex)
{
    WorldToEntityData* worldData = m_worldEntities[worldIndex];
    for (int i = 0; i < worldData->entitiesCreated.getSize(); i++)
    {
        m_displayHandler->removeGeometry(worldData->entitiesCreated[i], m_tag);
    }
    worldData->entitiesCreated.setSize(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091B160 XB1.2.1 0x82840C38 PC1.2 0x00773400 PC1.1 0x0080CE30 PC1.0 0x0080CDC0 XB1.0 ?.
void hkSweptTransformDisplayViewer::removeWorld(int worldIndex)
{
    m_worldEntities[worldIndex]->world->removeEntityListener(this);
    m_worldEntities[worldIndex]->world->removeWorldPostSimulationListener(this);
    removeAllGeometries(worldIndex);
    delete m_worldEntities[worldIndex];
    m_worldEntities.removeAt(worldIndex);
}

// FUNCTION PC1.2.1 0x0091B210 XB1.2.1 0x82840CD0 PC1.2 0x007734B0 PC1.1 0x0080CEE0 PC1.0 0x0080CE70 XB1.0 ?.
hkSweptTransformDisplayViewer::~hkSweptTransformDisplayViewer()
{
    for (int i = m_worldEntities.getSize() - 1; i >= 0; i--)
    {
        removeWorld(i);
    }
}

// FUNCTION PC1.2.1 0x0091B2E0 XB1.2.1 0x82840E10 PC1.2 0x00773580 PC1.1 0x0080CFB0 PC1.0 0x0080CF40 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091AAA0 XB1.2.1 0x828402C8 PC1.2 0x00772D40 PC1.1 0x0080C770 PC1.0 0x0080C700 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091A910 XB1.2.1 0x828400E0 PC1.2 0x00772BB0 PC1.1 0x0080C5E0 PC1.0 0x0080C570 XB1.0 ?.
void hkSweptTransformDisplayViewer::inactiveEntityMovedCallback(hkEntity* entity)
{
    hkTransform transform;
    hkSweptTransformUtil::calcTransAtT0(static_cast<hkRigidMotion*>(entity->getMotion())->getMotionState()->getSweptTransform(), transform);
    m_displayHandler->updateGeometry(transform, (hkUlong)entity->getCollidable() + 1, m_tag);
    hkSweptTransformUtil::calcTransAtT1(static_cast<hkRigidMotion*>(entity->getMotion())->getMotionState()->getSweptTransform(), transform);
    m_displayHandler->updateGeometry(transform, (hkUlong)entity->getCollidable() + 2, m_tag);
}

// FUNCTION PC1.2.1 0x0091AA10 XB1.2.1 0x82840208 PC1.2 0x00772CB0 PC1.1 0x0080C6E0 PC1.0 0x0080C670 XB1.0 ?.
hkSweptTransformDisplayViewer::hkSweptTransformDisplayViewer(const hkArray<hkProcessContext*>& contexts)
    : hkWorldViewerBase(contexts)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091B110 XB1.2.1 0x82840BC8 PC1.2 0x007733B0 PC1.1 0x0080CDE0 PC1.0 0x0080CD70 XB1.0 ?.
void hkSweptTransformDisplayViewer::init()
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
// FUNCTION PC1.2.1 0x0091B150 XB1.2.1 0x82840C30 PC1.2 0x007733F0 PC1.1 0x0080CE20 PC1.0 0x0080CDB0 XB1.0 ?.
void hkSweptTransformDisplayViewer::worldAddedCallback(hkWorld* world)
{
    addWorld(world);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091B2A0 XB1.2.1 0x82840DC0 PC1.2 0x00773540 PC1.1 0x0080CF70 PC1.0 0x0080CF00 XB1.0 ?.
void hkSweptTransformDisplayViewer::worldRemovedCallback(hkWorld* world)
{
    int index = findWorld(world);
    if (index >= 0)
    {
        removeWorld(index);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091AC10 XB1.2.1 0x828404E8 PC1.2 0x00772EB0 PC1.1 0x0080C8E0 PC1.0 0x0080C870 XB1.0 ?.
hkProcess* hkSweptTransformDisplayViewer::create(const hkArray<hkProcessContext*>& contexts)
{
    return new hkSweptTransformDisplayViewer(contexts);
}
// FUNCTION PC1.2.1 0x0091AA80 XB1.2.1 0x828402B8 PC1.2 0x00772D20 PC1.1 0x0080C750 PC1.0 0x0080C6E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0091AA90 XB1.2.1 0x828402C0 PC1.2 0x00772D30 PC1.1 0x0080C760 PC1.0 0x0080C6F0 XB1.0 ?.

// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/entity/hkentity.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/action/hkAction.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkEntityActivationListener.h>
#include <hkdynamics/entity/hkEntityDeactivator.h>
#include <hkdynamics/entity/hkEntityListener.h>
#include <hkdynamics/entity/util/hkEntityCallbackUtil.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A6300 XB1.2.1 ? PC1.2 0x006FE690 PC1.1 0x0073FA50 PC1.0 0x0073FBE0 XB1.0 ?.
void hkEntity::removeEntityListener(hkEntityListener* listener)
{
    int index = m_entityListeners.indexOf(listener);
    m_entityListeners.m_data[index] = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A6350 XB1.2.1 ? PC1.2 0x006FE6E0 PC1.1 0x0073FAA0 PC1.0 0x0073FC30 XB1.0 ?.
void hkEntity::removeEntityActivationListener(
    hkEntityActivationListener* listener)
{
    int index = m_activationListeners.indexOf(listener);
    m_activationListeners.m_data[index] = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A63A0 XB1.2.1 ? PC1.2 0x006FE730 PC1.1 0x0073FAF0 PC1.0 0x0073FC80 XB1.0 ?.
void hkEntity::removeCollisionListener(hkCollisionListener* listener)
{
    int index = m_collisionListeners.indexOf(listener);
    m_collisionListeners.m_data[index] = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A6550 XB1.2.1 ? PC1.2 0x006FE8E0 PC1.1 0x0073FCA0 PC1.0 0x0073FE30 XB1.0 ?.
void hkEntity::addEntityListener(hkEntityListener* listener)
{
    int empty = m_entityListeners.indexOf(static_cast<hkEntityListener*>(0));
    if (empty >= 0)
    {
        m_entityListeners.m_data[empty] = listener;
        return;
    }
    m_entityListeners.pushBack(listener);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A65C0 XB1.2.1 ? PC1.2 0x006FE950 PC1.1 0x0073FD10 PC1.0 0x0073FEA0 XB1.0 ?.
void hkEntity::addEntityActivationListener(hkEntityActivationListener* listener)
{
    int empty = m_activationListeners.indexOf(
        static_cast<hkEntityActivationListener*>(0));
    if (empty >= 0)
    {
        m_activationListeners.m_data[empty] = listener;
        return;
    }
    m_activationListeners.pushBack(listener);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A6630 XB1.2.1 ? PC1.2 0x006FE9C0 PC1.1 0x0073FD80 PC1.0 0x0073FF10 XB1.0 ?.
void hkEntity::addCollisionListener(hkCollisionListener* listener)
{
    int empty = m_collisionListeners.indexOf(static_cast<hkCollisionListener*>(0));
    if (empty >= 0)
    {
        m_collisionListeners.m_data[empty] = listener;
        return;
    }
    m_collisionListeners.pushBack(listener);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A6460 XB1.2.1 0x827B04F0 PC1.2 0x006FE7F0 PC1.1 0x0073FBB0 PC1.0 0x0073FD40 XB1.0 ?.
void hkEntity::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("Entity", hkStatisticsCollector::MEMORY_INSTANCE,
                           this);
    hkWorldObject::calcStatistics(collector);
    collector->addChildObject("Motion", hkStatisticsCollector::MEMORY_ENGINE,
                              m_motion);
    collector->addChildObject("Deactivator",
                              hkStatisticsCollector::MEMORY_ENGINE,
                              m_deactivator);

    if ((m_collisionListeners.m_capacityAndFlags & 0x80000000) == 0)
    {
        collector->addChunk("CollisionListnr",
                            hkStatisticsCollector::MEMORY_ENGINE,
                            m_collisionListeners.m_data,
                            m_collisionListeners.m_size * sizeof(void*),
                            (m_collisionListeners.m_capacityAndFlags & 0x3fffffff)
                                * sizeof(void*));
    }
    if ((m_activationListeners.m_capacityAndFlags & 0x80000000) == 0)
    {
        collector->addChunk("ActLstnrPtrs",
                            hkStatisticsCollector::MEMORY_ENGINE,
                            m_activationListeners.m_data,
                            m_activationListeners.m_size * sizeof(void*),
                            (m_activationListeners.m_capacityAndFlags & 0x3fffffff)
                                * sizeof(void*));
    }
    if ((m_entityListeners.m_capacityAndFlags & 0x80000000) == 0)
    {
        collector->addChunk("ListenerPtrs.",
                            hkStatisticsCollector::MEMORY_ENGINE,
                            m_entityListeners.m_data,
                            m_entityListeners.m_size * sizeof(void*),
                            (m_entityListeners.m_capacityAndFlags & 0x3fffffff)
                                * sizeof(void*));
    }
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A62C0 XB1.2.1 0x827B02D0 PC1.2 0x006FE650 PC1.1 0x0073FA10 PC1.0 0x0073FBA0 XB1.0 ?.
void hkEntity::setDeactivator(hkEntityDeactivator* deactivator)
{
    if (deactivator)
        deactivator->addReference();
    if (m_deactivator)
        m_deactivator->removeReference();
    m_deactivator = deactivator;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A63F0 XB1.2.1 0x827B0368 PC1.2 0x006FE780 PC1.1 0x0073FB40 PC1.0 0x0073FCD0 XB1.0 ?.
hkBool hkEntity::isActive() const
{
    if (!m_simulationIsland)
        return false;
    return m_simulationIsland->isActive();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A6410 XB1.2.1 0x82224E28 PC1.2 0x006FE7A0 PC1.1 0x0073FB60 PC1.0 0x0073FCF0 XB1.0 ?.
void hkEntity::activate()
{
    if (m_simulationIsland && m_simulationIsland->isActive())
    {
        return;
    }
    if (m_fixed)
    {
        return;
    }
    if (m_world)
    {
        hkWorldOperationUtil::markIslandActive(m_world, m_simulationIsland);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A6440 XB1.2.1 ? PC1.2 0x006FE7D0 PC1.1 0x0073FB90 PC1.0 0x0073FD20 XB1.0 ?.
void hkEntity::deactivate()
{
    if (m_simulationIsland && m_simulationIsland->isActive())
    {
        hkWorldOperationUtil::markIslandInactive(m_world, m_simulationIsland);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkMaterial::hkMaterial(hkFinishLoadedObjectFlag)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A6740 XB1.2.1 0x827B09B0 PC1.2 0x006FEAD0 PC1.1 0x0073FE90 PC1.0 0x00740020 XB1.0 ?.
hkEntity::hkEntity(hkFinishLoadedObjectFlag flag)
	: hkWorldObject(flag), m_material(flag)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A6850 XB1.2.1 0x827B0A90 PC1.2 0x006FEBE0 PC1.1 0x0073FFA0 PC1.0 0x00740130 XB1.0 ?.
hkEntity::hkEntity(const hkShape* shape)
	: hkWorldObject(shape, BROAD_PHASE_ENTITY)
{
	m_storageIndex = 0xffff;
	m_simulationIsland = HK_NULL;
	m_deactivator = HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A6AB0 XB1.2.1 0x827B0D88 PC1.2 0x006FEE40 PC1.1 0x00740200 PC1.0 0x00740390 XB1.0 ?.
void hkEntity::deallocateInternalArrays()
{
	if (m_collidable.m_collisionEntries.m_size == 0)
		m_collidable.m_collisionEntries.clearAndDeallocate();
	if (m_constraintsMaster.m_size == 0)
		m_constraintsMaster.clearAndDeallocate();
	if (m_constraintsSlave.m_size == 0)
		m_constraintsSlave.clearAndDeallocate();
	if (m_constraintRuntime.m_size == 0)
		m_constraintRuntime.clearAndDeallocate();
	{
		hkBool allNull = true;
		for (int i = 0; i < m_collisionListeners.getSize(); i++)
		{
			if (m_collisionListeners[i] != HK_NULL)
			{
				allNull = false;
				break;
			}
		}
		if (allNull)
		{
			m_collisionListeners.clearAndDeallocate();
		}
	}
	{
		hkBool allNull = true;
		for (int i = 0; i < m_activationListeners.getSize(); i++)
		{
			if (m_activationListeners[i] != HK_NULL)
			{
				allNull = false;
				break;
			}
		}
		if (allNull)
		{
			m_activationListeners.clearAndDeallocate();
		}
	}
	{
		hkBool allNull = true;
		for (int i = 0; i < m_entityListeners.getSize(); i++)
		{
			if (m_entityListeners[i] != HK_NULL)
			{
				allNull = false;
				break;
			}
		}
		if (allNull)
		{
			m_entityListeners.clearAndDeallocate();
		}
	}
	{
		hkBool allNull = true;
		for (int i = 0; i < m_actions.getSize(); i++)
		{
			if (m_actions[i] != HK_NULL)
			{
				allNull = false;
				break;
			}
		}
		if (allNull)
		{
			m_actions.clearAndDeallocate();
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A6900 XB1.2.1 0x827B0B58 PC1.2 0x006FEC90 PC1.1 0x00740050 PC1.0 0x007401E0 XB1.0 ?.
hkEntity::~hkEntity()
{
	hkEntityCallbackUtil::fireEntityDeleted(this);
	if (m_deactivator)
	{
		m_deactivator->removeReference();
	}
}

// FUNCTION PC1.2.1 0x008A6E10 XB1.2.1 0x827B1230 PC1.2 0x006FF1A0 PC1.1 0x00740560 PC1.0 0x007406F0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
class hkMotionState * hkEntity::getMotionState(void)
{
    return 0;
}

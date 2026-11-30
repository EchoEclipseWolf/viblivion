// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkUnaryAction.obj).

#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkWorld.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5750 XB1.2.1 0x82811758 PC1.2 0x0074D970 PC1.1 0x007DC5A0 PC1.0 0x007DC550 XB1.0 ?.
hkUnaryAction::hkUnaryAction(hkEntity* entity, hkUint32 userData)
	: hkAction(userData), m_entity(entity)
{
	if (m_entity != HK_NULL)
	{
		m_entity->addReference();
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008F5790 XB1.2.1 ? PC1.2 F0x0073FDA0 PC1.1 F0x007DC5E0 PC1.0 F0x007B50F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F5790 XB1.2.1 0x82870CC0 PC1.2 0x0073FDA0 PC1.1 0x007DC5E0 PC1.0 0x007B50F0 XB1.0 ?.
void hkUnaryAction::entityRemovedCallback(hkEntity* entity)
{
	if (m_world != HK_NULL)
	{
		m_world->removeActionImmediately(this);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F57B0 XB1.2.1 ? PC1.2 0x0074D9B0 PC1.1 0x007DC600 PC1.0 0x007DC590 XB1.0 ?.
hkUnaryAction::~hkUnaryAction()
{
	if (m_entity != HK_NULL)
	{
		m_entity->removeReference();
		m_entity = HK_NULL;
	}
}

// FUNCTION PC1.2.1 0x008F57E0 XB1.2.1 0x828574A0 PC1.2 0x0074D9E0 PC1.1 0x007DC630 PC1.0 0x007DC5C0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5830 XB1.2.1 0x82811818 PC1.2 0x0074DA30 PC1.1 0x007DC680 PC1.0 0x007DC610 XB1.0 ?.
void hkUnaryAction::getEntities(hkArray<hkEntity*>& entitiesOut)
{
	entitiesOut.pushBack(m_entity);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E7BD0 XB1.2.1 0x82870CD8 PC1.2 0x0073FDC0 PC1.1 0x007B51C0 PC1.0 0x007B5110 XB1.0 ?.
void hkUnaryAction::setEntity(hkEntity* entity)
{
	if (m_entity != HK_NULL)
	{
		if (m_world != HK_NULL)
		{
			m_world->detachActionFromEntity(this, m_entity);
		}
		m_entity->removeReference();
		m_entity = HK_NULL;
	}
	m_entity = entity;
	m_entity->addReference();
	if (m_world != HK_NULL)
	{
		m_world->attachActionToEntity(this, m_entity);
	}
}

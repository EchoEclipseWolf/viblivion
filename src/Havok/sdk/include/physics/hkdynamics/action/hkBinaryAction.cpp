// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkBinaryAction.obj).

#include <hkdynamics/action/hkBinaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkWorld.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E7B70 XB1.2.1 0x82870C48 PC1.2 0x0073FD40 PC1.1 0x007B5160 PC1.0 0x007B5090 XB1.0 ?.
hkBinaryAction::hkBinaryAction(hkEntity* entityA, hkEntity* entityB, hkUint32 userData)
	: hkAction(userData), m_entityA(entityA), m_entityB(entityB)
{
	if (entityB || entityA)
	{
		_referenceBodies();
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E7C20 XB1.2.1 0x82870D60 PC1.2 0x0073FE10 PC1.1 0x007B5210 PC1.0 0x007B5160 XB1.0 ?.
void hkBinaryAction::setEntityB(hkEntity* entityB)
{
	if (m_entityB)
	{
		if (m_world)
		{
			m_world->detachActionFromEntity(this, m_entityB);
		}
		m_entityB->removeReference();
		m_entityB = HK_NULL;
	}
	m_entityB = entityB;
	m_entityB->addReference();
	if (m_world)
	{
		m_world->attachActionToEntity(this, m_entityB);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E7C70 XB1.2.1 ? PC1.2 0x0073FE60 PC1.1 0x007B5260 PC1.0 0x007B51B0 XB1.0 ?.
hkBinaryAction::~hkBinaryAction()
{
	if (m_entityA)
	{
		m_entityA->removeReference();
		m_entityA = HK_NULL;
	}
	if (m_entityB)
	{
		m_entityB->removeReference();
		m_entityB = HK_NULL;
	}
}

// FUNCTION PC1.2.1 0x008E7CB0 XB1.2.1 ? PC1.2 0x0073FEA0 PC1.1 0x007B52A0 PC1.0 0x007B51F0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E7D10 XB1.2.1 0x82870E60 PC1.2 0x0073FF00 PC1.1 0x007B5300 PC1.0 0x007B5250 XB1.0 ?.
void hkBinaryAction::getEntities(hkArray<hkEntity*>& entitiesOut)
{
	entitiesOut.pushBack(m_entityA);
	entitiesOut.pushBack(m_entityB);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008E7BD0 XB1.2.1 ? PC1.2 F0x0073FDC0 PC1.1 F0x007B51C0 PC1.0 F0x007B5110 XB1.0 ?.
void hkBinaryAction::setEntityA(hkEntity* entityA)
{
    if (m_entityA != HK_NULL)
    {
        m_entityA->removeReference();
    }
    m_entityA = entityA;
    m_entityA->addReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008F5790 XB1.2.1 ? PC1.2 F0x0073FDA0 PC1.1 F0x007DC5E0 PC1.0 F0x007B50F0 XB1.0 ?.
void hkBinaryAction::entityRemovedCallback(hkEntity* entity)
{
	if (m_world != HK_NULL)
	{
		m_world->removeActionImmediately(this);
	}
}

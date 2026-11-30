// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkMousePickingViewer.obj).

#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkutilities/visualdebugger/viewer/hkMousePickingViewer.h>
#include <hkvisualize/hkProcessFactory.h>
#include <hkvisualize/serialize/hkDisplaySerializeIStream.h>

static hkUint8 commands[] =
{
    hkMousePickingViewer::HK_PICK_OBJECT,
    hkMousePickingViewer::HK_DRAG_OBJECT,
    hkMousePickingViewer::HK_RELEASE_OBJECT
};

// GLOBAL PC1.2.1 0x00BA8414 XB1.2.1 ? PC1.2 0x00B9CE14 PC1.1 0x00B67494 PC1.0 0x00B4D814 XB1.0 ?. Name src: OR PDB
int hkMousePickingViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918E60 XB1.2.1 ? PC1.2 0x007711A0 PC1.1 0x0080AB70 PC1.0 0x0080AA70 XB1.0 ?.
int hkMousePickingViewer::getProcessTag()
{
    return m_tag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918E70 XB1.2.1 ? PC1.2 0x007711B0 PC1.1 0x0080AB80 PC1.0 0x0080AA80 XB1.0 ?.
void hkMousePickingViewer::getConsumableCommands(hkUint8*& outCommands, int& numCommands)
{
    outCommands = commands;
    numCommands = 3;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919030 XB1.2.1 0x8283E230 PC1.2 0x00771370 PC1.1 0x0080AD40 PC1.0 0x0080AC40 XB1.0 ?.
void hkMousePickingViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8283DF60 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline hkMousePickingViewer::hkMousePickingViewer(const hkArray<hkProcessContext*>& contexts)
    : hkWorldViewerBase(contexts)
{
    m_currentWorld = HK_NULL;
    m_mouseSpring = HK_NULL;
    m_mouseSpringMaxRelativeForce = 1000.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918FE0 XB1.2.1 0x8283E1C8 PC1.2 0x00771320 PC1.1 0x0080ACF0 PC1.0 0x0080ABF0 XB1.0 ?.
hkProcess* hkMousePickingViewer::create(const hkArray<hkProcessContext*>& contexts)
{
    return new hkMousePickingViewer(contexts);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00918E90 XB1.2.1 0x8283DFF8 PC1.2 0x007711D0 PC1.1 0x0080ABA0 PC1.0 0x0080AAA0 XB1.0 ?.
hkBool hkMousePickingViewer::pickObject(hkUint64 id, const hkVector4& worldPosition)
{
	if ((id & 0x03) == 0x03)
	{
		id &= ~0x03;
	}
	else if ((id % 4) != 0)
	{
		return false;
	}

	hkCollidable* col = reinterpret_cast<hkCollidable*>((hkUlong)id);
	hkRigidBody* rb = hkGetRigidBody(col);
	if (rb)
	{
		m_currentWorld = rb->getWorld();
		if (rb && !rb->isFixed() && rb->getWorld() == m_currentWorld)
		{
			hkVector4 positionAinA;
			positionAinA.setTransformedInversePos(rb->getTransform(), worldPosition);

			const hkReal springDamping = 0.5f;
			const hkReal springElasticity = 0.3f;
			const hkReal objectDamping = 0.95f;
			m_mouseSpring = new hkMouseSpringAction(positionAinA, worldPosition, springDamping, springElasticity, objectDamping, rb);
			m_mouseSpring->setMaxRelativeForce(m_mouseSpringMaxRelativeForce);
			m_currentWorld->addAction(m_mouseSpring);
			return true;
		}
	}
	return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918F80 XB1.2.1 0x8283E120 PC1.2 0x007712C0 PC1.1 0x0080AC90 PC1.0 0x0080AB90 XB1.0 ?.
void hkMousePickingViewer::releaseObject()
{
    if (m_mouseSpring != HK_NULL)
    {
        if (m_mouseSpring->getWorld())
        {
            m_currentWorld->removeAction(m_mouseSpring);
            m_mouseSpring->getEntity()->activate();
        }
        m_mouseSpring->removeReference();
        m_mouseSpring = HK_NULL;
    }
    m_currentWorld = HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919070 XB1.2.1 0x8283E2E0 PC1.2 0x007713B0 PC1.1 0x0080AD80 PC1.0 0x0080AC80 XB1.0 ?.
void hkMousePickingViewer::consumeCommand(hkUint8 command)
{
    switch (command)
    {
    case HK_PICK_OBJECT:
        {
            hkVector4 worldPosition;
            m_inStream->readQuadVector4(worldPosition);
            hkUint64 id;
            m_inStream->readArrayGeneric(&id, 8, 1);
            if (m_inStream->isOk())
            {
                pickObject(id, worldPosition);
            }
        }
        break;
    case HK_DRAG_OBJECT:
        {
            hkVector4 newWorldPosition;
            m_inStream->readQuadVector4(newWorldPosition);
            if (m_inStream->isOk() && m_mouseSpring)
            {
                m_mouseSpring->setMousePosition(newWorldPosition);
            }
        }
        break;
    case HK_RELEASE_OBJECT:
        releaseObject();
        break;
    }
}
// FUNCTION PC1.2.1 0x00919130 XB1.2.1 0x8283E3D8 PC1.2 0x00771470 PC1.1 0x0080AE40 PC1.0 0x0080AD40 XB1.0 ?.
// FUNCTION PC1.2.1 0x00918FD0 XB1.2.1 0x8283E1C0 PC1.2 0x00771310 PC1.1 0x0080ACE0 PC1.0 0x0080ABE0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00919050 XB1.2.1 0x8283E270 PC1.2 0x00771390 PC1.1 0x0080AD60 PC1.0 0x0080AC60 XB1.0 ?.
void hkMousePickingViewer::worldRemovedCallback(hkWorld* world)
{
    if (world == m_currentWorld)
    {
        releaseObject();
    }
}

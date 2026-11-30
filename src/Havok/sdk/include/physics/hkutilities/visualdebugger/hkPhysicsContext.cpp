// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkutilities/visualdebugger/hkphysicscontext.h).

#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/world/hkPhysicsSystem.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkutilities/visualdebugger/hkPhysicsContext.h>
#include <hkutilities/visualdebugger/viewer/hkBroadphaseViewer.h>
#include <hkutilities/visualdebugger/viewer/hkContactPointViewer.h>
#include <hkutilities/visualdebugger/viewer/hkConvexRadiusViewer.h>
#include <hkutilities/visualdebugger/viewer/collide/hkForcedContactPointViewer.h>
#include <hkutilities/visualdebugger/viewer/hkShapeDisplayViewer.h>
#include <hkutilities/visualdebugger/viewer/hkConstraintViewer.h>
#include <hkutilities/visualdebugger/viewer/hkPhantomDisplayViewer.h>
#include <hkutilities/visualdebugger/viewer/hkRigidBodyCentreOfMassViewer.h>
#include <hkutilities/visualdebugger/viewer/hkRigidBodyInertiaViewer.h>
#include <hkutilities/visualdebugger/viewer/hkSimulationIslandViewer.h>
#include <hkutilities/visualdebugger/viewer/hkSweptTransformDisplayViewer.h>
#include <hkutilities/visualdebugger/viewer/hkWorldMemoryViewer.h>
#include <hkutilities/visualdebugger/viewer/hkMousePickingViewer.h>
#include <hkvisualize/hkVisualDebugger.h>
#include <hkvisualize/hkProcessContext.h>

extern const hkClass hkConstraintInstanceClass;   // 0xBA84AC
extern const hkClass hkEntityClass;   // 0xBA8464
extern const hkClass hkPhantomClass;   // 0xBA8488
extern const hkClass hkActionClass;   // 0xBA84D0

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAF80 XB1.2.1 0x827DF970 PC1.2 0x00723240 PC1.1 0x0079BC10 PC1.0 0x0079BE80 XB1.0 ?.
void hkPhysicsContext::setOwner(hkVisualDebugger* owner)
{
    if (m_owner != 0)
    {
        for (int i = 0; i < m_worlds.m_size; i++) removeFromInspection(m_worlds.m_data[i]);
    }
    m_owner = owner;
    if (owner != 0)
    {
        for (int i = 0; i < m_worlds.m_size; i++) addForInspection(m_worlds.m_data[i]);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAFF0 XB1.2.1 0x827DFA20 PC1.2 0x007232B0 PC1.1 0x0079BC80 PC1.0 0x0079BEF0 XB1.0 ?.
void hkPhysicsContext::removeWorld(hkWorld* world)
{
    int index = m_worlds.indexOf(world);
    if (index >= 0)
    {
        world->removeWorldDeletionListener(this);
        for (int i = 0; i < m_addListeners.m_size; i++) m_addListeners.m_data[i]->worldRemovedCallback(world);
        m_worlds.removeAt(index);
        removeFromInspection(world);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAF40 XB1.2.1 ? PC1.2 0x00723200 PC1.1 0x0079BBD0 PC1.0 0x0079BE40 XB1.0 ?.
void hkPhysicsContext::removeWorldAddedListener(hkPhysicsContextWorldListener* listener)
{
    int index = m_addListeners.indexOf(listener);
    if (index >= 0) m_addListeners.removeAt(index);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAD40 XB1.2.1 0x827DF568 PC1.2 0x00723000 PC1.1 0x0079B9D0 PC1.0 0x0079BC40 XB1.0 ?.
void hkPhysicsContext::addForInspection(hkWorld* world)
{
    if (m_owner == 0) return;
    world->addEntityListener(this);
    world->addPhantomListener(this);
    world->addActionListener(this);
    world->addConstraintListener(this);
    hkPhysicsSystem* objects = world->getWorldAsOneSystem();
    hkEntityListener* entityListener = this;
    hkPhantomListener* phantomListener = this;
    hkActionListener* actionListener = this;
    hkConstraintListener* constraintListener = this;
    for (int i = 0; i < objects->m_rigidBodies.m_size; i++) entityListener->entityAddedCallback(objects->m_rigidBodies.m_data[i]);
    for (int i = 0; i < objects->m_phantoms.m_size; i++) phantomListener->phantomAddedCallback(objects->m_phantoms.m_data[i]);
    for (int i = 0; i < objects->m_actions.m_size; i++) actionListener->actionAddedCallback(objects->m_actions.m_data[i]);
    for (int i = 0; i < objects->m_constraints.m_size; i++) constraintListener->constraintAddedCallback(objects->m_constraints.m_data[i]);
    objects->removeReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAE40 XB1.2.1 0x827DF738 PC1.2 0x00723100 PC1.1 0x0079BAD0 PC1.0 0x0079BD40 XB1.0 ?.
void hkPhysicsContext::removeFromInspection(hkWorld* world)
{
    if (m_owner == 0) return;
    world->removeEntityListener(this);
    world->removePhantomListener(this);
    world->removeActionListener(this);
    world->removeConstraintListener(this);
    hkPhysicsSystem* objects = world->getWorldAsOneSystem();
    hkEntityListener* entityListener = this;
    hkPhantomListener* phantomListener = this;
    hkActionListener* actionListener = this;
    hkConstraintListener* constraintListener = this;
    for (int i = 0; i < objects->m_rigidBodies.m_size; i++) entityListener->entityRemovedCallback(objects->m_rigidBodies.m_data[i]);
    for (int i = 0; i < objects->m_phantoms.m_size; i++) phantomListener->phantomRemovedCallback(objects->m_phantoms.m_data[i]);
    for (int i = 0; i < objects->m_actions.m_size; i++) actionListener->actionRemovedCallback(objects->m_actions.m_data[i]);
    for (int i = 0; i < objects->m_constraints.m_size; i++) constraintListener->constraintRemovedCallback(objects->m_constraints.m_data[i]);
    objects->removeReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CB220 XB1.2.1 0x827DFDD8 PC1.2 0x007234E0 PC1.1 0x0079BEA0 PC1.0 0x0079C110 XB1.0 ?.
hkPhysicsContext::hkPhysicsContext() {}

// FUNCTION PC1.2.1 0x008CB330 XB1.2.1 0x827DFF30 PC1.2 0x007235F0 PC1.1 0x0079BFB0 PC1.0 0x0079C220 XB1.0 ?.
hkPhysicsContext::~hkPhysicsContext()
{
    for (int i = m_worlds.m_size - 1; i >= 0; i--)
        removeWorld(m_worlds.m_data[i]);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CB2C0 XB1.2.1 0x827DFEF0 PC1.2 0x00723580 PC1.1 0x0079BF40 PC1.0 0x0079C1B0 XB1.0 ?.
const char* hkPhysicsContext::getType()
{
    return "Physics";
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CACA0 XB1.2.1 0x827DF438 PC1.2 0x00722F60 PC1.1 0x0079B930 PC1.0 0x0079BBA0 XB1.0 ?.
void hkPhysicsContext::constraintAddedCallback(hkConstraintInstance* constraint)
{
	if (m_owner)
	{
		hkConstraintData* data = constraint->getData();
		if (data && data->getType() != 0xb)
		{
			m_owner->addTrackedObject(constraint, hkConstraintInstanceClass, "Constraints");
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CB110 XB1.2.1 0x827DFC10 PC1.2 0x007233D0 PC1.1 0x0079BDA0 PC1.0 0x0079C010 XB1.0 ?.
void hkPhysicsContext::worldDeletedCallback(hkWorld* world)
{
	removeWorld(world);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAC40 XB1.2.1 0x827DF3B8 PC1.2 0x00722F00 PC1.1 0x0079B8D0 PC1.0 0x0079BB40 XB1.0 ?.
void hkPhysicsContext::entityAddedCallback(hkEntity* entity)
{
	if (m_owner)
	{
		m_owner->addTrackedObject(entity, hkEntityClass, "Entities");
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAC60 XB1.2.1 0x827DF3E0 PC1.2 0x00722F20 PC1.1 0x0079B8F0 PC1.0 0x0079BB60 XB1.0 ?.
void hkPhysicsContext::entityRemovedCallback(hkEntity* entity)
{
	if (m_owner)
	{
		m_owner->removeTrackedObject(entity);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAC70 XB1.2.1 0x827DF3F8 PC1.2 0x00722F30 PC1.1 0x0079B900 PC1.0 0x0079BB70 XB1.0 ?.
void hkPhysicsContext::phantomAddedCallback(hkPhantom* phantom)
{
	if (m_owner)
	{
		m_owner->addTrackedObject(phantom, hkPhantomClass, "Phantoms");
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAC90 XB1.2.1 0x827DF420 PC1.2 0x00722F50 PC1.1 0x0079B920 PC1.0 0x0079BB90 XB1.0 ?.
void hkPhysicsContext::phantomRemovedCallback(hkPhantom* phantom)
{
	if (m_owner)
	{
		m_owner->removeTrackedObject(phantom);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CACE0 XB1.2.1 0x827DF4B8 PC1.2 0x00722FA0 PC1.1 0x0079B970 PC1.0 0x0079BBE0 XB1.0 ?.
void hkPhysicsContext::constraintRemovedCallback(hkConstraintInstance* constraint)
{
	if (m_owner)
	{
		hkConstraintData* data = constraint->getData();
		if (data && data->getType() != 0xb)
		{
			m_owner->removeTrackedObject(constraint);
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAD10 XB1.2.1 0x827DF528 PC1.2 0x00722FD0 PC1.1 0x0079B9A0 PC1.0 0x0079BC10 XB1.0 ?.
void hkPhysicsContext::actionAddedCallback(hkAction* action)
{
	if (m_owner)
	{
		m_owner->addTrackedObject(action, hkActionClass, "Actions");
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAD30 XB1.2.1 0x827DF550 PC1.2 0x00722FF0 PC1.1 0x0079B9C0 PC1.0 0x0079BC30 XB1.0 ?.
void hkPhysicsContext::actionRemovedCallback(hkAction* action)
{
	if (m_owner)
	{
		m_owner->removeTrackedObject(action);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CB070 XB1.2.1 0x827DFB10 PC1.2 0x00723330 PC1.1 0x0079BD00 PC1.0 0x0079BF70 XB1.0 ?.
void hkPhysicsContext::addWorld(hkWorld* newWorld)
{
	if (m_worlds.indexOf(newWorld) >= 0)
	{
		return;
	}
	newWorld->addWorldDeletionListener(this);
	m_worlds.pushBack(newWorld);
	for (int i = 0; i < m_addListeners.getSize(); ++i)
	{
		m_addListeners[i]->worldAddedCallback(newWorld);
	}
	addForInspection(newWorld);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CB120 XB1.2.1 0x827DFC18 PC1.2 0x007233E0 PC1.1 0x0079BDB0 PC1.0 0x0079C020 XB1.0 ?.
void hkPhysicsContext::addWorldAddedListener(hkPhysicsContextWorldListener* cb)
{
	if (m_addListeners.indexOf(cb) < 0)
	{
		m_addListeners.pushBack(cb);
	}
}

// FUNCTION PC1.2.1 0x008CB420 XB1.2.1 0x827E0098 PC1.2 0x007236E0 PC1.1 0x0079C0A0 PC1.0 0x0079C310 XB1.0 ?.
// FUNCTION PC1.2.1 0x008CB2D0 XB1.2.1 0x827DFF00 PC1.2 0x00723590 PC1.1 0x0079BF50 PC1.0 0x0079C1C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008CB2E0 XB1.2.1 0x827DFF08 PC1.2 0x007235A0 PC1.1 0x0079BF60 PC1.0 0x0079C1D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008CB2F0 XB1.2.1 0x827DFF10 PC1.2 0x007235B0 PC1.1 0x0079BF70 PC1.0 0x0079C1E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008CB300 XB1.2.1 0x827DFF18 PC1.2 0x007235C0 PC1.1 0x0079BF80 PC1.0 0x0079C1F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008CB310 XB1.2.1 0x827DFF20 PC1.2 0x007235D0 PC1.1 0x0079BF90 PC1.0 0x0079C200 XB1.0 ?.
// FUNCTION PC1.2.1 0x008CB320 XB1.2.1 0x827DFF28 PC1.2 0x007235E0 PC1.1 0x0079BFA0 PC1.0 0x0079C210 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CABF0 XB1.2.1 0x827DF368 PC1.2 0x00722EB0 PC1.1 0x0079B880 PC1.0 0x0079BAF0 XB1.0 ?.
void hkPhysicsContext::registerAllPhysicsProcesses()
{
	hkBroadphaseViewer::registerViewer();
	hkConstraintViewer::registerViewer();
	hkContactPointViewer::registerViewer();
	hkForcedContactPointViewer::registerViewer();
	hkPhantomDisplayViewer::registerViewer();
	hkRigidBodyCentreOfMassViewer::registerViewer();
	hkShapeDisplayViewer::registerViewer();
	hkConvexRadiusViewer::registerViewer();
	hkSweptTransformDisplayViewer::registerViewer();
	hkRigidBodyInertiaViewer::registerViewer();
	hkSimulationIslandViewer::registerViewer();
	hkMousePickingViewer::registerViewer();
	hkWorldMemoryViewer::registerViewer();
}

/* Havok 3.1 hkProcessContext (hkvisualize/hkProcessContext.h). */


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CB180 XB1.2.1 0x827DFCD0 PC1.2 0x00723440 PC1.1 0x0079BE00 PC1.0 0x0079C070 XB1.0 ?.
hkProcessContext::~hkProcessContext()
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008CB170 XB1.2.1 ? PC1.2 0x00723430 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
void hkProcessContext::setOwner(hkVisualDebugger* vdb)
{
	m_owner = vdb;
}

// FUNCTION PC1.2.1 0x008CB200 XB1.2.1 0x827DFD88 PC1.2 0x007234C0 PC1.1 0x0079BE80 PC1.0 0x0079C0F0 XB1.0 ?.

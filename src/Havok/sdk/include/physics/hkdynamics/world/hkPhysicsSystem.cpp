// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/world/hkphysicssystem.h).

#include <hkcollide/filter/null/hkNullCollisionFilter.h>
#include <hkdynamics/action/hkAction.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkPhysicsSystem.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D9EC0 XB1.2.1 ? PC1.2 0x00732100 PC1.1 0x007C31C0 PC1.0 0x007C3140 XB1.0 ?.
hkPhysicsSystem::hkPhysicsSystem()
    : m_name(0), m_userData(0)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA080 XB1.2.1 0x827F12E0 PC1.2 0x007322C0 PC1.1 0x007C3380 PC1.0 0x007C3300 XB1.0 ?.
void hkPhysicsSystem::addRigidBody(hkRigidBody* body)
{
    if (body)
    {
        body->addReference();
        m_rigidBodies.pushBack(body);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA0C0 XB1.2.1 0x827F1368 PC1.2 0x00732300 PC1.1 0x007C33C0 PC1.0 0x007C3340 XB1.0 ?.
void hkPhysicsSystem::addPhantom(hkPhantom* phantom)
{
    if (phantom)
    {
        phantom->addReference();
        m_phantoms.pushBack(phantom);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA100 XB1.2.1 0x827F13F0 PC1.2 0x00732340 PC1.1 0x007C3400 PC1.0 0x007C3380 XB1.0 ?.
void hkPhysicsSystem::addConstraint(hkConstraintInstance* constraint)
{
    if (constraint)
    {
        constraint->addReference();
        m_constraints.pushBack(constraint);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA150 XB1.2.1 0x827F1480 PC1.2 0x00732390 PC1.1 0x007C3450 PC1.0 0x007C33D0 XB1.0 ?.
void hkPhysicsSystem::addAction(hkAction* action)
{
    if (action)
    {
        action->addReference();
        m_actions.pushBack(action);
    }
}

// FUNCTION PC1.2.1 0x008DA1A0 XB1.2.1 0x827F1510 PC1.2 0x007323E0 PC1.1 0x007C34A0 PC1.0 0x007C3420 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D9F00 XB1.2.1 0x827F10A0 PC1.2 0x00732140 PC1.1 0x007C3200 PC1.0 0x007C3180 XB1.0 ?.
hkPhysicsSystem::~hkPhysicsSystem()
{
    int rigidBodyCount = m_rigidBodies.m_size;
    for (int i = 0; i < rigidBodyCount; ++i)
    {
        m_rigidBodies.m_data[i]->removeReference();
    }
    int phantomCount = m_phantoms.m_size;
    for (int i = 0; i < phantomCount; ++i)
    {
        m_phantoms.m_data[i]->removeReference();
    }
    int constraintCount = m_constraints.m_size;
    for (int i = 0; i < constraintCount; ++i)
    {
        m_constraints.m_data[i]->removeReference();
    }
    int actionCount = m_actions.m_size;
    for (int i = 0; i < actionCount; ++i)
    {
        if (m_actions.m_data[i])
        {
            m_actions.m_data[i]->removeReference();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA1D0 XB1.2.1 ? PC1.2 0x00732410 PC1.1 0x007C34D0 PC1.0 0x007C3450 XB1.0 ?.
hkNullCollisionFilter::~hkNullCollisionFilter()
{
}

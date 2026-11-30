// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkEntityCallbackUtil.obj).

#include <hkdynamics/action/hkAction.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkEntityListener.h>
#include <hkdynamics/entity/util/hkEntityCallbackUtil.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DBEF0 XB1.2.1 0x827F37E0 PC1.2 0x00734130 PC1.1 0x007BBD80 PC1.0 0x007BBCD0 XB1.0 ?.
void hkEntityCallbackUtil::fireEntityAdded(hkEntity* entity)
{
    for (int i = entity->getEntityListeners().getSize() - 1; i >= 0; --i)
    {
        if (entity->getEntityListeners()[i] != 0)
        {
            entity->getEntityListeners()[i]->entityAddedCallback(entity);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DBF20 XB1.2.1 0x827F3840 PC1.2 0x00734160 PC1.1 0x007BBDB0 PC1.0 0x007BBD00 XB1.0 ?.
void hkEntityCallbackUtil::fireEntityShapeSet(hkEntity* entity)
{
    for (int i = entity->getEntityListeners().getSize() - 1; i >= 0; --i)
    {
        if (entity->getEntityListeners()[i] != 0)
        {
            entity->getEntityListeners()[i]->entityShapeSetCallback(entity);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DBF50 XB1.2.1 0x827F38A0 PC1.2 0x00734190 PC1.1 0x007BBDE0 PC1.0 0x007BBD30 XB1.0 ?.
void hkEntityCallbackUtil::fireEntityDeleted(hkEntity* entity)
{
    for (int i = entity->getEntityListeners().getSize() - 1; i >= 0; --i)
    {
        if (entity->getEntityListeners()[i] != 0)
        {
            entity->getEntityListeners()[i]->entityDeletedCallback(entity);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC1C0 XB1.2.1 0x827F3AC0 PC1.2 0x00734400 PC1.1 0x007BC050 PC1.0 0x007BBFA0 XB1.0 ?.
void hkEntityCallbackUtil::fireEntityRemoved(hkEntity* entity)
{
    for (int i = entity->getEntityListeners().getSize() - 1; i >= 0; --i)
    {
        if (entity->getEntityListeners()[i] != 0)
        {
            entity->getEntityListeners()[i]->entityRemovedCallback(entity);
        }
    }
    while (entity->m_constraintsMaster.getSize() != 0)
    {
        entity->m_constraintsMaster[0].m_constraint->entityRemovedCallback(entity);
    }
    while (entity->m_constraintsSlave.getSize() != 0)
    {
        entity->m_constraintsSlave[0]->entityRemovedCallback(entity);
    }
    for (int i = 0; i < entity->m_actions.getSize(); ++i)
    {
        if (entity->m_actions[i] != 0)
        {
            entity->m_actions[i]->entityRemovedCallback(entity);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DBF80 XB1.2.1 0x827F3900 PC1.2 0x007341C0 PC1.1 0x007BBE10 PC1.0 0x007BBD60 XB1.0 ?.
void hkEntityCallbackUtil::fireContactPointAddedInternal(hkEntity* entity, hkContactPointAddedEvent& event)
{
    event.m_callbackFiredFrom = entity;
    for (int i = entity->getCollisionListeners().getSize() - 1; i >= 0; i--)
    {
        if (entity->getCollisionListeners()[i] != 0)
        {
            entity->getCollisionListeners()[i]->contactPointAddedCallback(event);
        }
    }
    for (int i = entity->getCollisionListeners().getSize() - 1; i >= 0; i--)
    {
        if (entity->getCollisionListeners()[i] == 0)
        {
            entity->m_collisionListeners.removeAtAndCopy(i);
        }
    }
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC010 XB1.2.1 0x827F3970 PC1.2 0x00734250 PC1.1 0x007BBEA0 PC1.0 0x007BBDF0 XB1.0 ?.
void hkEntityCallbackUtil::fireContactPointConfirmedInternal(hkEntity* entity, hkContactPointConfirmedEvent& event)
{
    event.m_callbackFiredFrom = entity;
    for (int i = entity->getCollisionListeners().getSize() - 1; i >= 0; i--)
    {
        if (entity->getCollisionListeners()[i] != 0)
        {
            entity->getCollisionListeners()[i]->contactPointConfirmedCallback(event);
        }
    }
    for (int i = entity->getCollisionListeners().getSize() - 1; i >= 0; i--)
    {
        if (entity->getCollisionListeners()[i] == 0)
        {
            entity->m_collisionListeners.removeAtAndCopy(i);
        }
    }
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC0A0 XB1.2.1 ? PC1.2 0x007342E0 PC1.1 0x007BBF30 PC1.0 0x007BBE80 XB1.0 ?.
void hkEntityCallbackUtil::fireContactPointRemovedInternal(hkEntity* entity, hkContactPointRemovedEvent& event)
{
    event.m_callbackFiredFrom = entity;
    for (int i = entity->getCollisionListeners().getSize() - 1; i >= 0; i--)
    {
        if (entity->getCollisionListeners()[i] != 0)
        {
            entity->getCollisionListeners()[i]->contactPointRemovedCallback(event);
        }
    }
    for (int i = entity->getCollisionListeners().getSize() - 1; i >= 0; i--)
    {
        if (entity->getCollisionListeners()[i] == 0)
        {
            entity->m_collisionListeners.removeAtAndCopy(i);
        }
    }
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DC130 XB1.2.1 0x827F3A50 PC1.2 0x00734370 PC1.1 0x007BBFC0 PC1.0 0x007BBF10 XB1.0 ?.
void hkEntityCallbackUtil::fireContactProcessInternal(hkEntity* entity, hkContactProcessEvent& event)
{
    event.m_callbackFiredFrom = entity;
    for (int i = entity->getCollisionListeners().getSize() - 1; i >= 0; i--)
    {
        if (entity->getCollisionListeners()[i] != 0)
        {
            entity->getCollisionListeners()[i]->contactProcessCallback(event);
        }
    }
    for (int i = entity->getCollisionListeners().getSize() - 1; i >= 0; i--)
    {
        if (entity->getCollisionListeners()[i] == 0)
        {
            entity->m_collisionListeners.removeAtAndCopy(i);
        }
    }
}

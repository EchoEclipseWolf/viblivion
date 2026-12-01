// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWorldOperationUtil.obj).
#include <hkbase/htl/hkAlgorithm.h>
#include <hkbase/sort/hkUnionFind.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseDispatcher.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/action/hkAction.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/motion/rigid/hkFixedRigidMotion.h>
#include <hkdynamics/motion/rigid/hkKeyframedRigidMotion.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkinternal/dynamics/world/simulation/continuous/hkContinuousSimulation.h>
#include <hkdynamics/world/simulation/discrete/hkDiscreteSimulation.h>
#include <hkdynamics/world/simulation/hkSimulation.h>
#include <hkdynamics/world/util/hkWorldAgentUtil.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkdynamics/world/util/hkWorldConstraintUtil.h>
#include <hkdynamics/world/util/hkWorldOperationQueue.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnMachine.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnTrack.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/linear/hkSweptTransformUtil.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkWorldOperationUtil::putIslandOnDirtyList(hkWorld* world, hkSimulationIsland* island)
{
    if (island->m_dirtyListIndex == 0xffff)
    {
        island->m_dirtyListIndex = (hkUint16)world->m_dirtySimulationIslands.getSize();
        world->m_dirtySimulationIslands.pushBack(island);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CBBB0 XB1.2.1 0x827E0B08 PC1.2 0x00723E70 PC1.1 0x0079C830 PC1.0 0x0079CAA0 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::markIslandInactive(hkWorld* world, hkSimulationIsland* island)
{
    island->m_active = false;
    putIslandOnDirtyList(world, island);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CBC00 XB1.2.1 0x827E0B98 PC1.2 0x00723EC0 PC1.1 0x0079C880 PC1.0 0x0079CAF0 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::markIslandActive(hkWorld* world, hkSimulationIsland* island)
{
    island->m_active = true;
    island->m_lowFrequencyDeactivationCounter = 0;
    island->m_highFrequencyDeactivationCounter = 0;
    putIslandOnDirtyList(world, island);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CB450 XB1.2.1 0x827E0100 PC1.2 0x00723710 PC1.1 0x0079C0D0 PC1.0 0x0079C340 XB1.0 ?.
hkConstraintInstance* HK_CALL hkWorldOperationUtil::addConstraintImmediately(
    hkWorld* world, hkConstraintInstance* constraint, FireCallbacks fireCallbacks)
{
    constraint->pointNullsToFixedRigidBody();
    if (world->m_lockCount)
    {
        hkWorldConstraintUtil::addConstraint(world, constraint);
        if (fireCallbacks)
            hkWorldCallbackUtil::fireConstraintAdded(world, constraint);
    }
    else
    {
        world->m_lockCount = 1;
        hkWorldConstraintUtil::addConstraint(world, constraint);
        if (fireCallbacks)
            hkWorldCallbackUtil::fireConstraintAdded(world, constraint);
        world->unlockAndAttemptToExecutePendingOperations();
    }
    return constraint;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CB4E0 XB1.2.1 0x827E0220 PC1.2 0x007237A0 PC1.1 0x0079C160 PC1.0 0x0079C3D0 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::removeConstraintImmediately(
    hkWorld* world, hkConstraintInstance* constraint, FireCallbacks fireCallbacks)
{
    if (world->m_lockCount)
    {
        if (fireCallbacks && world->m_constraintListeners.m_size)
            hkWorldCallbackUtil::fireConstraintRemoved(world, constraint);
        hkWorldConstraintUtil::removeConstraint(constraint);
    }
    else
    {
        world->m_lockCount = 1;
        if (fireCallbacks && world->m_constraintListeners.m_size)
            hkWorldCallbackUtil::fireConstraintRemoved(world, constraint);
        hkWorldConstraintUtil::removeConstraint(constraint);
        world->unlockAndAttemptToExecutePendingOperations();
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008CB820 XB1.2.1 ? PC1.2 0x00723AE0 PC1.1 0x0079C4A0 PC1.0 0x0079C710 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::removeIsland(hkWorld* world, hkSimulationIsland* island)
{
    if (!island->m_isInActiveIslandsArray)
    {
        hkArray<hkSimulationIsland*>& islands = world->m_inactiveSimulationIslands;
        islands.m_data[island->m_storageIndex] = islands.m_data[islands.m_size - 1];
        islands.m_data[island->m_storageIndex]->m_storageIndex = island->m_storageIndex;
        --islands.m_size;
    }
    else
    {
        hkArray<hkSimulationIsland*>& islands = world->m_activeSimulationIslands;
        islands.m_data[island->m_storageIndex] = islands.m_data[islands.m_size - 1];
        islands.m_data[island->m_storageIndex]->m_storageIndex = island->m_storageIndex;
        --islands.m_size;
    }

    const hkUint16 dirtyIndex = island->m_dirtyListIndex;
    if (dirtyIndex != 0xffff)
    {
        world->m_dirtySimulationIslands.m_data[dirtyIndex] = 0;
        island->m_dirtyListIndex = -1;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CB640 XB1.2.1 0x827E0468 PC1.2 0x00723900 PC1.1 0x0079C2C0 PC1.0 0x0079C530 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::addEntitySI(hkWorld* world, hkEntity* entity, hkEntityActivation activation)
{
    entity->m_world = world;
    if (entity->m_fixed)
    {
        world->m_fixedIsland->internalAddEntity(entity);
        return;
    }
    if (world->m_wantSimulationIslands)
    {
        hkSimulationIsland* island = new hkSimulationIsland(world);
        if (activation == HK_ENTITY_ACTIVATION_DO_ACTIVATE)
        {
            island->m_active = true;
            island->m_isInActiveIslandsArray = true;
            island->m_storageIndex = (hkUint16)world->m_activeSimulationIslands.m_size;
            hkArray<hkSimulationIsland*>& islands = world->m_activeSimulationIslands;
            islands.pushBack(island);
        }
        else
        {
            island->m_active = false;
            island->m_isInActiveIslandsArray = false;
            island->m_storageIndex = (hkUint16)world->m_inactiveSimulationIslands.m_size;
            hkArray<hkSimulationIsland*>& islands = world->m_inactiveSimulationIslands;
            islands.pushBack(island);
        }
        island->internalAddEntity(entity);
        return;
    }
    if (activation == HK_ENTITY_ACTIVATION_DO_ACTIVATE)
        world->m_activeSimulationIslands.m_data[0]->internalAddEntity(entity);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CBE90 XB1.2.1 0x827E0F08 PC1.2 0x00724150 PC1.1 0x0079CB10 PC1.0 0x0079CD80 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::removeEntitySI(hkWorld* world, hkEntity* entity)
{
    entity->m_world = 0;
    hkSimulationIsland* island = entity->getSimulationIsland();
    island->internalRemoveEntity(entity);
    if (island->m_storageIndex != 0xffff &&
        island->m_entities.m_size == 0 &&
        world->m_wantSimulationIslands)
    {
        removeIsland(world, island);
        delete island;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CD320 XB1.2.1 0x827E2A58 PC1.2 0x007255E0 PC1.1 0x0079DFA0 PC1.0 0x0079E210 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::mergeIslands(hkWorld* world, hkEntity* entityA, hkEntity* entityB)
{
    hkSimulationIsland* islandA = entityA->getSimulationIsland();
    hkSimulationIsland* islandB = entityB->getSimulationIsland();
    if (world->m_lockCount)
    {
        hkWorldOperation::MergeIslands operation;
        operation.m_entities[0] = entityA;
        operation.m_entities[1] = entityB;
        world->queueOperation(operation);
        return;
    }
    internalMergeTwoIslands(world, islandA, islandB);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008CB580 XB1.2.1 0x827E02F8 PC1.2 0x00723840 PC1.1 0x0079C200 PC1.0 0x0079C470 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::removeAttachedAgentsConnectingTheEntityAndAFixedPartnerEntityPlus(
    hkAgentNnTrack& trackToScan, hkEntity* entity, hkAgentNnTrack& agentsRemoved, int newMotionType)
{
    for (int i = 0; i < entity->m_collidable.m_collisionEntries.getSize(); ++i)
    {
        hkLinkedCollidable::CollisionEntry& entry = entity->m_collidable.m_collisionEntries[i];
        hkEntity* otherBody = static_cast<hkEntity*>(entry.m_partner->getOwner());

        if (otherBody->m_fixed)
        {
            hkAgentNnEntry* oldAgentEntry = entry.m_agentEntry;
            hkAgentNnMachine_InternalStealAgent(agentsRemoved, oldAgentEntry);
            hkAgentNnMachine_InternalDeallocateEntry(trackToScan, oldAgentEntry);
        }
        else if (newMotionType == 7)
        {
            hkSimulationIsland* islandOfAgent = hkWorldAgentUtil::getIslandFromAgentEntry(
                entry.m_agentEntry, entity->m_simulationIsland, otherBody->m_simulationIsland);
            if (islandOfAgent == entity->m_simulationIsland)
            {
                hkAgentNnEntry* oldAgentEntry = entry.m_agentEntry;
                hkAgentNnMachine_InternalStealAgent(otherBody->m_simulationIsland->m_agentTrack, entry.m_agentEntry);
                hkAgentNnMachine_InternalDeallocateEntry(trackToScan, oldAgentEntry);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CC800 XB1.2.1 0x827E1D18 PC1.2 0x00724AC0 PC1.1 0x0079D480 PC1.0 0x0079D6F0 XB1.0 ?.
void hkWorldOperationUtil::addEntityBP(hkWorld* world, hkEntity* entity)
{
    if (entity->m_collidable.getShape())
    {
        hkLocalArray<hkBroadPhaseHandlePair> newPairs(world->m_broadPhaseQuerySize);
        hkAabb aabb;
        entity->m_collidable.getShape()->getAabb(entity->m_collidable.getTransform(), world->m_collisionInput->m_tolerance * 0.5f, aabb);
        world->m_broadPhase->addObject(entity->m_collidable.getBroadPhaseHandle(), aabb, newPairs);
        if (newPairs.getSize() > 0)
        {
            world->m_broadPhaseDispatcher->addPairs(static_cast<hkTypedBroadPhaseHandlePair*>(newPairs.begin()), newPairs.getSize(), world->m_collisionFilter);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CC950 XB1.2.1 0x827E1EA8 PC1.2 0x00724C10 PC1.1 0x0079D5D0 PC1.0 0x0079D840 XB1.0 ?.
void hkWorldOperationUtil::addPhantomBP(hkWorld* world, hkPhantom* phantom)
{
    hkLocalArray<hkBroadPhaseHandlePair> newPairs(world->m_broadPhaseQuerySize);
    hkAabb aabb;
    phantom->calcAabb(aabb);
    world->m_broadPhase->addObject(phantom->m_collidable.getBroadPhaseHandle(), aabb, newPairs);
    if (newPairs.getSize() != 0)
    {
        world->m_broadPhaseDispatcher->addPairs(static_cast<hkTypedBroadPhaseHandlePair*>(newPairs.begin()), newPairs.getSize(), world->m_collisionFilter);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CCA80 XB1.2.1 0x827E2010 PC1.2 0x00724D40 PC1.1 0x0079D700 PC1.0 0x0079D970 XB1.0 ?.
void hkWorldOperationUtil::removeEntityBP(hkWorld* world, hkEntity* entity)
{
    hkLocalArray<hkBroadPhaseHandlePair> removedPairs(world->m_broadPhaseQuerySize);
    if (entity->m_collidable.getShape())
    {
        world->m_broadPhase->removeObject(entity->m_collidable.getBroadPhaseHandle(), removedPairs);
        if (removedPairs.getSize() > 0)
        {
            world->m_broadPhaseDispatcher->removePairs(static_cast<hkTypedBroadPhaseHandlePair*>(removedPairs.begin()), removedPairs.getSize());
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CCB90 XB1.2.1 0x827E2158 PC1.2 0x00724E50 PC1.1 0x0079D810 PC1.0 0x0079DA80 XB1.0 ?.
void hkWorldOperationUtil::removePhantomBP(hkWorld* world, hkPhantom* phantom)
{
    hkLocalArray<hkBroadPhaseHandlePair> removedPairs(world->m_broadPhaseQuerySize);
    world->m_broadPhase->removeObject(phantom->m_collidable.getBroadPhaseHandle(), removedPairs);
    if (removedPairs.getSize() != 0)
    {
        world->m_broadPhaseDispatcher->removePairs(static_cast<hkTypedBroadPhaseHandlePair*>(removedPairs.begin()), removedPairs.getSize());
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008CB740 XB1.2.1 0x827E0598 PC1.2 0x00723A00 PC1.1 0x0079C3C0 PC1.0 0x0079C630 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::removeAttachedActionsFromFixedIsland(hkWorld* world, hkEntity* entity, hkArray<hkAction*>& actionsOut)
{
    for (int i = 0; i < entity->m_actions.m_size; i++)
    {
        hkAction* action = entity->m_actions.m_data[i];
        if (action && action->m_island == world->m_fixedIsland)
        {
            actionsOut.pushBack(action);
            action->addReference();
            world->m_fixedIsland->removeAction(action);
            world->m_fixedIsland->m_actionListCleanupNeeded = true;
            putIslandOnDirtyList(world, world->m_fixedIsland);
        }
    }
}

// Name src: TDU PDB. Actions whose other entities are all fixed leave the.
// FUNCTION PC1.2.1 0x008CBEE0 XB1.2.1 0x827E0FC8 PC1.2 0x007241A0 PC1.1 0x0079CB60 PC1.0 0x0079CDD0 XB1.0 ?.
// Actions whose other entities are all fixed leave the
// entity's island (setRigidBodyMotionType re-adds them once the entity has moved islands).
void HK_CALL hkWorldOperationUtil::removeAttachedActionsFromDynamicIsland(hkWorld* world, hkEntity* entity, hkArray<hkAction*>& actionsOut)
{
    hkSimulationIsland* island = entity->getSimulationIsland();
    hkInplaceArray<hkEntity*, 16> entities;
    for (int i = 0; i < entity->m_actions.m_size; i++)
    {
        hkAction* action = entity->m_actions.m_data[i];
        if (action)
        {
            action->getEntities(entities);
            for (int j = 0; j < entities.getSize(); j++)
            {
                hkEntity* other = entities[j];
                if (!other->m_fixed && other != entity)
                {
                    goto nextAction;
                }
            }
            actionsOut.pushBack(action);
            action->addReference();
            island->removeAction(action);
            island->m_actionListCleanupNeeded = true;
            putIslandOnDirtyList(world, island);
        }
nextAction:;
    }
}

#include <hkdynamics/world/util/hkWorldOperationUtil.inl>

// Name src: OR PDB. Re-attaches the actions taken off by removeAttachedActionsFrom*Island.
// FUNCTION PC1.2.1 0x008CD380 XB1.2.1 0x827E2AB0 PC1.2 0x00725640 PC1.1 0x0079E000 PC1.0 0x0079E270 XB1.0 ?.
// Re-attaches the actions taken off by removeAttachedActionsFrom*Island
// to the entity's new island, merging with the islands of the other (non-fixed) entities they act on.
void HK_CALL hkWorldOperationUtil::addActionsToEntitysIsland(hkWorld* world, hkEntity* entity, hkArray<hkAction*>& actionsToBeMoved)
{
    hkSimulationIsland* entitySI = entity->getSimulationIsland();

    hkInplaceArray<hkEntity*, 16> attachedEntities;

    for (int i = 0; i < actionsToBeMoved.getSize(); i++)
    {
        hkAction* action = actionsToBeMoved[i];

        if (entitySI != world->m_fixedIsland)
        {
            entitySI->addAction(action);
            action->removeReference();

            attachedEntities.clear();
            action->getEntities(attachedEntities);

            {
                for (int j = 0; j < attachedEntities.getSize(); j++)
                {
                    if (!attachedEntities[j]->m_fixed && (attachedEntities[j] != entity))
                    {
                        hkWorldOperationUtil::mergeIslandsIfNeeded(attachedEntities[j], entity);
                    }
                }
            }
        }
        else
        {
            world->m_fixedIsland->addAction(action);
            action->removeReference();
        }
    }
}

// Name src: OR PDB. Compacts the action lists of.
// FUNCTION PC1.2.1 0x008CC3F0 XB1.2.1 0x827E17D8 PC1.2 0x007246B0 PC1.1 0x0079D070 PC1.0 0x0079D2E0 XB1.0 ?.
// Compacts the action lists of
// the islands flagged dirty and brings their activation state in line with the active-islands array.
void HK_CALL hkWorldOperationUtil::cleanupDirtyIslands(hkWorld* world)
{
    while (world->m_dirtySimulationIslands.getSize())
    {
        hkSimulationIsland* island = world->m_dirtySimulationIslands.back();
        world->m_dirtySimulationIslands.popBack();
        if (!island)
        {
            continue;
        }
        island->m_dirtyListIndex = 0xffff;
        if (island->m_actionListCleanupNeeded)
        {
            hkArray<hkAction*>& actions = island->m_actions;
            int freeSlot = -1;
            int i = 0;
            for (; i < actions.getSize(); i++)
            {
                if (actions[i] == HK_NULL)
                {
                    freeSlot = i++;
                    break;
                }
            }
            for (; i < actions.getSize(); i++)
            {
                if (actions[i] != HK_NULL)
                {
                    actions[freeSlot++] = actions[i];
                }
            }
            if (freeSlot != -1)
            {
                actions.setSize(freeSlot);
            }
            island->m_actionListCleanupNeeded = false;
        }
        if (island->m_active.m_bool != bool(island->m_isInActiveIslandsArray))
        {
            if (island->m_active.m_bool)
            {
                internalActivateIsland(world, island);
            }
            else
            {
                internalDeactivateIsland(world, island);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CB8A0 XB1.2.1 0x827E0760 PC1.2 0x00723B60 PC1.1 0x0079C520 PC1.0 0x0079C790 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::removeAttachedConstraints(hkEntity* entity, hkArray<hkConstraintInstance*>& constraintsOut)
{
    hkWorld* world = entity->m_world;
    for (int i = entity->m_constraintsMaster.m_size - 1; i >= 0; i--)
    {
        hkConstraintInstance* constraint = entity->m_constraintsMaster.m_data[i].m_constraint;
        constraint->addReference();
        if (world->m_lockCount)
        {
            hkWorldConstraintUtil::removeConstraint(constraint);
        }
        else
        {
            world->m_lockCount = 1;
            hkWorldConstraintUtil::removeConstraint(constraint);
            world->unlockAndAttemptToExecutePendingOperations();
        }
        constraintsOut.pushBack(constraint);
    }
    for (int j = entity->m_constraintsSlave.m_size - 1; j >= 0; j--)
    {
        hkConstraintInstance* constraint = entity->m_constraintsSlave.m_data[j];
        constraint->addReference();
        if (world->m_lockCount)
        {
            hkWorldConstraintUtil::removeConstraint(constraint);
        }
        else
        {
            world->m_lockCount = 1;
            hkWorldConstraintUtil::removeConstraint(constraint);
            world->unlockAndAttemptToExecutePendingOperations();
        }
        constraintsOut.pushBack(constraint);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CBA20 XB1.2.1 0x827E0890 PC1.2 0x00723CE0 PC1.1 0x0079C6A0 PC1.0 0x0079C910 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::internalActivateIsland(hkWorld* world, hkSimulationIsland* island)
{
    world->m_activeSimulationIslands.pushBack(island);
    hkArray<hkSimulationIsland*>& inactive = world->m_inactiveSimulationIslands;
    inactive.m_data[island->m_storageIndex] = inactive.m_data[inactive.m_size - 1];
    inactive.m_data[island->m_storageIndex]->m_storageIndex = island->m_storageIndex;
    inactive.m_size--;
    island->m_storageIndex = (hkUint16)(world->m_activeSimulationIslands.m_size - 1);
    island->m_isInActiveIslandsArray = true;
    island->m_timeSinceLastHighFrequencyCheck = 0;
    island->m_timeSinceLastLowFrequencyCheck = 0;
    for (int i = 0; i < island->m_entities.m_size; i++)
    {
        hkSweptTransformUtil::setTimeInformation(0, 0, static_cast<hkRigidMotion*>(island->m_entities.m_data[i]->m_motion)->m_motionState);
    }
    hkWorldAgentUtil::warpTime(island, island->m_timeOfDeactivation, world->m_dynamicsStepInfo.m_stepInfo.m_startTime, *world->m_collisionInput);
    hkWorldCallbackUtil::fireIslandActivated(world, island);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008CBAF0 XB1.2.1 0x827E09C8 PC1.2 0x00723DB0 PC1.1 0x0079C770 PC1.0 0x0079C9E0 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::internalDeactivateIsland(hkWorld* world, hkSimulationIsland* island)
{
    world->m_inactiveSimulationIslands.pushBack(island);
    hkArray<hkSimulationIsland*>& active = world->m_activeSimulationIslands;
    active.m_data[island->m_storageIndex] = active.m_data[active.m_size - 1];
    active.m_data[island->m_storageIndex]->m_storageIndex = island->m_storageIndex;
    active.m_size--;
    island->m_storageIndex = (hkUint16)(world->m_inactiveSimulationIslands.m_size - 1);
    island->m_isInActiveIslandsArray = false;
    island->m_timeOfDeactivation = world->m_dynamicsStepInfo.m_stepInfo.m_startTime;
    for (int i = 0; i < island->m_entities.m_size; i++)
    {
        hkEntity* entity = island->m_entities.m_data[i];
        hkSweptTransformUtil::freezeMotionState(island->m_timeOfDeactivation, static_cast<hkRigidMotion*>(entity->m_motion)->m_motionState);
        static_cast<hkRigidMotion*>(entity->m_motion)->setLinearVelocity(hkVector4::getZero());
        static_cast<hkRigidMotion*>(entity->m_motion)->setAngularVelocity(hkVector4::getZero());
    }
    hkWorldCallbackUtil::fireIslandDeactivated(world, island);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0091EE60 XB1.2.1 0x82846070 PC1.2 0x00777160 PC1.1 0x00810B70 PC1.0 0x00810AA0 XB1.0 ?.
template void hkArray<hkConstraintInternal>::insertAt(int, const hkArray<hkConstraintInternal>&);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CB610 XB1.2.1 0x827E03C8 PC1.2 0x007238D0 PC1.1 0x0079C290 PC1.0 0x0079C500 XB1.0 ?.
void hkWorldOperationUtil::removeIslandFromDirtyList(hkWorld* world, hkSimulationIsland* island)
{
	if (island->m_dirtyListIndex != 0xffff)
	{
		world->m_dirtySimulationIslands.m_data[island->m_dirtyListIndex] = HK_NULL;
		island->m_dirtyListIndex = 0xffff;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CC4E0 XB1.2.1 0x827E1990 PC1.2 0x007247A0 PC1.1 0x0079D160 PC1.0 0x0079D3D0 XB1.0 ?.
void hkWorldOperationUtil::removeToiEventsOfEntity(hkContinuousSimulation* simulation, hkEntity* entity)
{
	for (int i = 0; i < simulation->m_toiEvents.m_size; i++)
	{
		hkToiEvent& event = simulation->m_toiEvents.m_data[i];
		if (event.m_entities[0] == entity || event.m_entities[1] == entity)
		{
			simulation->m_toiEvents.m_size--;
			simulation->m_toiEvents.m_data[i] = simulation->m_toiEvents.m_data[simulation->m_toiEvents.m_size];
			i--;
		}
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008CBC60 XB1.2.1 0x827E0C30 PC1.2 0x00723F20 PC1.1 0x0079C8E0 PC1.0 0x0079CB50 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::replaceMotionObject(hkRigidBody* body, hkMotion::MotionType newType, hkBool newIsDynamic, hkBool wasDynamic)
{
    if (newIsDynamic)
    {
        if (!wasDynamic)
        {
            hkKeyframedRigidMotion* old = static_cast<hkKeyframedRigidMotion*>(body->m_motion);
            hkRigidMotion* saved = old->m_savedMotion;
            body->m_motion = saved;
            body->m_collidable.getBroadPhaseHandle()->m_objectQualityType = old->m_savedQualityTypeIndex;
            old->getMotionStateAndVelocities(saved);
            old->m_savedMotion = HK_NULL;
            delete old;
        }
        if (body->m_motion->getType() != newType && newType != hkMotion::MOTION_DYNAMIC)
        {
            hkRigidMotion* old = static_cast<hkRigidMotion*>(body->m_motion);
            hkMatrix3 inertia;
            old->getInertiaLocal(inertia);
            hkRigidMotion* nm = hkRigidBody::createDynamicRigidMotion(newType, old->m_motionState.getTransform().getTranslation(), old->m_motionState.getSweptTransform().m_rotation1, old->getMass(), inertia, old->m_motionState.getSweptTransform().m_centerOfMassLocal, old->m_motionState.m_maxLinearVelocity, old->m_motionState.m_maxAngularVelocity);
            old->getMotionStateAndVelocities(nm);
            nm->m_linearDamping = old->m_linearDamping;
            nm->m_angularDamping = old->m_angularDamping;
            body->m_motion = nm;
            delete old;
        }
    }
    else
    {
        hkRigidMotion* old = static_cast<hkRigidMotion*>(body->m_motion);
        hkRigidMotion* nm;
        if (newType == hkMotion::MOTION_FIXED)
        {
            nm = new hkFixedRigidMotion(static_cast<hkRigidMotion*>(body->m_motion)->m_motionState.getTransform().getTranslation(), static_cast<hkRigidMotion*>(body->m_motion)->m_motionState.getSweptTransform().m_rotation1);
            nm->m_motionState = old->m_motionState;
            if (nm->m_motionState.getSweptTransform().m_centerOfMass1(3) != 0.0f)
            {
                float t;
                if (body->m_world) t = body->m_world->m_currentTime;
                else t = 1.0f / nm->m_motionState.getSweptTransform().m_centerOfMass1(3) + nm->m_motionState.getSweptTransform().m_centerOfMass0(3);
                hkSweptTransformUtil::freezeMotionState(t, nm->m_motionState);
            }
        }
        else
        {
            nm = new hkKeyframedRigidMotion(static_cast<hkRigidMotion*>(body->m_motion)->m_motionState.getTransform().getTranslation(), static_cast<hkRigidMotion*>(body->m_motion)->m_motionState.getSweptTransform().m_rotation1);
            old->getMotionStateAndVelocities(nm);
        }
        if (wasDynamic)
        {
            static_cast<hkKeyframedRigidMotion*>(nm)->m_savedMotion = old;
            static_cast<hkKeyframedRigidMotion*>(nm)->m_savedQualityTypeIndex =
                body->m_collidable.getBroadPhaseHandle()->m_objectQualityType;
            body->m_motion = nm;
        }
        else
        {
            static_cast<hkKeyframedRigidMotion*>(nm)->m_savedMotion = static_cast<hkKeyframedRigidMotion*>(old)->m_savedMotion;
            static_cast<hkKeyframedRigidMotion*>(nm)->m_savedQualityTypeIndex = static_cast<hkKeyframedRigidMotion*>(old)->m_savedQualityTypeIndex;
            body->m_motion = nm;
            delete old;
        }
        body->m_collidable.getBroadPhaseHandle()->m_objectQualityType = (newType != hkMotion::MOTION_FIXED) + 1;
    }
    body->m_collidable.m_motion = &static_cast<hkRigidMotion*>(body->getMotion())->m_motionState;
    body->m_fixed = (newType == hkMotion::MOTION_FIXED);
    body->m_isFixedOrKeyframed = (newType == hkMotion::MOTION_FIXED || newType == hkMotion::MOTION_KEYFRAMED);
}

// Timer string "TtMergeIsle" in the game. Return type inferred: the game returns the surviving island in eax.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CC050 XB1.2.1 0x827E11C8 PC1.2 0x00724310 PC1.1 0x0079CCD0 PC1.0 0x0079CF40 XB1.0 ?.
hkSimulationIsland* HK_CALL hkWorldOperationUtil::internalMergeTwoIslands(hkWorld* world, hkSimulationIsland* islandA, hkSimulationIsland* islandB)
{
    HK_TIMER_BEGIN("MergeIsle", HK_NULL);
    if (islandA->m_entities.getSize() < islandB->m_entities.getSize())
    {
        hkAlgorithm::swap(islandA, islandB);
    }
    world->lockCriticalOperations();

    hkBool activate = islandA->m_isInActiveIslandsArray || islandB->m_isInActiveIslandsArray;
    hkBool finalActiveState = islandA->isActive() || islandB->isActive();
    if (activate)
    {
        if (!islandA->m_isInActiveIslandsArray)
        {
            islandA->m_active = true;
            internalActivateIsland(world, islandA);
            islandA->m_highFrequencyDeactivationCounter = islandB->m_highFrequencyDeactivationCounter;
            islandA->m_lowFrequencyDeactivationCounter = islandB->m_lowFrequencyDeactivationCounter;
        }
        else if (!islandB->m_isInActiveIslandsArray)
        {
            islandB->m_active = true;
            internalActivateIsland(world, islandB);
        }
        else
        {
            islandA->m_highFrequencyDeactivationCounter = hkMath::min2(islandA->m_highFrequencyDeactivationCounter, islandB->m_highFrequencyDeactivationCounter);
            islandA->m_lowFrequencyDeactivationCounter = hkMath::min2(islandA->m_lowFrequencyDeactivationCounter, islandB->m_lowFrequencyDeactivationCounter);
        }
    }
    hkAgentNnMachine_AppendTrack(islandA->m_agentTrack, islandB->m_agentTrack);

    {
        hkObjectIndex insertIndex = (hkObjectIndex)islandA->m_entities.getSize();
        islandA->m_entities.setSize(islandA->m_entities.getSize() + islandB->m_entities.getSize());
        for (int i = 0; i < islandB->m_entities.getSize(); ++i, insertIndex++)
        {
            islandA->m_entities[insertIndex] = islandB->m_entities[i];
            islandB->m_entities[i]->m_simulationIsland = islandA;
            islandB->m_entities[i]->m_storageIndex = insertIndex;
        }
    }
    {
        int insertIndex = islandA->m_actions.getSize();
        islandA->m_actions.setSize(islandA->m_actions.getSize() + islandB->m_actions.getSize());
        for (int i = 0; i < islandB->m_actions.getSize(); ++i)
        {
            if (islandB->m_actions[i] != HK_NULL)
            {
                islandA->m_actions[insertIndex] = islandB->m_actions[i];
                islandA->m_actions[insertIndex]->m_island = islandA;
                insertIndex++;
            }
        }
        islandA->m_actions.setSize(insertIndex);
    }
    {
        for (int e = 0; e < islandB->m_entities.getSize(); ++e)
        {
            hkEntity* entity = islandB->m_entities[e];
            hkConstraintInternal* ci = entity->m_constraintsMaster.begin();
            for (int c = entity->m_constraintsMaster.getSize() - 1; c >= 0; ci++, c--)
            {
                hkConstraintInstance* constraint = ci->m_constraint;
                constraint->setOwner(islandA);
            }
        }
        islandA->mergeConstraintInfo(*islandB);
    }
    {
        hkArray<hkSimulationIsland*>* arrayToRemoveFrom;
        hkObjectIndex indexToRemoveAt;
        if (islandB->m_isInActiveIslandsArray)
        {
            arrayToRemoveFrom = &world->m_activeSimulationIslands;
            indexToRemoveAt = (hkObjectIndex)islandB->m_storageIndex;
        }
        else
        {
            arrayToRemoveFrom = &world->m_inactiveSimulationIslands;
            indexToRemoveAt = (hkObjectIndex)islandB->m_storageIndex;
        }
        if (indexToRemoveAt < arrayToRemoveFrom->getSize() - 1)
        {
            (*arrayToRemoveFrom)[indexToRemoveAt] = (*arrayToRemoveFrom)[arrayToRemoveFrom->getSize() - 1];
            (*arrayToRemoveFrom)[indexToRemoveAt]->m_storageIndex = indexToRemoveAt;
        }
        (*arrayToRemoveFrom).popBack();
    }

    islandA->m_splitCheckRequested = islandA->m_splitCheckRequested || islandB->m_splitCheckRequested;
    islandA->m_actionListCleanupNeeded = islandA->m_actionListCleanupNeeded || islandB->m_actionListCleanupNeeded;
    islandA->m_active = finalActiveState;

    if (islandB->m_dirtyListIndex != 0xffff)
    {
        putIslandOnDirtyList(world, islandA);
    }
    removeIslandFromDirtyList(world, islandB);
    delete islandB;

    HK_TIMER_END();
    world->unlockAndAttemptToExecutePendingOperations();
    return islandA;
}

/* Name src: inferred. */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CC570 XB1.2.1 0x827E1A18 PC1.2 0x00724830 PC1.1 0x0079D1F0 PC1.0 0x0079D460 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::updateEntityBP(hkWorld* world, hkEntity* entity)
{
    if (world->m_lockCount)
    {
        hkWorldOperation::UpdateEntityBP operation;
        operation.m_entity = entity;
        world->queueOperation(operation);
        return;
    }
    const hkShape* shape = entity->m_collidable.getShape();
    world->m_lockCount = 1;
    if (shape)
    {
        hkLocalArray<hkBroadPhaseHandlePair> newPairs(world->m_broadPhaseQuerySize);
        hkLocalArray<hkBroadPhaseHandlePair> delPairs(world->m_broadPhaseQuerySize);
        hkAabb aabb;
        entity->m_collidable.getShape()->getAabb(entity->m_collidable.getTransform(), world->m_collisionInput->m_tolerance * 0.5f, aabb);
        hkBroadPhaseHandle* handle = entity->m_collidable.getBroadPhaseHandle();
        world->m_broadPhase->updateAabbs(&handle, &aabb, 1, newPairs, delPairs);
        if (newPairs.getSize() + delPairs.getSize() > 0)
        {
            hkTypedBroadPhaseDispatcher::removeDuplicates(reinterpret_cast<hkArray<hkTypedBroadPhaseHandlePair>&>(newPairs), reinterpret_cast<hkArray<hkTypedBroadPhaseHandlePair>&>(delPairs));
            world->m_broadPhaseDispatcher->removePairs(static_cast<hkTypedBroadPhaseHandlePair*>(delPairs.begin()), delPairs.getSize());
            world->m_broadPhaseDispatcher->addPairs(static_cast<hkTypedBroadPhaseHandlePair*>(newPairs.begin()), newPairs.getSize(), world->m_collisionFilter);
        }
    }
    world->m_lockCount--;
    world->attemptToExecutePendingOperations();
}

// The 3.1 form takes (body, newType, preferredActivation, collisionFilterUpdateMode).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CD4E0 XB1.2.1 0x827E2CC0 PC1.2 0x007257A0 PC1.1 0x0079E160 PC1.0 0x0079E3D0 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::setRigidBodyMotionType(hkRigidBody* body, hkMotion::MotionType newType, hkEntityActivation preferredActivation, hkUpdateCollisionFilterOnEntityMode collisionFilterUpdateMode)
{
    hkMotion::MotionType oldType = body->m_motion->getType();
    if (oldType == newType) return;

    hkBool newIsDynamic = (newType != hkMotion::MOTION_FIXED && newType != hkMotion::MOTION_KEYFRAMED);
    hkBool oldIsDynamic = (oldType != hkMotion::MOTION_FIXED && oldType != hkMotion::MOTION_KEYFRAMED);
    if (newIsDynamic && !oldIsDynamic && !static_cast<hkKeyframedRigidMotion*>(body->m_motion)->m_savedMotion) return;

    body->addReference();
    hkWorld* world = body->m_world;
    if (world && ((oldType == hkMotion::MOTION_FIXED) != (newType == hkMotion::MOTION_FIXED)))
    {
        hkInplaceArray<hkConstraintInstance*, 16> constraints;
        hkInplaceArray<hkAction*, 16> actions;
        hkAgentNnTrack removedAgents(world->m_collisionDispatcher->m_agent3AgentSize, world->m_collisionDispatcher->m_agent3SectorSize);
        world->blockExecutingPendingOperations(true);
        world->allowCriticalOperations(false);
        removeAttachedConstraints(body, constraints);
        if (newType != hkMotion::MOTION_FIXED) removeAttachedActionsFromFixedIsland(world, body, actions);
        else removeAttachedActionsFromDynamicIsland(world, body, actions);
        removeAttachedAgentsConnectingTheEntityAndAFixedPartnerEntityPlus(body->getSimulationIsland()->m_agentTrack, body, removedAgents, newType);
        if (oldType != hkMotion::MOTION_FIXED)
        {
            if (body->getSimulationIsland()->m_entities.getSize() > 2) body->getSimulationIsland()->m_splitCheckRequested = true;
        }
        removeEntitySI(world, body);
        replaceMotionObject(body, newType, newIsDynamic, oldIsDynamic);
        addEntitySI(world, body, preferredActivation);
        addActionsToEntitysIsland(world, body, actions);
        world->allowCriticalOperations(true);
        for (int i = 0; i < constraints.getSize(); i++)
        {
            hkConstraintInstance* constraint = constraints[i];
            constraint->pointNullsToFixedRigidBody();
            if (world->m_lockCount)
            {
                hkWorldConstraintUtil::addConstraint(world, constraint);
            }
            else
            {
                world->m_lockCount = 1;
                hkWorldConstraintUtil::addConstraint(world, constraint);
                world->m_lockCount--;
                world->attemptToExecutePendingOperations();
            }
            constraint->removeReference();
        }
        if (newType != hkMotion::MOTION_FIXED)
        {
            hkArray<hkLinkedCollidable::CollisionEntry>& entries = body->m_collidable.m_collisionEntries;
            for (int i = 0; i < entries.getSize(); i++)
            {
                hkEntity* partner = static_cast<hkEntity*>(entries[i].m_partner->getOwner());
                hkWorldOperationUtil::mergeIslandsIfNeeded(body, partner);
            }
        }
        hkAgentNnMachine_AppendTrack(body->getSimulationIsland()->m_agentTrack, removedAgents);
        if (newType == hkMotion::MOTION_FIXED)
        {
            hkSweptTransformUtil::freezeMotionState(world->m_dynamicsStepInfo.m_stepInfo.m_startTime, static_cast<hkRigidMotion*>(body->m_motion)->m_motionState);
            world->m_lockCount++;
            hkDiscreteSimulation::collideEntitiesBroadPhaseDiscrete(reinterpret_cast<hkEntity**>(&body), 1, world);
            world->m_simulation->resetCollisionInformationForEntities(reinterpret_cast<hkEntity**>(&body), 1, world);
            hkWorldCallbackUtil::fireInactiveEntityMoved(body->m_world, body);
            world->m_lockCount--;
        }
        world->updateCollisionFilterOnEntity(body, collisionFilterUpdateMode, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
        world->blockExecutingPendingOperations(false);
        if (world->m_lockCount == 0 && world->m_pendingOperationsCount)
            world->attemptToExecutePendingOperations();
    }
    else
    {
        replaceMotionObject(body, newType, newIsDynamic, oldIsDynamic);
        if (world)
        {
            world->allowCriticalOperations(false);
            if (world->m_simulationType >= hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS && newType == hkMotion::MOTION_KEYFRAMED)
                removeToiEventsOfEntity(reinterpret_cast<hkContinuousSimulation*>(world->m_simulation), body);
            world->allowCriticalOperations(true);
            world->updateCollisionFilterOnEntity(body, collisionFilterUpdateMode, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
        }
    }
    body->removeReference();
}

// Union-find over the entities of every active island flagged m_splitCheckRequested: unconnected groups get a new
// island each; entities, constraint infos, actions and agent entries are moved over.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CCC90 XB1.2.1 0x827E2290 PC1.2 0x00724F50 PC1.1 0x0079D910 PC1.0 0x0079DB80 XB1.0 ?.
void HK_CALL hkWorldOperationUtil::splitSimulationIslands(hkWorld* world)
{
    if (!world->m_wantSimulationIslands) return;
    for (int islandIndex = world->m_activeSimulationIslands.getSize() - 1; islandIndex >= 0; islandIndex--)
    {
        hkSimulationIsland* island = world->m_activeSimulationIslands[islandIndex];
        if (island->m_splitCheckRequested)
        {
            hkLocalArray<int> parents(island->m_entities.getSize());
            hkUnionFind unionFind(parents, island->m_entities.getSize());
            hkBool connected = island->isFullyConnected(unionFind);
            if (!connected)
            {
                hkInplaceArray<int, 32> elementsPerGroup;
                unionFind.assignGroups(elementsPerGroup);

                hkInplaceArray<hkSimulationIsland*, 32> newIslands;
                newIslands.pushBack(island);
                for (int g = 1; g < elementsPerGroup.getSize(); g++)
                {
                    hkSimulationIsland* newIsland = new hkSimulationIsland(world);
                    world->m_activeSimulationIslands.pushBack(newIsland);
                    newIsland->m_storageIndex = (hkUint16)(world->m_activeSimulationIslands.getSize() - 1);
                    newIslands.pushBack(newIsland);
                    newIsland->m_entities.reserveExactly(elementsPerGroup[g]);
                }

                hkEntity** oldEntities = island->m_entities.m_data;
                int numOldEntities = island->m_entities.m_size;
                island->m_entities.m_size = 0;
                for (int e = 0; e < numOldEntities; e++)
                {
                    hkSimulationIsland* newIsland = newIslands[parents[e]];
                    hkEntity* entity = oldEntities[e];
                    entity->m_simulationIsland = newIsland;
                    entity->m_storageIndex = (hkUint16)newIsland->m_entities.getSize();
                    newIsland->m_entities.pushBack(entity);
                    if (island != newIsland)
                    {
                        int motionSize = entity->m_motion->getAccumulatorSize();
                        island->m_sumSizeOfMotions -= motionSize;
                        newIsland->m_sumSizeOfMotions += motionSize;
                        hkConstraintInternal* master = entity->m_constraintsMaster.m_data;
                        for (int c = 0; c < entity->m_constraintsMaster.m_size; c++)
                        {
                            hkConstraintInfo info;
                            master->m_constraint->getData()->getConstraintInfo(info); HK_CONSTRAINT_INFO_ADD_PTR64_SLACK(info);
                            island->subConstraintInfo(master->m_constraint, info);
                            newIsland->addConstraintInfo(master->m_constraint, info);
                            master->m_constraint->setOwner(newIsland);
                            master++;
                        }
                    }
                }

                hkSimulationIsland* fixedIsland = world->m_fixedIsland;
                hkAction** oldActions = island->m_actions.m_data;
                int numOldActions = island->m_actions.m_size;
                island->m_actions.m_size = 0;
                for (int a = 0; a < numOldActions; a++)
                {
                    hkAction* action = oldActions[a];
                    if (action)
                    {
                        hkSimulationIsland* actionIsland = HK_NULL;
                        {
                            hkInplaceArray<hkEntity*, 16> entities;
                            action->getEntities(entities);
                            for (int k = 0; k < entities.getSize(); k++)
                            {
                                actionIsland = entities[k]->getSimulationIsland();
                                if (actionIsland != fixedIsland) break;
                            }
                        }
                        action->setSimulationIsland(actionIsland);
                        actionIsland->m_actions.pushBack(action);
                    }
                }

                {
                    hkAgentNnTrack oldTrack(world->m_collisionDispatcher->m_agent3AgentSize, world->m_collisionDispatcher->m_agent3SectorSize);
                    {
                        if (island->m_agentTrack.m_sectors.getSize() == 1)
                        {
                            oldTrack.m_sectors.pushBackUnchecked(island->m_agentTrack.m_sectors[0]);
                            island->m_agentTrack.m_sectors.clear();
                        }
                        else if (island->m_agentTrack.m_sectors.getSize() > 1)
                        {
                            oldTrack.m_sectors.reserveExactly(2);
                            oldTrack.m_sectors.swap(island->m_agentTrack.m_sectors);
                        }
                        hkAlgorithm::swap(oldTrack.m_bytesUsedInLastSector, island->m_agentTrack.m_bytesUsedInLastSector);
                    }
                    for (int sectorIndex = 0; sectorIndex < oldTrack.m_sectors.getSize(); )
                    {
                        hkAgentNnSector* currentSector = oldTrack.m_sectors[sectorIndex];
                        hkAgentNnEntry* entry = currentSector->getBegin();
                        sectorIndex++;
                        hkAgentNnEntry* endEntry = (sectorIndex == oldTrack.m_sectors.getSize()) ?
                            hkAddByteOffset(entry, oldTrack.m_bytesUsedInLastSector) : hkAddByteOffset(entry, oldTrack.m_sectorSize);
                        for( ; entry < endEntry; entry = hkAddByteOffset( entry, entry->m_size ) )
                        {
                            hkSimulationIsland* newIsland = static_cast<hkEntity*>(entry->getCollidableA()->getOwner())->getSimulationIsland();
                            if ( newIsland->isFixed() )
                            {
                                newIsland = static_cast<hkEntity*>( entry->getCollidableB()->getOwner() )->getSimulationIsland();
                            }
                            hkAgentNnMachine_InternalStealAgent(newIsland->m_agentTrack, entry);
                        }
                        hkMemory::getInstance().deallocateChunk(currentSector, oldTrack.m_sectorSize, HK_MEMORY_CLASS_CDINFO);
                    }
                    oldTrack.m_sectors.clear();
                }
                {
                    hkInplaceArray<hkAgentNnSector*,1>& sectors = island->m_agentTrack.m_sectors;
                    if ((sectors.m_capacityAndFlags & hkArray<hkAgentNnSector*>::DONT_DEALLOCATE_FLAG) == 0)
                    {
                        int sz = sectors.m_size;
                        if (sz < 1 || sz + sz < (sectors.m_capacityAndFlags & hkArray<hkAgentNnSector*>::CAPACITY_MASK))
                            hkArrayUtil::_reduce(&sectors, sizeof(void*), reinterpret_cast<char*>(sectors.m_storage), 1);
                    }
                }
            }
            island->m_splitCheckRequested = false;
        }
    }
}

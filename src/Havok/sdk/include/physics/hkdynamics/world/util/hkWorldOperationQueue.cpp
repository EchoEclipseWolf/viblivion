// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWorldOperationQueue.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/htl/hkArray.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/string/hkString.h>
#include <hkdynamics/action/hkAction.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/simulation/hkSimulation.h>
#include <hkdynamics/world/util/hkWorldOperationQueue.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.inl>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline static void addReferenceTo(hkReferencedObject* obj) { obj->addReference(); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline static void removeReferenceFrom(hkReferencedObject* obj) { obj->removeReference(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D87A0 XB1.2.1 0x827EF5E0 PC1.2 0x007309E0 PC1.1 0x007C1C70 PC1.0 0x007C1BF0 XB1.0 ?.
hkWorldOperationQueue::hkWorldOperationQueue(hkWorld* world)
	: m_criticalSection(4000)
{
	m_world = world;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D87E0 XB1.2.1 ? PC1.2 0x00730A20 PC1.1 0x007C1CB0 PC1.0 0x007C1C30 XB1.0 ?.
hkWorldOperationQueue::~hkWorldOperationQueue()
{
}

// Name src: TDU PDB. The operation is copied (0x14 bytes) into the pending array under the.
// FUNCTION PC1.2.1 0x008D8830 XB1.2.1 0x827EF688 PC1.2 0x00730A70 PC1.1 0x007C1D00 PC1.0 0x007C1C80 XB1.0 ?.
// The operation is copied (0x14 bytes) into the pending array under the
// critical section and every object it refers to is referenced so it stays alive until the operation is executed (batch operations
// duplicate their arrays; update-broad-phase duplicates its aabb). Types 29/30 (reference add/remove on a world object) take their reference and
// drop the queued entry again; types 20 and 31 hold no references.
void hkWorldOperationQueue::queueOperation(const hkWorldOperation::BaseOperation& operation)
{
	m_criticalSection.enter();
	hkWorldOperation::BiggestOperation& newOperation = m_pending.expandOne();
	m_world->m_pendingOperationsCount++;
	hkString::memCpy(&newOperation, &operation, sizeof(hkWorldOperation::BiggestOperation));
	switch (newOperation.m_type)
	{
	case hkWorldOperation::WORLD_OBJECT_SET_SHAPE:
	{
		hkWorldOperation::SetWorldObjectShape& op = reinterpret_cast<hkWorldOperation::SetWorldObjectShape&>(newOperation);
		addReferenceTo(op.m_worldObject);
		addReferenceTo(const_cast<hkShape*>(op.m_shape));
		break;
	}
	case hkWorldOperation::ISLAND_MERGE:
	{
		hkWorldOperation::MergeIslands& op = reinterpret_cast<hkWorldOperation::MergeIslands&>(newOperation);
		addReferenceTo(op.m_entities[0]);
		addReferenceTo(op.m_entities[1]);
		break;
	}
	case hkWorldOperation::ENTITY_BATCH_ADD:
	{
		hkWorldOperation::AddEntityBatch& op = reinterpret_cast<hkWorldOperation::AddEntityBatch&>(newOperation);
		const hkWorldOperation::AddEntityBatch& src = reinterpret_cast<const hkWorldOperation::AddEntityBatch&>(operation);
		op.m_entities = hkAllocateChunk<hkEntity*>(op.m_numEntities, HK_MEMORY_CLASS_DYNAMICS);
		hkString::memCpy(op.m_entities, src.m_entities, src.m_numEntities * sizeof(hkEntity*));
		hkEntity** end = op.m_entities + op.m_numEntities;
		for (hkEntity** it = op.m_entities; it < end; ++it)
		{
			addReferenceTo(*it);
		}
		break;
	}
	case hkWorldOperation::ENTITY_BATCH_REMOVE:
	{
		hkWorldOperation::RemoveEntityBatch& op = reinterpret_cast<hkWorldOperation::RemoveEntityBatch&>(newOperation);
		const hkWorldOperation::RemoveEntityBatch& src = reinterpret_cast<const hkWorldOperation::RemoveEntityBatch&>(operation);
		op.m_entities = hkAllocateChunk<hkEntity*>(op.m_numEntities, HK_MEMORY_CLASS_DYNAMICS);
		hkString::memCpy(op.m_entities, src.m_entities, src.m_numEntities * sizeof(hkEntity*));
		hkEntity** end = op.m_entities + op.m_numEntities;
		for (hkEntity** it = op.m_entities; it < end; ++it)
		{
			addReferenceTo(*it);
		}
		break;
	}
	case hkWorldOperation::PHANTOM_BATCH_ADD:
	{
		hkWorldOperation::AddPhantomBatch& op = reinterpret_cast<hkWorldOperation::AddPhantomBatch&>(newOperation);
		const hkWorldOperation::AddPhantomBatch& src = reinterpret_cast<const hkWorldOperation::AddPhantomBatch&>(operation);
		op.m_phantoms = hkAllocateChunk<hkPhantom*>(op.m_numPhantoms, HK_MEMORY_CLASS_DYNAMICS);
		hkString::memCpy(op.m_phantoms, src.m_phantoms, src.m_numPhantoms * sizeof(hkPhantom*));
		hkPhantom** end = op.m_phantoms + op.m_numPhantoms;
		for (hkPhantom** it = op.m_phantoms; it < end; ++it)
		{
			addReferenceTo(*it);
		}
		break;
	}
	case hkWorldOperation::PHANTOM_BATCH_REMOVE:
	{
		hkWorldOperation::RemovePhantomBatch& op = reinterpret_cast<hkWorldOperation::RemovePhantomBatch&>(newOperation);
		const hkWorldOperation::RemovePhantomBatch& src = reinterpret_cast<const hkWorldOperation::RemovePhantomBatch&>(operation);
		op.m_phantoms = hkAllocateChunk<hkPhantom*>(op.m_numPhantoms, HK_MEMORY_CLASS_DYNAMICS);
		hkString::memCpy(op.m_phantoms, src.m_phantoms, src.m_numPhantoms * sizeof(hkPhantom*));
		hkPhantom** end = op.m_phantoms + op.m_numPhantoms;
		for (hkPhantom** it = op.m_phantoms; it < end; ++it)
		{
			addReferenceTo(*it);
		}
		break;
	}
	case hkWorldOperation::PHANTOM_UPDATE_BROAD_PHASE:
	{
		hkWorldOperation::UpdatePhantomBP& op = reinterpret_cast<hkWorldOperation::UpdatePhantomBP&>(newOperation);
		addReferenceTo(op.m_phantom);
		const hkWorldOperation::UpdatePhantomBP& coperation = reinterpret_cast<const hkWorldOperation::UpdatePhantomBP&>(operation);
		op.m_aabb = new hkAabb(coperation.m_aabb->m_min, coperation.m_aabb->m_max);
		break;
	}
	case hkWorldOperation::ENTITY_BATCH_REINTEGRATE_AND_RECOLLIDE:
	{
		hkWorldOperation::ReintegrateAndRecollideEntityBatch& op = reinterpret_cast<hkWorldOperation::ReintegrateAndRecollideEntityBatch&>(newOperation);
		const hkWorldOperation::ReintegrateAndRecollideEntityBatch& src = reinterpret_cast<const hkWorldOperation::ReintegrateAndRecollideEntityBatch&>(operation);
		op.m_entities = hkAllocateChunk<hkEntity*>(op.m_numEntities, HK_MEMORY_CLASS_DYNAMICS);
		hkString::memCpy(op.m_entities, src.m_entities, src.m_numEntities * sizeof(hkEntity*));
		hkEntity** end = op.m_entities + op.m_numEntities;
		for (hkEntity** it = op.m_entities; it < end; ++it)
		{
			addReferenceTo(*it);
		}
		break;
	}
	case hkWorldOperation::UPDATE_FILTER_WORLD:
	case hkWorldOperation::ACTIVATE_REGION:
		break;
	case hkWorldOperation::WORLD_OBJECT_ADD_REFERENCE:
	case hkWorldOperation::WORLD_OBJECT_REMOVE_REFERENCE:
		addReferenceTo(reinterpret_cast<hkWorldOperation::AddReference&>(newOperation).m_worldObject);
		m_pending.setSizeUnchecked(m_pending.getSize() - 1);
		m_world->m_pendingOperationsCount--;
		break;
	case hkWorldOperation::ENTITY_ADD:
		addReferenceTo(reinterpret_cast<hkWorldOperation::AddEntity&>(newOperation).m_entity);
		break;
	case hkWorldOperation::ENTITY_REMOVE:
		addReferenceTo(reinterpret_cast<hkWorldOperation::RemoveEntity&>(newOperation).m_entity);
		break;
	case hkWorldOperation::ENTITY_UPDATE_BROAD_PHASE:
		addReferenceTo(reinterpret_cast<hkWorldOperation::UpdateEntityBP&>(newOperation).m_entity);
		break;
	case hkWorldOperation::RIGIDBODY_SET_MOTION_TYPE:
		addReferenceTo(reinterpret_cast<hkWorldOperation::SetRigidBodyMotionType&>(newOperation).m_rigidBody);
		break;
	case hkWorldOperation::CONSTRAINT_ADD:
		addReferenceTo(reinterpret_cast<hkWorldOperation::AddConstraint&>(newOperation).m_constraint);
		break;
	case hkWorldOperation::CONSTRAINT_REMOVE:
		addReferenceTo(reinterpret_cast<hkWorldOperation::RemoveConstraint&>(newOperation).m_constraint);
		break;
	case hkWorldOperation::ACTION_ADD:
		addReferenceTo(reinterpret_cast<hkWorldOperation::AddAction&>(newOperation).m_action);
		break;
	case hkWorldOperation::ACTION_REMOVE:
		addReferenceTo(reinterpret_cast<hkWorldOperation::RemoveAction&>(newOperation).m_action);
		break;
	case hkWorldOperation::PHANTOM_ADD:
		addReferenceTo(reinterpret_cast<hkWorldOperation::AddPhantom&>(newOperation).m_phantom);
		break;
	case hkWorldOperation::PHANTOM_REMOVE:
		addReferenceTo(reinterpret_cast<hkWorldOperation::RemovePhantom&>(newOperation).m_phantom);
		break;
	case hkWorldOperation::UPDATE_FILTER_ENTITY:
		addReferenceTo(reinterpret_cast<hkWorldOperation::UpdateFilterOnEntity&>(newOperation).m_entity);
		break;
	case hkWorldOperation::UPDATE_FILTER_PHANTOM:
		addReferenceTo(reinterpret_cast<hkWorldOperation::UpdateFilterOnPhantom&>(newOperation).m_phantom);
		break;
	case hkWorldOperation::UPDATE_MOVED_BODY_INFO:
		addReferenceTo(reinterpret_cast<hkWorldOperation::UpdateMovedBodyInfo&>(newOperation).m_entity);
		break;
	case hkWorldOperation::RIGIDBODY_SET_POSITION_AND_ROTATION:
		addReferenceTo(reinterpret_cast<hkWorldOperation::SetRigidBodyPositionAndRotation&>(newOperation).m_rigidBody);
		break;
	case hkWorldOperation::RIGIDBODY_SET_LINEAR_VELOCITY:
		addReferenceTo(reinterpret_cast<hkWorldOperation::SetRigidBodyLinearVelocity&>(newOperation).m_rigidBody);
		break;
	case hkWorldOperation::RIGIDBODY_SET_ANGULAR_VELOCITY:
		addReferenceTo(reinterpret_cast<hkWorldOperation::SetRigidBodyAngularVelocity&>(newOperation).m_rigidBody);
		break;
	case hkWorldOperation::RIGIDBODY_APPLY_LINEAR_IMPULSE:
		addReferenceTo(reinterpret_cast<hkWorldOperation::ApplyRigidBodyLinearImpulse&>(newOperation).m_rigidBody);
		break;
	case hkWorldOperation::RIGIDBODY_APPLY_POINT_IMPULSE:
		addReferenceTo(reinterpret_cast<hkWorldOperation::ApplyRigidBodyPointImpulse&>(newOperation).m_rigidBody);
		break;
	case hkWorldOperation::RIGIDBODY_APPLY_ANGULAR_IMPULSE:
		addReferenceTo(reinterpret_cast<hkWorldOperation::ApplyRigidBodyAngularImpulse&>(newOperation).m_rigidBody);
		break;
	case hkWorldOperation::ACTIVATE_ENTITY:
		addReferenceTo(reinterpret_cast<hkWorldOperation::ActivateEntity&>(newOperation).m_entity);
		break;
	case hkWorldOperation::DEACTIVATE_ENTITY:
		addReferenceTo(reinterpret_cast<hkWorldOperation::DeactivateEntity&>(newOperation).m_entity);
		break;
	case hkWorldOperation::USER_CALLBACK:
		addReferenceTo(reinterpret_cast<hkWorldOperation::UserCallbackOperation&>(newOperation).m_userCallback);
		break;
	}
	m_criticalSection.leave();
}

// Name src: TDU PDB. The pending operations are moved into a local array (so operations queued while.
// FUNCTION PC1.2.1 0x008D8BF0 XB1.2.1 0x827EFAC0 PC1.2 0x00730E30 PC1.1 0x007C20C0 PC1.0 0x007C2040 XB1.0 ?.
// The pending operations are moved into a local array (so operations queued while
// executing go to the fresh m_pending and are handled by a recursive call), then each is executed on the world (only when the object still belongs to
// it) and the references queueOperation took are released (batch arrays / aabbs freed).
void hkWorldOperationQueue::executeAllPending()
{
	hkInplaceArray<hkWorldOperation::BiggestOperation, 16> local;
	local.swap(m_pending);
	m_world->m_pendingOperationQueueCount++;
	for (int i = 0; i < local.getSize(); i++)
	{
		hkWorldOperation::BaseOperation* op = &local[i];
		switch (op->m_type)
		{
		case hkWorldOperation::ENTITY_ADD:
		{
			hkWorldOperation::AddEntity& o = reinterpret_cast<hkWorldOperation::AddEntity&>(*op);
			if (o.m_entity->getWorld() == HK_NULL)
			{
				m_world->addEntity(o.m_entity, static_cast<hkEntityActivation>(o.m_activation));
			}
			removeReferenceFrom(o.m_entity);
			break;
		}
		case hkWorldOperation::ENTITY_REMOVE:
		{
			hkWorldOperation::RemoveEntity& o = reinterpret_cast<hkWorldOperation::RemoveEntity&>(*op);
			if (o.m_entity->getWorld() == m_world)
			{
				m_world->removeEntity(o.m_entity);
			}
			removeReferenceFrom(o.m_entity);
			break;
		}
		case hkWorldOperation::RIGIDBODY_SET_MOTION_TYPE:
		{
			hkWorldOperation::SetRigidBodyMotionType& o = reinterpret_cast<hkWorldOperation::SetRigidBodyMotionType&>(*op);
			o.m_rigidBody->setMotionType(static_cast<hkMotion::MotionType>(o.m_motionType), static_cast<hkEntityActivation>(o.m_activation), static_cast<hkUpdateCollisionFilterOnEntityMode>(o.m_collisionFilterUpdateMode));
			removeReferenceFrom(o.m_rigidBody);
			break;
		}
		case hkWorldOperation::WORLD_OBJECT_SET_SHAPE:
		{
			hkWorldOperation::SetWorldObjectShape& o = reinterpret_cast<hkWorldOperation::SetWorldObjectShape&>(*op);
			o.m_worldObject->setShape(const_cast<hkShape*>(o.m_shape));
			removeReferenceFrom(o.m_worldObject);
			removeReferenceFrom(const_cast<hkShape*>(o.m_shape));
			break;
		}
		case hkWorldOperation::ENTITY_BATCH_ADD:
		{
			hkWorldOperation::AddEntityBatch& o = reinterpret_cast<hkWorldOperation::AddEntityBatch&>(*op);
			m_world->addEntityBatch(o.m_entities, o.m_numEntities, static_cast<hkEntityActivation>(o.m_activation));
			hkEntity** e = o.m_entities;
			hkEntity** eEnd = e + o.m_numEntities;
			while (e < eEnd)
			{
				removeReferenceFrom((e++)[0]);
			}
			hkMemory::getInstance().deallocateChunk(o.m_entities, o.m_numEntities * sizeof(hkEntity*), HK_MEMORY_CLASS_DYNAMICS);
			break;
		}
		case hkWorldOperation::ENTITY_BATCH_REMOVE:
		{
			hkWorldOperation::RemoveEntityBatch& o = reinterpret_cast<hkWorldOperation::RemoveEntityBatch&>(*op);
			m_world->removeEntityBatch(o.m_entities, o.m_numEntities);
			hkEntity** e = o.m_entities;
			hkEntity** eEnd = e + o.m_numEntities;
			while (e < eEnd)
			{
				removeReferenceFrom((e++)[0]);
			}
			hkMemory::getInstance().deallocateChunk(o.m_entities, o.m_numEntities * sizeof(hkEntity*), HK_MEMORY_CLASS_DYNAMICS);
			break;
		}
		case hkWorldOperation::CONSTRAINT_ADD:
		{
			hkWorldOperation::AddConstraint& o = reinterpret_cast<hkWorldOperation::AddConstraint&>(*op);
			if (o.m_constraint->getOwner() == HK_NULL && o.m_constraint->m_entities[0]->getWorld() == m_world && o.m_constraint->m_entities[1]->getWorld() == m_world)
			{
				m_world->addConstraint(o.m_constraint);
			}
			removeReferenceFrom(o.m_constraint);
			break;
		}
		case hkWorldOperation::CONSTRAINT_REMOVE:
		{
			hkWorldOperation::RemoveConstraint& o = reinterpret_cast<hkWorldOperation::RemoveConstraint&>(*op);
			if (o.m_constraint->getOwner() != HK_NULL)
			{
				m_world->removeConstraint(o.m_constraint);
			}
			removeReferenceFrom(o.m_constraint);
			break;
		}
		case hkWorldOperation::ACTION_ADD:
		{
			hkWorldOperation::AddAction& o = reinterpret_cast<hkWorldOperation::AddAction&>(*op);
			if (o.m_action->getWorld() == HK_NULL)
			{
				hkBool allActionsInWorld = true;
				hkArray<hkEntity*> actionEntities;
				o.m_action->getEntities(actionEntities);
				for (int k = 0; k < actionEntities.getSize(); k++)
				{
					if (actionEntities[k]->getWorld() != m_world)
					{
						allActionsInWorld = false;
						break;
					}
				}
				if (allActionsInWorld)
				{
					m_world->addAction(o.m_action);
				}
			}
			removeReferenceFrom(o.m_action);
			break;
		}
		case hkWorldOperation::ACTION_REMOVE:
		{
			hkWorldOperation::RemoveAction& o = reinterpret_cast<hkWorldOperation::RemoveAction&>(*op);
			if (o.m_action->getSimulationIsland() != HK_NULL)
			{
				m_world->removeAction(o.m_action);
			}
			removeReferenceFrom(o.m_action);
			break;
		}
		case hkWorldOperation::ISLAND_MERGE:
		{
			hkWorldOperation::MergeIslands& o = reinterpret_cast<hkWorldOperation::MergeIslands&>(*op);
			if (o.m_entities[0]->getWorld() == m_world && o.m_entities[1]->getWorld() == m_world)
			{
				hkWorldOperationUtil::mergeIslandsIfNeeded(o.m_entities[0], o.m_entities[1]);
			}
			removeReferenceFrom(o.m_entities[0]);
			removeReferenceFrom(o.m_entities[1]);
			break;
		}
		case hkWorldOperation::PHANTOM_ADD:
		{
			hkWorldOperation::AddPhantom& o = reinterpret_cast<hkWorldOperation::AddPhantom&>(*op);
			if (o.m_phantom->getWorld() == HK_NULL)
			{
				m_world->addPhantom(o.m_phantom);
			}
			removeReferenceFrom(o.m_phantom);
			break;
		}
		case hkWorldOperation::PHANTOM_REMOVE:
		{
			hkWorldOperation::RemovePhantom& o = reinterpret_cast<hkWorldOperation::RemovePhantom&>(*op);
			if (o.m_phantom->getWorld() == m_world)
			{
				m_world->removePhantom(o.m_phantom);
			}
			removeReferenceFrom(o.m_phantom);
			break;
		}
		case hkWorldOperation::PHANTOM_BATCH_ADD:
		{
			hkWorldOperation::AddPhantomBatch& o = reinterpret_cast<hkWorldOperation::AddPhantomBatch&>(*op);
			m_world->addPhantomBatch(o.m_phantoms, o.m_numPhantoms);
			hkPhantom** e = o.m_phantoms;
			hkPhantom** eEnd = e + o.m_numPhantoms;
			while (e < eEnd)
			{
				removeReferenceFrom((e++)[0]);
			}
			hkMemory::getInstance().deallocateChunk(o.m_phantoms, o.m_numPhantoms * sizeof(hkPhantom*), HK_MEMORY_CLASS_DYNAMICS);
			break;
		}
		case hkWorldOperation::PHANTOM_BATCH_REMOVE:
		{
			hkWorldOperation::RemovePhantomBatch& o = reinterpret_cast<hkWorldOperation::RemovePhantomBatch&>(*op);
			m_world->removePhantomBatch(o.m_phantoms, o.m_numPhantoms);
			hkPhantom** e = o.m_phantoms;
			hkPhantom** eEnd = e + o.m_numPhantoms;
			while (e < eEnd)
			{
				removeReferenceFrom((e++)[0]);
			}
			hkMemory::getInstance().deallocateChunk(o.m_phantoms, o.m_numPhantoms * sizeof(hkPhantom*), HK_MEMORY_CLASS_DYNAMICS);
			break;
		}
		case hkWorldOperation::ENTITY_UPDATE_BROAD_PHASE:
		{
			hkWorldOperation::UpdateEntityBP& o = reinterpret_cast<hkWorldOperation::UpdateEntityBP&>(*op);
			if (o.m_entity->getWorld() == m_world)
			{
				hkWorldOperationUtil::updateEntityBP(m_world, o.m_entity);
			}
			o.m_entity->removeReference();
			break;
		}
		case hkWorldOperation::PHANTOM_UPDATE_BROAD_PHASE:
		{
			hkWorldOperation::UpdatePhantomBP& o = reinterpret_cast<hkWorldOperation::UpdatePhantomBP&>(*op);
			if (o.m_phantom->getWorld() == m_world)
			{
				o.m_phantom->updateBroadPhase(*o.m_aabb);
			}
			removeReferenceFrom(o.m_phantom);
			delete o.m_aabb;
			break;
		}
		case hkWorldOperation::UPDATE_FILTER_ENTITY:
		{
			hkWorldOperation::UpdateFilterOnEntity& o = reinterpret_cast<hkWorldOperation::UpdateFilterOnEntity&>(*op);
			if (o.m_entity->getWorld() == m_world)
			{
				m_world->updateCollisionFilterOnEntity(o.m_entity, static_cast<hkUpdateCollisionFilterOnEntityMode>(o.m_collisionFilterUpdateMode), static_cast<hkUpdateCollectionFilterMode>(o.m_updateShapeCollections));
			}
			removeReferenceFrom(o.m_entity);
			break;
		}
		case hkWorldOperation::UPDATE_FILTER_PHANTOM:
		{
			hkWorldOperation::UpdateFilterOnPhantom& o = reinterpret_cast<hkWorldOperation::UpdateFilterOnPhantom&>(*op);
			if (o.m_phantom->getWorld() == m_world)
			{
				m_world->updateCollisionFilterOnPhantom(o.m_phantom, static_cast<hkUpdateCollectionFilterMode>(o.m_updateShapeCollections));
			}
			removeReferenceFrom(o.m_phantom);
			break;
		}
		case hkWorldOperation::UPDATE_FILTER_WORLD:
		{
			hkWorldOperation::UpdateFilterOnWorld& o = reinterpret_cast<hkWorldOperation::UpdateFilterOnWorld&>(*op);
			m_world->updateCollisionFilterOnWorld(static_cast<hkUpdateCollisionFilterOnWorldMode>(o.m_collisionFilterUpdateMode), static_cast<hkUpdateCollectionFilterMode>(o.m_updateShapeCollections));
			break;
		}
		case hkWorldOperation::UPDATE_MOVED_BODY_INFO:
		{
			hkWorldOperation::UpdateMovedBodyInfo& o = reinterpret_cast<hkWorldOperation::UpdateMovedBodyInfo&>(*op);
			hkRigidBody::updateBroadphaseAndResetCollisionInformationOfWarpedBody(o.m_entity);
			removeReferenceFrom(o.m_entity);
			break;
		}
		case hkWorldOperation::RIGIDBODY_SET_POSITION_AND_ROTATION:
		{
			hkWorldOperation::SetRigidBodyPositionAndRotation& o = reinterpret_cast<hkWorldOperation::SetRigidBodyPositionAndRotation&>(*op);
			o.m_rigidBody->setPositionAndRotation(o.m_positionAndRotation[0], reinterpret_cast<hkQuaternion&>(o.m_positionAndRotation[1]));
			hkMemory::getInstance().deallocateChunk(o.m_positionAndRotation, 2 * sizeof(hkVector4), HK_MEMORY_CLASS_DYNAMICS);
			removeReferenceFrom(o.m_rigidBody);
			break;
		}
		case hkWorldOperation::RIGIDBODY_SET_LINEAR_VELOCITY:
		{
			hkWorldOperation::SetRigidBodyLinearVelocity& o = reinterpret_cast<hkWorldOperation::SetRigidBodyLinearVelocity&>(*op);
			hkVector4 v;
			v(0) = o.m_linearVelocity[0];
			v(1) = o.m_linearVelocity[1];
			v(2) = o.m_linearVelocity[2];
			v(3) = 0.0f;
			o.m_rigidBody->setLinearVelocity(v);
			removeReferenceFrom(o.m_rigidBody);
			break;
		}
		case hkWorldOperation::RIGIDBODY_SET_ANGULAR_VELOCITY:
		{
			hkWorldOperation::SetRigidBodyAngularVelocity& o = reinterpret_cast<hkWorldOperation::SetRigidBodyAngularVelocity&>(*op);
			hkVector4 v;
			v(0) = o.m_angularVelocity[0];
			v(1) = o.m_angularVelocity[1];
			v(2) = o.m_angularVelocity[2];
			v(3) = 0.0f;
			o.m_rigidBody->setAngularVelocity(v);
			removeReferenceFrom(o.m_rigidBody);
			break;
		}
		case hkWorldOperation::RIGIDBODY_APPLY_LINEAR_IMPULSE:
		{
			hkWorldOperation::ApplyRigidBodyLinearImpulse& o = reinterpret_cast<hkWorldOperation::ApplyRigidBodyLinearImpulse&>(*op);
			hkVector4 v;
			v(0) = o.m_linearImpulse[0];
			v(1) = o.m_linearImpulse[1];
			v(2) = o.m_linearImpulse[2];
			v(3) = 0.0f;
			o.m_rigidBody->applyLinearImpulse(v);
			removeReferenceFrom(o.m_rigidBody);
			break;
		}
		case hkWorldOperation::RIGIDBODY_APPLY_POINT_IMPULSE:
		{
			hkWorldOperation::ApplyRigidBodyPointImpulse& o = reinterpret_cast<hkWorldOperation::ApplyRigidBodyPointImpulse&>(*op);
			o.m_rigidBody->applyPointImpulse(o.m_pointAndImpulse[1], o.m_pointAndImpulse[0]);
			hkMemory::getInstance().deallocateChunk(o.m_pointAndImpulse, 2 * sizeof(hkVector4), HK_MEMORY_CLASS_DYNAMICS);
			removeReferenceFrom(o.m_rigidBody);
			break;
		}
		case hkWorldOperation::RIGIDBODY_APPLY_ANGULAR_IMPULSE:
		{
			hkWorldOperation::ApplyRigidBodyAngularImpulse& o = reinterpret_cast<hkWorldOperation::ApplyRigidBodyAngularImpulse&>(*op);
			hkVector4 v;
			v(0) = o.m_angularImpulse[0];
			v(1) = o.m_angularImpulse[1];
			v(2) = o.m_angularImpulse[2];
			v(3) = 0.0f;
			o.m_rigidBody->applyAngularImpulse(v);
			removeReferenceFrom(o.m_rigidBody);
			break;
		}
		case hkWorldOperation::ACTIVATE_REGION:
		{
			hkWorldOperation::ActivateRegion& o = reinterpret_cast<hkWorldOperation::ActivateRegion&>(*op);
			m_world->activateRegion(*o.m_aabb);
			hkMemory::getInstance().deallocateChunk(o.m_aabb, sizeof(hkAabb), HK_MEMORY_CLASS_DYNAMICS);
			break;
		}
		case hkWorldOperation::ACTIVATE_ENTITY:
		{
			hkWorldOperation::ActivateEntity& o = reinterpret_cast<hkWorldOperation::ActivateEntity&>(*op);
			o.m_entity->activate();
			removeReferenceFrom(o.m_entity);
			break;
		}
		case hkWorldOperation::DEACTIVATE_ENTITY:
		{
			hkWorldOperation::DeactivateEntity& o = reinterpret_cast<hkWorldOperation::DeactivateEntity&>(*op);
			if (o.m_entity->getWorld() == m_world)
			{
				o.m_entity->deactivate();
			}
			removeReferenceFrom(o.m_entity);
			break;
		}
		case hkWorldOperation::ENTITY_BATCH_REINTEGRATE_AND_RECOLLIDE:
		{
			hkWorldOperation::ReintegrateAndRecollideEntityBatch& o = reinterpret_cast<hkWorldOperation::ReintegrateAndRecollideEntityBatch&>(*op);
			m_world->m_simulation->reintegrateAndRecollideEntities(o.m_entities, o.m_numEntities, m_world);
			hkEntity** e = o.m_entities;
			hkEntity** eEnd = e + o.m_numEntities;
			while (e < eEnd)
			{
				removeReferenceFrom((e++)[0]);
			}
			hkMemory::getInstance().deallocateChunk(o.m_entities, o.m_numEntities * sizeof(hkEntity*), HK_MEMORY_CLASS_DYNAMICS);
			break;
		}
		case hkWorldOperation::USER_CALLBACK:
		{
			hkWorldOperation::UserCallbackOperation& o = reinterpret_cast<hkWorldOperation::UserCallbackOperation&>(*op);
			o.m_userCallback->worldOperationUserCallback(o.m_userData);
			o.m_userCallback->removeReference();
			break;
		}
		default:
		case hkWorldOperation::WORLD_OBJECT_ADD_REFERENCE:
		case hkWorldOperation::WORLD_OBJECT_REMOVE_REFERENCE:
			break;
		}
		if (m_pending.getSize() != 0)
		{
			executeAllPending();
		}
	}
	local.swap(m_pending);
	m_pending.setSizeUnchecked(0);
	m_world->m_pendingOperationQueueCount--;
}

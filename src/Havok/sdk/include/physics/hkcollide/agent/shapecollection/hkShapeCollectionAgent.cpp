// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkShapeCollectionAgent.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/shapecollection/hkShapeCollectionAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00905C90 XB1.2.1 0x82825CD0 PC1.2 0x0075DEA0 PC1.1 0x007F7DD0 PC1.0 0x007F7A70 XB1.0 ?.
hkCollisionAgent* HK_CALL hkShapeCollectionAgent::createListBAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkShapeCollectionAgent(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00904EB0 XB1.2.1 0x82824A08 PC1.2 0x0075D0C0 PC1.1 0x007F6DD0 PC1.0 0x007F6C90 XB1.0 ?.
void hkShapeCollectionAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
	HK_TIMER_BEGIN("ShapeCollection", this);
	const hkShapeCollection* collection = (const hkShapeCollection*)bodyA.getShape();
	hkCdBody child;
	child.setMotionState(bodyA.getMotionState());
	child.m_parent = &bodyA;
	KeyAgentPair* entry = m_agents.m_data;
	for (int i = m_agents.m_size - 1; i >= 0; i--)
	{
		hkShapeCollection::ShapeBuffer buffer;
		hkShapeKey key = entry->m_key;
		child.setShape(collection->getChildShape(key, buffer));
		child.m_shapeKey = key;
		entry->m_agent->processCollision(child, bodyB, input, result);
		entry++;
	}
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00904FD0 XB1.2.1 0x82824B68 PC1.2 0x0075D1E0 PC1.1 0x007F6EF0 PC1.0 0x007F6DB0 XB1.0 ?.
void hkShapeCollectionAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN("ShapeCollection", this);
	const hkShapeCollection* collection = (const hkShapeCollection*)bodyA.getShape();
	hkCdBody child;
	child.setMotionState(bodyA.getMotionState());
	child.m_parent = &bodyA;
	KeyAgentPair* entry = m_agents.m_data;
	for (int i = m_agents.m_size - 1; i >= 0; i--)
	{
		hkShapeCollection::ShapeBuffer buffer;
		hkShapeKey key = entry->m_key;
		child.setShape(collection->getChildShape(key, buffer));
		child.m_shapeKey = key;
		entry->m_agent->getClosestPoints(child, bodyB, input, collector);
		entry++;
	}
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00905250 XB1.2.1 0x82824ED0 PC1.2 0x0075D460 PC1.1 0x007F7170 PC1.0 0x007F7030 XB1.0 ?.
void hkShapeCollectionAgent::linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
	HK_TIMER_BEGIN("ShapeCollection", this);
	const hkShapeCollection* collection = (const hkShapeCollection*)bodyA.getShape();
	hkCdBody child;
	child.setMotionState(bodyA.getMotionState());
	child.m_parent = &bodyA;
	KeyAgentPair* entry = m_agents.m_data;
	for (int i = m_agents.m_size - 1; i >= 0; i--)
	{
		hkShapeCollection::ShapeBuffer buffer;
		hkShapeKey key = entry->m_key;
		child.setShape(collection->getChildShape(key, buffer));
		child.m_shapeKey = key;
		entry->m_agent->linearCast(child, bodyB, input, castCollector, startCollector);
		entry++;
	}
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00905510 XB1.2.1 0x82825278 PC1.2 0x0075D720 PC1.1 0x007F7430 PC1.0 0x007F72F0 XB1.0 ?.
void hkShapeCollectionAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	HK_TIMER_BEGIN("ShapeCollection", this);
	const hkShapeCollection* collection = (const hkShapeCollection*)bodyA.getShape();
	hkCdBody child;
	child.setMotionState(bodyA.getMotionState());
	child.m_parent = &bodyA;
	KeyAgentPair* entry = m_agents.m_data;
	for (int i = m_agents.m_size - 1; i >= 0; i--)
	{
		hkShapeCollection::ShapeBuffer buffer;
		hkShapeKey key = entry->m_key;
		child.setShape(collection->getChildShape(key, buffer));
		child.m_shapeKey = key;
		entry->m_agent->getPenetrations(child, bodyB, input, collector);
		if (collector.m_earlyOut) { break; }
		entry++;
	}
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00904E30 XB1.2.1 0x82824918 PC1.2 0x0075D040 PC1.1 0x007F6D50 PC1.0 0x007F6C10 XB1.0 ?.
void hkShapeCollectionAgent::invalidateTim(hkCollisionInput& input)
{
	const int initialCount = m_agents.m_size;
	int i = 0;
	if (initialCount > 0)
	{
		do
		{
			m_agents.m_data[i].m_agent->invalidateTim(input);
			++i;
		}
		while (i < m_agents.m_size);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00904E60 XB1.2.1 0x82824980 PC1.2 0x0075D070 PC1.1 0x007F6D80 PC1.0 0x007F6C40 XB1.0 ?.
void hkShapeCollectionAgent::warpTime(float oldTime, float newTime, hkCollisionInput& input)
{
	const int initialCount = m_agents.m_size;
	int i = 0;
	if (initialCount > 0)
	{
		do
		{
			m_agents.m_data[i].m_agent->warpTime(oldTime, newTime, input);
			++i;
		}
		while (i < m_agents.m_size);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00909620 XB1.2.1 ? PC1.2 0x0075D010 PC1.1 0x007FB550 PC1.0 0x007FB3D0 XB1.0 ?.
void hkShapeCollectionAgent::cleanup()
{
	for (int index = 0; index < m_agents.m_size; ++index)
	{
		m_agents.m_data[index].m_agent->cleanup();
	}
	delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009050F0 XB1.2.1 0x82824CC8 PC1.2 0x0075D300 PC1.1 0x007F7010 PC1.0 0x007F6ED0 XB1.0 ?.
void HK_CALL hkShapeCollectionAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN("ShapeCollection", HK_NULL);
	const hkShapeCollection* collection = (const hkShapeCollection*)bodyA.getShape();
	hkCdBody child;
	child.setMotionState(bodyA.getMotionState());
	child.m_parent = &bodyA;
	hkShapeType typeB = bodyB.getShape()->getType();
	for (hkShapeKey key = collection->getFirstKey(); key != 0xffffffff; key = collection->getNextKey(key))
	{
		if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *collection, key))
		{
			hkShapeCollection::ShapeBuffer buffer;
			child.setShape(collection->getChildShape(key, buffer));
			child.m_shapeKey = key;
			hkShapeType typeA = child.getShape()->getType();
			input.m_dispatcher->getGetClosestPointsFunc(typeA, typeB)(child, bodyB, input, collector);
		}
	}
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00905630 XB1.2.1 0x828253F8 PC1.2 0x0075D840 PC1.1 0x007F7550 PC1.0 0x007F7410 XB1.0 ?.
void HK_CALL hkShapeCollectionAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	HK_TIMER_BEGIN("ShapeCollection", HK_NULL);
	const hkShapeCollection* collection = (const hkShapeCollection*)bodyA.getShape();
	hkCdBody child;
	child.setMotionState(bodyA.getMotionState());
	child.m_parent = &bodyA;
	hkShapeType typeB = bodyB.getShape()->getType();
	for (hkShapeKey key = collection->getFirstKey(); key != 0xffffffff; key = collection->getNextKey(key))
	{
		if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *collection, key))
		{
			hkShapeCollection::ShapeBuffer buffer;
			child.setShape(collection->getChildShape(key, buffer));
			child.m_shapeKey = key;
			hkShapeType typeA = child.getShape()->getType();
			input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB)(child, bodyB, input, collector);
			if (collector.m_earlyOut) { break; }
		}
	}
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00905370 XB1.2.1 0x82825038 PC1.2 0x0075D580 PC1.1 0x007F7290 PC1.0 0x007F7150 XB1.0 ?.
void HK_CALL hkShapeCollectionAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
{
	HK_TIMER_BEGIN("ShapeCollection", HK_NULL);
	const hkShapeCollection* collection = (const hkShapeCollection*)bodyA.getShape();
	hkCdBody child;
	child.setMotionState(bodyA.getMotionState());
	child.m_parent = &bodyA;
	hkShapeType typeB = bodyB.getShape()->getType();
	for (hkShapeKey key = collection->getFirstKey(); key != 0xffffffff; key = collection->getNextKey(key))
	{
		if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *collection, key))
		{
			hkShapeCollection::ShapeBuffer buffer;
			child.setShape(collection->getChildShape(key, buffer));
			child.m_shapeKey = key;
			hkShapeType typeA = child.getShape()->getType();
			if (typeB == HK_SHAPE_MOPP)
			{
				const hkCdBody* root = &bodyB;
				while (root->getParent()) { root = root->getParent(); }
				if (static_cast<const hkCollidable*>(root)->m_broadPhaseHandle.m_collisionFilterInfo & 0x2000) { typeB = HK_SHAPE_BV_TREE; }
			}
			input.m_dispatcher->getLinearCastFunc(typeA, typeB)(child, bodyB, input, collector, startCollector);
		}
	}
	HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00905990 XB1.2.1 0x828258C0 PC1.2 0x0075DBA0 PC1.1 0x007F78B0 PC1.0 0x007F7770 XB1.0 ?.
hkShapeCollectionAgent::hkShapeCollectionAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
	: hkCollisionAgent(mgr)
{
	hkCdBody childBody(&bodyA);
	const hkShapeCollection* collection = static_cast<const hkShapeCollection*>(bodyA.getShape());
	const int childCount = collection->getNumChildShapes();
	hkInplaceArray<KeyAgentPair, 4>& agents = m_agents;
	agents.reserve(childCount);
	hkShapeKey key = collection->getFirstKey();
	for (int childIndex = 0; childIndex < childCount; ++childIndex)
	{
		hkShapeCollection::ShapeBuffer buffer;
		childBody.setShape(collection->getChildShape(key, buffer), key);
		if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *collection, key))
		{
			KeyAgentPair& pair = agents[agents.m_size++];
			pair.m_agent = input.m_dispatcher->getNewCollisionAgent(childBody, bodyB, input, mgr);
			pair.m_key = key;
		}
		key = collection->getNextKey(key);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009057A0 XB1.2.1 0x82825620 PC1.2 0x0075D9B0 PC1.1 0x007F76C0 PC1.0 0x007F7580 XB1.0 ?.
void hkShapeCollectionAgent::updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input)
{
	hkCdBody childBody(&bodyA);
	const hkShapeCollection* collection = static_cast<const hkShapeCollection*>(bodyA.getShape());
	const int childCount = collection->getNumChildShapes();
	hkShapeKey key = collection->getFirstKey();
	for (int childIndex = 0; childIndex < childCount; ++childIndex)
	{
		hkShapeCollection::ShapeBuffer buffer;
		childBody.setShape(collection->getChildShape(key, buffer), key);

		const int pairIndex = getAgentIndex(key);
		if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *collection, key))
		{
			if (pairIndex == -1)
			{
				KeyAgentPair& pair = m_agents.expandOne();
				pair.m_key = key;
				pair.m_agent = input.m_dispatcher->getNewCollisionAgent(childBody, bodyB, input, m_contactMgr);
			}
			else
			{
				m_agents[pairIndex].m_agent->updateShapeCollectionFilter(childBody, bodyB, input);
			}
		}
		else if (pairIndex != -1)
		{
			m_agents[pairIndex].m_agent->cleanup();
			m_agents[pairIndex] = m_agents[--m_agents.m_size];
		}
		key = collection->getNextKey(key);
	}
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00901DC0 XB1.2.1 0x82820990 PC1.2 0x00759F70 PC1.1 0x007F3C90 PC1.0 0x007F3BB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00901E00 XB1.2.1 0x828209E0 PC1.2 0x00759FB0 PC1.1 0x007F3CD0 PC1.0 0x007F3BF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00901E40 XB1.2.1 0x82820A30 PC1.2 0x00759FF0 PC1.1 0x007F3D10 PC1.0 0x007F3C30 XB1.0 ?.
// FUNCTION PC1.2.1 0x00905B50 XB1.2.1 0x82825B60 PC1.2 F0x0075D720 PC1.1 0x007F7A70 PC1.0 0x007F7930 XB1.0 ?.
// FUNCTION PC1.2.1 0x00905B90 XB1.2.1 0x82825BB0 PC1.2 F0x0075D1E0 PC1.1 0x007F7AB0 PC1.0 0x007F7970 XB1.0 ?.
// FUNCTION PC1.2.1 0x00905BD0 XB1.2.1 0x82825C00 PC1.2 F0x0075D0C0 PC1.1 0x007F7AF0 PC1.0 0x007F79B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00905C70 XB1.2.1 0x82825CC0 PC1.2 F0x0075D9B0 PC1.1 0x007F7D90 PC1.0 0x007F7A50 XB1.0 ?.
// FUNCTION PC1.2.1 0x00905D40 XB1.2.1 0x82825D98 PC1.2 F0x0075D460 PC1.1 0x007F7BF0 PC1.0 0x007F7AB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0090A6B0 XB1.2.1 ? PC1.2 0x00762890 PC1.1 0x007FC650 PC1.0 0x007FC4D0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00905E10 XB1.2.1 0x82825E88 PC1.2 0x0075DFB0 PC1.1 0x007F7CC0 PC1.0 0x007F7B80 XB1.0 ?.
hkCollisionAgent* HK_CALL hkShapeCollectionAgent::createListAAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgent<hkShapeCollectionAgent>(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00905E50 XB1.2.1 0x82825F00 PC1.2 0x0075DFF0 PC1.1 0x007F7D00 PC1.0 0x007F7BC0 XB1.0 ?.
void HK_CALL hkShapeCollectionAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createListAAgent;
		af.m_getPenetrationsFunc = hkSymmetricAgent<hkShapeCollectionAgent>::staticGetPenetrations;
		af.m_getClosestPointFunc = hkSymmetricAgent<hkShapeCollectionAgent>::staticGetClosestPoints;
		af.m_linearCastFunc = hkSymmetricAgent<hkShapeCollectionAgent>::staticLinearCast;
		af.m_isFlipped = true;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_ALL, HK_SHAPE_COLLECTION);
	}
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createListBAgent;
		af.m_getPenetrationsFunc = staticGetPenetrations;
		af.m_getClosestPointFunc = staticGetClosestPoints;
		af.m_linearCastFunc = staticLinearCast;
		af.m_isFlipped = false;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_COLLECTION, HK_SHAPE_ALL);
	}
}

// FUNCTION PC1.2.1 0x00905CD0 XB1.2.1 0x82825D30 PC1.2 0x00762750 PC1.1 0x007FC510 PC1.0 0x007FC390 XB1.0 ?.

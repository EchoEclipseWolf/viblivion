// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkListAgent.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkcollide/agent/list/hkListAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/hkShapeCollectionFilter.h>
#include <hkcollide/agent/null/hkNullAgent.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/shape/List/hkListShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009031C0 XB1.2.1 0x82822160 PC1.2 0x0075B3A0 PC1.1 0x007F50F0 PC1.0 0x007F4FB0 XB1.0 ?.
void hkListAgent::cleanup()
{
    for (int i = 0; i < m_childAgents.getSize(); i++)
    {
        m_childAgents[i]->cleanup();
    }
    delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009031F0 XB1.2.1 0x828221D0 PC1.2 0x0075B3D0 PC1.1 0x007F5120 PC1.0 0x007F4FE0 XB1.0 ?.
void hkListAgent::invalidateTim(hkCollisionInput& input)
{
    for (int i = 0; i < m_childAgents.getSize(); i++)
    {
        m_childAgents[i]->invalidateTim(input);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903220 XB1.2.1 0x82822230 PC1.2 0x0075B400 PC1.1 0x007F5150 PC1.0 0x007F5010 XB1.0 ?.
void hkListAgent::warpTime(float oldTime, float newTime, hkCollisionInput& input)
{
    for (int i = 0; i < m_childAgents.getSize(); i++)
    {
        m_childAgents[i]->warpTime(oldTime, newTime, input);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903270 XB1.2.1 0x828222B0 PC1.2 0x0075B450 PC1.1 0x007F51A0 PC1.0 0x007F5060 XB1.0 ?.
void hkListAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& result)
{
    HK_TIMER_BEGIN("list", this);
    int n = m_childAgents.m_size;
    hkCdBody child;
    child.m_parent = &bodyA;
    child.setMotionState(bodyA.getMotionState());
    const hkListShape* list = (const hkListShape*)bodyA.getShape();
    hkCollisionAgent** agent = m_childAgents.m_data;
    for (int i = 0; i < n; i++)
    {
        child.m_shape = list->m_childInfo[i].m_shape;
        child.m_shapeKey = i;
        (*agent)->processCollision(child, bodyB, input, result);
        agent++;
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903360 XB1.2.1 0x82822408 PC1.2 0x0075B540 PC1.1 0x007F5290 PC1.0 0x007F5150 XB1.0 ?.
void hkListAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
    HK_TIMER_BEGIN("ListAgent", this);
    int n = m_childAgents.m_size;
    hkCdBody child;
    child.m_parent = &bodyA;
    child.setMotionState(bodyA.getMotionState());
    const hkListShape* list = (const hkListShape*)bodyA.getShape();
    hkCollisionAgent** agent = m_childAgents.m_data;
    for (int i = 0; i < n; i++)
    {
        child.m_shape = list->m_childInfo[i].m_shape;
        child.m_shapeKey = i;
        (*agent)->getClosestPoints(child, bodyB, input, collector);
        agent++;
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903450 XB1.2.1 0x82822560 PC1.2 0x0075B630 PC1.1 0x007F5380 PC1.0 0x007F5240 XB1.0 ?.
void hkListAgent::linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
{
    HK_TIMER_BEGIN("ListAgent", this);
    int n = m_childAgents.m_size;
    hkCdBody child;
    child.m_parent = &bodyA;
    child.setMotionState(bodyA.getMotionState());
    const hkListShape* list = (const hkListShape*)bodyA.getShape();
    hkCollisionAgent** agent = m_childAgents.m_data;
    for (int i = 0; i < n; i++)
    {
        child.m_shape = list->m_childInfo[i].m_shape;
        child.m_shapeKey = i;
        (*agent)->linearCast(child, bodyB, input, collector, startCollector);
        agent++;
    }
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903550 XB1.2.1 0x828226C0 PC1.2 0x0075B730 PC1.1 0x007F5480 PC1.0 0x007F5340 XB1.0 ?.
void hkListAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
    HK_TIMER_BEGIN("ListAgent", this);

    hkCdBody newBodyA(&bodyA);
    const hkListShape* ls = static_cast<const hkListShape*>(bodyA.getShape());
    for (int i = 0; i < m_childAgents.getSize(); i++)
    {
        newBodyA.setShape(ls->m_childInfo[i].m_shape, i);
        m_childAgents[i]->getPenetrations(newBodyA, bodyB, input, collector);
        if (collector.getEarlyOut())
        {
            break;
        }
    }

    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903650 XB1.2.1 0x82822840 PC1.2 0x0075B830 PC1.1 0x007F5580 PC1.0 0x007F5440 XB1.0 ?.
void hkListAgent::updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input)
{
    const hkListShape* list = (const hkListShape*)bodyA.getShape();
    hkCdBody child;
    child.setMotionState(bodyA.getMotionState());
    child.m_parent = &bodyA;
    for (int i = 0; i < m_childAgents.m_size; i++)
    {
        child.m_shape = list->m_childInfo[i].m_shape;
        child.m_shapeKey = i;
        if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *(const hkShapeCollection*)list, i).m_bool)
        {
            hkCollisionAgent* agent = m_childAgents.m_data[i];
            if (agent == hkNullAgent::getNullAgent())
            {
                hkContactMgr* mgr = m_contactMgr;
                hkCollisionDispatcher* dispatcher = input.m_dispatcher;
                int typeA = child.getShape()->getType();
                int typeB = bodyB.getShape()->getType();
                const hkUint8 (*table)[32] = input.m_createPredictiveAgents.m_bool ? dispatcher->m_agent2TypesPred : dispatcher->m_agent2Types;
                hkCollisionDispatcher::CreateFunc create = (hkCollisionDispatcher::CreateFunc)dispatcher->m_agent2Func[table[typeA][typeB]].m_createFunc;
                hkCollisionAgent** slot = m_childAgents.m_data + i;
                *slot = create(child, bodyB, input, mgr);
            }
            else
            {
                agent->updateShapeCollectionFilter(child, bodyB, input);
            }
        }
        else
        {
            hkCollisionAgent* agent = m_childAgents.m_data[i];
            if (agent != hkNullAgent::getNullAgent())
            {
                agent->cleanup();
                hkCollisionAgent** slot = m_childAgents.m_data + i;
                *slot = hkNullAgent::getNullAgent();
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009037A0 XB1.2.1 0x82822A08 PC1.2 0x0075B980 PC1.1 0x007F56D0 PC1.0 0x007F5590 XB1.0 ?.
hkListAgent::hkListAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
    : hkCollisionAgent(mgr)
{
    hkCdBody child;
    const void* motion = bodyA.getMotionState();
    child.m_parent = &bodyA;
    child.m_motion = motion;
    const hkListShape* list = (const hkListShape*)bodyA.getShape();
    int n = list->getNumChildShapes();
    m_childAgents.setSize(n);
    for (int i = 0; i < m_childAgents.m_size; i++)
    {
        child.m_shape = list->m_childInfo[i].m_shape;
        child.m_shapeKey = i;
        if (input.m_filter->isCollisionEnabled(input, bodyB, bodyA, *(const hkShapeCollection*)list, i).m_bool)
        {
            hkCollisionDispatcher* dispatcher = input.m_dispatcher;
            int typeA = child.getShape()->getType();
            int typeB = bodyB.getShape()->getType();
            const hkUint8 (*table)[32] = input.m_createPredictiveAgents.m_bool ? dispatcher->m_agent2TypesPred : dispatcher->m_agent2Types;
            hkCollisionDispatcher::CreateFunc create = (hkCollisionDispatcher::CreateFunc)dispatcher->m_agent2Func[table[typeA][typeB]].m_createFunc;
            hkCollisionAgent** slot = m_childAgents.m_data + i;
            *slot = create(child, bodyB, input, mgr);
        }
        else
        {
            hkCollisionAgent** slot = m_childAgents.m_data + i;
            *slot = hkNullAgent::getNullAgent();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903AA0 XB1.2.1 0x82822DD8 PC1.2 0x0075BC80 PC1.1 0x007F59D0 PC1.0 0x007F5890 XB1.0 ?.
hkCollisionAgent* HK_CALL hkListAgent::createListAAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkListAgent(bodyA, bodyB, input, mgr);
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00903960 XB1.2.1 0x82822C68 PC1.2 F0x0075B730 PC1.1 0x007F5890 PC1.0 0x007F5750 XB1.0 ?.
// FUNCTION PC1.2.1 0x009039A0 XB1.2.1 0x82822CB8 PC1.2 F0x0075B540 PC1.1 0x007F58D0 PC1.0 0x007F5790 XB1.0 ?.
// FUNCTION PC1.2.1 0x009039E0 XB1.2.1 0x82822D08 PC1.2 F0x0075B450 PC1.1 0x007F5910 PC1.0 0x007F57D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00903A80 XB1.2.1 0x82822DC8 PC1.2 F0x0075B830 PC1.1 0x007F59B0 PC1.0 0x007F5870 XB1.0 ?.
// FUNCTION PC1.2.1 0x00903B50 XB1.2.1 0x82822E38 PC1.2 F0x0075B630 PC1.1 0x007F5A80 PC1.0 0x007F5940 XB1.0 ?.
// FUNCTION PC1.2.1 0x00903C20 XB1.2.1 0x82822F28 PC1.2 0x0075BE00 PC1.1 0x007F5B50 PC1.0 0x007F5A10 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903C50 XB1.2.1 0x82822F90 PC1.2 0x0075BE30 PC1.1 0x007F5B80 PC1.0 0x007F5A40 XB1.0 ?.
hkCollisionAgent* HK_CALL hkListAgent::createListBAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgent<hkListAgent>(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00903C90 XB1.2.1 0x82823008 PC1.2 0x0075BE70 PC1.1 0x007F5BC0 PC1.0 0x007F5A80 XB1.0 ?.
void HK_CALL hkListAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createListBAgent;
		af.m_getPenetrationsFunc = hkSymmetricAgent<hkListAgent>::staticGetPenetrations;
		af.m_getClosestPointFunc = hkSymmetricAgent<hkListAgent>::staticGetClosestPoints;
		af.m_linearCastFunc = hkSymmetricAgent<hkListAgent>::staticLinearCast;
		af.m_isFlipped = true;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_ALL, HK_SHAPE_LIST);
	}
	{
		hkCollisionDispatcher::AgentFuncs af;
		af.m_createFunc = createListAAgent;
		af.m_getPenetrationsFunc = staticGetPenetrations;
		af.m_getClosestPointFunc = staticGetClosestPoints;
		af.m_linearCastFunc = staticLinearCast;
		af.m_isFlipped = false;
		af.m_isPredictive = true;
		dispatcher->registerCollisionAgent(af, HK_SHAPE_LIST, HK_SHAPE_ALL);
	}
}

// FUNCTION PC1.2.1 0x00903AE0 XB1.2.1 ? PC1.2 0x0075BCC0 PC1.1 0x007F5A10 PC1.0 0x007F58D0 XB1.0 ?.

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x009050F0 XB1.2.1 ? PC1.2 F0x0075D300 PC1.1 F0x007F7010 PC1.0 F0x007F6ED0 XB1.0 ?.
void HK_CALL hkListAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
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

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00905630 XB1.2.1 ? PC1.2 F0x0075D840 PC1.1 F0x007F7550 PC1.0 F0x007F7410 XB1.0 ?.
void HK_CALL hkListAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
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

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00905370 XB1.2.1 ? PC1.2 F0x0075D580 PC1.1 F0x007F7290 PC1.0 F0x007F7150 XB1.0 ?.
void HK_CALL hkListAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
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

// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBvTreeAgent.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/htl/hkAlgorithm.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/agent/bvtree/hkBvTreeAgent.h>
#include <hkcollide/agent/bvtreestream/hkBvTreeStreamAgent.h>
#include <hkcollide/agent/bvtree/hkMoppAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/null/hkNullAgent.h>
#include <hkcollide/agent/symmetric/hkSymmetricAgent.h>
#include <hkcollide/dispatch/hkAgentDispatchUtil.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkcollide/shape/Mopp/hkMoppBvTreeShape.h>
#include <hkinternal/collide/mopp/machine/hkMoppAabbCastVirtualMachine.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/linear/hkTransform.h>

hkBool hkBvTreeAgent::m_useAabbCaching = true;

hkBool hkBvTreeAgent::m_useFastUpdate = false;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009064C0 XB1.2.1 0x828268E8 PC1.2 0x0075E660 PC1.1 0x007F8320 PC1.0 0x007F82B0 XB1.0 ?.
void hkBvTreeAgent::cleanup()
{
    hkBvAgentEntryInfo* current = m_collisionPartners.begin();
    hkBvAgentEntryInfo* end = m_collisionPartners.end();
    for (; current != end; ++current)
    {
        if (current->m_collisionAgent)
            current->m_collisionAgent->cleanup();
    }
    delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00906500 XB1.2.1 0x82826960 PC1.2 0x0075E6A0 PC1.1 0x007F8360 PC1.0 0x007F82F0 XB1.0 ?.
void hkBvTreeAgent::invalidateTim(hkCollisionInput& input)
{
    hkBvAgentEntryInfo* current = m_collisionPartners.begin();
    hkBvAgentEntryInfo* end = m_collisionPartners.end();
    for (; current != end; ++current)
    {
        if (current->m_collisionAgent)
            current->m_collisionAgent->invalidateTim(input);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00906540 XB1.2.1 0x828269C0 PC1.2 0x0075E6E0 PC1.1 0x007F83A0 PC1.0 0x007F8330 XB1.0 ?.
void hkBvTreeAgent::warpTime(float oldTime, float newTime, hkCollisionInput& input)
{
    hkBvAgentEntryInfo* current = m_collisionPartners.begin();
    hkBvAgentEntryInfo* end = m_collisionPartners.end();
    for (; current != end; ++current)
    {
        if (current->m_collisionAgent)
            current->m_collisionAgent->warpTime(oldTime, newTime, input);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00906860 XB1.2.1 0x82826E50 PC1.2 0x0075EA00 PC1.1 0x007F86C0 PC1.0 0x007F8650 XB1.0 ?.
void hkBvTreeAgent::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("BvTreeAgt", hkStatisticsCollector::MEMORY_RUNTIME, this);
    if ((m_collisionPartners.m_capacityAndFlags & 0x80000000) == 0)
    {
        collector->addChunk("AgentPtrs", hkStatisticsCollector::MEMORY_RUNTIME, m_collisionPartners.m_data, m_collisionPartners.m_size * sizeof(hkBvAgentEntryInfo), (m_collisionPartners.m_capacityAndFlags & 0x3fffffff) * sizeof(hkBvAgentEntryInfo));
    }
    const hkBvAgentEntryInfo* current = m_collisionPartners.begin();
    const hkBvAgentEntryInfo* end = m_collisionPartners.end();
    for (; current != end; ++current)
    {
        if (current->m_collisionAgent)
            collector->addChildObject("Agent", hkStatisticsCollector::MEMORY_RUNTIME, current->m_collisionAgent);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009067E0 XB1.2.1 0x82826DB0 PC1.2 0x0075E980 PC1.1 0x007F8640 PC1.0 0x007F85D0 XB1.0 ?.
void HK_CALL hkBvTreeAgent::calcAabbLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkAabb& output)
{
    hkTransform bTa;
    bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
    bodyA.getShape()->getAabb(bTa, input.m_tolerance, output);
    hkVector4 pathInB;
    pathInB.setRotatedInverseDir(bodyB.getTransform().getRotation(), input.m_path);
    hkVector4 zero;
    zero.setZero4();
    hkVector4 minPath;
    minPath.setMin4(zero, pathInB);
    output.m_min.add4(minPath);
    hkVector4 maxPath;
    maxPath.setMax4(zero, pathInB);
    output.m_max.add4(maxPath);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00906590 XB1.2.1 0x82826AA8 PC1.2 0x0075E730 PC1.1 0x007F83F0 PC1.0 0x007F8380 XB1.0 ?.
void hkBvTreeAgent::updateShapeCollectionFilter(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input)
{
    const hkBvTreeShape& tree = *static_cast<const hkBvTreeShape*>(bodyB.getShape());
    const hkShapeCollection& collection = *tree.m_shapeCollection;
    for (int index = 0; index < m_collisionPartners.getSize(); ++index)
    {
        hkShapeCollection::ShapeBuffer buffer;
        hkCdBody childBody;
        const hkShape* childShape = collection.getChildShape(m_collisionPartners[index].m_key, buffer);
        childBody.m_parent = &bodyB;
        childBody.setMotionState(bodyB.getMotionState());
        hkBvAgentEntryInfo& key = m_collisionPartners[index];
        childBody.setShape(childShape, key.m_key);
        if (input.m_filter->isCollisionEnabled(input, bodyA, bodyB, collection, key.m_key))
        {
            if (m_collisionPartners[index].m_collisionAgent == hkNullAgent::getNullAgent())
            {
                m_collisionPartners[index].m_collisionAgent = input.m_dispatcher->getNewCollisionAgent(bodyA, childBody, input, m_contactMgr);
            }
            else
            {
                m_collisionPartners[index].m_collisionAgent->updateShapeCollectionFilter(bodyA, childBody, input);
            }
        }
        else if (m_collisionPartners[index].m_collisionAgent != hkNullAgent::getNullAgent())
        {
            m_collisionPartners[index].m_collisionAgent->cleanup();
            m_collisionPartners[index].m_collisionAgent = hkNullAgent::getNullAgent();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00906780 XB1.2.1 0x82826D00 PC1.2 0x0075E920 PC1.1 0x007F85E0 PC1.0 0x007F8570 XB1.0 ?.
hkCollisionAgent* HK_CALL hkBvTreeAgent::createShapeBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkBvTreeAgent(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009068E0 XB1.2.1 0x82826F38 PC1.2 0x0075EA80 PC1.1 0x007F8770 PC1.0 0x007F8720 XB1.0 ?.
hkCollisionAgent* HK_CALL hkBvTreeAgent::createBvTreeShapeAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    return new hkSymmetricAgent<hkBvTreeAgent>(bodyA, bodyB, input, mgr);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00906940 XB1.2.1 0x82826FF0 PC1.2 0x0075EAE0 PC1.1 0x007F87D0 PC1.0 0x007F8780 XB1.0 ?.
hkCollisionAgent* HK_CALL hkBvTreeAgent::createBvBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
    const float metricA = static_cast<const hkMotionState*>(bodyA.getMotionState())->m_objectRadius;
    const float metricB = static_cast<const hkMotionState*>(bodyB.getMotionState())->m_objectRadius;
    if (metricA < metricB)
    {
        return new hkBvTreeAgent(mgr);
    }
    return new hkSymmetricAgent<hkBvTreeAgent>(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00909560 XB1.2.1 0x8282A4D0 PC1.2 0x00761700 PC1.1 0x007FB490 PC1.0 0x007FB310 XB1.0 ?.
void HK_CALL hkBvTreeAgent::registerAgent(hkCollisionDispatcher* dispatcher)
{
    hkCollisionDispatcher::AgentFuncs af;
    af.m_createFunc = createBvTreeShapeAgent;
    af.m_getPenetrationsFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetPenetrations;
    af.m_getClosestPointFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetClosestPoints;
    af.m_linearCastFunc = hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticLinearCast;
    af.m_isFlipped = true;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_BV_TREE, HK_SHAPE_ALL);

    af.m_createFunc = createShapeBvAgent;
    af.m_getPenetrationsFunc = hkBvTreeAgent::staticGetPenetrations;
    af.m_getClosestPointFunc = hkBvTreeAgent::staticGetClosestPoints;
    af.m_linearCastFunc = hkBvTreeAgent::staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_ALL, HK_SHAPE_BV_TREE);

    af.m_createFunc = createBvBvAgent;
    af.m_getPenetrationsFunc = hkBvTreeAgent::staticGetPenetrations;
    af.m_getClosestPointFunc = hkBvTreeAgent::staticGetClosestPoints;
    af.m_linearCastFunc = hkBvTreeAgent::staticLinearCast;
    af.m_isFlipped = false;
    af.m_isPredictive = true;
    dispatcher->registerCollisionAgent(af, HK_SHAPE_BV_TREE, HK_SHAPE_BV_TREE);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00906210 XB1.2.1 0x82826448 PC1.2 0x0075E3B0 PC1.1 0x007F8140 PC1.0 0x007F7FC0 XB1.0 ?.
hkBvTreeAgent::~hkBvTreeAgent()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00906730 XB1.2.1 0x82826CA0 PC1.2 0x0075E8D0 PC1.1 0x007F8590 PC1.0 0x007F8520 XB1.0 ?.
hkBvTreeAgent::hkBvTreeAgent(hkContactMgr* mgr)
    : hkCollisionAgent(mgr)
{
    m_cachedAabb.m_max.setAll(3.402823466e+38F);
    m_cachedAabb.m_min.setAll(3.402823466e+38F);
}

// FUNCTION PC1.2.1 0x00906360 XB1.2.1 0x828264C8 PC1.2 0x0075E400 PC1.1 0x007F8740 PC1.0 0x007F86F0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00906090 XB1.2.1 0x82826258 PC1.2 0x0075E230 PC1.1 0x007F7FC0 PC1.0 0x007F7E40 XB1.0 ?.
void HK_CALL hkMoppAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
{
	HK_TIMER_BEGIN("Mopp", HK_NULL);
	hkTransform bTa;
	bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
	hkAabb bounds;
	bodyA.getShape()->getAabb(bTa, input.m_tolerance, bounds);
	hkVector4 pathInB;
	pathInB.setRotatedInverseDir(bodyB.getTransform().getRotation(), input.m_path);

	const hkReal half = 0.5f;
	hkMoppAabbCastVirtualMachine::hkAabbCastInput ai;
	ai.m_from.setInterpolate4(bounds.m_min, bounds.m_max, half);
	ai.m_to.setAdd4(ai.m_from, pathInB);
	hkVector4 extent; extent.setSub4(bounds.m_max, bounds.m_min);
	hkVector4 he; he.setMul4(half, extent);
	ai.m_castBody = &bodyA;
	ai.m_moppBody = &bodyB;
	hkVector4 tol4; tol4.setAll(input.m_tolerance);
	ai.m_extents.setAdd4(he, tol4);
	ai.m_collisionInput = &input;
	hkMoppAabbCastVirtualMachine machine;
	machine.aabbCast(ai, collector, startCollector);
	HK_TIMER_END();
}

// Name + members src: TH1 PDB.
// Type location src: inferred.
class hkAgentDispatchUtilHelper
{
	public:
		// Name & args src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		hkAgentDispatchUtilHelper(const hkCdBody& bodyB)
			: m_bodyB(&bodyB)
		{
		}

		// Name & args src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		const hkCdBody* getBodyA(const hkCdBody& cA, const hkCollisionInput& input, hkShapeKey key)
		{
			return &cA;
		}

		// Name & args src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		const hkCdBody* getBodyB(const hkCdBody& cA, const hkCollisionInput& input, hkShapeKey key)
		{
			m_bodyB.setShape(m_collection->getChildShape(key, m_shapeBuffer), key);
			return &m_bodyB;
		}

		// Name & args src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		const hkShapeCollection* getShapeCollectionB()
		{
			return m_collection;
		}

		const hkShapeCollection* m_collection;  // Name src: inferred
		hkCdBody m_bodyB;  // Name src: FNV PDB
		hkShapeCollection::ShapeBuffer m_shapeBuffer;  // Name src: FNV PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009072C0 XB1.2.1 0x82827C20 PC1.2 0x0075F460 PC1.1 0x007F9150 PC1.0 0x007F9100 XB1.0 ?.
void hkBvTreeAgent::prepareCollisionPartnersLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input)
{
	hkAabb queryAabb;
	calcAabbLinearCast(bodyA, bodyB, input, queryAabb);
	m_cachedAabb = queryAabb;
	const hkBvTreeShape& tree = *static_cast<const hkBvTreeShape*>(bodyB.getShape());
	hkInplaceArray<unsigned int, 128> hitList;
	tree.queryAabb(queryAabb, hitList);
	const hkShapeCollection* collection = tree.m_shapeCollection;
	// The linear-cast path sorts the hits before choosing the update strategy.
	hkAlgorithm::quickSort(hitList.begin(), hitList.getSize());
	hkAgentDispatchUtilHelper helper(bodyB);
	helper.m_collection = collection;
	if (hkBvTreeAgent::m_useFastUpdate)
		hkAgentDispatchUtil<hkShapeKey, hkBvAgentEntryInfo, hkAgentDispatchUtilHelper>::fastUpdate(m_collisionPartners, hitList, bodyA, bodyB, input, m_contactMgr, helper);
	else
	{
		hkAlgorithm::quickSort(hitList.begin(), hitList.getSize());
		hkAgentDispatchUtil<hkShapeKey, hkBvAgentEntryInfo, hkAgentDispatchUtilHelper>::update(m_collisionPartners, hitList, bodyA, bodyB, input, m_contactMgr, helper);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009069E0 XB1.2.1 0x82827130 PC1.2 0x0075EB80 PC1.1 0x007F8870 PC1.0 0x007F8820 XB1.0 ?.
void hkBvTreeAgent::prepareCollisionPartners(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input)
{
	hkTransform bTa;
	bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
	hkAabb queryAabb;
	const hkReal extra = input.m_tolerance * 0.5f;
	bodyA.getShape()->getAabb(bTa, input.m_tolerance + extra, queryAabb);
	if (hkBvTreeAgent::m_useAabbCaching)
	{
		if (((m_cachedAabb.m_min.compareLessThanEqual4(queryAabb.m_min) & queryAabb.m_max.compareLessThanEqual4(m_cachedAabb.m_max)) & HK_VECTOR3_COMPARE_MASK_XYZ) == HK_VECTOR3_COMPARE_MASK_XYZ)
			return;
		m_cachedAabb = queryAabb;
	}
	const hkBvTreeShape* tree = static_cast<const hkBvTreeShape*>(bodyB.getShape());
	hkInplaceArray<unsigned int, 128> hitList;
	tree->queryAabb(queryAabb, hitList);
	const int requiredMemory = (hitList.getSize() - m_collisionPartners.getSize()) * 128;
	if (requiredMemory > hkMemory::getInstance().getAvailableMemory())
	{
		hkMemory::getInstance().m_memoryState = hkMemory::MEMORY_STATE_OUT_OF_MEMORY;
		return;
	}
	hkAgentDispatchUtilHelper helper(bodyB);
	helper.m_collection = tree->getShapeCollection();
	if (hkBvTreeAgent::m_useFastUpdate)
		hkAgentDispatchUtil<hkShapeKey, hkBvAgentEntryInfo, hkAgentDispatchUtilHelper>::fastUpdate(m_collisionPartners, hitList, bodyA, bodyB, input, m_contactMgr, helper);
	else
	{
		hkAlgorithm::quickSort(hitList.begin(), hitList.getSize());
		hkAgentDispatchUtil<hkShapeKey, hkBvAgentEntryInfo, hkAgentDispatchUtilHelper>::update(m_collisionPartners, hitList, bodyA, bodyB, input, m_contactMgr, helper);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00909050 XB1.2.1 0x82829E60 PC1.2 0x007611F0 PC1.1 0x007FAEE0 PC1.0 0x007FAE90 XB1.0 ?.
void hkBvTreeAgent::getPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	HK_TIMER_BEGIN_LIST("BvTree", "QueryTree");
	prepareCollisionPartners(bodyA, bodyB, input);
	HK_TIMER_SPLIT_LIST("NarrowPhase");
	const hkBvAgentEntryInfo* current = m_collisionPartners.begin();
	const hkBvTreeShape& tree = *static_cast<const hkBvTreeShape*>(bodyB.getShape());
	const hkBvAgentEntryInfo* end = m_collisionPartners.end();
	hkCdBody child(&bodyB);
	const hkShapeCollection& collection = *tree.m_shapeCollection;
	for (; current != end; ++current)
	{
		hkShapeCollection::ShapeBuffer buffer;
		const hkShape* shape = collection.getChildShape(current->m_key, buffer);
		child.setShape(shape, current->m_key);
		current->m_collisionAgent->getPenetrations(bodyA, child, input, collector);
		if (collector.m_earlyOut)
			break;
	}
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00908C70 XB1.2.1 0x828299B0 PC1.2 0x00760E10 PC1.1 0x007FAB00 PC1.0 0x007FAAB0 XB1.0 ?.
void hkBvTreeAgent::getClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN_LIST("BvTree", "QueryTree");
	prepareCollisionPartners(bodyA, bodyB, input);
	HK_TIMER_SPLIT_LIST("NarrowPhase");
	const hkBvAgentEntryInfo* current = m_collisionPartners.begin();
	const hkBvTreeShape& tree = *static_cast<const hkBvTreeShape*>(bodyB.getShape());
	const hkBvAgentEntryInfo* end = m_collisionPartners.end();
	hkCdBody child(&bodyB);
	const hkShapeCollection& collection = *tree.m_shapeCollection;
	for (; current != end; ++current)
	{
		hkShapeCollection::ShapeBuffer buffer;
		const hkShape* shape = collection.getChildShape(current->m_key, buffer);
		child.setShape(shape, current->m_key);
		current->m_collisionAgent->getClosestPoints(bodyA, child, input, collector);
	}
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009088D0 XB1.2.1 0x82829510 PC1.2 0x00760A70 PC1.1 0x007FA760 PC1.0 0x007FA710 XB1.0 ?.
void hkBvTreeAgent::linearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
{
	HK_TIMER_BEGIN_LIST("BvTree", "QueryTree");
	prepareCollisionPartnersLinearCast(bodyA, bodyB, input);
	HK_TIMER_SPLIT_LIST("NarrowPhase");
	const hkBvAgentEntryInfo* current = m_collisionPartners.begin();
	const hkBvTreeShape& tree = *static_cast<const hkBvTreeShape*>(bodyB.getShape());
	const hkBvAgentEntryInfo* end = m_collisionPartners.end();
	hkCdBody child(&bodyB);
	const hkShapeCollection& collection = *tree.m_shapeCollection;
	for (; current != end; ++current)
	{
		hkShapeCollection::ShapeBuffer buffer;
		const hkShape* shape = collection.getChildShape(current->m_key, buffer);
		child.setShape(shape, current->m_key);
		current->m_collisionAgent->linearCast(bodyA, child, input, collector, startCollector);
	}
	HK_TIMER_END_LIST();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkBvTreeAgent::prepareCollisionPartnersProcess(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input)
{
	hkInplaceArray<unsigned int, 128> hitList;
	hkTransform bTa;
	bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
	hkVector4 worldLinear;
	{
		// Name src: FNV PDB
		const hkMotionState* msA = bodyA.getMotionState();
		const hkMotionState* msB = bodyB.getMotionState();
		hkSweptTransformUtil::calcTimInfo(*msA, *msB, input.m_stepInfo.m_deltaTime, worldLinear);
	}
	hkAabb* cachedAabb;
	if (hkBvTreeAgent::m_useAabbCaching)
		cachedAabb = &m_cachedAabb;
	else
		cachedAabb = HK_NULL;
	hkVector4 linearTimInfo;
	linearTimInfo._setRotatedInverseDir(bodyB.getMotionState()->getTransform().getRotation(), worldLinear);
	if (calcAabbAndQueryTree(bodyA, bodyB, bTa, linearTimInfo, input, cachedAabb, hitList) != HK_SUCCESS)
		return;
	const hkBvTreeShape* tree = static_cast<const hkBvTreeShape*>(bodyB.getShape());
	const hkShapeCollection* collection = tree->m_shapeCollection;
	hkAgentDispatchUtilHelper helper(bodyB);
	helper.m_collection = collection;
	if (hkBvTreeAgent::m_useFastUpdate)
		hkAgentDispatchUtil<hkShapeKey, hkBvAgentEntryInfo, hkAgentDispatchUtilHelper>::fastUpdate(m_collisionPartners, hitList, bodyA, bodyB, input, m_contactMgr, helper);
	else
	{
		hkAlgorithm::quickSort(hitList.begin(), hitList.getSize());
		hkAgentDispatchUtil<hkShapeKey, hkBvAgentEntryInfo, hkAgentDispatchUtilHelper>::update(m_collisionPartners, hitList, bodyA, bodyB, input, m_contactMgr, helper);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00907B30 XB1.2.1 0x82828568 PC1.2 0x0075FCD0 PC1.1 0x007F99C0 PC1.0 0x007F9970 XB1.0 ?.
void hkBvTreeAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output)
{
	HK_TIMER_BEGIN_LIST("BvTree", "QueryTree");
	hkShapeCollection::ShapeBuffer buffer;
	prepareCollisionPartnersProcess(bodyA, bodyB, input);
	const hkBvAgentEntryInfo* current = m_collisionPartners.begin();
	const hkBvAgentEntryInfo* end = m_collisionPartners.end();
	hkCdBody childBody(&bodyB);
	HK_TIMER_SPLIT_LIST("NarrowPhase");
	const hkShapeCollection& collection = *static_cast<const hkBvTreeShape*>(bodyB.getShape())->m_shapeCollection;
	for (; current != end; ++current)
	{
		const hkShape* shape = collection.getChildShape(current->m_key, buffer);
		childBody.setShape(shape, current->m_key);
		current->m_collisionAgent->processCollision(bodyA, childBody, input, output);
	}
	HK_TIMER_END_LIST();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkBvTreeAgent::staticCalcAabb(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkAabb& aabbOut)
{
	hkTransform bTa;
	bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
	bodyA.getShape()->getAabb(bTa, input.m_tolerance, aabbOut);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00908DE0 XB1.2.1 0x82829BA0 PC1.2 0x00760F80 PC1.1 0x007FAC70 PC1.0 0x007FAC20 XB1.0 ?.
// Queries the tree with the AABB of A in B space and runs the dispatcher's closest-points
// function against every enabled child.
void HK_CALL hkBvTreeAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
	HK_TIMER_BEGIN_LIST("BvTree", "QueryTree");
	hkAabb aabb;
	staticCalcAabb(bodyA, bodyB, input, aabb);
	hkInplaceArray<unsigned int, 128> hitList;
	const hkBvTreeShape* bvB = static_cast<const hkBvTreeShape*>(bodyB.getShape());
	bvB->queryAabb(aabb, hitList);
	HK_TIMER_SPLIT_LIST("NarrowPhase");

	const hkShapeType typeA = bodyA.getShape()->getType();
	const unsigned int* key = hitList.begin();
	const hkShapeCollection* collection = bvB->m_shapeCollection;
	const unsigned int* end = key + hitList.getSize();
	hkCdBody modifiedBodyB(&bodyB);
	for (; key != end; key++)
	{
		if (input.m_filter->isCollisionEnabled(input, bodyA, bodyB, *collection, *key))
		{
			hkShapeCollection::ShapeBuffer shapeBuffer;
			const hkShape* shape = collection->getChildShape(*key, shapeBuffer);
			modifiedBodyB.setShape(shape, *key);
			const hkShapeType typeB = shape->getType();
			hkCollisionDispatcher::GetClosestPointsFunc getClosestPoints = input.m_dispatcher->getGetClosestPointsFunc(typeA, typeB);
			getClosestPoints(bodyA, modifiedBodyB, input, collector);
		}
	}
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009091D0 XB1.2.1 0x8282A068 PC1.2 0x00761370 PC1.1 0x007FB060 PC1.0 0x007FB010 XB1.0 ?.
// Queries the tree with the AABB of A in B space and runs the dispatcher's penetrations function against every enabled
// child until the collector asks to stop.
void HK_CALL hkBvTreeAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
	HK_TIMER_BEGIN_LIST("BvTree", "QueryTree");
	hkAabb aabb;
	staticCalcAabb(bodyA, bodyB, input, aabb);
	hkInplaceArray<unsigned int, 128> hitList;
	const hkBvTreeShape* bvB = static_cast<const hkBvTreeShape*>(bodyB.getShape());
	bvB->queryAabb(aabb, hitList);
	HK_TIMER_SPLIT_LIST("NarrowPhase");

	const hkShapeType typeA = bodyA.getShape()->getType();
	const unsigned int* key = hitList.begin();
	const hkShapeCollection* collection = bvB->m_shapeCollection;
	const unsigned int* end = key + hitList.getSize();
	hkCdBody modifiedBodyB(&bodyB);
	for (; key != end; key++)
	{
		if (input.m_filter->isCollisionEnabled(input, bodyA, bodyB, *collection, *key))
		{
			hkShapeCollection::ShapeBuffer shapeBuffer;
			const hkShape* shape = collection->getChildShape(*key, shapeBuffer);
			modifiedBodyB.setShape(shape, *key);
			const hkShapeType typeB = shape->getType();
			hkCollisionDispatcher::GetPenetrationsFunc getPenetrations = input.m_dispatcher->getGetPenetrationsFunc(typeA, typeB);
			getPenetrations(bodyA, modifiedBodyB, input, collector);
			if (collector.getEarlyOut())
			{
				break;
			}
		}
	}
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00908A40 XB1.2.1 0x82829708 PC1.2 0x00760BE0 PC1.1 0x007FA8D0 PC1.0 0x007FA880 XB1.0 ?.
// Queries the tree with the swept AABB of.
// A in B space and runs the dispatcher's linear-cast function against every enabled child.
void HK_CALL hkBvTreeAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
{
	HK_TIMER_BEGIN_LIST("BvTree", "QueryTree");
	hkAabb aabb;
	hkBvTreeAgent::calcAabbLinearCast(bodyA, bodyB, input, aabb);
	const hkBvTreeShape* bvB = static_cast<const hkBvTreeShape*>(bodyB.getShape());
	hkInplaceArray<unsigned int, 128> hitList;
	bvB->queryAabb(aabb, hitList);
	HK_TIMER_SPLIT_LIST("NarrowPhase");

	const hkShapeType typeA = bodyA.getShape()->getType();
	const unsigned int* key = hitList.begin();
	const hkShapeCollection* collection = bvB->m_shapeCollection;
	const unsigned int* end = key + hitList.getSize();
	hkCdBody modifiedBodyB(&bodyB);
	for (; key != end; key++)
	{
		if (input.m_filter->isCollisionEnabled(input, bodyA, bodyB, *collection, *key))
		{
			hkShapeCollection::ShapeBuffer shapeBuffer;
			const hkShape* shape = collection->getChildShape(*key, shapeBuffer);
			modifiedBodyB.setShape(shape, *key);
			const hkShapeType typeB = shape->getType();
			hkCollisionDispatcher::LinearCastFunc linearCast = input.m_dispatcher->getLinearCastFunc(typeA, typeB);
			linearCast(bodyA, modifiedBodyB, input, collector, startCollector);
		}
	}
	HK_TIMER_END_LIST();
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00906260 XB1.2.1 0x82826F28 PC1.2 F0x0075E730 PC1.1 0x007F8190 PC1.0 0x007F86D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00906280 XB1.2.1 0x8282A340 PC1.2 F0x007611F0 PC1.1 0x007F81B0 PC1.0 0x007FB290 XB1.0 ?.
// FUNCTION PC1.2.1 0x009062C0 XB1.2.1 0x82826580 PC1.2 0x0075E490 PC1.1 0x007FB320 PC1.0 0x007F8010 XB1.0 ?.
// FUNCTION PC1.2.1 0x00909450 XB1.2.1 0x8282A390 PC1.2 F0x00760E10 PC1.1 0x007FB2E0 PC1.0 0x007FB2D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00909490 XB1.2.1 0x8282A3E0 PC1.2 F0x00760A70 PC1.1 0x007FB3C0 PC1.0 0x007F80B0 XB1.0 ?.


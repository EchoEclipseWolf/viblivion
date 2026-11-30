// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkBvTreeStreamAgent.obj).

#include <hkbase/htl/hkAlgorithm.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkStackTracer.h>
#include <hkcollide/agent/bvtreestream/hkBvTreeStreamAgent.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/agent3/machine/hkAgentMachineUtil.h>
#include <hkmath/linear/hkTransform.h>
#include <new>

// FUNCTION PC1.2.1 F0x008F66B0 XB1.2.1 ? PC1.2 F0x0074E8B0 PC1.1 F0x007E8590 PC1.0 F0x007E84A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008F6720 XB1.2.1 0x828129C8 PC1.2 0x0074E920 PC1.1 0x007E8600 PC1.0 0x007E8510 XB1.0 ?.
hkBvTreeStreamAgent::hkBvTreeStreamAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput& input, hkContactMgr* mgr)
	: hkCollisionAgent(mgr)
{
	m_dispatcher = input.m_dispatcher;
	m_cachedAabb.m_min.setZero4();
	m_cachedAabb.m_max.setZero4();
	hkAgent1nMachine_Create(m_agentTrack);
}

// FUNCTION PC1.2.1 0x008F66B0 XB1.2.1 0x82813468 PC1.2 0x0074E8B0 PC1.1 0x007E8590 PC1.0 0x007E84A0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F6780 XB1.2.1 0x82812A58 PC1.2 0x0074E980 PC1.1 0x007E8660 PC1.0 0x007E8570 XB1.0 ?.
hkCollisionAgent* HK_CALL hkBvTreeStreamAgent::createShapeBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkContactMgr* mgr)
{
	return new hkBvTreeStreamAgent(bodyA, bodyB, input, mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F62D0 XB1.2.1 0x828124E0 PC1.2 0x0074E4D0 PC1.1 0x007E8290 PC1.0 0x007E8160 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F62F0 XB1.2.1 0x828124F8 PC1.2 0x0074E4F0 PC1.1 0x007E82B0 PC1.0 0x007E8180 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F6310 XB1.2.1 0x82812510 PC1.2 0x0074E510 PC1.1 0x007E82D0 PC1.0 0x007E81A0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F6340 XB1.2.1 0x82812528 PC1.2 0x0074E540 PC1.1 0x007E8300 PC1.0 0x007E81D0 XB1.0 ?.
void hkBvTreeStreamAgent::cleanup()
{
	hkAgent1nMachine_Destroy(m_agentTrack, m_dispatcher, m_contactMgr);
	delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F6370 XB1.2.1 ? PC1.2 0x0074E570 PC1.1 0x007E8330 PC1.0 0x007E8200 XB1.0 ?.
void hkBvTreeStreamAgent::invalidateTim(hkCollisionInput& input)
{
	hkAgent1nMachine_InvalidateTim(m_agentTrack, input);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F6390 XB1.2.1 ? PC1.2 0x0074E590 PC1.1 0x007E8350 PC1.0 0x007E8220 XB1.0 ?.
void hkBvTreeStreamAgent::warpTime(float oldTime, float newTime, hkCollisionInput& input)
{
	hkAgent1nMachine_WarpTime(m_agentTrack, oldTime, newTime, input);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F63B0 XB1.2.1 ? PC1.2 0x0074E5B0 PC1.1 0x007E8370 PC1.0 0x007E8240 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F6660 XB1.2.1 0x828128A0 PC1.2 0x0074E860 PC1.1 0x007E8540 PC1.0 0x007E8450 XB1.0 ?.
void hkBvTreeStreamAgent::calcStatistics(hkStatisticsCollector* collector) const
{
	collector->beginObject("BvTreeAgt3", hkStatisticsCollector::MEMORY_RUNTIME, this);
	const hkAgent1nTrack& track = m_agentTrack;
	if ((track.m_capacityAndFlags & 0x80000000) == 0)
	{
		collector->addChunk("SectorPtrs", hkStatisticsCollector::MEMORY_RUNTIME, track.m_data, track.m_size * sizeof(void*), (track.m_capacityAndFlags & 0x3fffffff) * sizeof(void*));
	}
	hkAgentMachineUtil::calc1nStatistics(track, collector);
}


namespace hkAlgorithm
{
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008F6580 XB1.2.1 0x82812730 PC1.2 0x0074E780 PC1.1 0x007E84C0 PC1.0 0x007E83D0 XB1.0 ?.
    template void HK_CALL quickSortRecursive<unsigned int, less<unsigned int> >(unsigned int*, int, int, less<unsigned int>);
}

// FUNCTION PC1.2.1 0x008F62A0 XB1.2.1 ? PC1.2 0x0074E4A0 PC1.1 0x007E8260 PC1.0 0x007E8130 XB1.0 ?.

void HK_CALL hkAgent1nMachine_Process(hkAgent1nTrack& track, const hkAgent3ProcessInput& input, const hkShapeCollection* collection, const unsigned int* keys, int numKeys, hkProcessCollisionOutput& output);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F67C0 XB1.2.1 0x82812AB8 PC1.2 0x0074E9C0 PC1.1 0x007E86A0 PC1.0 0x007E85B0 XB1.0 ?.
void hkBvTreeStreamAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output)
{
	HK_TIMER_BEGIN_LIST("BvTree3", "QueryTree");
	hkAgent3ProcessInput agentInput;
	agentInput.m_bodyA = &bodyA;
	agentInput.m_bodyB = &bodyB;
	agentInput.m_input = &input;
	agentInput.m_contactMgr = m_contactMgr;

	{
		const hkMotionState* msA = bodyA.getMotionState();
		const hkMotionState* msB = bodyB.getMotionState();
		hkSweptTransformUtil::calcTimInfo(*msA, *msB, input.m_stepInfo.m_deltaTime, agentInput.m_linearTimInfo);
		agentInput.m_aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
	}
	hkInplaceArray<hkShapeKey, 128> hitList;
	hitList.pushBackUnchecked(HK_INVALID_SHAPE_KEY);
	hkTransform bTa;
	bTa.setInverse(agentInput.m_aTb);
	hkVector4 linearTimInfo;
	linearTimInfo._setRotatedInverseDir(bodyB.getMotionState()->getTransform().getRotation(), agentInput.m_linearTimInfo);
	const hkResult result = hkBvTreeAgent::calcAabbAndQueryTree(bodyA, bodyB, bTa, linearTimInfo, input, &m_cachedAabb, hitList);
	HK_TIMER_SPLIT_LIST("Narrow");
	if (result == HK_SUCCESS)
	{
		const int requiredMemory = ((hitList.getSize() / 4) - m_agentTrack.getSize() + 1) * int(sizeof(hkAgent1nSector));
		if (requiredMemory > hkMemory::getInstance().getAvailableMemory())
		{
			hkMemory::getInstance().m_memoryState = hkMemory::MEMORY_STATE_OUT_OF_MEMORY;
			return;
		}
		hkAlgorithm::quickSort(hitList.begin(), hitList.getSize());
		const hkBvTreeShape& tree = *static_cast<const hkBvTreeShape*>(bodyB.getShape());
		hkAgent1nMachine_Process(m_agentTrack, agentInput, tree.m_shapeCollection, hitList.begin(), hitList.getSize(), output);
	}
	else
	{
		const hkBvTreeShape& tree = *static_cast<const hkBvTreeShape*>(bodyB.getShape());
		hkAgent1nMachine_Process(m_agentTrack, agentInput, tree.m_shapeCollection, HK_NULL, 0, output);
	}
	HK_TIMER_END_LIST();
}

// FUNCTION PC1.2.1 0x00890230 XB1.2.1 ? PC1.2 0x006E8630 PC1.1 0x00526710 PC1.0 0x00526C40 XB1.0 ?.
// FUNCTION PC1.2.1 0x0088D540 XB1.2.1 ? PC1.2 0x006E5970 PC1.1 0x0052B340 PC1.0 0x0052B8D0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F6E30 XB1.2.1 ? PC1.2 0x0074F030 PC1.1 0x007E8D10 PC1.0 0x007E8C20 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F7000 XB1.2.1 ? PC1.2 0x0074F200 PC1.1 0x007E8EE0 PC1.0 0x007E8DF0 XB1.0 ?.
hkSimdReal hkContactPoint::getDistanceSimdReal() const
{
    return _mm_shuffle_ps(m_separatingNormal.getQuad(), m_separatingNormal.getQuad(), 0xFF);
}

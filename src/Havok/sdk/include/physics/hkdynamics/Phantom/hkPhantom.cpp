// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/phantom/hkphantom.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkPhantomListener.h>
#include <hkdynamics/Phantom/hkPhantomOverlapListener.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/simulation/hkSimulation.h>
#include <hkdynamics/world/util/hkWorldOperationQueue.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void hkPhantom::updateShapeCollectionFilter()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE710 XB1.2.1 0x827F6370 PC1.2 0x00736950 PC1.1 0x007C6C00 PC1.0 0x007C6B60 XB1.0 ?.
void hkPhantom::addPhantomListener(hkPhantomListener* listener)
{
    m_phantomListeners.pushBack(listener);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE750 XB1.2.1 0x827F63E0 PC1.2 0x00736990 PC1.1 0x007C6C40 PC1.0 0x007C6BA0 XB1.0 ?.
void hkPhantom::addPhantomOverlapListener(
    hkPhantomOverlapListener* listener)
{
    m_overlapListeners.pushBack(listener);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE520 XB1.2.1 0x827F6148 PC1.2 0x00736760 PC1.1 0x007C6A10 PC1.0 0x007C6970 XB1.0 ?.
void hkPhantom::firePhantomRemoved()
{
    for (int i = m_phantomListeners.m_size - 1; i >= 0; i--)
    {
        hkPhantomListener* listener = m_phantomListeners[i];
        if (listener != 0)
        {
            listener->phantomRemovedCallback(this);
        }
    }
    for (int i = m_phantomListeners.m_size - 1; i >= 0; i--)
    {
        if (m_phantomListeners[i] == 0)
        {
            m_phantomListeners.removeAtAndCopy(i);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE590 XB1.2.1 0x827F61B0 PC1.2 0x007367D0 PC1.1 0x007C6A80 PC1.0 0x007C69E0 XB1.0 ?.
void hkPhantom::firePhantomAdded()
{
    for (int i = m_phantomListeners.m_size - 1; i >= 0; i--)
    {
        hkPhantomListener* listener = m_phantomListeners[i];
        if (listener != 0)
        {
            listener->phantomAddedCallback(this);
        }
    }
    for (int i = m_phantomListeners.m_size - 1; i >= 0; i--)
    {
        if (m_phantomListeners[i] == 0)
        {
            m_phantomListeners.removeAtAndCopy(i);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE600 XB1.2.1 0x827F6218 PC1.2 0x00736840 PC1.1 0x007C6AF0 PC1.0 0x007C6A50 XB1.0 ?.
void hkPhantom::firePhantomShapeSet()
{
    for (int i = m_phantomListeners.m_size - 1; i >= 0; i--)
    {
        hkPhantomListener* listener = m_phantomListeners[i];
        if (listener != 0)
        {
            listener->phantomShapeSetCallback(this);
        }
    }
    for (int i = m_phantomListeners.m_size - 1; i >= 0; i--)
    {
        if (m_phantomListeners[i] == 0)
        {
            m_phantomListeners.removeAtAndCopy(i);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE670 XB1.2.1 ? PC1.2 0x007368B0 PC1.1 0x007C6B60 PC1.0 0x007C6AC0 XB1.0 ?.
void hkPhantom::removePhantomListener(hkPhantomListener* listener)
{
    m_phantomListeners.removeAtAndCopy(m_phantomListeners.indexOf(listener));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE6C0 XB1.2.1 ? PC1.2 0x00736900 PC1.1 0x007C6BB0 PC1.0 0x007C6B10 XB1.0 ?.
void hkPhantom::removePhantomOverlapListener(
    hkPhantomOverlapListener* listener)
{
    m_overlapListeners.removeAtAndCopy(m_overlapListeners.indexOf(listener));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE790 XB1.2.1 0x827F6450 PC1.2 0x007369D0 PC1.1 0x007C6C80 PC1.0 0x007C6BE0 XB1.0 ?.
void hkPhantom::calcStatistics(hkStatisticsCollector* collector) const
{
    hkWorldObject::calcStatistics(collector);
    collector->addArray("OvrlapLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_overlapListeners);
    collector->addArray("PhantmLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_phantomListeners);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE8B0 XB1.2.1 0x827F65E8 PC1.2 0x00736AF0 PC1.1 0x007C6DA0 PC1.0 0x007C6D00 XB1.0 ?.
hkPhantom::~hkPhantom()
{
	for (int i = m_phantomListeners.getSize() - 1; i >= 0; i--)
	{
		if (m_phantomListeners[i] != HK_NULL)
		{
			m_phantomListeners[i]->phantomDeletedCallback(this);
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE800 XB1.2.1 0x827F6500 PC1.2 0x00736A40 PC1.1 0x007C6CF0 PC1.0 0x007C6C50 XB1.0 ?.
void hkPhantom::deallocateInternalArrays()
{
    if (m_overlapListeners.m_size == 0)
    {
        m_overlapListeners.clearAndDeallocate();
    }
    if (m_phantomListeners.m_size == 0)
    {
        m_phantomListeners.clearAndDeallocate();
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008DE4E0 XB1.2.1 ? PC1.2 0x00736720 PC1.1 0x007C69D0 PC1.0 0x007C6930 XB1.0 ?.
static void compactNullListeners(hkArray<hkPhantomOverlapListener*>& listeners)
{
    for (int i = listeners.getSize() - 1; i >= 0; --i)
    {
        if (listeners.m_data[i] == 0)
        {
            listeners.removeAtAndCopy(i);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DE950 XB1.2.1 0x827F66B0 PC1.2 0x00736B90 PC1.1 0x007C6E40 PC1.0 0x007C6DA0 XB1.0 ?.
// hkCachingShapePhantom::setPositionAndLinearCast, hkWorldOperationQueue::executeAllPending). Moves the phantom's broadphase entry to
// the new aabb (queued while the world is locked) and dispatches the resulting pair changes.
void hkPhantom::updateBroadPhase(const hkAabb& aabb)
{
	if (m_world != HK_NULL)
	{
		if (m_world->areCriticalOperationsLockedForPhantoms())
		{
			hkWorldOperation::UpdatePhantomBP op;
			op.m_phantom = this;
			op.m_aabb = const_cast<hkAabb*>(&aabb);
			m_world->queueOperation(op);
			return;
		}
		m_world->lockCriticalOperations();
		hkLocalArray<hkBroadPhaseHandlePair> newPairs(m_world->m_broadPhaseUpdateSize);
		hkLocalArray<hkBroadPhaseHandlePair> delPairs(m_world->m_broadPhaseUpdateSize);
		hkBroadPhaseHandle* thisObj = m_collidable.getBroadPhaseHandle();
		m_world->m_simulation->enterBroadphaseCriticalSection();
		m_world->m_broadPhase->updateAabbs(&thisObj, &aabb, 1, newPairs, delPairs);
		if (newPairs.getSize() != 0 || delPairs.getSize() != 0)
		{
			hkTypedBroadPhaseDispatcher::removeDuplicates(reinterpret_cast<hkArray<hkTypedBroadPhaseHandlePair>&>(newPairs), reinterpret_cast<hkArray<hkTypedBroadPhaseHandlePair>&>(delPairs));
			m_world->m_broadPhaseDispatcher->removePairs(static_cast<hkTypedBroadPhaseHandlePair*>(delPairs.begin()), delPairs.getSize());
			m_world->m_broadPhaseDispatcher->addPairs(static_cast<hkTypedBroadPhaseHandlePair*>(newPairs.begin()), newPairs.getSize(), m_world->m_collisionFilter);
			compactNullListeners(m_overlapListeners);
		}
		m_world->m_simulation->leaveBroadphaseCriticalSection();
		m_world->unlockAndAttemptToExecutePendingOperations();
	}
}

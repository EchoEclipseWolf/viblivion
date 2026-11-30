// File src: inferred.
// The job queue and the last three critical sections are cache-line (64 byte) aligned, which gives the gaps at 0x94
// and after each 0x18-byte section. Name src: TDU PDB resetStepDeltaTime, enter/leaveBroadphaseCriticalSection.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_SIMULATION_MULTITHREADED_HKMULTITHREADEDSIMULATION_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_SIMULATION_MULTITHREADED_HKMULTITHREADEDSIMULATION_H
#include <hkbase/hkBase.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/multithreaded/hkCriticalSection.h>
#include <hkinternal/dynamics/world/simulation/multithreaded/hkMtSimulationJobQueue.h>
#include <hkinternal/dynamics/world/simulation/continuous/hkContinuousSimulation.h>
#include <hkcollide/dispatch/broadphase/hkBroadPhaseListener.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseDispatcher.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>

class hkWorld;
class hkMultiThreadedSimulation;

// Per-thread state of one simulation step.
// Type location src: inferred.
struct hkMtThreadStructure
{
	hkWorld* m_world;  // +0x0. Name src: inferred
	hkMultiThreadedSimulation* m_simulation;  // +0x4. Name src: inferred
	int m_threadIndex;  // +0x8 (hkMtSimulationJobQueue::ThreadIndex). Name src: inferred
	hkProcessCollisionInput m_collisionInput;  // +0xC (copy of the world's input). Name src: inferred
	hkConstraintQueryIn m_constraintQueryIn;  // +0x38. Name src: inferred
};

// Type location src: TDU PDB.
// CLASS hkMultiThreadedSimulation. Name src: TDU PDB
class hkMultiThreadedSimulation : public hkContinuousSimulation
{
public:
	// Type location src: inferred.
	class MtEntityEntityBroadPhaseListener : public hkBroadPhaseListener
	{
	public:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE MtEntityEntityBroadPhaseListener() : m_simulation(HK_NULL) {}
		virtual void addCollisionPair(hkTypedBroadPhaseHandlePair& pair);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008DFAD0 XB1.2.1 0x827F7EE0 PC1.2 0x00737D40 PC1.1 0x007C7ED0 PC1.0 0x007C7E30 XB1.0 ?.
		virtual void removeCollisionPair(hkTypedBroadPhaseHandlePair& pair);
		hkMultiThreadedSimulation* m_simulation;  // +0x8. Name src: FNV PDB
	};
	// Type location src: inferred.
	class MtPhantomBroadPhaseListener : public hkBroadPhaseListener
	{
	public:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE MtPhantomBroadPhaseListener() : m_criticalSection(HK_NULL) {}
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x008DF500 XB1.2.1 ? PC1.2 F0x00737770 PC1.1 F0x0074C660 PC1.0 F0x007C8D60 XB1.0 ?.
		virtual void addCollisionPair(hkTypedBroadPhaseHandlePair& pair);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008E0170 XB1.2.1 0x827F87A0 PC1.2 0x007383E0 PC1.1 0x007C8570 PC1.0 0x007C84D0 XB1.0 ?.
		virtual void removeCollisionPair(hkTypedBroadPhaseHandlePair& pair);
		hkCriticalSection* m_criticalSection;  // +0x8. Name src: FNV PDB
	};

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E0300 XB1.2.1 0x827F8980 PC1.2 0x00738570 PC1.1 0x007C8700 PC1.0 0x007C8660 XB1.0 ?.
	hkMultiThreadedSimulation(hkWorld* world);
	// FUNCTION PC1.2.1 0x008E0240 XB1.2.1 0x827F88D8 PC1.2 0x007384B0 PC1.1 0x007C8640 PC1.0 0x007C85A0 XB1.0 ?.
	virtual ~hkMultiThreadedSimulation();
	virtual hkStepResult stepDeltaTime(hkWorld* world, hkReal physicsDeltaTime, hkReal frameDeltaTime);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DF4E0 XB1.2.1 ? PC1.2 0x00737750 PC1.1 0x007C7910 PC1.0 0x007C7870 XB1.0 ?.
	virtual void resetStepDeltaTime();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DF530 XB1.2.1 0x827F7748 PC1.2 0x007377A0 PC1.1 0x007C7930 PC1.0 0x007C7890 XB1.0 ?.
	virtual void enterBroadphaseCriticalSection();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008DF4F0 XB1.2.1 ? PC1.2 0x00737760 PC1.1 0x007C7920 PC1.0 0x007C7880 XB1.0 ?.
	virtual void leaveBroadphaseCriticalSection();
	void masterThreadFunc(hkWorld* world, hkReal frameDeltaTime, hkReal physicsDeltaTime);
	void processNextJob(hkMtThreadStructure& threadStructure);

	hkWorld* m_world;  // +0x28. Name src: inferred
	MtEntityEntityBroadPhaseListener m_entityEntityBroadPhaseListener;  // +0x2C. Name src: inferred
	MtPhantomBroadPhaseListener m_phantomBroadPhaseListener;  // +0x38. Name src: inferred
	hkBool m_crossIslandPairsCollectingActive;  // +0x44. Name src: inferred
	hkArray<hkTypedBroadPhaseHandlePair> m_addedCrossIslandPairs;  // +0x48. Name src: inferred
	hkCriticalSection m_addCrossIslandPairCriticalSection;  // +0x54. Name src: inferred
	hkArray<hkTypedBroadPhaseHandlePair> m_removedCrossIslandPairs;  // +0x6C. Name src: inferred
	hkCriticalSection m_removeCrossIslandPairCriticalSection;  // +0x78. Name src: inferred
	int m_stepDeltaTimeState;  // +0x90. Name src: inferred
	HK_ALIGN( hkMtSimulationJobQueue m_jobQueue, 64 );  // +0xC0
	HK_ALIGN( hkCriticalSection m_toiQueueCriticalSection, 64 );  // +0x140 (name not evidenced)
	HK_ALIGN( hkCriticalSection m_broadphaseCriticalSection, 64 );  // +0x180 (enter/leaveBroadphaseCriticalSection)
	HK_ALIGN( hkCriticalSection m_phantomCriticalSection, 64 );  // +0x1C0 (handed to the phantom listener)
};


#endif

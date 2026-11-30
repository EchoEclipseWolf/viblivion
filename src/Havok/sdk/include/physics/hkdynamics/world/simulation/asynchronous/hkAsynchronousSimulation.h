// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkAsynchronousSimulation.obj).
// Built for hkWorldCinfo::SIMULATION_TYPE_ASYNCHRONOUS, object size 0xC. Name src: TDU PDB
// hkAsynchronousSimulation::stepDeltaTime / recoverFromStepFailure.
#ifndef HK_DYNAMICS_ASYNCHRONOUSSIMULATION_H
#define HK_DYNAMICS_ASYNCHRONOUSSIMULATION_H
#include <hkdynamics/world/simulation/discrete/hkDiscreteSimulation.h>

// Type location src: OR PDB.
// CLASS hkAsynchronousSimulation. Name src: TDU PDB
class hkAsynchronousSimulation : public hkDiscreteSimulation
{
public:
	virtual hkStepResult stepDeltaTime(hkWorld* world, hkReal physicsDeltaTime, hkReal frameDeltaTime);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x008A94B0 XB1.2.1 ? PC1.2 F0x00736E70 PC1.1 F0x0074C690 PC1.0 F0x007C8CD0 XB1.0 ?.
	virtual hkStepResult recoverFromStepFailure(hkWorld* world, hkStepResult stepResult);
};

#endif

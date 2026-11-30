// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkHalfstepSimulation.obj).
// Built for hkWorldCinfo::SIMULATION_TYPE_HALFSTEP, object size 0x10. Name src: TDU PDB.
#ifndef HK_DYNAMICS_HALFSTEPSIMULATION_H
#define HK_DYNAMICS_HALFSTEPSIMULATION_H
#include <hkbase/hkBase.h>
#include <hkdynamics/world/simulation/discrete/hkDiscreteSimulation.h>

// Type location src: OR PDB.
// CLASS hkHalfstepSimulation. Name src: TDU PDB
class hkHalfstepSimulation : public hkDiscreteSimulation
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E0950 XB1.2.1 ? PC1.2 0x00738BC0 PC1.1 0x007C8D50 PC1.0 0x007C8CB0 XB1.0 ?.
    hkHalfstepSimulation();
    virtual hkStepResult stepDeltaTime(hkWorld* world, hkReal physicsDeltaTime, hkReal frameDeltaTime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008A94B0 XB1.2.1 ? PC1.2 F0x00736E70 PC1.1 F0x0074C690 PC1.0 F0x007C8CD0 XB1.0 ?.
    virtual hkStepResult recoverFromStepFailure(hkWorld* world, hkStepResult stepResult);
    int m_inSecondHalfstep;  // +0xC. Name src: inferred
};

#endif

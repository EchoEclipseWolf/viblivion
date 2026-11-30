// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkDiscreteSimulation.obj).
// The concrete discrete stepper and base of the asynchronous, halfstep and continuous simulations. ..). Name src: TDU
// PDB processAgentsOfEntities, processAgentCollideDiscrete, processAgentResetCollisionInformation, .
#ifndef HK_DYNAMICS_DISCRETESIMULATION_H
#define HK_DYNAMICS_DISCRETESIMULATION_H
#include <hkdynamics/world/simulation/hkSimulation.h>

struct hkAgentNnEntry;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;
struct hkWorldDynamicsStepInfo;
class hkConstraintQueryIn;
class hkSimulationIsland;

// Type location src: OR PDB.
// CLASS hkDiscreteSimulation. Name src: TDU PDB
class hkDiscreteSimulation : public hkSimulation
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D7F80 XB1.2.1 0x827EE990 PC1.2 0x007301F0 PC1.1 0x007C1480 PC1.0 0x007C1400 XB1.0 ?.
    virtual hkStepResult stepDeltaTime(hkWorld* world, hkReal physicsDeltaTime, hkReal frameDeltaTime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D8200 XB1.2.1 0x827EECE8 PC1.2 0x00730470 PC1.1 0x007C1700 PC1.0 0x007C1680 XB1.0 ?.
    virtual hkStepResult recoverFromStepFailure(hkWorld* world, hkStepResult stepResult);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D7D50 XB1.2.1 0x827EE6E8 PC1.2 0x0072FFC0 PC1.1 0x007C1250 PC1.0 0x007C11D0 XB1.0 ?.
    virtual void reintegrateAndRecollideEntities(hkEntity** entityBatch, int numEntities, hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D7EB0 XB1.2.1 0x827EE888 PC1.2 0x00730120 PC1.1 0x007C13B0 PC1.0 0x007C1330 XB1.0 ?.
    virtual void collideEntitiesDiscrete(hkEntity** entities, int numEntities, hkWorld* world, const hkStepInfo& stepInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D73E0 XB1.2.1 0x827EDAF0 PC1.2 0x0072F650 PC1.1 0x007C08E0 PC1.0 0x007C0860 XB1.0 ?.
    virtual void resetCollisionInformationForEntities(hkEntity** entities, int numEntities, hkWorld* world);
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x008EA060 XB1.2.1 ? PC1.2 F0x00742390 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void warpTime(hkWorld* world, hkReal timeShift) {}

    void collide(hkWorld* world, const hkStepInfo& stepInfo);
    void integrate(hkWorld* world, const hkStepInfo& stepInfo);
    static void HK_CALL collideEntitiesBroadPhaseDiscrete(hkEntity** entities, int numEntities, hkWorld* world);

    /* agent walkers take a member-function callback */
    typedef void (hkDiscreteSimulation::*AgentEntryProcessFunction)(hkAgentNnEntry*, const hkProcessCollisionInput&, hkProcessCollisionOutput&);
    void processAgentsOfEntities(hkEntity** entities, int numEntities, const hkProcessCollisionInput& input, AgentEntryProcessFunction processFunc);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D6D80 XB1.2.1 0x827ED298 PC1.2 0x0072EFF0 PC1.1 0x007C0280 PC1.0 0x007C0200 XB1.0 ?.
    void processAgentCollideDiscrete(hkAgentNnEntry* entry, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008A94B0 XB1.2.1 ? PC1.2 F0x00736E70 PC1.1 F0x0074C690 PC1.0 F0x007C8CD0 XB1.0 ?.
    void processAgentResetCollisionInformation(hkAgentNnEntry* entry, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output);
private:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void HK_CALL applyActions(hkWorld* world);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void HK_CALL integrateIsland(hkSimulationIsland* island, const hkWorldDynamicsStepInfo& stepInfo, hkConstraintQueryIn& constraintQueryIn);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void HK_CALL collideIslandNarrowPhaseDiscrete(hkSimulationIsland* island, const hkProcessCollisionInput& input);
};

#endif

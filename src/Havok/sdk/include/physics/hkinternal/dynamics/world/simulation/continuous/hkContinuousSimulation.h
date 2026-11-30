// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkContinuousSimulation.obj).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_SIMULATION_CONTINUOUS_HKCONTINUOUSSIMULATION_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_SIMULATION_CONTINUOUS_HKCONTINUOUSSIMULATION_H
#include <hkbase/hkBase.h>
#include <hkbase/memory/hkLocalBuffer.h>
#include <hkdynamics/world/simulation/discrete/hkDiscreteSimulation.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/basetypes/hkContactPointMaterial.h>
#include <hkmath/hkMath.h>

class hkEntity;
class hkDynamicsContactMgr;

HK_CLASSALIGN16(struct) hkToiEvent
{
public:
    hkReal m_time;  // +0x0
    hkEntity* m_entities[2];  // +0x4
    hkReal m_seperatingVelocity;  // +0xC
    hkContactPointMaterial m_material;  // +0x10
    hkDynamicsContactMgr* m_contactMgr;  // +0x18
    hkContactPoint m_contactPoint;  // +0x20
};
#include <hkbase/htl/hkArray.h>
#include <hkinternal/dynamics/world/simulation/continuous/toiresourcemgr/hkToiResourceMgr.h>

struct hkAgentNnEntry;
class hkSimulationIsland;
class hkCriticalSection;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;

// Type location src: TDU PDB.
class hkContinuousSimulation : public hkDiscreteSimulation
{
public:
    int m_steppingMode;  // +0xC. Name src: inferred
    int m_collidePending;  // +0x10. Name src: inferred
    hkArray<hkToiEvent> m_toiEvents;  // +0x14. Name src: inferred
    hkToiResourceMgr* m_toiResourceMgr;  // +0x20. Name src: inferred
    int m_toiCounter;  // +0x24

    // FUNCTION PC1.2.1 0x008D3330 XB1.2.1 0x827E9088 PC1.2 0x0072B5A0 PC1.1 0x007BC860 PC1.0 0x007BC7B0 XB1.0 ?.
    hkContinuousSimulation(int steppingMode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D3390 XB1.2.1 0x827E9128 PC1.2 0x0072B600 PC1.1 0x007BC8C0 PC1.0 0x007BC810 XB1.0 ?.
    virtual ~hkContinuousSimulation();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D5970 XB1.2.1 0x827EBB30 PC1.2 0x0072DBE0 PC1.1 0x007BEE70 PC1.0 0x007BEDF0 XB1.0 ?.
    virtual void reintegrateAndRecollideEntities(hkEntity** entityBatch, int numEntities, hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D4260 XB1.2.1 0x827EA220 PC1.2 0x0072C4D0 PC1.1 0x007BD760 PC1.0 0x007BD6E0 XB1.0 ?.
    virtual void resetCollisionInformationForEntities(hkEntity** entities, int numEntities, hkWorld* world);
    virtual void warpTime(hkWorld* world, hkReal timeShift);
    virtual hkStepResult stepDeltaTime(hkWorld* world, hkReal physicsDeltaTime, hkReal frameDeltaTime);  // 0x008D66F0
    virtual hkStepResult recoverFromStepFailure(hkWorld* world, hkStepResult stepResult);  // 0x008D6B30
    void collideEntitiesBroadPhaseContinuous(hkEntity** entities, int numEntities, hkWorld* world, hkCriticalSection* criticalSection);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D4AD0 XB1.2.1 ? PC1.2 0x0072CD40 PC1.1 0x007BDFD0 PC1.0 0x007BDF50 XB1.0 ?.
    void collideEntitiesNarrowPhaseContinuous(hkEntity** entities, int numEntities, const hkProcessCollisionInput& input);
    void removeToiEventsOfEntities(hkEntity** entities, int numEntities);
    void collide(hkWorld* world, const hkStepInfo& stepInfo);  // 0x008D5B20. (hides hkDiscreteSimulation::collide)
    void collideIslandNarrowPhaseContinuous(hkSimulationIsland* island, const hkProcessCollisionInput& input);  // 0x008D4290
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D3600 XB1.2.1 0x827E9410 PC1.2 0x0072B870 PC1.1 0x007BCB30 PC1.0 0x007BCA80 XB1.0 ?.
    void addToiEvent(const hkProcessCollisionOutput& output, const hkAgentNnEntry& entry);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D44D0 XB1.2.1 0x827EA4C8 PC1.2 0x0072C740 PC1.1 0x007BD9D0 PC1.0 0x007BD950 XB1.0 ?.
    void processAgentCollideContinuous(hkAgentNnEntry* entry, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output);
protected:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void fireToiEventRemoved(hkToiEvent& event);
    // Vtable slot 11.
    virtual void simulateToi(hkWorld* world, hkToiEvent& event, hkReal physicsDeltaTime);
    hkStepResult handleAllToisTill(hkWorld* world, hkReal endTime);  // 0x008D33E0
private:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void deleteToiEventsForActiveEntitiesInIsland(const hkSimulationIsland* island, const hkFixedArray<hkUint8>& entityState, hkArray<hkToiEvent>& toiEvents);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void collideEntitiesOfOneIslandContinuous(hkEntity** entities, int numEntities, hkWorld* world, const hkProcessCollisionInput& input);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void collideEntitiesOfOneIslandNarrowPhaseContinuous(hkEntity** entities, int numEntities, const hkProcessCollisionInput& input);
};

#endif

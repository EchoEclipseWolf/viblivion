// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/world/hkSimulationIsland.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKSIMULATIONISLAND_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKSIMULATIONISLAND_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnTrack.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkMultiThreadLock.h>
#include <hkdynamics/constraint/hkSimpleConstraintOwner.h>
class hkAction;
class hkConstraintInstance;
class hkStatisticsCollector;
class hkStepInfo;
class hkUnionFind;
class hkWorld;

// Type location src: TDU PDB.
// CLASS hkSimulationIsland. Name src: TDU PDB
class hkSimulationIsland : public hkSimpleConstraintOwner
{
	friend class hkWorld;
	friend class hkWorldOperationUtil;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SIMISLAND)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkEntity*>& getEntities() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkAction*>& getActions() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool isActive() const;
    // Name src: OR PDB; body from 5.1 hkpSimulationIsland.inl.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool isFixed() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkWorld* getWorld();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DDE90 XB1.2.1 0x827F5690 PC1.2 0x007360D0 PC1.1 0x007C6380 PC1.0 0x007C62E0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE400 XB1.2.1 0x827F5F28 PC1.2 0x00736640 PC1.1 0x007C68F0 PC1.0 0x007C6850 XB1.0 ?.
    hkSimulationIsland(hkWorld*);
    // FUNCTION PC1.2.1 0x008DE350 XB1.2.1 0x827F5E08 PC1.2 0x00736590 PC1.1 0x007C6840 PC1.0 0x007C67A0 XB1.0 ?.
    virtual ~hkSimulationIsland();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DDE30 XB1.2.1 0x827F55F8 PC1.2 0x00736070 PC1.1 0x007C6320 PC1.0 0x007C6280 XB1.0 ?.
    void internalAddEntity(hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DDC20 XB1.2.1 0x827F52B8 PC1.2 0x00735E60 PC1.1 0x007C6110 PC1.0 0x007C6070 XB1.0 ?.
    void internalRemoveEntity(hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DDB60 XB1.2.1 0x827F51D0 PC1.2 0x00735DA0 PC1.1 0x007C6050 PC1.0 0x007C5FC0 XB1.0 ?.
    virtual void removeConstraint(hkConstraintInstance*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE080 XB1.2.1 0x827F59C8 PC1.2 0x007362C0 PC1.1 0x007C6570 PC1.0 0x007C64D0 XB1.0 ?.
    void addAction(hkAction*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DDC90 XB1.2.1 0x827F5370 PC1.2 0x00735ED0 PC1.1 0x007C6180 PC1.0 0x007C60E0 XB1.0 ?.
    void removeAction(hkAction*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DE0C0 XB1.2.1 0x827F5A28 PC1.2 0x00736300 PC1.1 0x007C65B0 PC1.0 0x007C6510 XB1.0 ?.
    hkBool isFullyConnected(hkUnionFind&);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DDCD0 XB1.2.1 0x827F53C8 PC1.2 0x00735F10 PC1.1 0x007C61C0 PC1.0 0x007C6120 XB1.0 ?.
    hkBool shouldDeactivate(const hkStepInfo&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkMultiThreadLock& getMultiThreadLock() const { return m_multiThreadLock; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkMultiThreadLock& getMultiThreadLock() { return m_multiThreadLock; }
    hkWorld* m_world;  // +0x1C. Name src: OR PDB
    unsigned short m_storageIndex;  // +0x20. Name src: OR PDB
    unsigned short m_dirtyListIndex;  // +0x22. Name src: OR PDB
    unsigned char m_highFrequencyDeactivationCounter;  // +0x24. Name src: OR PDB
    unsigned char m_lowFrequencyDeactivationCounter;  // +0x25. Name src: OR PDB
    hkBool m_splitCheckRequested;  // +0x26. Name src: OR PDB
    hkBool m_actionListCleanupNeeded;  // +0x27. Name src: OR PDB
    hkBool m_active;  // +0x28. Name src: OR PDB
    hkBool m_isInActiveIslandsArray;  // +0x29. Name src: OR PDB
    hkMultiThreadLock m_multiThreadLock;  // +0x2A. Name src: OR PDB
    float m_timeSinceLastHighFrequencyCheck;  // +0x2C. Name src: OR PDB
    float m_timeSinceLastLowFrequencyCheck;  // +0x30. Name src: OR PDB
    hkInplaceArray<hkEntity*,1> m_entities;  // +0x34. Name src: OR PDB
    hkAgentNnTrack m_agentTrack;  // +0x44. Name src: OR PDB
    hkArray<hkAction*> m_actions;  // +0x5C. Name src: OR PDB
    float m_timeOfDeactivation;  // +0x68. Name src: OR PDB
};


#include <hkdynamics/world/hkSimulationIsland.inl>

#endif

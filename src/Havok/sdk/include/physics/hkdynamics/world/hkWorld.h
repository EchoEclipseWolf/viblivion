// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/World/hkWorld.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKWORLD_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKWORLD_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/world/hkWorldObject.h>
namespace hkWorldOperation { struct BaseOperation; class UserCallback; }
#include <hkdynamics/world/hkMultiThreadLock.h>
#include <hkdynamics/world/hkWorldCinfo.h>
class hkAction;
class hkActionListener;
class hkBroadPhase;
class hkBroadPhaseBorder;
class hkCdBodyPairCollector;
class hkCdPointCollector;
class hkCollidable;
class hkCollisionDispatcher;
class hkCollisionFilter;
struct hkCollisionInput;
class hkCollisionListener;
class hkConstraintData;
class hkConstraintInstance;
class hkConstraintListener;
class hkCriticalSection;
class hkDebugInfoOnPendingOperationQueues;
class hkEntity;
class hkEntityEntityBroadPhaseListener;
class hkEntityListener;
class hkIslandActivationListener;
class hkIslandPostCollideListener;
class hkIslandPostIntegrateListener;
struct hkLinearCastInput;
class hkPhantom;
class hkPhantomBroadPhaseListener;
class hkPhantomListener;
class hkPhysicsSystem;
struct hkProcessCollisionInput;
class hkRayHitCollector;
class hkRigidBody;
class hkSimulation;
class hkSimulationIsland;
class hkStatisticsCollector;
#include <hkdynamics/world/simulation/hkSimulation.h>
#include <hkconstraintsolver/solve/hkSolverInfo.h>
#include <hkmath/basetypes/hkStepInfo.h>
class hkTypedBroadPhaseDispatcher;
class hkWorldDeletionListener;
class hkWorldMaintenanceMgr;
class hkWorldMemoryWatchDog;
class hkWorldOperationQueue;
class hkWorldPostCollideListener;
class hkWorldPostIntegrateListener;
class hkWorldPostSimulationListener;
struct hkWorldRayCastInput;
struct hkWorldRayCastOutput;

// Type location src: inferred.
enum hkEntityActivation 
{
    HK_ENTITY_ACTIVATION_DO_NOT_ACTIVATE = 0, HK_ENTITY_ACTIVATION_DO_ACTIVATE = 1
};

// Type location src: inferred.
enum hkUpdateCollectionFilterMode 
{
    HK_UPDATE_COLLECTION_FILTER_IGNORE_SHAPE_COLLECTIONS = 0, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS = 1
};

// Type location src: inferred.
enum hkUpdateCollisionFilterOnEntityMode 
{
    HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK = 0, HK_UPDATE_FILTER_ON_ENTITY_DISABLE_ENTITY_ENTITY_COLLISIONS_ONLY = 1
};

// Type location src: inferred.
enum hkUpdateCollisionFilterOnWorldMode 
{
    HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK = 0, HK_UPDATE_FILTER_ON_WORLD_DISABLE_ENTITY_ENTITY_COLLISIONS_ONLY = 1
};

// Type location src: inferred.
struct hkWorldDynamicsStepInfo
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkWorldDynamicsStepInfo();
    hkStepInfo m_stepInfo;  // +0x0. Name src: OR PDB
    hkSolverInfo m_solverInfo;  // +0x10. Name src: OR PDB
};


// Type location src: TDU PDB.
// CLASS hkWorld. Name src: TDU PDB
class hkWorld : public hkReferencedObject
{
	friend class hkContinuousSimulation;
	friend class hkDiscreteSimulation;
	friend class hkMultiThreadedSimulation;
	friend class hkWorldCallbackUtil;
	friend class hkWorldOperationUtil;
public:
    // Type location src: inferred.
    enum MtAccessChecking 
    {
        MT_ACCESS_CHECKING_ENABLED = 0, MT_ACCESS_CHECKING_DISABLED = 1
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_WORLD)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089A230 XB1.2.1 0x827A44C8 PC1.2 0x006F2680 PC1.1 0x0074DA30 PC1.0 0x0074DA10 XB1.0 ?.
    hkWorld(const hkWorldCinfo&, unsigned int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00898DB0 XB1.2.1 ? PC1.2 0x006F1210 PC1.1 0x0074C540 PC1.0 0x0074C5B0 XB1.0 ?.
    void getCinfo(hkWorldCinfo&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008994E0 XB1.2.1 0x827A30A0 PC1.2 0x006F1930 PC1.1 0x0074CCE0 PC1.0 0x0074CCC0 XB1.0 ?.
    hkEntity* addEntity(hkEntity*, hkEntityActivation);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008996C0 XB1.2.1 0x827A3348 PC1.2 0x006F1B10 PC1.1 0x0074CEC0 PC1.0 0x0074CEA0 XB1.0 ?.
    hkBool removeEntity(hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089C310 XB1.2.1 0x827A6F98 PC1.2 0x006F4760 PC1.1 0x0074FB10 PC1.0 0x0074FAF0 XB1.0 ?.
    void addEntityBatch(hkEntity* const*, int, hkEntityActivation);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089C8E0 XB1.2.1 0x827A7790 PC1.2 0x006F4D30 PC1.1 0x007500E0 PC1.0 0x007500C0 XB1.0 ?.
    void removeEntityBatch(hkEntity* const*, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008988A0 XB1.2.1 0x827A1FB0 PC1.2 0x006F0D00 PC1.1 0x0074C030 PC1.0 0x0074C0A0 XB1.0 ?.
    hkConstraintInstance* addConstraint(hkConstraintInstance*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008988F0 XB1.2.1 0x827A2008 PC1.2 0x006F0D50 PC1.1 0x0074C080 PC1.0 0x0074C0F0 XB1.0 ?.
    hkBool removeConstraint(hkConstraintInstance*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089BAE0 XB1.2.1 0x827A64C0 PC1.2 0x006F3F30 PC1.1 0x0074F2E0 PC1.0 0x0074F2C0 XB1.0 ?.
    hkAction* addAction(hkAction*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089CCC0 XB1.2.1 0x827A7CB0 PC1.2 0x006F5110 PC1.1 0x007504C0 PC1.0 0x007504A0 XB1.0 ?.
    void removeAction(hkAction*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089BCC0 XB1.2.1 0x827A6748 PC1.2 0x006F4110 PC1.1 0x0074F4C0 PC1.0 0x0074F4A0 XB1.0 ?.
    void removeActionImmediately(hkAction*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899A50 XB1.2.1 0x827A3880 PC1.2 0x006F1EA0 PC1.1 0x0074D250 PC1.0 0x0074D230 XB1.0 ?.
    hkPhantom* addPhantom(hkPhantom*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089CD00 XB1.2.1 0x827A7D00 PC1.2 0x006F5150 PC1.1 0x00750500 PC1.0 0x007504E0 XB1.0 ?.
    void addPhantomBatch(hkPhantom* const*, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899B30 XB1.2.1 0x827A39A8 PC1.2 0x006F1F80 PC1.1 0x0074D330 PC1.0 0x0074D310 XB1.0 ?.
    void removePhantom(hkPhantom*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D080 XB1.2.1 0x827A8138 PC1.2 0x006F54D0 PC1.1 0x00750880 PC1.0 0x00750860 XB1.0 ?.
    void removePhantomBatch(hkPhantom* const*, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008998A0 XB1.2.1 0x827A35E8 PC1.2 0x006F1CF0 PC1.1 0x0074D0A0 PC1.0 0x0074D080 XB1.0 ?.
    void activateRegion(const hkAabb&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkRigidBody* getFixedRigidBody() const { return m_fixedRigidBody; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089B630 XB1.2.1 0x827A5EC0 PC1.2 0x006F3A80 PC1.1 0x0074EE30 PC1.0 0x0074EE10 XB1.0 ?.
    void updateCollisionFilterOnEntity(hkEntity*, hkUpdateCollisionFilterOnEntityMode, hkUpdateCollectionFilterMode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089B390 XB1.2.1 0x827A5B30 PC1.2 0x006F37E0 PC1.1 0x0074EB90 PC1.0 0x0074EB70 XB1.0 ?.
    void updateCollisionFilterOnPhantom(hkPhantom*, hkUpdateCollectionFilterMode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089BF50 XB1.2.1 0x827A6AF8 PC1.2 0x006F43A0 PC1.1 0x0074F750 PC1.0 0x0074F730 XB1.0 ?.
    void updateCollisionFilterOnWorld(hkUpdateCollisionFilterOnWorldMode, hkUpdateCollectionFilterMode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkPhantom*>& getPhantoms() const { return m_phantoms; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setGravity(const hkVector4& v) { m_gravity = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getGravity() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008992B0 XB1.2.1 0x827A2D38 PC1.2 0x006F1710 PC1.1 0x0074CAA0 PC1.0 0x0074CAB0 XB1.0 ?.
    int getMemUsageForIntegration();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899DE0 XB1.2.1 0x827A3E08 PC1.2 0x006F2230 PC1.1 0x0074D5E0 PC1.0 0x0074D5C0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkWorldMemoryWatchDog* getMemoryWatchDog() const { return m_memoryWatchDog; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setMemoryWatchDog(hkWorldMemoryWatchDog* v) { m_memoryWatchDog = v; }
    // Multithreading access checks compile out of release builds.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void markForRead() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void markForWrite() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void unmarkForRead() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void unmarkForWrite() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899C20 XB1.2.1 0x827A3AF8 PC1.2 0x006F2070 PC1.1 0x0074D420 PC1.0 0x0074D400 XB1.0 ?.
    void addActionListener(hkActionListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00898940 XB1.2.1 ? PC1.2 0x006F0DA0 PC1.1 0x0074C0D0 PC1.0 0x0074C140 XB1.0 ?.
    void removeActionListener(hkActionListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899C60 XB1.2.1 0x827A3B68 PC1.2 0x006F20B0 PC1.1 0x0074D460 PC1.0 0x0074D440 XB1.0 ?.
    void addConstraintListener(hkConstraintListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00898990 XB1.2.1 ? PC1.2 0x006F0DF0 PC1.1 0x0074C120 PC1.0 0x0074C190 XB1.0 ?.
    void removeConstraintListener(hkConstraintListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899CA0 XB1.2.1 0x827A3BD8 PC1.2 0x006F20F0 PC1.1 0x0074D4A0 PC1.0 0x0074D480 XB1.0 ?.
    void addEntityListener(hkEntityListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008989E0 XB1.2.1 0x827A2110 PC1.2 0x006F0E40 PC1.1 0x0074C170 PC1.0 0x0074C1E0 XB1.0 ?.
    void removeEntityListener(hkEntityListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899CE0 XB1.2.1 0x827A3C48 PC1.2 0x006F2130 PC1.1 0x0074D4E0 PC1.0 0x0074D4C0 XB1.0 ?.
    void addPhantomListener(hkPhantomListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00898A30 XB1.2.1 0x827A2158 PC1.2 0x006F0E90 PC1.1 0x0074C1C0 PC1.0 0x0074C230 XB1.0 ?.
    void removePhantomListener(hkPhantomListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899D20 XB1.2.1 0x827A3CB8 PC1.2 0x006F2170 PC1.1 0x0074D520 PC1.0 0x0074D500 XB1.0 ?.
    void addWorldPostSimulationListener(hkWorldPostSimulationListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00898A80 XB1.2.1 0x827A21A0 PC1.2 0x006F0EE0 PC1.1 0x0074C210 PC1.0 0x0074C280 XB1.0 ?.
    void removeWorldPostSimulationListener(hkWorldPostSimulationListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899D60 XB1.2.1 0x827A3D28 PC1.2 0x006F21B0 PC1.1 0x0074D560 PC1.0 0x0074D540 XB1.0 ?.
    void addCollisionListener(hkCollisionListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00898AD0 XB1.2.1 0x827A21E8 PC1.2 0x006F0F30 PC1.1 0x0074C260 PC1.0 0x0074C2D0 XB1.0 ?.
    void removeCollisionListener(hkCollisionListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899DA0 XB1.2.1 0x827A3D98 PC1.2 0x006F21F0 PC1.1 0x0074D5A0 PC1.0 0x0074D580 XB1.0 ?.
    void addWorldDeletionListener(hkWorldDeletionListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00898B20 XB1.2.1 0x827A2230 PC1.2 0x006F0F80 PC1.1 0x0074C2B0 PC1.0 0x0074C320 XB1.0 ?.
    void removeWorldDeletionListener(hkWorldDeletionListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBroadPhase* getBroadPhase() const { return m_broadPhase; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkProcessCollisionInput* getCollisionInput() const { return m_collisionInput; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollisionDispatcher* getCollisionDispatcher() const { return m_collisionDispatcher; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkCollisionFilter* getCollisionFilter() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D340 XB1.2.1 0x827A84A8 PC1.2 0x006F5790 PC1.1 0x00750B40 PC1.0 0x00750B20 XB1.0 ?.
    void setCollisionFilter(hkCollisionFilter*, hkBool, hkUpdateCollisionFilterOnWorldMode, hkUpdateCollectionFilterMode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008987E0 XB1.2.1 0x827A1EA0 PC1.2 0x006F0C40 PC1.1 0x0074BF90 PC1.0 0x0074C030 XB1.0 ?.
    void castRay(const hkWorldRayCastInput&, hkRayHitCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00898ED0 XB1.2.1 0x827A26F0 PC1.2 0x006F1330 PC1.1 0x0074C6C0 PC1.0 0x0074C6D0 XB1.0 ?.
    void castRay(const hkWorldRayCastInput&, hkWorldRayCastOutput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBroadPhaseBorder* getBroadPhaseBorder() const { return m_broadPhaseBorder; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setBroadPhaseBorder(hkBroadPhaseBorder* v) { m_broadPhaseBorder = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkSimulationIsland*>& getActiveSimulationIslands() const { return m_activeSimulationIslands; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkSimulationIsland*>& getInactiveSimulationIslands() const { return m_inactiveSimulationIslands; }
    hkStepResult stepDeltaTime(float);
    hkStepResult stepAsynchronously(float, float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getCurrentTime() const { return m_timeOfNextFrame; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008991C0 XB1.2.1 0x827A2A30 PC1.2 0x006F1620 PC1.1 0x0074C9B0 PC1.0 0x0074C9C0 XB1.0 ?.
    hkPhysicsSystem* getWorldAsOneSystem() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089AD80 XB1.2.1 0x827A52D8 PC1.2 0x006F31D0 PC1.1 0x0074E580 PC1.0 0x0074E560 XB1.0 ?.
    virtual ~hkWorld();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getHighFrequencyDeactivationPeriod() const { return m_highFrequencyDeactivationPeriod; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setHighFrequencyDeactivationPeriod(float v) { m_highFrequencyDeactivationPeriod = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getLowFrequencyDeactivationPeriod() const { return m_lowFrequencyDeactivationPeriod; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setLowFrequencyDeactivationPeriod(float v) { m_lowFrequencyDeactivationPeriod = v; }
    void attachActionToEntity(hkAction*, hkEntity*);
    void detachActionFromEntity(hkAction*, hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void lockCriticalOperations() { m_lockCount++; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int areCriticalOperationsLocked() const { return m_lockCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int areCriticalOperationsLockedForPhantoms() const { return m_lockCountForPhantoms + m_lockCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void blockExecutingPendingOperations(hkBool);
    // hkWorld.inl: drop the lock, run deferred operations once the last lock is gone.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void unlockAndAttemptToExecutePendingOperations()
    {
        m_lockCount--;
        attemptToExecutePendingOperations();
    }
    /* hkWorld.inl: runs the deferred operations once nothing holds the critical-operation lock */
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void attemptToExecutePendingOperations()
    {
        if (m_lockCount == 0 && m_pendingOperationsCount && !m_blockExecutingPendingOperations)
        {
            internal_executePendingOperations();
        }
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00898820 XB1.2.1 0x827A1EF8 PC1.2 0x006F0C80 PC1.1 0x0074BFD0 PC1.0 0x0074C070 XB1.0 ?.
    void queueOperation(const hkWorldOperation::BaseOperation&);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899210 XB1.2.1 0x827A2C48 PC1.2 0x006F1670 PC1.1 0x0074CA00 PC1.0 0x0074CA10 XB1.0 ?.
    void internal_executePendingOperations();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void allowCriticalOperations(hkBool);
    hkSimulation* m_simulation;  // +0x8. Name src: OR PDB
    float m_currentTime;  // +0xC. Name src: OR PDB
    float m_timeOfNextFrame;  // +0x10. Name src: OR PDB
    float m_timeOfLastPsi;  // +0x14. Name src: OR PDB
    float m_timeOfNextPsi;  // +0x18. Name src: OR PDB
    hkVector4 m_gravity;  // +0x20. Name src: OR PDB
    hkSimulationIsland* m_fixedIsland;  // +0x30. Name src: OR PDB
    hkRigidBody* m_fixedRigidBody;  // +0x34. Name src: OR PDB
    hkArray<hkSimulationIsland*> m_activeSimulationIslands;  // +0x38. Name src: OR PDB
    hkArray<hkSimulationIsland*> m_inactiveSimulationIslands;  // +0x44. Name src: OR PDB
    hkArray<hkSimulationIsland*> m_dirtySimulationIslands;  // +0x50. Name src: OR PDB
    hkWorldMaintenanceMgr* m_maintenanceMgr;  // +0x5C. Name src: OR PDB
    hkWorldMemoryWatchDog* m_memoryWatchDog;  // +0x60. Name src: OR PDB
    hkBroadPhase* m_broadPhase;  // +0x64. Name src: OR PDB
    hkTypedBroadPhaseDispatcher* m_broadPhaseDispatcher;  // +0x68. Name src: OR PDB
    hkPhantomBroadPhaseListener* m_phantomBroadPhaseListener;  // +0x6C. Name src: OR PDB
    hkEntityEntityBroadPhaseListener* m_entityEntityBroadPhaseListener;  // +0x70. Name src: OR PDB
    hkProcessCollisionInput* m_collisionInput;  // +0x74. Name src: OR PDB
    hkCollisionFilter* m_collisionFilter;  // +0x78. Name src: OR PDB
    hkCollisionDispatcher* m_collisionDispatcher;  // +0x7C. Name src: OR PDB
    hkWorldOperationQueue* m_pendingOperations;  // +0x80. Name src: OR PDB
    int m_pendingOperationsCount;  // +0x84. Name src: OR PDB
    int m_lockCount;  // +0x88. Name src: OR PDB
    int m_lockCountForPhantoms;  // +0x8C. Name src: OR PDB
    hkBool m_blockExecutingPendingOperations;  // +0x90. Name src: OR PDB
    hkBool m_criticalOperationsAllowed;  // +0x91. Name src: OR PDB
    hkDebugInfoOnPendingOperationQueues* m_pendingOperationQueues;  // +0x94. Name src: OR PDB
    int m_pendingOperationQueueCount;  // +0x98. Name src: OR PDB
    hkMultiThreadLock m_multiThreadLock;  // +0x9C. Name src: OR PDB
    hkCriticalSection* m_modifyConstraintCriticalSection;  // +0xA0. Name src: OR PDB
    hkBool m_wantSimulationIslands;  // +0xA4. Name src: OR PDB
    hkBool m_wantDeactivation;  // +0xA5. Name src: OR PDB
    hkBool m_shouldActivateOnRigidBodyTransformChange;  // +0xA6. Name src: OR PDB
    float m_highFrequencyDeactivationPeriod;  // +0xA8. Name src: OR PDB
    float m_lowFrequencyDeactivationPeriod;  // +0xAC. Name src: OR PDB
    float m_toiCollisionResponseRotateNormal;  // +0xB0. Name src: OR PDB
    hkWorldCinfo::SimulationType m_simulationType;  // +0xB4. Name src: OR PDB
protected:
    hkArray<hkPhantom*> m_phantoms;  // +0xB8. Name src: OR PDB
    hkArray<hkActionListener*> m_actionListeners;  // +0xC4. Name src: OR PDB
    hkArray<hkEntityListener*> m_entityListeners;  // +0xD0. Name src: OR PDB
    hkArray<hkPhantomListener*> m_phantomListeners;  // +0xDC. Name src: OR PDB
    hkArray<hkConstraintListener*> m_constraintListeners;  // +0xE8. Name src: OR PDB
    hkArray<hkWorldDeletionListener*> m_worldDeletionListeners;  // +0xF4. Name src: OR PDB
    hkArray<hkIslandActivationListener*> m_islandActivationListeners;  // +0x100. Name src: OR PDB
    hkArray<hkWorldPostSimulationListener*> m_worldPostSimulationListeners;  // +0x10C. Name src: OR PDB
    hkArray<hkWorldPostIntegrateListener*> m_worldPostIntegrateListeners;  // +0x118. Name src: OR PDB
    hkArray<hkWorldPostCollideListener*> m_worldPostCollideListeners;  // +0x124. Name src: OR PDB
    hkArray<hkIslandPostIntegrateListener*> m_islandPostIntegrateListeners;  // +0x130. Name src: OR PDB
    hkArray<hkIslandPostCollideListener*> m_islandPostCollideListeners;  // +0x13C. Name src: OR PDB
    hkArray<hkCollisionListener*> m_collisionListeners;  // +0x148. Name src: OR PDB
    hkBroadPhaseBorder* m_broadPhaseBorder;  // +0x154. Name src: OR PDB
public:
    hkWorldDynamicsStepInfo m_dynamicsStepInfo;  // +0x160. Name src: OR PDB
    hkVector4 m_broadPhaseExtents[2];  // +0x280. Name src: OR PDB
    int m_broadPhaseNumMarkers;  // +0x2A0. Name src: OR PDB
    int m_broadPhaseQuerySize;  // +0x2A4. Name src: OR PDB
    int m_broadPhaseUpdateSize;  // +0x2A8. Name src: OR PDB
    hkEnum<hkWorldCinfo::ContactPointGeneration,signed char> m_contactPointGeneration;  // +0x2AC. Name src: OR PDB
};
/* hkWorld.inl */
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkWorld::blockExecutingPendingOperations(hkBool block) { m_blockExecutingPendingOperations = block; }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkWorld::allowCriticalOperations(hkBool allow) { m_criticalOperationsAllowed = allow; }


#include <hkdynamics/world/hkWorld.inl>

#endif

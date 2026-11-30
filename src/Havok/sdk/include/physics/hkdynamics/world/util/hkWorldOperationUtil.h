// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/world/util/hkWorldOperationUtil.h).
#ifndef HK_SDK_HKDYNAMICS_WORLD_UTIL_HKWORLDOPERATIONUTIL_H
#define HK_SDK_HKDYNAMICS_WORLD_UTIL_HKWORLDOPERATIONUTIL_H
#include <hkbase/hkBase.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkmath/hkMath.h>

class hkRigidBody;
class hkEntity;
struct hkAgentNnTrack;
class hkConstraintInstance;
class hkWorld;
class hkSimulationIsland;
class hkPhantom;
class hkAction;
class hkContinuousSimulation;

// Type location src: TDU PDB.
class hkWorldOperationUtil
{
public:
    // Type location src: inferred.
    enum FireCallbacks
    {
        DO_NOT_FIRE_CALLBACKS_AND_SUPPRESS_EXECUTION_OF_PENDING_OPERATIONS = 0,
        DO_FIRE_CALLBACKS = 1
    };
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void HK_CALL putIslandOnDirtyList(hkWorld* world, hkSimulationIsland* island);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x008CBC60 XB1.2.1 0x827E0C30 PC1.2 0x00723F20 PC1.1 0x0079C8E0 PC1.0 0x0079CB50 XB1.0 ?.
    static void HK_CALL replaceMotionObject(hkRigidBody* body, hkMotion::MotionType newType, hkBool wasNonDynamic, hkBool newIsNonDynamic);  // Name src: TH1 PDB.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CC570 XB1.2.1 0x827E1A18 PC1.2 0x00724830 PC1.1 0x0079D1F0 PC1.0 0x0079D460 XB1.0 ?.
    static void HK_CALL updateEntityBP(hkWorld* world, hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CD4E0 XB1.2.1 0x827E2CC0 PC1.2 0x007257A0 PC1.1 0x0079E160 PC1.0 0x0079E3D0 XB1.0 ?.
    static void HK_CALL setRigidBodyMotionType(hkRigidBody* body, hkMotion::MotionType newType, hkEntityActivation preferredActivation, hkUpdateCollisionFilterOnEntityMode collisionFilterUpdateMode);
    static void HK_CALL removeAttachedActionsFromDynamicIsland(hkWorld* world, hkEntity* entity, hkArray<hkAction*>& actionsOut);
    static void HK_CALL addActionsToEntitysIsland(hkWorld* world, hkEntity* entity, hkArray<hkAction*>& actions);  // Name src: TH1 PDB.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CCB90 XB1.2.1 0x827E2158 PC1.2 0x00724E50 PC1.1 0x0079D810 PC1.0 0x0079DA80 XB1.0 ?.
    static void HK_CALL removePhantomBP(hkWorld* world, hkPhantom* phantom);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CC800 XB1.2.1 0x827E1D18 PC1.2 0x00724AC0 PC1.1 0x0079D480 PC1.0 0x0079D6F0 XB1.0 ?.
    static void HK_CALL addEntityBP(hkWorld* world, hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CCA80 XB1.2.1 0x827E2010 PC1.2 0x00724D40 PC1.1 0x0079D700 PC1.0 0x0079D970 XB1.0 ?.
    static void HK_CALL removeEntityBP(hkWorld* world, hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CC950 XB1.2.1 0x827E1EA8 PC1.2 0x00724C10 PC1.1 0x0079D5D0 PC1.0 0x0079D840 XB1.0 ?.
    static void HK_CALL addPhantomBP(hkWorld* world, hkPhantom* phantom);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CBC00 XB1.2.1 0x827E0B98 PC1.2 0x00723EC0 PC1.1 0x0079C880 PC1.0 0x0079CAF0 XB1.0 ?.
    static void HK_CALL markIslandActive(hkWorld* world, hkSimulationIsland* island);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CCC90 XB1.2.1 0x827E2290 PC1.2 0x00724F50 PC1.1 0x0079D910 PC1.0 0x0079DB80 XB1.0 ?.
    static void HK_CALL splitSimulationIslands(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CBBB0 XB1.2.1 0x827E0B08 PC1.2 0x00723E70 PC1.1 0x0079C830 PC1.0 0x0079CAA0 XB1.0 ?.
    static void HK_CALL markIslandInactive(hkWorld* world, hkSimulationIsland* island);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CB450 XB1.2.1 0x827E0100 PC1.2 0x00723710 PC1.1 0x0079C0D0 PC1.0 0x0079C340 XB1.0 ?.
    static hkConstraintInstance* HK_CALL addConstraintImmediately(hkWorld* world, hkConstraintInstance* constraint, FireCallbacks fireCallbacks);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x008CB820 XB1.2.1 ? PC1.2 0x00723AE0 PC1.1 0x0079C4A0 PC1.0 0x0079C710 XB1.0 ?.
    static void HK_CALL removeIsland(hkWorld* world, hkSimulationIsland* island);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CB640 XB1.2.1 0x827E0468 PC1.2 0x00723900 PC1.1 0x0079C2C0 PC1.0 0x0079C530 XB1.0 ?.
    static void HK_CALL addEntitySI(hkWorld* world, hkEntity* entity, hkEntityActivation activation);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CBE90 XB1.2.1 0x827E0F08 PC1.2 0x00724150 PC1.1 0x0079CB10 PC1.0 0x0079CD80 XB1.0 ?.
    static void HK_CALL removeEntitySI(hkWorld* world, hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CD320 XB1.2.1 0x827E2A58 PC1.2 0x007255E0 PC1.1 0x0079DFA0 PC1.0 0x0079E210 XB1.0 ?.
    static void HK_CALL mergeIslands(hkWorld* world, hkEntity* entityA, hkEntity* entityB);
    // Name src: TDU PDB; body: 5.1 hkpWorldOperationUtil.inl. Forced inline: exe inlines it in hkWorldOperationQueue::executeAllPending (0x8D8BF0).
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline void HK_CALL mergeIslandsIfNeeded(hkEntity* entityA, hkEntity* entityB);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CC050 XB1.2.1 0x827E11C8 PC1.2 0x00724310 PC1.1 0x0079CCD0 PC1.0 0x0079CF40 XB1.0 ?.
    static hkSimulationIsland* HK_CALL internalMergeTwoIslands(hkWorld* world, hkSimulationIsland* islandA, hkSimulationIsland* islandB);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x008CB580 XB1.2.1 0x827E02F8 PC1.2 0x00723840 PC1.1 0x0079C200 PC1.0 0x0079C470 XB1.0 ?.
    static void HK_CALL removeAttachedAgentsConnectingTheEntityAndAFixedPartnerEntityPlus(hkAgentNnTrack& trackToScan, hkEntity* entity, hkAgentNnTrack& agentsRemoved, int newMotionType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CB4E0 XB1.2.1 0x827E0220 PC1.2 0x007237A0 PC1.1 0x0079C160 PC1.0 0x0079C3D0 XB1.0 ?.
    static void HK_CALL removeConstraintImmediately(hkWorld* world, hkConstraintInstance* constraint, FireCallbacks fireCallbacks);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x008CB740 XB1.2.1 0x827E0598 PC1.2 0x00723A00 PC1.1 0x0079C3C0 PC1.0 0x0079C630 XB1.0 ?.
    static void HK_CALL removeAttachedActionsFromFixedIsland(hkWorld* world, hkEntity* entity, hkArray<hkAction*>& actionsOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CB8A0 XB1.2.1 0x827E0760 PC1.2 0x00723B60 PC1.1 0x0079C520 PC1.0 0x0079C790 XB1.0 ?.
    static void HK_CALL removeAttachedConstraints(hkEntity* entity, hkArray<hkConstraintInstance*>& constraintsOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CBA20 XB1.2.1 0x827E0890 PC1.2 0x00723CE0 PC1.1 0x0079C6A0 PC1.0 0x0079C910 XB1.0 ?.
    static void HK_CALL internalActivateIsland(hkWorld* world, hkSimulationIsland* island);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x008CBAF0 XB1.2.1 0x827E09C8 PC1.2 0x00723DB0 PC1.1 0x0079C770 PC1.0 0x0079C9E0 XB1.0 ?.
    static void HK_CALL internalDeactivateIsland(hkWorld* world, hkSimulationIsland* island);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CB610 XB1.2.1 0x827E03C8 PC1.2 0x007238D0 PC1.1 0x0079C290 PC1.0 0x0079C500 XB1.0 ?.
    static void HK_CALL removeIslandFromDirtyList(hkWorld* world, hkSimulationIsland* island);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CC4E0 XB1.2.1 0x827E1990 PC1.2 0x007247A0 PC1.1 0x0079D160 PC1.0 0x0079D3D0 XB1.0 ?.
    static void HK_CALL removeToiEventsOfEntity(hkContinuousSimulation* simulation, hkEntity* entity);
    static void HK_CALL cleanupDirtyIslands(hkWorld* world);
};

#endif

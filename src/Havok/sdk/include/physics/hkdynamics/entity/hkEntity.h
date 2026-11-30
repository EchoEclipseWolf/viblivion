// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/entity/hkEntity.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKENTITY_H
#define HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKENTITY_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/common/hkMaterial.h>
#include <hkdynamics/world/hkWorldObject.h>
class hkAction;
class hkCollisionListener;
class hkConstraintInstance;
struct hkConstraintInternal;
class hkEntityActivationListener;
class hkEntityDeactivator;
class hkEntityListener;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkLinkedCollidable;
class hkMotion;
class hkShape;
class hkSimulationIsland;
class hkStatisticsCollector;

// Type location src: OR PDB.
// CLASS hkEntity. Name src: TDU PDB
class hkEntity : public hkWorldObject
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkTelekinesisListener;
	friend class MtEntityEntityBroadPhaseListener;
	friend class bhkBlendCollisionObject;
	friend class bhkNiCollisionObject;
	friend class bhkRigidBody;
	friend class bhkRigidBodyT;
	friend class hkBackstepSimulation;
	friend class hkCharacterProxy;
	friend class hkConstraintSolverSetup;
	friend class hkContinuousSimulation;
	friend class hkConvexRadiusViewer;
	friend class hkDefaultWorldMaintenanceMgr;
	friend class hkDiscreteSimulation;
	friend class hkEntityCallbackUtil;
	friend class hkMultiThreadedSimulation;
	friend class hkRigidBody;
	friend class hkShapeDisplayViewer;
	friend class hkSimulationIsland;
	friend class hkSpatialRigidBodyDeactivator;
	friend class hkSweptTransformDisplayViewer;
	friend class hkWorld;
	friend class hkWorldCallbackUtil;
	friend class hkWorldConstraintUtil;
	friend class hkWorldOperationQueue;
	friend class hkWorldOperationUtil;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_ENTITY)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A6550 XB1.2.1 ? PC1.2 0x006FE8E0 PC1.1 0x0073FCA0 PC1.0 0x0073FE30 XB1.0 ?.
    void addEntityListener(hkEntityListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A6300 XB1.2.1 ? PC1.2 0x006FE690 PC1.1 0x0073FA50 PC1.0 0x0073FBE0 XB1.0 ?.
    void removeEntityListener(hkEntityListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A65C0 XB1.2.1 ? PC1.2 0x006FE950 PC1.1 0x0073FD10 PC1.0 0x0073FEA0 XB1.0 ?.
    void addEntityActivationListener(hkEntityActivationListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A6350 XB1.2.1 ? PC1.2 0x006FE6E0 PC1.1 0x0073FAA0 PC1.0 0x0073FC30 XB1.0 ?.
    void removeEntityActivationListener(hkEntityActivationListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A6630 XB1.2.1 ? PC1.2 0x006FE9C0 PC1.1 0x0073FD80 PC1.0 0x0073FF10 XB1.0 ?.
    void addCollisionListener(hkCollisionListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A63A0 XB1.2.1 ? PC1.2 0x006FE730 PC1.1 0x0073FAF0 PC1.0 0x0073FC80 XB1.0 ?.
    void removeCollisionListener(hkCollisionListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkEntityListener*>& getEntityListeners() const { return m_entityListeners; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkCollisionListener*>& getCollisionListeners() const { return m_collisionListeners; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE unsigned short getProcessContactCallbackDelay() const { return m_processContactCallbackDelay; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setProcessContactCallbackDelay(unsigned short v) { m_processContactCallbackDelay = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkMaterial& getMaterial() const { return m_material; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkMaterial& getMaterial() { return m_material; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBool isFixed() const;
    // Name src: TDU PDB; body from 5.1 hkpEntity.inl.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool isFixedOrKeyframed() const { return m_isFixedOrKeyframed; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A6410 XB1.2.1 0x82224E28 PC1.2 0x006FE7A0 PC1.1 0x0073FB60 PC1.0 0x0073FCF0 XB1.0 ?.
    void activate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A6440 XB1.2.1 ? PC1.2 0x006FE7D0 PC1.1 0x0073FB90 PC1.0 0x0073FD20 XB1.0 ?.
    void deactivate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A63F0 XB1.2.1 0x827B0368 PC1.2 0x006FE780 PC1.1 0x0073FB40 PC1.0 0x0073FCD0 XB1.0 ?.
    hkBool isActive() const;
    const hkEntityDeactivator* getDeactivator() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkEntityDeactivator* getDeactivator() { return m_deactivator; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getNumConstraints() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkConstraintInstance* getConstraint(int i) const;
    hkConstraintInstance* getConstraint(int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A6460 XB1.2.1 0x827B04F0 PC1.2 0x006FE7F0 PC1.1 0x0073FBB0 PC1.0 0x0073FD40 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A6740 XB1.2.1 0x827B09B0 PC1.2 0x006FEAD0 PC1.1 0x0073FE90 PC1.0 0x00740020 XB1.0 ?.
    hkEntity(hkFinishLoadedObjectFlag);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A6850 XB1.2.1 0x827B0A90 PC1.2 0x006FEBE0 PC1.1 0x0073FFA0 PC1.0 0x00740130 XB1.0 ?.
    hkEntity(const hkShape*);
public:
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A6900 XB1.2.1 0x827B0B58 PC1.2 0x006FEC90 PC1.1 0x00740050 PC1.0 0x007401E0 XB1.0 ?.
    virtual ~hkEntity();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A62C0 XB1.2.1 0x827B02D0 PC1.2 0x006FE650 PC1.1 0x0073FA10 PC1.0 0x0073FBA0 XB1.0 ?.
    void setDeactivator(hkEntityDeactivator* deactivator);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkLinkedCollidable* getLinkedCollidable();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkMotion* getMotion() { return m_motion; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSimulationIsland* getSimulationIsland() const { return m_simulationIsland; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A6AB0 XB1.2.1 0x827B0D88 PC1.2 0x006FEE40 PC1.1 0x00740200 PC1.0 0x00740390 XB1.0 ?.
    virtual void deallocateInternalArrays();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkMotionState* getMotionState();
protected:
    hkMotion* m_motion;  // +0x50. Name src: OR PDB
    hkSimulationIsland* m_simulationIsland;  // +0x54. Name src: OR PDB
    hkMaterial m_material;  // +0x58. Name src: OR PDB
    hkEntityDeactivator* m_deactivator;  // +0x64. Name src: OR PDB
public:
    hkArray<hkConstraintInternal> m_constraintsMaster;  // +0x68. Name src: OR PDB
    hkArray<hkConstraintInstance*> m_constraintsSlave;  // +0x74. Name src: OR PDB
    hkArray<unsigned char> m_constraintRuntime;  // +0x80. Name src: OR PDB
    unsigned short m_storageIndex;  // +0x8C. Name src: OR PDB
protected:
    unsigned short m_processContactCallbackDelay;  // +0x8E. Name src: OR PDB
public:
    signed char m_autoRemoveLevel;  // +0x90. Name src: OR PDB
protected:
    hkBool m_fixed;  // +0x91. Name src: OR PDB
    hkBool m_isFixedOrKeyframed;  // +0x92. Name src: OR PDB
    hkBool m_internalCollideFlag;  // +0x93. Name src: OR PDB
    hkArray<hkCollisionListener*> m_collisionListeners;  // +0x94. Name src: OR PDB
    hkArray<hkEntityActivationListener*> m_activationListeners;  // +0xA0. Name src: OR PDB
    hkArray<hkEntityListener*> m_entityListeners;  // +0xAC. Name src: OR PDB
    hkArray<hkAction*> m_actions;  // +0xB8. Name src: OR PDB
};


#include <hkdynamics/entity/hkEntityListener.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004CA2A0 XB1.2.1 0x822107E8 PC1.2 0x004CA2B0 PC1.1 0x0052B350 PC1.0 0x004C05C0 XB1.0 ?.
inline void hkEntityListener::entityShapeSetCallback(hkEntity* entity)
{
    if (entity->getWorld())
    {
        entityRemovedCallback(entity);
        entityAddedCallback(entity);
    }
}

#include <hkdynamics/entity/hkEntity.inl>

#endif

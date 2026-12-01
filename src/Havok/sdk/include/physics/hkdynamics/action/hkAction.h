// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/action/hkAction.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_ACTION_HKACTION_H
#define HK_SDK_PHYSICS_HKDYNAMICS_ACTION_HKACTION_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkEntity;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkPhantom;
class hkSimulationIsland;
class hkStepInfo;
class hkWorld;

// Type location src: OR PDB.
// CLASS hkAction. Name src: TDU PDB
class hkAction : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkAction;
	friend class hkBinaryAction;
	friend class hkDiscreteSimulation;
	friend class hkSimulationIsland;
	friend class hkUnaryAction;
	friend class hkWorld;
	friend class hkWorldOperationUtil;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_ACTION)
    hkAction(const hkAction&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAction(hkFinishLoadedObjectFlag flag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAction(hkUint32 userData = 0);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkAction() {}
    virtual void applyAction(const hkStepInfo&) = 0;
    virtual void getEntities(hkArray<hkEntity*>&) = 0;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x009266A0 XB1.2.1 ? PC1.2 0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void getPhantoms(hkArray<hkPhantom*>& phantomsOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkWorld* getWorld();
    virtual void entityRemovedCallback(hkEntity*) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkUserDataUint getUserData() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setUserData(hkUserDataUint v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const char* getName() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setName(const char* v);
    virtual hkAction* clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSimulationIsland* getSimulationIsland();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setSimulationIsland(hkSimulationIsland*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setWorld(hkWorld* v);
public:
private:
    hkWorld* m_world;  // +0x8. Name src: OR PDB
    hkSimulationIsland* m_island;  // +0xC. Name src: OR PDB
protected:
    hkUserDataUint m_userData;  // +0x10. Name src: OR PDB
    const char* m_name;  // +0x14. Name src: OR PDB
};


#include <hkdynamics/action/hkAction.inl>

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/world/hkWorldObject.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKWORLDOBJECT_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_HKWORLDOBJECT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>
class hkCollidable;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkMultiThreadLock;
class hkProperty;
struct hkPropertyValue;
class hkShape;
class hkStatisticsCollector;
class hkWorld;
class hkPhantom;
class hkRigidBody;
// This namespace refers to the operation postponing framework in hkWorldOperationQueue.h
namespace hkWorldOperation
{
    // Type location src: inferred.
    enum Result
    {
        POSTPONED = 0, DONE = 1
    };
}

// Type location src: OR PDB.
// CLASS hkWorldObject. Name src: TDU PDB
class hkWorldObject : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkWorldObject;
	friend class hkContinuousSimulation;
	friend class hkDiscreteSimulation;
	friend class hkSimulationIsland;
public:
    // Type location src: inferred.
    enum BroadPhaseType 
    {
        BROAD_PHASE_INVALID = 0, BROAD_PHASE_ENTITY = 1, BROAD_PHASE_PHANTOM = 2, BROAD_PHASE_MAX_ID = 3
    };
    void addProperty(unsigned int, hkPropertyValue);
    hkPropertyValue removeProperty(unsigned int);
    inline hkPropertyValue getProperty(unsigned int) const;
    inline hkBool hasProperty(unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkCollidable* getCollidable() const { return &m_collidable; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollidable* getCollidable() { return &m_collidable; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkLinkedCollidable* getLinkedCollidable() { return const_cast<hkLinkedCollidable*>(&m_collidable); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBool isAddedToWorld() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkWorld* getWorld() const { return m_world; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void* getUserData() const { return m_userData; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setUserData(void* v) { m_userData = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const char* getName() const { return m_name; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setName(const char* v) { m_name = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC870 XB1.2.1 0x827CD4F8 PC1.2 0x00714C20 PC1.1 0x0078DEB0 PC1.0 0x0078E100 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC710 XB1.2.1 ? PC1.2 0x00709AA0 PC1.1 0x004039F0 PC1.0 0x00758EC0 XB1.0 ?.
    virtual hkWorldOperation::Result setShape(hkShape* shape);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void markForWrite();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void unmarkForWrite();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC720 XB1.2.1 ? PC1.2 0x00714AD0 PC1.1 0x0078DD60 PC1.0 0x0078DFB0 XB1.0 ?.
    void addReference();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC730 XB1.2.1 0x827CD380 PC1.2 0x00714AE0 PC1.1 0x0078DD70 PC1.0 0x0078DFC0 XB1.0 ?.
    void removeReference();
protected:
    friend class hkWorld;  /* 5.1 hkpWorldObject.h */
    friend class hkWorldOperationUtil;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setWorld(hkWorld* v) { m_world = v; }
    virtual hkMotionState* getMotionState() = 0;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkWorldObject(hkFinishLoadedObjectFlag);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC8F0 XB1.2.1 0x827CD5C8 PC1.2 0x00714CA0 PC1.1 0x0078DF30 PC1.0 0x0078E180 XB1.0 ?.
    hkWorldObject(const hkShape*, hkWorldObject::BroadPhaseType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A66A0 XB1.2.1 0x827B08A8 PC1.2 0x006FEA30 PC1.1 0x0073FDF0 PC1.0 0x0073FF80 XB1.0 ?.
    virtual ~hkWorldObject();
public:
    const hkMultiThreadLock& getMultiThreadLock() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DF540 XB1.2.1 0x827F7750 PC1.2 0x007377B0 PC1.1 0x007C7940 PC1.0 0x007C78A0 XB1.0 ?.
    hkMultiThreadLock& getMultiThreadLock();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9E50 XB1.2.1 0x827B67F0 PC1.2 0x00702260 PC1.1 0x00751700 PC1.0 0x00751710 XB1.0 ?.
    void copyProperties(hkWorldObject* otherObj);
protected:
    hkWorld* m_world;  // +0x8. Name src: OR PDB
    void* m_userData;  // +0xC. Name src: OR PDB
    const char* m_name;  // +0x10. Name src: OR PDB
    hkLinkedCollidable m_collidable;  // +0x14. Name src: OR PDB
    hkArray<hkProperty> m_properties;  // +0x44. Name src: OR PDB
};


#include <hkdynamics/common/hkProperty.h>

/* owner of a collidable, which is always a hkWorldObject */
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkWorldObject* HK_CALL hkGetWorldObject(const hkCollidable* collidable)
{
    return reinterpret_cast<hkWorldObject*>(const_cast<void*>(collidable->getOwner()));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkWorldObject::hkWorldObject(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_collidable(flag), m_properties(flag)
{
}

#include <hkdynamics/world/hkWorldObject.inl>

#endif

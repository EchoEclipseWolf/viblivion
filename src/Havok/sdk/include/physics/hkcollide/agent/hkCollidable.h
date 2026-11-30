// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkCollidable.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCOLLIDABLE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCOLLIDABLE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkcollide/agent/hkCollidableQualityType.h>
#include <hkcollide/shape/hkShape.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkShape;

// Type location src: TDU PDB.
// CLASS hkCollidable. Name src: TDU PDB
class hkCollidable : public hkCdBody
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class Actor;
	friend class hkListAgent;
	friend class hkRigidBody;
	friend class hkShapeCollectionAgent;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCollidable(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollidable(const hkShape* s, const hkMotionState* m, int type)
        : hkCdBody(s, m), m_ownerOffset(0), m_broadPhaseHandle(type)
    {
        m_broadPhaseHandle.setOwner(this);
    }
    hkCollidable(const hkShape*, const hkTransform*, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE ~hkCollidable() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkShape* getShape() const { return m_shape; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setOwner(void* o) { m_ownerOffset = static_cast<int>(reinterpret_cast<char*>(o) - reinterpret_cast<char*>(this)); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void* getOwner() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollidableQualityType getQualityType() const { return hkCollidableQualityType(m_broadPhaseHandle.m_objectQualityType); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkTypedBroadPhaseHandle* getBroadPhaseHandle() { return const_cast<hkTypedBroadPhaseHandle*>(&m_broadPhaseHandle); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setQualityType(hkCollidableQualityType type);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getAllowedPenetrationDepth() const { return m_allowedPenetrationDepth; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setAllowedPenetrationDepth(float v) { m_allowedPenetrationDepth = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE unsigned int getCollisionFilterInfo() const { return m_broadPhaseHandle.m_collisionFilterInfo; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setCollisionFilterInfo(unsigned int info) { m_broadPhaseHandle.m_collisionFilterInfo = info; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getType() const;
private:
protected:
    int m_ownerOffset;  // +0x10. Name src: OR PDB
    hkTypedBroadPhaseHandle m_broadPhaseHandle;  // +0x14. Name src: OR PDB
public:
    float m_allowedPenetrationDepth;  // +0x20. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkCollidable::hkCollidable(hkFinishLoadedObjectFlag flag) : hkCdBody(flag), m_broadPhaseHandle(flag)
{
}

#include <hkcollide/agent/hkCollidable.inl>

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkCdBody.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCDBODY_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCDBODY_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCollidable;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkShape;

// Type location src: TDU PDB.
// CLASS hkCdBody. Name src: TDU PDB
class hkCdBody
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkRigidBodyT;
	friend class bhkWorldObject;
	friend class hkShapePhantom;
	friend class hkBvAgent;
	friend class hkBvTreeAgent;
	friend class hkListAgent;
	friend class hkMoppAabbCastVirtualMachine;
	friend class hkMultiSphereAgent;
	friend class hkPredGskfAgent;
	friend class hkShapeCollection;
	friend class hkShapeCollectionAgent;
	friend class hkTransformAgent;
	friend class hkTransformShape;
	friend class hkWorldOperationUtil;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT, hkCdBody)
    HK_FORCE_INLINE const hkTransform& getTransform() const { return *static_cast<const hkTransform*>(m_motion); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkShape* getShape() const { return m_shape; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkCollidable* getRootCollidable() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE unsigned int getShapeKey() const { return m_shapeKey; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkCdBody* getParent() const { return m_parent; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCdBody(hkFinishLoadedObjectFlag);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCdBody(const hkShape* s, const hkTransform* t)
    {
        m_shape = s;
        m_motion = const_cast<hkTransform*>(t);
        m_parent = 0;
        m_shapeKey = 0xffffffff;
    }
public:
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCdBody(const hkShape* s, const hkMotionState* m)
    {
        m_shape = s;
        m_motion = const_cast<hkMotionState*>(m);
        m_parent = 0;
        m_shapeKey = 0xffffffff;
    }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCdBody() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCdBody(const hkCdBody* parent, const hkTransform* t)
    {
        m_parent = parent;
        m_motion = const_cast<hkTransform*>(t);
    }
    // Name src: OR PDB. Body: TDU 0x82521300.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCdBody(const hkCdBody* parent, const hkMotionState* ms)
    {
        m_parent = parent;
        m_motion = const_cast<hkMotionState*>(ms);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCdBody(const hkCdBody* parent) { m_parent = parent; m_motion = parent->m_motion; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setShape(const hkShape* shape, unsigned int key) { m_shape = shape; m_shapeKey = key; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setShape(const hkShape* v) { m_shapeKey = m_parent->m_shapeKey; m_shape = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkMotionState* getMotionState() const { return static_cast<const hkMotionState*>(m_motion); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setMotionState(const hkMotionState* ms) { m_motion = const_cast<hkMotionState*>(ms); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setTransform(const hkTransform* t) { m_motion = const_cast<hkTransform*>(t); }
protected:
    const hkShape* m_shape;  // +0x0. Name src: OR PDB
    unsigned int m_shapeKey;  // +0x4. Name src: OR PDB
    const void* m_motion;  // +0x8. Name src: OR PDB
    const hkCdBody* m_parent;  // +0xC. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkCdBody::hkCdBody(hkFinishLoadedObjectFlag)
{
}

#include <hkcollide/agent/hkCdBody.inl>

#endif

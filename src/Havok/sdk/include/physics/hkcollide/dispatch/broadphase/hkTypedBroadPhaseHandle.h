// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_BROADPHASE_HKTYPEDBROADPHASEHANDLE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_DISPATCH_BROADPHASE_HKTYPEDBROADPHASEHANDLE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/broadphase/hkBroadPhaseHandle.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

// Type location src: TDU PDB.
// CLASS hkTypedBroadPhaseHandle. Name src: TDU PDB
class hkTypedBroadPhaseHandle : public hkBroadPhaseHandle
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class Actor;
	friend class hkCollidable;
	friend class hkSimpleWorldRayCaster;
	friend class hkWorldRayCaster;
public:
    enum 
    {
        OFFSET_INVALID = 127
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkTypedBroadPhaseHandle(hkFinishLoadedObjectFlag);
    hkTypedBroadPhaseHandle(void*, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkTypedBroadPhaseHandle(int type)
    {
        m_type = static_cast<signed char>(type);
        m_collisionFilterInfo = 0;
        m_ownerOffset = OFFSET_INVALID;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setOwner(void* o) { m_ownerOffset = static_cast<signed char>(reinterpret_cast<char*>(o) - reinterpret_cast<char*>(this)); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void* getOwner() const { return const_cast<char*>(reinterpret_cast<const char*>(this)) + m_ownerOffset; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE unsigned int getCollisionFilterInfo() const { return m_collisionFilterInfo; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setCollisionFilterInfo(unsigned int v) { m_collisionFilterInfo = v; }
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setType(int type) { m_type = static_cast<signed char>(type); }
    signed char m_type;  // +0x4. Name src: OR PDB
    signed char m_ownerOffset;  // +0x5. Name src: OR PDB
public:
    unsigned short m_objectQualityType;  // +0x6. Name src: OR PDB
    unsigned int m_collisionFilterInfo;  // +0x8. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkTypedBroadPhaseHandle::hkTypedBroadPhaseHandle(hkFinishLoadedObjectFlag) : hkBroadPhaseHandle()
{
}

#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.inl>

#endif

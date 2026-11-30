// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkinternal/collide/broadphase/hkBroadPhaseHandle.h).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_BROADPHASE_HKBROADPHASEHANDLE_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_BROADPHASE_HKBROADPHASEHANDLE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

// Type location src: TDU PDB.
// CLASS hkBroadPhaseHandle. Name src: TDU PDB
class hkBroadPhaseHandle
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO, hkBroadPhaseHandle)
    hkBroadPhaseHandle(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBroadPhaseHandle() { m_id = 0; }
    unsigned int m_id;  // +0x0. Name src: OR PDB
};


#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/filter/hkCollisionFilter.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_FILTER_HKCOLLISIONFILTER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_FILTER_HKCOLLISIONFILTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/filter/hkCollidableCollidableFilter.h>
#include <hkcollide/filter/hkRayCollidableFilter.h>
#include <hkcollide/shape/hkRayShapeCollectionFilter.h>
#include <hkcollide/agent/hkShapeCollectionFilter.h>
class hkCdBody;
class hkCollidable;
struct hkCollisionInput;
struct hkInternalClassMember;
class hkShapeCollection;
struct hkShapeRayCastInput;
struct hkWorldRayCastInput;

// Type location src: OR PDB.
// CLASS hkCollisionFilter. Name src: TDU PDB
class __declspec(novtable) hkCollisionFilter : public hkReferencedObject, public hkCollidableCollidableFilter, public hkShapeCollectionFilter, public hkRayShapeCollectionFilter, public hkRayCollidableFilter
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    virtual hkBool isCollisionEnabled(const hkCollidable&, const hkCollidable&) const = 0;
    virtual hkBool isCollisionEnabled(const hkCollisionInput&, const hkCdBody&, const hkCdBody&, const hkShapeCollection&, unsigned int) const = 0;
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput&, const hkShapeCollection&, unsigned int) const = 0;
    virtual hkBool isCollisionEnabled(const hkWorldRayCastInput&, const hkCollidable&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollisionFilter() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollisionFilter(hkFinishLoadedObjectFlag f) : hkReferencedObject(f) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008895C0 XB1.2.1 ? PC1.2 0x006E1A10 PC1.1 0x006F4340 PC1.0 0x006F54C0 XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkCollisionFilter() {}
};


#endif

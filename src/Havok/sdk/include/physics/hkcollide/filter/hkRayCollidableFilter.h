// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/filter/hkRayCollidableFilter.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_FILTER_HKRAYCOLLIDABLEFILTER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_FILTER_HKRAYCOLLIDABLEFILTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCollidable;
struct hkInternalClassMember;
struct hkWorldRayCastInput;

// Type location src: TDU PDB.
// CLASS hkRayCollidableFilter. Name src: TDU PDB
class hkRayCollidableFilter
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    virtual hkBool isCollisionEnabled(const hkWorldRayCastInput&, const hkCollidable&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkRayCollidableFilter() {}
};


#endif

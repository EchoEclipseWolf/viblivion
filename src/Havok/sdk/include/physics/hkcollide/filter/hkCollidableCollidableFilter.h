// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/filter/hkCollidableCollidableFilter.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_FILTER_HKCOLLIDABLECOLLIDABLEFILTER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_FILTER_HKCOLLIDABLECOLLIDABLEFILTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCollidable;
struct hkInternalClassMember;

// Type location src: TDU PDB.
// CLASS hkCollidableCollidableFilter. Name src: TDU PDB
class hkCollidableCollidableFilter
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    virtual hkBool isCollisionEnabled(const hkCollidable&, const hkCollidable&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollidableCollidableFilter() {}
};


#endif

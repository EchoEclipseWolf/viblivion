// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/hkRayShapeCollectionFilter.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HKRAYSHAPECOLLECTIONFILTER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HKRAYSHAPECOLLECTIONFILTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkInternalClassMember;
class hkShapeCollection;
struct hkShapeRayCastInput;

// Type location src: TDU PDB.
// CLASS hkRayShapeCollectionFilter. Name src: TDU PDB
class hkRayShapeCollectionFilter
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput&, const hkShapeCollection&, unsigned int) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00889550 XB1.2.1 ? PC1.2 0x006E1980 PC1.1 0x006F42C0 PC1.0 0x006F44E0 XB1.0 ?.
    virtual ~hkRayShapeCollectionFilter() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkRayShapeCollectionFilter() {}
};


#endif

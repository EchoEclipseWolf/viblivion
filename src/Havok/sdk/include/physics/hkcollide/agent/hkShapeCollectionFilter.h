// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkShapeCollectionFilter.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKSHAPECOLLECTIONFILTER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKSHAPECOLLECTIONFILTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCdBody;
struct hkCollisionInput;
struct hkInternalClassMember;
class hkShapeCollection;

// Type location src: TDU PDB.
// CLASS hkShapeCollectionFilter. Name src: TDU PDB
class hkShapeCollectionFilter
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    virtual hkBool isCollisionEnabled(const hkCollisionInput&, const hkCdBody&, const hkCdBody&, const hkShapeCollection&, unsigned int) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00889530 XB1.2.1 ? PC1.2 0x006E1960 PC1.1 0x006F42A0 PC1.0 0x006F44C0 XB1.0 ?.
    virtual ~hkShapeCollectionFilter() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkShapeCollectionFilter() {}
};


#endif

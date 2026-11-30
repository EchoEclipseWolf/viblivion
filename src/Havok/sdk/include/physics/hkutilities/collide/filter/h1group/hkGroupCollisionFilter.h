// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkGroupCollisionFilter.obj).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_FILTER_GROUP_HKGROUPCOLLISIONFILTER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_FILTER_GROUP_HKGROUPCOLLISIONFILTER_H
#include <hkcollide/filter/hkCollisionFilter.h>

// Type location src: TDU PDB.
class hkGroupCollisionFilter : public hkCollisionFilter
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkGroupCollisionFilter(hkFinishLoadedObjectFlag);  // Reflection finish ctor.
    // FUNCTION PC1.2.1 0x009279D0 XB1.2.1 ? PC1.2 0x0077FD10 PC1.1 F0x006F52C0 PC1.0 0x006F54A0 XB1.0 ?.
    hkGroupCollisionFilter();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkGroupCollisionFilter() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00927680 XB1.2.1 ? PC1.2 0x0077F9C0 PC1.1 0x00814230 PC1.0 0x00814190 XB1.0 ?.
    hkBool isCollisionEnabled(unsigned int, unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009278F0 XB1.2.1 ? PC1.2 0x0077FC30 PC1.1 0x008144A0 PC1.0 0x00814400 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollidable&, const hkCollidable&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00927920 XB1.2.1 ? PC1.2 0x0077FC60 PC1.1 0x008144D0 PC1.0 0x00814430 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollisionInput&, const hkCdBody&, const hkCdBody&, const hkShapeCollection&, unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00927970 XB1.2.1 ? PC1.2 0x0077FCB0 PC1.1 0x00814520 PC1.0 0x00814480 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput&, const hkShapeCollection&, unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009279A0 XB1.2.1 ? PC1.2 0x0077FCE0 PC1.1 0x00814550 PC1.0 0x008144B0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkWorldRayCastInput&, const hkCollidable&) const;
    hkBool m_noGroupCollisionEnabled;  // +0x18. Name src: inferred
    unsigned int m_collisionGroups[32];  // +0x1C. Name src: inferred
};

// FUNCTION PC1.2.1 0x009279F0 XB1.2.1 ? PC1.2 0x0077FD30 PC1.1 F0x006F52E0 PC1.0 0x008144E0 XB1.0 ?.

#endif

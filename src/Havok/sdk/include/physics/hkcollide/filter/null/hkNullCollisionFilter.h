// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkNullCollisionFilter.obj).
// Accepts every pair.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_FILTER_NULL_HKNULLCOLLISIONFILTER_H
#define HK_SDK_PHYSICS_HKCOLLIDE_FILTER_NULL_HKNULLCOLLISIONFILTER_H
#include <hkcollide/filter/hkCollisionFilter.h>

// Type location src: TDU PDB.
class hkNullCollisionFilter : public hkCollisionFilter
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkNullCollisionFilter(hkFinishLoadedObjectFlag);  // Reflection finish ctor.
    // FUNCTION PC1.2.1 0x00899330 XB1.2.1 0x827A2E10 PC1.2 0x006F1790 PC1.1 0x0074CB20 PC1.0 0x0074CB30 XB1.0 ?.
    hkNullCollisionFilter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DA1D0 XB1.2.1 ? PC1.2 0x00732410 PC1.1 0x007C34D0 PC1.0 0x007C3450 XB1.0 ?.
    virtual ~hkNullCollisionFilter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899380 XB1.2.1 ? PC1.2 0x006F17E0 PC1.1 0x0074CB70 PC1.0 0x00813E60 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollidable&, const hkCollidable&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00927A70 XB1.2.1 ? PC1.2 0x0077FDB0 PC1.1 0x0074CB80 PC1.0 0x0074CBB0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollisionInput&, const hkCdBody&, const hkCdBody&, const hkShapeCollection&, unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00899390 XB1.2.1 ? PC1.2 0x0077F690 PC1.1 0x0074CB90 PC1.0 0x0074CBC0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput&, const hkShapeCollection&, unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkWorldRayCastInput&, const hkCollidable&) const;
};

#endif

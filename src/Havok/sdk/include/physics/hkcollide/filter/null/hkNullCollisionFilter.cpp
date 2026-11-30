// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkNullCollisionFilter.obj).

#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/filter/null/hkNullCollisionFilter.h>

// FUNCTION PC1.2.1 0x00899330 XB1.2.1 0x827A2E10 PC1.2 0x006F1790 PC1.1 0x0074CB20 PC1.0 0x0074CB30 XB1.0 ?.
hkNullCollisionFilter::hkNullCollisionFilter()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899380 XB1.2.1 ? PC1.2 0x006F17E0 PC1.1 0x0074CB70 PC1.0 0x00813E60 XB1.0 ?.
hkBool hkNullCollisionFilter::isCollisionEnabled(
    const hkCollidable&, const hkCollidable&) const
{
    return true;
}

// FUNCTION PC1.2.1 0x008993A0 XB1.2.1 0x827A2E80 PC1.2 0x00782810 PC1.1 0x0074CBA0 PC1.0 0x0074CB80 XB1.0 ?.

// FUNCTION PC1.2.1 0x008993D0 XB1.2.1 0x827A2EE8 PC1.2 0x006F1820 PC1.1 0x0074CBD0 PC1.0 0x00813E70 XB1.0 ?.

// FUNCTION PC1.2.1 0x008993E0 XB1.2.1 0x827A2EF0 PC1.2 0x006F1830 PC1.1 0x0074CBE0 PC1.0 0x00813E50 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899390 XB1.2.1 ? PC1.2 0x0077F690 PC1.1 0x0074CB90 PC1.0 0x0074CBC0 XB1.0 ?.
hkBool hkNullCollisionFilter::isCollisionEnabled(const hkShapeRayCastInput&, const hkShapeCollection&, unsigned int) const
{
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927A70 XB1.2.1 ? PC1.2 0x0077FDB0 PC1.1 0x0074CB80 PC1.0 0x0074CBB0 XB1.0 ?.
hkBool hkNullCollisionFilter::isCollisionEnabled(const hkCollisionInput&, const hkCdBody&, const hkCdBody&, const hkShapeCollection&, unsigned int) const
{
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkBool hkNullCollisionFilter::isCollisionEnabled(const hkWorldRayCastInput&, const hkCollidable&) const
{
    return true;
}

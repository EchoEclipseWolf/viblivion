// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexListShape.obj).

#include <hkcollide/shape/ConvexList/hkConvexListShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E8710 XB1.2.1 ? PC1.2 0x00768780 PC1.1 F0x00848840 PC1.0 F0x008022D0 XB1.0 ?.
hkShapeType hkConvexListShape::getType() const { return HK_SHAPE_CONVEX_LIST; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E86E0 XB1.2.1 0x82838A50 PC1.2 0x007408D0 PC1.1 0x007B5E70 PC1.0 0x007B5DC0 XB1.0 ?.
hkConvexListShape::hkConvexListShape(const hkConvexShape* const* shapes, int numShapes)
    : hkListShape(reinterpret_cast<const hkShape* const*>(shapes), numShapes)
{
    m_minDistanceToUseConvexHullForGetClosestPoints = 1.0f;
}

// FUNCTION PC1.2.1 0x008E8720 XB1.2.1 ? PC1.2 0x00740900 PC1.1 0x007B5EA0 PC1.0 0x007B5E00 XB1.0 ?.
inline hkConvexListShape::hkConvexListShape(hkFinishLoadedObjectFlag flag) : hkListShape(flag)
{
}

// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPrimitiveDrawer.obj).
/* Havok 3.1 hkPrimitiveDrawer (viewer/dynamics/constraint/drawer): helper that draws constraint primitives (arrows, oriented points, cones, ...)
   through an hkDebugDisplayHandler. Size 0x4: m_displayHandler only (ctor 0x9585F0 zeroes it, setDisplayHandler 0x958600).
   Name src: Havok 5.1; only the members recovered so far are declared. */
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKPRIMITIVEDRAWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKPRIMITIVEDRAWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

class hkDebugDisplayHandler;

// Type location src: TDU PDB.
class hkPrimitiveDrawer
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB, hkPrimitiveDrawer)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009585F0 XB1.2.1 ? PC1.2 0x007B0980 PC1.1 0x0084B5C0 PC1.0 0x0084B4A0 XB1.0 ?.
    hkPrimitiveDrawer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00958600 XB1.2.1 0x829A9FD8 PC1.2 0x007B0990 PC1.1 F0x00429C10 PC1.0 0x0084B4B0 XB1.0 ?.
    void setDisplayHandler(hkDebugDisplayHandler* displayHandler);
    void displayOrientedPoint(const hkVector4& position, const hkRotation& rotation, hkReal size, hkUint32 color, int tag);
    void displayArrow(const hkVector4& startPos, const hkVector4& arrowDirection, const hkVector4& perpDirection, hkUint32 color, hkReal scale, int tag);
    hkDebugDisplayHandler* m_displayHandler;  // +0x0. Name src: inferred
};

#endif

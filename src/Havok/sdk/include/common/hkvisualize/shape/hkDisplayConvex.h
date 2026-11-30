// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayConvex.obj).
/* Havok 3.1 hkDisplayConvex: display geometry wrapping an hkGeometry (type HK_DISPLAY_CONVEX = 6). Size 0x60: hkDisplayGeometry only
   (vtable 0xAA2BEC, ctor 0x94CCB0 writes m_geometry at +0x50, m_type at +0x54). Name src: Havok 5.1. */
#ifndef HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYCONVEX_H
#define HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYCONVEX_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>
struct hkGeometry;

// Type location src: FNV PDB.
class hkDisplayConvex : public hkDisplayGeometry
{
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
    hkDisplayConvex(hkGeometry* geom);
    virtual void getWireframeGeometry(hkArray<hkVector4>& lines);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void buildGeometry() {}
};

#endif

// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplaySphere.obj).

#include <hkvisualize/shape/hkDisplaySphere.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00958590 XB1.2.1 0x82886A48 PC1.2 0x007B08F0 PC1.1 0x0084B560 PC1.0 0x0084B440 XB1.0 ?.
hkDisplaySphere::hkDisplaySphere(const hkSphere& sphere, int xRes, int yRes)
    : hkDisplayGeometry(HK_DISPLAY_SPHERE), m_sphere(sphere), m_xRes(xRes), m_yRes(yRes)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0094D240 XB1.2.1 ? PC1.2 F0x007A55E0 PC1.1 F0x00840280 PC1.0 F0x00840160 XB1.0 ?.
hkSphere hkDisplaySphere::getSphere()
{
    return m_sphere;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkDisplaySphere::getWireframeGeometry(class hkArray<class hkVector4> &)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void hkDisplaySphere::buildGeometry(void)
{
}

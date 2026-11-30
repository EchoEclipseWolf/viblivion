// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayAABB.obj).

#include <hkmath/basetypes/hkGeometry.h>
#include <hkvisualize/shape/hkDisplayAABB.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00949300 XB1.2.1 ? PC1.2 0x007A16A0 PC1.1 0x0083C340 PC1.0 0x0083C220 XB1.0 ?.
hkDisplayAABB::hkDisplayAABB() : hkDisplayGeometry(HK_DISPLAY_AABB)
{
    m_minExtent.setZero4();
    m_maxExtent.setZero4();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009492E0 XB1.2.1 0x82875C60 PC1.2 0x007A1680 PC1.1 0x0083C320 PC1.0 0x0083C200 XB1.0 ?.
void hkDisplayAABB::setExtents(const hkVector4& min, const hkVector4& max)
{
    m_minExtent = min;
    m_maxExtent = max;
}

// FUNCTION PC1.2.1 0x009193A0 XB1.2.1 0x8283E758 PC1.2 0x00771710 PC1.1 0x0080B080 PC1.0 0x0080AF80 XB1.0 ?.
hkDisplayAABB::hkDisplayAABB(const hkDisplayAABB& other)
    : hkDisplayGeometry(other), m_minExtent(other.m_minExtent), m_maxExtent(other.m_maxExtent)
{
}

// Name src: TDU PDB; body from Havok 5.1 donor hkDisplayAABB.cpp. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00949350 XB1.2.1 0x82875D20 PC1.2 0x007A16F0 PC1.1 0x0083C390 PC1.0 0x0083C270 XB1.0 ?.
void hkDisplayAABB::getWireframeGeometry(hkArray<hkVector4>& lines)
{
	lines.setSize(24);
	
	lines[0].set(m_minExtent(0),m_minExtent(1),m_minExtent(2));
	lines[1].set(m_minExtent(0),m_maxExtent(1),m_minExtent(2));

	lines[2].set(m_minExtent(0),m_minExtent(1),m_minExtent(2));
	lines[3].set(m_minExtent(0),m_minExtent(1),m_maxExtent(2));

	lines[4].set(m_minExtent(0),m_minExtent(1),m_minExtent(2));
	lines[5].set(m_maxExtent(0),m_minExtent(1),m_minExtent(2));

	lines[6].set(m_maxExtent(0),m_maxExtent(1),m_maxExtent(2));
	lines[7].set(m_maxExtent(0),m_maxExtent(1),m_minExtent(2));

	lines[8].set(m_maxExtent(0),m_maxExtent(1),m_maxExtent(2));
	lines[9].set(m_minExtent(0),m_maxExtent(1),m_maxExtent(2));

	lines[10].set(m_maxExtent(0),m_maxExtent(1),m_maxExtent(2));
	lines[11].set(m_maxExtent(0),m_minExtent(1),m_maxExtent(2));

	lines[12].set(m_minExtent(0),m_maxExtent(1),m_minExtent(2));
	lines[13].set(m_maxExtent(0),m_maxExtent(1),m_minExtent(2));

	lines[14].set(m_minExtent(0),m_maxExtent(1),m_minExtent(2));
	lines[15].set(m_minExtent(0),m_maxExtent(1),m_maxExtent(2));

	lines[16].set(m_maxExtent(0),m_maxExtent(1),m_minExtent(2));
	lines[17].set(m_maxExtent(0),m_minExtent(1),m_minExtent(2));

	lines[18].set(m_minExtent(0),m_maxExtent(1),m_maxExtent(2));
	lines[19].set(m_minExtent(0),m_minExtent(1),m_maxExtent(2));

	lines[20].set(m_minExtent(0),m_minExtent(1),m_maxExtent(2));
	lines[21].set(m_maxExtent(0),m_minExtent(1),m_maxExtent(2));

	lines[22].set(m_maxExtent(0),m_minExtent(1),m_maxExtent(2));
	lines[23].set(m_maxExtent(0),m_minExtent(1),m_minExtent(2));
}

// Name src: TDU PDB; body from Havok donor hkDisplayAABB.cpp.
// FUNCTION PC1.2.1 0x00949680 XB1.2.1 0x82876210 PC1.2 0x007A1A20 PC1.1 0x0083C6C0 PC1.0 0x0083C5A0 XB1.0 ?.
void hkDisplayAABB::buildGeometry()
{
    m_geometry = new hkGeometry;

    m_geometry->m_vertices.expandBy(1)->set(m_minExtent(0), m_minExtent(1), m_minExtent(2));
    m_geometry->m_vertices.expandBy(1)->set(m_minExtent(0), m_minExtent(1), m_maxExtent(2));
    m_geometry->m_vertices.expandBy(1)->set(m_maxExtent(0), m_minExtent(1), m_maxExtent(2));
    m_geometry->m_vertices.expandBy(1)->set(m_maxExtent(0), m_minExtent(1), m_minExtent(2));
    m_geometry->m_vertices.expandBy(1)->set(m_minExtent(0), m_maxExtent(1), m_minExtent(2));
    m_geometry->m_vertices.expandBy(1)->set(m_minExtent(0), m_maxExtent(1), m_maxExtent(2));
    m_geometry->m_vertices.expandBy(1)->set(m_maxExtent(0), m_maxExtent(1), m_maxExtent(2));
    m_geometry->m_vertices.expandBy(1)->set(m_maxExtent(0), m_maxExtent(1), m_minExtent(2));

    m_geometry->m_triangles.expandBy(1)->set(0, 3, 1);
    m_geometry->m_triangles.expandBy(1)->set(1, 3, 2);
    m_geometry->m_triangles.expandBy(1)->set(2, 6, 5);
    m_geometry->m_triangles.expandBy(1)->set(5, 1, 2);
    m_geometry->m_triangles.expandBy(1)->set(5, 6, 4);
    m_geometry->m_triangles.expandBy(1)->set(4, 6, 7);
    m_geometry->m_triangles.expandBy(1)->set(7, 3, 0);
    m_geometry->m_triangles.expandBy(1)->set(0, 4, 7);
    m_geometry->m_triangles.expandBy(1)->set(0, 1, 4);
    m_geometry->m_triangles.expandBy(1)->set(4, 1, 5);
    m_geometry->m_triangles.expandBy(1)->set(2, 3, 6);
    m_geometry->m_triangles.expandBy(1)->set(6, 3, 7);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x0094D5D0 XB1.2.1 ? PC1.2 F0x007A5970 PC1.1 INLINEE PC1.0 F0x00840500 XB1.0 ?.
const hkVector4& hkDisplayAABB::getMinExtent()
{
    return m_minExtent;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x009492D0 XB1.2.1 ? PC1.2 F0x007A1670 PC1.1 F0x0083C310 PC1.0 F0x00753440 XB1.0 ?.
const hkVector4& hkDisplayAABB::getMaxExtent()
{
    return m_maxExtent;
}

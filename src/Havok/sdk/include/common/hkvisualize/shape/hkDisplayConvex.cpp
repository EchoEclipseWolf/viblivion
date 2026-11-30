// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayConvex.obj).

#include <hkbase/htl/hkArray.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkvisualize/shape/hkDisplayConvex.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0094CCB0 XB1.2.1 0x82879DF8 PC1.2 0x007A5050 PC1.1 0x0083FCF0 PC1.0 0x0083FBD0 XB1.0 ?.
hkDisplayConvex::hkDisplayConvex(hkGeometry* geom)
	: hkDisplayGeometry(HK_DISPLAY_CONVEX)
{
	m_geometry = geom;
}

// Name src: OR PDB; ported from the parked b3/f94CD00.cpp. Three edges per triangle. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0094CD00 XB1.2.1 0x82879E78 PC1.2 0x007A50A0 PC1.1 0x0083FD40 PC1.0 0x0083FC20 XB1.0 ?.
// Three edges per triangle.
void hkDisplayConvex::getWireframeGeometry(hkArray<hkVector4>& lines)
{
	if (m_geometry != HK_NULL)
	{
		long v[3];
		for (int i = m_geometry->m_triangles.getSize() - 1; i >= 0; i--)
		{
			v[0] = m_geometry->m_triangles[i].m_a;
			v[1] = m_geometry->m_triangles[i].m_b;
			v[2] = m_geometry->m_triangles[i].m_c;
			lines.pushBack(m_geometry->m_vertices[v[0]]);
			lines.pushBack(m_geometry->m_vertices[v[1]]);
			lines.pushBack(m_geometry->m_vertices[v[0]]);
			lines.pushBack(m_geometry->m_vertices[v[2]]);
			lines.pushBack(m_geometry->m_vertices[v[1]]);
			lines.pushBack(m_geometry->m_vertices[v[2]]);
		}
	}
}

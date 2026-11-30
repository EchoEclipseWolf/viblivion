// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayGeometry.obj).

#include <hkmath/basetypes/hkGeometry.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00933DD0 XB1.2.1 0x8284EA08 PC1.2 0x0078C0F0 PC1.1 0x00826D00 PC1.0 0x00826C80 XB1.0 ?.
hkDisplayGeometry::~hkDisplayGeometry()
{
	if (m_geometry)
	{
		delete m_geometry;
		m_geometry = HK_NULL;
	}
}

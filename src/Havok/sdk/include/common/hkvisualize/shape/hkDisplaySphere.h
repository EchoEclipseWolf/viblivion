// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplaySphere.obj).
#ifndef HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYSPHERE_H
#define HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYSPHERE_H
#include <hkbase/hkBase.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/hkMath.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>
// Type location src: FNV PDB.
class hkDisplaySphere : public hkDisplayGeometry
{
	public:
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
		hkDisplaySphere(const hkSphere& sphere, int xRes, int yRes);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
		virtual void buildGeometry();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
		virtual void getWireframeGeometry(hkArray<hkVector4>& lines);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x0094D240 XB1.2.1 ? PC1.2 F0x007A55E0 PC1.1 F0x00840280 PC1.0 F0x00840160 XB1.0 ?.
		hkSphere getSphere();
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		inline int getXRes() { return m_xRes; }
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		inline int getYRes() { return m_yRes; }
	protected:
		hkSphere m_sphere;  // Name src: FNV PDB
		int m_xRes;  // Name src: FNV PDB
		int m_yRes;  // Name src: FNV PDB
};
#endif

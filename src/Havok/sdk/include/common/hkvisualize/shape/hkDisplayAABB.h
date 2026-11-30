// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayAABB.obj).
#ifndef HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYAABB_H
#define HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYAABB_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>
// Type location src: FNV PDB.
class hkDisplayAABB : public hkDisplayGeometry
{
	public:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
		hkDisplayAABB();
		// FUNCTION PC1.2.1 0x009193A0 XB1.2.1 0x8283E758 PC1.2 0x00771710 PC1.1 0x0080B080 PC1.0 0x0080AF80 XB1.0 ?.
		hkDisplayAABB(const hkDisplayAABB&);
		hkDisplayAABB(const hkVector4& min, const hkVector4& max);
		// Name src: TDU PDB; body from Havok donor hkDisplayAABB.cpp.
		// FUNCTION PC1.2.1 0x00949680 XB1.2.1 0x82876210 PC1.2 0x007A1A20 PC1.1 0x0083C6C0 PC1.0 0x0083C5A0 XB1.0 ?.
		virtual void buildGeometry();
		// Name src: TDU PDB; body from Havok 5.1 donor hkDisplayAABB.cpp. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x00949350 XB1.2.1 0x82875D20 PC1.2 0x007A16F0 PC1.1 0x0083C390 PC1.0 0x0083C270 XB1.0 ?.
		virtual void getWireframeGeometry(hkArray<hkVector4>& lines);
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x009492E0 XB1.2.1 0x82875C60 PC1.2 0x007A1680 PC1.1 0x0083C320 PC1.0 0x0083C200 XB1.0 ?.
		void setExtents(const hkVector4& min, const hkVector4& max);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 F0x0094D5D0 XB1.2.1 ? PC1.2 F0x007A5970 PC1.1 INLINEE PC1.0 F0x00840500 XB1.0 ?.
		const hkVector4& getMinExtent();
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 F0x009492D0 XB1.2.1 ? PC1.2 F0x007A1670 PC1.1 F0x0083C310 PC1.0 F0x00753440 XB1.0 ?.
		const hkVector4& getMaxExtent();
	protected:
		hkVector4 m_minExtent;  // Name src: FNV PDB
		hkVector4 m_maxExtent;  // Name src: FNV PDB
};
#endif

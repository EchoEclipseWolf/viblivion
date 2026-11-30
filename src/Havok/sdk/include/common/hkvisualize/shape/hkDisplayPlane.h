// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayPlane.obj).
#ifndef HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYPLANE_H
#define HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYPLANE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>
// Type location src: FNV PDB.
class hkDisplayPlane : public hkDisplayGeometry
{
	public:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094D790 XB1.2.1 0x8287AAF0 PC1.2 0x007A5B30 PC1.1 0x008407C0 PC1.0 0x008406C0 XB1.0 ?.
		hkDisplayPlane();	
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x0094D710 XB1.2.1 0x8287AA38 PC1.2 0x007A5AB0 PC1.1 0x00840740 PC1.0 0x00840640 XB1.0 ?.
		hkDisplayPlane(const hkVector4& normal, const hkVector4& perpToNormal, 
			const hkVector4& center, const hkVector4& extent);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094D8B0 XB1.2.1 0x8287AD18 PC1.2 0x007A5C50 PC1.1 0x008408E0 PC1.0 0x008407E0 XB1.0 ?.
		virtual void buildGeometry();
		// Name src: OR PDB. Args & locals src: FNV PDB.
		// FUNCTION PC1.2.1 0x0094D7F0 XB1.2.1 0x8287ABB8 PC1.2 0x007A5B90 PC1.1 0x00840820 PC1.0 0x00840720 XB1.0 ?.
		virtual void getWireframeGeometry(hkArray<hkVector4>& lines);
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x0094D6D0 XB1.2.1 ? PC1.2 0x007A5A70 PC1.1 0x00840700 PC1.0 0x00840600 XB1.0 ?.
		void setParameters(const hkVector4& normal, const hkVector4& perpToNormal, 
						   const hkVector4& center,  const hkVector4& extents);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094D5D0 XB1.2.1 ? PC1.2 0x007A5970 PC1.1 INLINEE PC1.0 0x00840500 XB1.0 ?.
		hkVector4& getNormal();
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 F0x009492D0 XB1.2.1 ? PC1.2 F0x007A1670 PC1.1 F0x0083C310 PC1.0 F0x00753440 XB1.0 ?.
		hkVector4& getCenter();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094D5E0 XB1.2.1 ? PC1.2 0x007A5980 PC1.1 0x00840610 PC1.0 0x00840510 XB1.0 ?.
		hkVector4& getPerpToNormal();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094D5F0 XB1.2.1 ? PC1.2 0x007A5990 PC1.1 0x00840620 PC1.0 0x00840520 XB1.0 ?.
		hkVector4& getExtents();
	protected:
		hkVector4 m_normal;  // Name src: FNV PDB
		hkVector4 m_center;  // Name src: FNV PDB
		hkVector4 m_perpToNormal;  // Name src: FNV PDB
		hkVector4 m_extent;  // Name src: FNV PDB
		// Name src: TDU PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
		void createPlanePoints(hkVector4* points);
};
#endif

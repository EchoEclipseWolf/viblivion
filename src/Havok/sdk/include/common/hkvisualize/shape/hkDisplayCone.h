// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayCone.obj).
#ifndef HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYCONE_H
#define HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYCONE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>
// Type location src: FNV PDB.
class hkDisplayCone : public hkDisplayGeometry
{
	public:
		hkDisplayCone(const hkReal coneAngle, 
					  const hkReal coneHeight,
					  const int numSegments, 
					  const hkVector4& coneAxis, 
					  const hkVector4& startPos);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094DAE0 XB1.2.1 ? PC1.2 0x007A5E80 PC1.1 0x00840B00 PC1.0 0x008409E0 XB1.0 ?.
		hkDisplayCone();
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x0094DA90 XB1.2.1 ? PC1.2 0x007A5E30 PC1.1 0x00840A90 PC1.0 0x008409A0 XB1.0 ?.
		void setParameters(const hkReal coneAngle, 
						   const hkReal coneHeight,
						   const int numSegments, 
						   const hkVector4& coneAxis, 
						   const hkVector4& startPos);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094DFA0 XB1.2.1 0x8287B548 PC1.2 0x007A6340 PC1.1 0x00840FC0 PC1.0 0x00840EA0 XB1.0 ?.
		virtual void buildGeometry();
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x0094DE80 XB1.2.1 0x8287B3F0 PC1.2 0x007A6220 PC1.1 0x00840EA0 PC1.0 0x00840D80 XB1.0 ?.
		virtual void getWireframeGeometry(hkArray<hkVector4>& lines);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 F0x0094D240 XB1.2.1 ? PC1.2 F0x007A55E0 PC1.1 F0x00840280 PC1.0 F0x00840160 XB1.0 ?.
		hkVector4 getPosition();
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 0x0094DAD0 XB1.2.1 ? PC1.2 0x007A5E70 PC1.1 INLINEE PC1.0 F0x00840170 XB1.0 ?.
		hkVector4 getAxis();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094DA60 XB1.2.1 ? PC1.2 0x007A5E00 PC1.1 0x0061B8F0 PC1.0 F0x006DFDA0 XB1.0 ?.
		hkReal getHeight();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094DA70 XB1.2.1 ? PC1.2 0x007A5E10 PC1.1 F0x004A2130 PC1.0 F0x004A2270 XB1.0 ?.
		hkReal getAngle();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094DA80 XB1.2.1 ? PC1.2 0x007A5E20 PC1.1 F0x005F7A50 PC1.0 0x00840990 XB1.0 ?.
		int getNumSegments();
	protected:
		hkVector4 m_startPos;  // Name src: FNV PDB
		hkVector4 m_coneAxis;  // Name src: FNV PDB
		int m_numSegments;  // Name src: FNV PDB
		hkReal m_coneAngle;  // Name src: FNV PDB
		hkReal m_coneHeight;  // Name src: FNV PDB
		// Name src: TDU PDB; body from Havok 5.1 donor. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x0094DB40 XB1.2.1 0x8287B0B8 PC1.2 0x007A5EE0 PC1.1 0x00840B60 PC1.0 0x00840A40 XB1.0 ?.
		void generateConeVertices(hkArray<hkVector4>& conePoints);
};
#endif

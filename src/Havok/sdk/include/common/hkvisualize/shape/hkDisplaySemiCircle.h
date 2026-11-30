// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplaySemiCircle.obj).
#ifndef HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYSEMICIRCLE_H
#define HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYSEMICIRCLE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>
// Type location src: FNV PDB.
class hkDisplaySemiCircle : public hkDisplayGeometry
{
	public:
		hkDisplaySemiCircle(const hkVector4& center, 
							const hkVector4& normal, 
							const hkVector4& startPerp,
							const hkReal thetaMin,
							const hkReal thetaMax,
							const hkReal radius,
							const int numSegments);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094D270 XB1.2.1 0x8287A4B0 PC1.2 0x007A5610 PC1.1 0x008402B0 PC1.0 0x008401A0 XB1.0 ?.
		hkDisplaySemiCircle();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094D510 XB1.2.1 0x8287A820 PC1.2 0x007A58B0 PC1.1 0x00840550 PC1.0 0x00840440 XB1.0 ?.
		virtual void buildGeometry();
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x0094D430 XB1.2.1 0x8287A710 PC1.2 0x007A57D0 PC1.1 0x00840470 PC1.0 0x00840360 XB1.0 ?.
		virtual void getWireframeGeometry(hkArray<hkVector4>& lines);
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x0094D1F0 XB1.2.1 ? PC1.2 0x007A5590 PC1.1 0x00840230 PC1.0 0x00840110 XB1.0 ?.
		void setParameters(const hkReal radius, 
						   const hkReal thetaMin,
						   const hkReal thetaMax,
						   const int numSegments, 
						   const hkVector4& center,
						   const hkVector4& normal, 
						   const hkVector4& startPerp);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094D240 XB1.2.1 ? PC1.2 0x007A55E0 PC1.1 0x00840280 PC1.0 0x00840160 XB1.0 ?.
		hkVector4 getNormal();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094D250 XB1.2.1 ? PC1.2 0x007A55F0 PC1.1 0x00840290 PC1.0 0x00840180 XB1.0 ?.
		hkVector4 getCenter();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x0094DAD0 XB1.2.1 ? PC1.2 F0x007A5E70 PC1.1 INLINEE PC1.0 0x00840170 XB1.0 ?.
		hkVector4 getPerp();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x0094D1B0 XB1.2.1 ? PC1.2 F0x007A5550 PC1.1 F0x008401F0 PC1.0 F0x008400D0 XB1.0 ?.
		hkReal getThetaMin();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x0094D1C0 XB1.2.1 ? PC1.2 F0x007A5560 PC1.1 F0x00840200 PC1.0 F0x008400E0 XB1.0 ?.
		hkReal getThetaMax();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094D1D0 XB1.2.1 ? PC1.2 0x007A5570 PC1.1 0x00840210 PC1.0 0x008400F0 XB1.0 ?.
		hkReal getRadius();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094D1E0 XB1.2.1 ? PC1.2 0x007A5580 PC1.1 0x00840220 PC1.0 0x00840100 XB1.0 ?.
		int getNumSegments();
	protected:
		hkVector4 m_normal;  // Name src: FNV PDB
		hkVector4 m_perp;  // Name src: FNV PDB
		hkVector4 m_center;  // Name src: FNV PDB
		hkReal m_thetaMin;  // Name src: FNV PDB
		hkReal m_thetaMax;  // Name src: FNV PDB
		hkReal m_radius;  // Name src: FNV PDB
		int m_numSegments;  // Name src: FNV PDB
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
		void generatePoints(hkArray<hkVector4>& points);
};
#endif

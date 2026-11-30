// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplayBox.obj).
#ifndef HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYBOX_H
#define HK_SDK_COMMON_HKVISUALIZE_SHAPE_HKDISPLAYBOX_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>
// Type location src: FNV PDB.
class hkDisplayBox : public hkDisplayGeometry
{
	public:
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x00949CA0 XB1.2.1 ? PC1.2 0x007A2040 PC1.1 0x0083CCE0 PC1.0 0x0083CBC0 XB1.0 ?.
		hkDisplayBox(const hkVector4& halfExtents);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00949D00 XB1.2.1 0x8283F508 PC1.2 0x007A20A0 PC1.1 0x0083CD40 PC1.0 0x0083CC20 XB1.0 ?.
		hkDisplayBox();
		// .
		// FUNCTION PC1.2.1 0x00919F20 XB1.2.1 0x8283F508 PC1.2 0x007721C0 PC1.1 0x0080BBF0 PC1.0 0x0080BB80 XB1.0 ?.
		inline hkDisplayBox(const hkDisplayBox& other) : hkDisplayGeometry(other), m_halfExtents(other.m_halfExtents) {}
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x00949D50 XB1.2.1 ? PC1.2 0x007A20F0 PC1.1 0x0083CD90 PC1.0 0x0083CC70 XB1.0 ?.
		void setParameters(const hkVector4& halfExtents, const hkTransform& t);
		// Name src: TDU PDB; body from Havok donor hkDisplayBox.cpp.
		// FUNCTION PC1.2.1 0x00949EC0 XB1.2.1 0x82876D40 PC1.2 0x007A2260 PC1.1 0x0083CF00 PC1.0 0x0083CDE0 XB1.0 ?.
		virtual void buildGeometry();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
		virtual void getWireframeGeometry(hkArray<hkVector4>& lines);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		inline const hkVector4& getHalfExtents() { return m_halfExtents; }
	protected:
		hkVector4 m_halfExtents;  // Name src: FNV PDB
};
#endif

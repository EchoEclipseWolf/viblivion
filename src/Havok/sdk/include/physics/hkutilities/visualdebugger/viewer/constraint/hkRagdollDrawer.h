// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkRagdollDrawer.obj).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKRAGDOLLDRAWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKRAGDOLLDRAWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkConstraintDrawer.h>
#include <hkvisualize/shape/hkDisplayCone.h>
#include <hkvisualize/shape/hkDisplayPlane.h>
// Type location src: TDU PDB.
class hkRagdollDrawer : public hkConstraintDrawer
{
	public:
		HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR( HK_MEMORY_CLASS_VDB, hkRagdollDrawer );
		// FUNCTION PC1.2.1 0x0091E0B0 XB1.2.1 0x82844F58 PC1.2 0x007763E0 PC1.1 0x0080FDF0 PC1.0 0x0080FCC0 XB1.0 ?.
		hkRagdollDrawer();
		// FUNCTION PC1.2.1 0x0091E0F0 XB1.2.1 ? PC1.2 0x00776420 PC1.1 0x0080FE30 PC1.0 0x0080FD00 XB1.0 ?.
		~hkRagdollDrawer();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094E0A0 XB1.2.1 0x8287B6B8 PC1.2 0x007A6440 PC1.1 0x008410C0 PC1.0 0x00840FA0 XB1.0 ?.
		void drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag);
	protected:
		hkDisplayCone m_twistCone;  // Name src: inferred
		hkDisplayCone m_planeCone1;  // Name src: inferred
		hkDisplayCone m_planeCone2;  // Name src: inferred
		hkDisplayPlane m_plane;  // Name src: inferred
};
#endif

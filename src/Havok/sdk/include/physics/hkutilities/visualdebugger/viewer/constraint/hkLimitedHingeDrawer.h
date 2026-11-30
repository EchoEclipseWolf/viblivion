// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkLimitedHingeDrawer.obj).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKLIMITEDHINGEDRAWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKLIMITEDHINGEDRAWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkConstraintDrawer.h>
#include <hkvisualize/shape/hkDisplaySemiCircle.h>
// Type location src: TDU PDB.
class hkLimitedHingeDrawer : public hkConstraintDrawer
{
	public:
		HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR( HK_MEMORY_CLASS_VDB, hkLimitedHingeDrawer );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094F1C0 XB1.2.1 0x8287C8F0 PC1.2 0x007A7560 PC1.1 0x008421E0 PC1.0 0x008420C0 XB1.0 ?.
		void drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag);
	protected:
		hkDisplaySemiCircle m_angularLimit;  // Name src: inferred
};
#endif

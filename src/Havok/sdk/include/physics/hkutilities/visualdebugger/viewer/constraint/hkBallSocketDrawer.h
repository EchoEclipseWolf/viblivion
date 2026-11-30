// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkBallSocketDrawer.obj).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKBALLSOCKETDRAWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKBALLSOCKETDRAWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkConstraintDrawer.h>
// Type location src: TDU PDB.
class hkBallSocketDrawer : public hkConstraintDrawer
{
	public:
		HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR( HK_MEMORY_CLASS_VDB, hkBallSocketDrawer );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094F610 XB1.2.1 0x8287CDA0 PC1.2 0x007A79B0 PC1.1 0x00842630 PC1.0 0x00842510 XB1.0 ?.
		void drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag);
};
#endif

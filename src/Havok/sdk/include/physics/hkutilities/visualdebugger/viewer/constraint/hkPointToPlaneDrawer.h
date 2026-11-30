// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPointToPlaneDrawer.obj).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKPOINTTOPLANEDRAWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKPOINTTOPLANEDRAWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkConstraintDrawer.h>
// Type location src: TDU PDB.
class hkPointToPlaneDrawer : public hkConstraintDrawer
{
	public:
		HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR( HK_MEMORY_CLASS_VDB, hkPointToPlaneDrawer );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094E5C0 XB1.2.1 0x8287BBB0 PC1.2 0x007A6960 PC1.1 0x008415E0 PC1.0 0x008414C0 XB1.0 ?.
		void drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag);	
};
#endif

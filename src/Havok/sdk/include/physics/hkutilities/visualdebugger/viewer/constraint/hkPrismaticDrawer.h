// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPrismaticDrawer.obj).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKPRISMATICDRAWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_CONSTRAINT_DRAWER_HKPRISMATICDRAWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkConstraintDrawer.h>
// Type location src: TDU PDB.
class hkPrismaticDrawer : public hkConstraintDrawer
{
	public:
		HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR( HK_MEMORY_CLASS_VDB, hkPrismaticDrawer );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094EEE0 XB1.2.1 0x8287C5D8 PC1.2 0x007A7280 PC1.1 0x00841F00 PC1.0 0x00841DE0 XB1.0 ?.
		void drawConstraint( hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag);
};
#endif

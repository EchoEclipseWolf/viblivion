// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkShapePhantomClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>

extern const hkClass hkMotionStateClass;
extern const hkClass hkPhantomClass;
extern const hkClass hkShapePhantomClass;

const hkInternalClassMember hkShapePhantom::Members[] =
{
	{ "motionState", &hkMotionStateClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x70 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15AE0 XB1.2.1 0x82A15B98 PC1.2 0x00A03C60 PC1.1 0x009EDA20 PC1.0 0x009DC3D0 XB1.0 ?.
const hkClass hkShapePhantomClass("hkShapePhantom", &hkPhantomClass, 0x120, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkShapePhantom::Members), 1, HK_NULL);

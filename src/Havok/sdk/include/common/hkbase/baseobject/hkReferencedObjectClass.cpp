// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkReferencedObjectClass.obj).
// Member/enum tables are constant data, the hkClass objects are built by dynamic initializers. Tables: the game
// .rdata (names, types, flags, offsets).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/baseobject/hkReferencedObject.h>

extern const hkClass hkBaseObjectClass;
extern const hkClass hkReferencedObjectClass;

const hkInternalClassMember hkReferencedObject::Members[] =
{
	{ "memSizeAndFlags", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_UINT16, 0, 0, 0x4 },
	{ "referenceCount", HK_NULL, HK_NULL, hkClassMember::TYPE_ZERO, hkClassMember::TYPE_INT16, 0, 0, 0x6 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A159A0 XB1.2.1 0x82A15980 PC1.2 0x00A03B20 PC1.1 0x009ED8E0 PC1.0 0x009DC290 XB1.0 ?.
const hkClass hkReferencedObjectClass("hkReferencedObject", &hkBaseObjectClass, 0x8, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkReferencedObject::Members), 2, HK_NULL);

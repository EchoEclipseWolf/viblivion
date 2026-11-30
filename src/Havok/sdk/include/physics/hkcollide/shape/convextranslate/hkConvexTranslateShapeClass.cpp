// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexTranslateShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/convextranslate/hkConvexTranslateShape.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x0092A710 XB1.2.1 ? PC1.2 0x00782A50 PC1.1 0x00817250 PC1.0 0x00817200 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkConvexTranslateShape, hkConvexTranslateShape, hkConvexTranslateShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkConvexTranslateShape, hkConvexTranslateShape, hkConvexTranslateShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A157B0 XB1.2.1 ? PC1.2 0x00A03930 PC1.1 0x009ED6D0 PC1.0 0x009DC080 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkConvexTranslateShape, finishLoadedObjecthkConvexTranslateShape, getVtablehkConvexTranslateShape());

extern const hkClass hkConvexShapeClass;
extern const hkClass hkConvexTranslateShapeClass;

const hkInternalClassMember hkConvexTranslateShape::Members[] =
{
	{ "childShape", &hkConvexShapeClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x10 },
	{ "translation", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15090 XB1.2.1 0x82A14D90 PC1.2 0x00A03210 PC1.1 0x009ECFB0 PC1.0 0x009DB960 XB1.0 ?.
const hkClass hkConvexTranslateShapeClass("hkConvexTranslateShape", &hkConvexShapeClass, 0x30, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkConvexTranslateShape::Members), 2, HK_NULL);

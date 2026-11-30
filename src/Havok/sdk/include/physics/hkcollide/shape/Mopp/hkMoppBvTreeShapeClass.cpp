// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMoppBvTreeShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/Mopp/hkMoppBvTreeShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkMoppBvTreeShape::hkMoppBvTreeShape(hkFinishLoadedObjectFlag flag) : hkBvTreeShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00914400 XB1.2.1 ? PC1.2 0x0076C710 PC1.1 0x008061E0 PC1.0 0x008060C0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkMoppBvTreeShape, hkMoppBvTreeShape, hkMoppBvTreeShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkMoppBvTreeShape, hkMoppBvTreeShape, hkMoppBvTreeShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A139A0 XB1.2.1 ? PC1.2 0x00A01B20 PC1.1 0x009EB130 PC1.0 0x009D9AE0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkMoppBvTreeShape, finishLoadedObjecthkMoppBvTreeShape, getVtablehkMoppBvTreeShape());

extern const hkClass hkBvTreeShapeClass;
extern const hkClass hkMoppCodeClass;
extern const hkClass hkMoppBvTreeShapeClass;

const hkInternalClassMember hkMoppBvTreeShape::Members[] =
{
	{ "code", &hkMoppCodeClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14F10 XB1.2.1 0x82A14A68 PC1.2 0x00A03090 PC1.1 0x009ECE30 PC1.0 0x009DB7E0 XB1.0 ?.
const hkClass hkMoppBvTreeShapeClass("hkMoppBvTreeShape", &hkBvTreeShapeClass, 0x14, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkMoppBvTreeShape::Members), 1, HK_NULL);

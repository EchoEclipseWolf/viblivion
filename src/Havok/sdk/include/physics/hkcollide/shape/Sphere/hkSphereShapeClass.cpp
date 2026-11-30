// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSphereShapeClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSphereShape::hkSphereShape(hkFinishLoadedObjectFlag flag) : hkConvexShape(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008ED3F0 XB1.2.1 ? PC1.2 0x00745600 PC1.1 0x007D3C90 PC1.0 0x007D3C50 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkSphereShape, hkSphereShape, hkSphereShape)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkSphereShape, hkSphereShape, hkSphereShape)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13070 XB1.2.1 ? PC1.2 0x00A011F0 PC1.1 0x009E9700 PC1.0 0x009D80B0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkSphereShape, finishLoadedObjecthkSphereShape, getVtablehkSphereShape());

extern const hkClass hkConvexShapeClass;
extern const hkClass hkSphereShapeClass;

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14D90 XB1.2.1 0x82A14748 PC1.2 0x00A02F10 PC1.1 0x009ECCB0 PC1.0 0x009DB660 XB1.0 ?.
const hkClass hkSphereShapeClass("hkSphereShape", &hkConvexShapeClass, 0x10, HK_NULL, 0, HK_NULL, 0, HK_NULL, 0, HK_NULL);

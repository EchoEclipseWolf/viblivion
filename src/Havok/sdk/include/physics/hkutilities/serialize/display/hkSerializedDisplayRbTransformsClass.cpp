// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSerializedDisplayRbTransformsClass.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkutilities/serialize/display/hkSerializedDisplayRbTransforms.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSerializedDisplayRbTransforms::hkSerializedDisplayRbTransforms(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_transforms(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00926C80 XB1.2.1 ? PC1.2 0x0077EF70 PC1.1 0x00813800 PC1.0 0x00813760 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkSerializedDisplayRbTransforms, hkSerializedDisplayRbTransforms, hkSerializedDisplayRbTransforms)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkSerializedDisplayRbTransforms, hkSerializedDisplayRbTransforms, hkSerializedDisplayRbTransforms)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A15250 XB1.2.1 ? PC1.2 0x00A033D0 PC1.1 0x009ED170 PC1.0 0x009DBB20 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkSerializedDisplayRbTransforms, finishLoadedObjecthkSerializedDisplayRbTransforms, getVtablehkSerializedDisplayRbTransforms());

extern const hkClass hkReferencedObjectClass;
extern const hkClass hkRigidBodyClass;
extern const hkClass hkSerializedDisplayRbTransformsDisplayTransformPairClass;
extern const hkClass hkSerializedDisplayRbTransformsClass;

static const hkInternalClassMember hkSerializedDisplayRbTransformsDisplayTransformPairClass_Members[] =
{
	{ "rb", &hkRigidBodyClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x0 },
	{ "localToDisplay", HK_NULL, HK_NULL, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14310 XB1.2.1 0x82A130D0 PC1.2 0x00A02490 PC1.1 0x009EC230 PC1.0 0x009DABE0 XB1.0 ?.
const hkClass hkSerializedDisplayRbTransformsDisplayTransformPairClass("DisplayTransformPair", HK_NULL, 0x50, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSerializedDisplayRbTransformsDisplayTransformPairClass_Members), 2, HK_NULL);

static const hkInternalClassMember hkSerializedDisplayRbTransformsClass_Members[] =
{
	{ "transforms", &hkSerializedDisplayRbTransformsDisplayTransformPairClass, HK_NULL, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, 0x8 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A14340 XB1.2.1 0x82A13130 PC1.2 0x00A024C0 PC1.1 0x009EC260 PC1.0 0x009DAC10 XB1.0 ?.
const hkClass hkSerializedDisplayRbTransformsClass("hkSerializedDisplayRbTransforms", &hkReferencedObjectClass, 0x14, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkSerializedDisplayRbTransformsClass_Members), 1, HK_NULL);

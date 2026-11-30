// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/util/hkbuiltintyperegistry.h).

#include <hkbase/singleton/hkSingleton.h>
#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkserialize/util/hkVtableClassRegistry.h>
#include <hkserialize/util/hkBuiltinTypeRegistry.h>
#include <hkserialize/util/hkClassNameRegistry.h>
#include <hkserialize/util/hkFinishLoadedObjectRegistry.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00942ED0 XB1.2.1 0x8286DA88 PC1.2 0x0079B260 PC1.1 0x00835E70 PC1.0 0x00835D70 XB1.0 ?.
void hkBuiltinTypeRegistry::addType(hkTypeInfo* info, hkClass* klass)
{
    getClassNameRegistry()->registerClass(klass, klass->getName());
    getFinishLoadedObjectRegistry()->registerTypeInfo(info);
    getVtableClassRegistry()->registerVtable(info->getVtable(), klass);
}

// FUNCTION PC1.2.1 0x009431A0 XB1.2.1 0x8286DE48 PC1.2 0x0079B530 PC1.1 0x00836140 PC1.0 0x00836040 XB1.0 ?.
hkBuiltinTypeRegistry::~hkBuiltinTypeRegistry()
{
    m_classNameRegistry->removeReference();
    m_finishLoadedObjectRegistry->removeReference();
    m_vtableClassRegistry->removeReference();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
hkFinishLoadedObjectRegistry* hkBuiltinTypeRegistry::getFinishLoadedObjectRegistry() { return m_finishLoadedObjectRegistry; }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
hkClassNameRegistry* hkBuiltinTypeRegistry::getClassNameRegistry() { return m_classNameRegistry; }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 ? PC1.2 F0x00810390 PC1.1 F0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
hkVtableClassRegistry* hkBuiltinTypeRegistry::getVtableClassRegistry() { return m_vtableClassRegistry; }


// FUNCTION PC1.2.1 0x00943070 XB1.2.1 0x8286DD18 PC1.2 0x0079B400 PC1.1 0x00836010 PC1.0 0x00835F10 XB1.0 ?.
hkBuiltinTypeRegistry::hkBuiltinTypeRegistry()
{
    hkClassNameRegistry* names = new hkClassNameRegistry();
    m_classNameRegistry = names;
    for (const hkClass* const* c = StaticLinkedClasses; *c; ++c)
        names->registerClass(*c, HK_NULL);
    hkFinishLoadedObjectRegistry* finish = new hkFinishLoadedObjectRegistry();
    m_finishLoadedObjectRegistry = finish;
    for (const hkTypeInfo* const* t = StaticLinkedTypeInfos; *t; ++t)
        finish->registerTypeInfo(*t);
    hkVtableClassRegistry* vtables = new hkVtableClassRegistry();
    m_vtableClassRegistry = vtables;
    vtables->registerList(StaticLinkedTypeInfos, StaticLinkedClasses);
}

extern const hkClass hkBoxShapeClass;
extern const hkClass hkBvShapeClass;
extern const hkClass hkCapsuleShapeClass;
extern const hkClass hkCollisionFilterListClass;
extern const hkClass hkConvexListShapeClass;
extern const hkClass hkConvexPieceMeshShapeClass;
extern const hkClass hkConvexTransformShapeClass;
extern const hkClass hkConvexTranslateShapeClass;
extern const hkClass hkConvexVerticesShapeClass;
extern const hkClass hkCylinderShapeClass;
extern const hkClass hkFastMeshShapeClass;
extern const hkClass hkGroupFilterClass;
extern const hkClass hkListShapeClass;
extern const hkClass hkMeshShapeClass;
extern const hkClass hkMoppBvTreeShapeClass;
extern const hkClass hkMultiRayShapeClass;
extern const hkClass hkMultiSphereShapeClass;
extern const hkClass hkNullCollisionFilterClass;
extern const hkClass hkPlaneShapeClass;
extern const hkClass hkSimpleMeshShapeClass;
extern const hkClass hkSphereShapeClass;
extern const hkClass hkStorageMeshShapeClass;
extern const hkClass hkStorageSampledHeightFieldShapeClass;
extern const hkClass hkTransformShapeClass;
extern const hkClass hkTriSampledHeightFieldBvTreeShapeClass;
extern const hkClass hkTriSampledHeightFieldCollectionClass;
extern const hkClass hkTriangleShapeClass;
extern const hkClass hkAabbPhantomClass;
extern const hkClass hkBallAndSocketConstraintDataClass;
extern const hkClass hkBoxMotionClass;
extern const hkClass hkBreakableConstraintDataClass;
extern const hkClass hkCachingShapePhantomClass;
extern const hkClass hkConstraintInstanceClass;
extern const hkClass hkEntityClass;
extern const hkClass hkFakeRigidBodyDeactivatorClass;
extern const hkClass hkFixedRigidMotionClass;
extern const hkClass hkGenericConstraintDataClass;
extern const hkClass hkHingeConstraintDataClass;
extern const hkClass hkKeyframedRigidMotionClass;
extern const hkClass hkLimitedHingeConstraintDataClass;
extern const hkClass hkLinearParametricCurveClass;
extern const hkClass hkMalleableConstraintDataClass;
extern const hkClass hkPhysicsSystemClass;
extern const hkClass hkPointToPathConstraintDataClass;
extern const hkClass hkPointToPlaneConstraintDataClass;
extern const hkClass hkPositionConstraintMotorClass;
extern const hkClass hkPoweredHingeConstraintDataClass;
extern const hkClass hkPrismaticConstraintDataClass;
extern const hkClass hkRigidBodyClass;
extern const hkClass hkSimpleShapePhantomClass;
extern const hkClass hkSpatialRigidBodyDeactivatorClass;
extern const hkClass hkSphereMotionClass;
extern const hkClass hkSpringDamperConstraintMotorClass;
extern const hkClass hkStabilizedBoxMotionClass;
extern const hkClass hkStabilizedSphereMotionClass;
extern const hkClass hkStiffSpringConstraintDataClass;
extern const hkClass hkVelocityConstraintMotorClass;
extern const hkClass hkWheelConstraintDataClass;
extern const hkClass hkWorldCinfoClass;
extern const hkClass hkAngularDashpotActionClass;
extern const hkClass hkConstrainedSystemFilterClass;
extern const hkClass hkDashpotActionClass;
extern const hkClass hkDisableEntityCollisionFilterClass;
extern const hkClass hkGroupCollisionFilterClass;
extern const hkClass hkMotorActionClass;
extern const hkClass hkMouseSpringActionClass;
extern const hkClass hkPairwiseCollisionFilterClass;
extern const hkClass hkPhysicsDataClass;
extern const hkClass hkReorientActionClass;
extern const hkClass hkSerializedDisplayMarkerClass;
extern const hkClass hkSerializedDisplayMarkerListClass;
extern const hkClass hkSerializedDisplayRbTransformsClass;
extern const hkClass hkSpringActionClass;
extern const hkClass hkMoppCodeClass;
extern const hkClass hkPoweredRagdollConstraintDataClass;
extern const hkClass hkRagdollConstraintDataClass;
extern const hkClass hkClassClass;
extern const hkClass hkClassEnumClass;
extern const hkClass hkClassMemberClass;
extern const hkClass hkRootLevelContainerClass;
extern const hkClass hkCdBodyClass;
extern const hkClass hkCollidableClass;
extern const hkClass hkMeshMaterialClass;
extern const hkClass hkShapeRayCastInputClass;
extern const hkClass hkStorageMeshShapeSubpartStorageClass;
extern const hkClass hkTypedBroadPhaseHandleClass;
extern const hkClass hkConstraintInfoClass;
extern const hkClass hkGenericConstraintDataSchemeClass;
extern const hkClass hkMaterialClass;
extern const hkClass hkPropertyClass;
extern const hkClass hkPropertyValueClass;
extern const hkClass hkCharacterProxyCinfoClass;
extern const hkClass hkBroadPhaseHandleClass;
extern const hkClass hkLinkedCollidableClass;
extern const hkTypeInfo hkBoxShapeTypeInfo;
extern const hkTypeInfo hkBvShapeTypeInfo;
extern const hkTypeInfo hkCapsuleShapeTypeInfo;
extern const hkTypeInfo hkCollisionFilterListTypeInfo;
extern const hkTypeInfo hkConvexListShapeTypeInfo;
extern const hkTypeInfo hkConvexPieceMeshShapeTypeInfo;
extern const hkTypeInfo hkConvexTransformShapeTypeInfo;
extern const hkTypeInfo hkConvexTranslateShapeTypeInfo;
extern const hkTypeInfo hkConvexVerticesShapeTypeInfo;
extern const hkTypeInfo hkCylinderShapeTypeInfo;
extern const hkTypeInfo hkFastMeshShapeTypeInfo;
extern const hkTypeInfo hkGroupFilterTypeInfo;
extern const hkTypeInfo hkListShapeTypeInfo;
extern const hkTypeInfo hkMeshShapeTypeInfo;
extern const hkTypeInfo hkMoppBvTreeShapeTypeInfo;
extern const hkTypeInfo hkMultiRayShapeTypeInfo;
extern const hkTypeInfo hkMultiSphereShapeTypeInfo;
extern const hkTypeInfo hkNullCollisionFilterTypeInfo;
extern const hkTypeInfo hkPlaneShapeTypeInfo;
extern const hkTypeInfo hkSimpleMeshShapeTypeInfo;
extern const hkTypeInfo hkSphereShapeTypeInfo;
extern const hkTypeInfo hkStorageMeshShapeTypeInfo;
extern const hkTypeInfo hkStorageSampledHeightFieldShapeTypeInfo;
extern const hkTypeInfo hkTransformShapeTypeInfo;
extern const hkTypeInfo hkTriSampledHeightFieldBvTreeShapeTypeInfo;
extern const hkTypeInfo hkTriSampledHeightFieldCollectionTypeInfo;
extern const hkTypeInfo hkTriangleShapeTypeInfo;
extern const hkTypeInfo hkAabbPhantomTypeInfo;
extern const hkTypeInfo hkBallAndSocketConstraintDataTypeInfo;
extern const hkTypeInfo hkBoxMotionTypeInfo;
extern const hkTypeInfo hkBreakableConstraintDataTypeInfo;
extern const hkTypeInfo hkCachingShapePhantomTypeInfo;
extern const hkTypeInfo hkConstraintInstanceTypeInfo;
extern const hkTypeInfo hkEntityTypeInfo;
extern const hkTypeInfo hkFakeRigidBodyDeactivatorTypeInfo;
extern const hkTypeInfo hkFixedRigidMotionTypeInfo;
extern const hkTypeInfo hkGenericConstraintDataTypeInfo;
extern const hkTypeInfo hkHingeConstraintDataTypeInfo;
extern const hkTypeInfo hkKeyframedRigidMotionTypeInfo;
extern const hkTypeInfo hkLimitedHingeConstraintDataTypeInfo;
extern const hkTypeInfo hkLinearParametricCurveTypeInfo;
extern const hkTypeInfo hkMalleableConstraintDataTypeInfo;
extern const hkTypeInfo hkPhysicsSystemTypeInfo;
extern const hkTypeInfo hkPointToPathConstraintDataTypeInfo;
extern const hkTypeInfo hkPointToPlaneConstraintDataTypeInfo;
extern const hkTypeInfo hkPositionConstraintMotorTypeInfo;
extern const hkTypeInfo hkPoweredHingeConstraintDataTypeInfo;
extern const hkTypeInfo hkPrismaticConstraintDataTypeInfo;
extern const hkTypeInfo hkRigidBodyTypeInfo;
extern const hkTypeInfo hkSimpleShapePhantomTypeInfo;
extern const hkTypeInfo hkSpatialRigidBodyDeactivatorTypeInfo;
extern const hkTypeInfo hkSphereMotionTypeInfo;
extern const hkTypeInfo hkSpringDamperConstraintMotorTypeInfo;
extern const hkTypeInfo hkStabilizedBoxMotionTypeInfo;
extern const hkTypeInfo hkStabilizedSphereMotionTypeInfo;
extern const hkTypeInfo hkStiffSpringConstraintDataTypeInfo;
extern const hkTypeInfo hkVelocityConstraintMotorTypeInfo;
extern const hkTypeInfo hkWheelConstraintDataTypeInfo;
extern const hkTypeInfo hkWorldCinfoTypeInfo;
extern const hkTypeInfo hkAngularDashpotActionTypeInfo;
extern const hkTypeInfo hkConstrainedSystemFilterTypeInfo;
extern const hkTypeInfo hkDashpotActionTypeInfo;
extern const hkTypeInfo hkDisableEntityCollisionFilterTypeInfo;
extern const hkTypeInfo hkGroupCollisionFilterTypeInfo;
extern const hkTypeInfo hkMotorActionTypeInfo;
extern const hkTypeInfo hkMouseSpringActionTypeInfo;
extern const hkTypeInfo hkPairwiseCollisionFilterTypeInfo;
extern const hkTypeInfo hkPhysicsDataTypeInfo;
extern const hkTypeInfo hkReorientActionTypeInfo;
extern const hkTypeInfo hkSerializedDisplayMarkerTypeInfo;
extern const hkTypeInfo hkSerializedDisplayMarkerListTypeInfo;
extern const hkTypeInfo hkSerializedDisplayRbTransformsTypeInfo;
extern const hkTypeInfo hkSpringActionTypeInfo;
extern const hkTypeInfo hkMoppCodeTypeInfo;
extern const hkTypeInfo hkPoweredRagdollConstraintDataTypeInfo;
extern const hkTypeInfo hkRagdollConstraintDataTypeInfo;

// GLOBAL PC1.2.1 0x00A9AA48 XB1.2.1 ? PC1.2 0x00A7E938 PC1.1 0x00A5BAC8 PC1.0 0x00A4AED0 XB1.0 ?. Name src: OR PDB
const hkClass* const hkBuiltinTypeRegistry::StaticLinkedClasses[] =
{
	&hkBoxShapeClass,
	&hkBvShapeClass,
	&hkCapsuleShapeClass,
	&hkCollisionFilterListClass,
	&hkConvexListShapeClass,
	&hkConvexPieceMeshShapeClass,
	&hkConvexTransformShapeClass,
	&hkConvexTranslateShapeClass,
	&hkConvexVerticesShapeClass,
	&hkCylinderShapeClass,
	&hkFastMeshShapeClass,
	&hkGroupFilterClass,
	&hkListShapeClass,
	&hkMeshShapeClass,
	&hkMoppBvTreeShapeClass,
	&hkMultiRayShapeClass,
	&hkMultiSphereShapeClass,
	&hkNullCollisionFilterClass,
	&hkPlaneShapeClass,
	&hkSimpleMeshShapeClass,
	&hkSphereShapeClass,
	&hkStorageMeshShapeClass,
	&hkStorageSampledHeightFieldShapeClass,
	&hkTransformShapeClass,
	&hkTriSampledHeightFieldBvTreeShapeClass,
	&hkTriSampledHeightFieldCollectionClass,
	&hkTriangleShapeClass,
	&hkAabbPhantomClass,
	&hkBallAndSocketConstraintDataClass,
	&hkBoxMotionClass,
	&hkBreakableConstraintDataClass,
	&hkCachingShapePhantomClass,
	&hkConstraintInstanceClass,
	&hkEntityClass,
	&hkFakeRigidBodyDeactivatorClass,
	&hkFixedRigidMotionClass,
	&hkGenericConstraintDataClass,
	&hkHingeConstraintDataClass,
	&hkKeyframedRigidMotionClass,
	&hkLimitedHingeConstraintDataClass,
	&hkLinearParametricCurveClass,
	&hkMalleableConstraintDataClass,
	&hkPhysicsSystemClass,
	&hkPointToPathConstraintDataClass,
	&hkPointToPlaneConstraintDataClass,
	&hkPositionConstraintMotorClass,
	&hkPoweredHingeConstraintDataClass,
	&hkPrismaticConstraintDataClass,
	&hkRigidBodyClass,
	&hkSimpleShapePhantomClass,
	&hkSpatialRigidBodyDeactivatorClass,
	&hkSphereMotionClass,
	&hkSpringDamperConstraintMotorClass,
	&hkStabilizedBoxMotionClass,
	&hkStabilizedSphereMotionClass,
	&hkStiffSpringConstraintDataClass,
	&hkVelocityConstraintMotorClass,
	&hkWheelConstraintDataClass,
	&hkWorldCinfoClass,
	&hkAngularDashpotActionClass,
	&hkConstrainedSystemFilterClass,
	&hkDashpotActionClass,
	&hkDisableEntityCollisionFilterClass,
	&hkGroupCollisionFilterClass,
	&hkMotorActionClass,
	&hkMouseSpringActionClass,
	&hkPairwiseCollisionFilterClass,
	&hkPhysicsDataClass,
	&hkReorientActionClass,
	&hkSerializedDisplayMarkerClass,
	&hkSerializedDisplayMarkerListClass,
	&hkSerializedDisplayRbTransformsClass,
	&hkSpringActionClass,
	&hkMoppCodeClass,
	&hkPoweredRagdollConstraintDataClass,
	&hkRagdollConstraintDataClass,
	&hkClassClass,
	&hkClassEnumClass,
	&hkClassMemberClass,
	&hkRootLevelContainerClass,
	&hkCdBodyClass,
	&hkCollidableClass,
	&hkMeshMaterialClass,
	&hkShapeRayCastInputClass,
	&hkStorageMeshShapeSubpartStorageClass,
	&hkTypedBroadPhaseHandleClass,
	&hkConstraintInfoClass,
	&hkGenericConstraintDataSchemeClass,
	&hkMaterialClass,
	&hkPropertyClass,
	&hkPropertyValueClass,
	&hkCharacterProxyCinfoClass,
	&hkBroadPhaseHandleClass,
	&hkLinkedCollidableClass,
	HK_NULL
};

// GLOBAL PC1.2.1 0x00A9A910 XB1.2.1 ? PC1.2 0x00A7E800 PC1.1 0x00A5B990 PC1.0 0x00A4AD98 XB1.0 ?. Name src: OR PDB
const hkTypeInfo* const hkBuiltinTypeRegistry::StaticLinkedTypeInfos[] =
{
	&hkBoxShapeTypeInfo,
	&hkBvShapeTypeInfo,
	&hkCapsuleShapeTypeInfo,
	&hkCollisionFilterListTypeInfo,
	&hkConvexListShapeTypeInfo,
	&hkConvexPieceMeshShapeTypeInfo,
	&hkConvexTransformShapeTypeInfo,
	&hkConvexTranslateShapeTypeInfo,
	&hkConvexVerticesShapeTypeInfo,
	&hkCylinderShapeTypeInfo,
	&hkFastMeshShapeTypeInfo,
	&hkGroupFilterTypeInfo,
	&hkListShapeTypeInfo,
	&hkMeshShapeTypeInfo,
	&hkMoppBvTreeShapeTypeInfo,
	&hkMultiRayShapeTypeInfo,
	&hkMultiSphereShapeTypeInfo,
	&hkNullCollisionFilterTypeInfo,
	&hkPlaneShapeTypeInfo,
	&hkSimpleMeshShapeTypeInfo,
	&hkSphereShapeTypeInfo,
	&hkStorageMeshShapeTypeInfo,
	&hkStorageSampledHeightFieldShapeTypeInfo,
	&hkTransformShapeTypeInfo,
	&hkTriSampledHeightFieldBvTreeShapeTypeInfo,
	&hkTriSampledHeightFieldCollectionTypeInfo,
	&hkTriangleShapeTypeInfo,
	&hkAabbPhantomTypeInfo,
	&hkBallAndSocketConstraintDataTypeInfo,
	&hkBoxMotionTypeInfo,
	&hkBreakableConstraintDataTypeInfo,
	&hkCachingShapePhantomTypeInfo,
	&hkConstraintInstanceTypeInfo,
	&hkEntityTypeInfo,
	&hkFakeRigidBodyDeactivatorTypeInfo,
	&hkFixedRigidMotionTypeInfo,
	&hkGenericConstraintDataTypeInfo,
	&hkHingeConstraintDataTypeInfo,
	&hkKeyframedRigidMotionTypeInfo,
	&hkLimitedHingeConstraintDataTypeInfo,
	&hkLinearParametricCurveTypeInfo,
	&hkMalleableConstraintDataTypeInfo,
	&hkPhysicsSystemTypeInfo,
	&hkPointToPathConstraintDataTypeInfo,
	&hkPointToPlaneConstraintDataTypeInfo,
	&hkPositionConstraintMotorTypeInfo,
	&hkPoweredHingeConstraintDataTypeInfo,
	&hkPrismaticConstraintDataTypeInfo,
	&hkRigidBodyTypeInfo,
	&hkSimpleShapePhantomTypeInfo,
	&hkSpatialRigidBodyDeactivatorTypeInfo,
	&hkSphereMotionTypeInfo,
	&hkSpringDamperConstraintMotorTypeInfo,
	&hkStabilizedBoxMotionTypeInfo,
	&hkStabilizedSphereMotionTypeInfo,
	&hkStiffSpringConstraintDataTypeInfo,
	&hkVelocityConstraintMotorTypeInfo,
	&hkWheelConstraintDataTypeInfo,
	&hkWorldCinfoTypeInfo,
	&hkAngularDashpotActionTypeInfo,
	&hkConstrainedSystemFilterTypeInfo,
	&hkDashpotActionTypeInfo,
	&hkDisableEntityCollisionFilterTypeInfo,
	&hkGroupCollisionFilterTypeInfo,
	&hkMotorActionTypeInfo,
	&hkMouseSpringActionTypeInfo,
	&hkPairwiseCollisionFilterTypeInfo,
	&hkPhysicsDataTypeInfo,
	&hkReorientActionTypeInfo,
	&hkSerializedDisplayMarkerTypeInfo,
	&hkSerializedDisplayMarkerListTypeInfo,
	&hkSerializedDisplayRbTransformsTypeInfo,
	&hkSpringActionTypeInfo,
	&hkMoppCodeTypeInfo,
	&hkPoweredRagdollConstraintDataTypeInfo,
	&hkRagdollConstraintDataTypeInfo,
	HK_NULL
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00942FF0 XB1.2.1 ? PC1.2 F0x0079B380 PC1.1 F0x00835F90 PC1.0 F0x00835E90 XB1.0 ?.
// FUNCTION PC1.2.1 0x00942F20 XB1.2.1 0x8286DB38 PC1.2 0x0079B2B0 PC1.1 0x00835EC0 PC1.0 0x00835DC0 XB1.0 ?.
void hkClassNameRegistry::registerClass(const hkClass* klass, const char* name)
{
	m_map.insert(const_cast<char*>(name ? name : klass->getName()), reinterpret_cast<hkUlong>(klass));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00942F50 XB1.2.1 0x8286DB98 PC1.2 0x0079B2E0 PC1.1 0x00835EF0 PC1.0 0x00835DF0 XB1.0 ?.
const hkClass* hkClassNameRegistry::getClassByName(const char* className) const
{
	return reinterpret_cast<const hkClass*>(m_map.getWithDefault(const_cast<char*>(className), 0));
}

// FUNCTION PC1.2.1 0x00943170 XB1.2.1 0x8286DF30 PC1.2 0x0079B500 PC1.1 0x00836110 PC1.0 0x00836010 XB1.0 ?.

// FUNCTION PC1.2.1 0x00943030 XB1.2.1 0x8286DCA0 PC1.2 0x0079B3C0 PC1.1 0x00835FD0 PC1.0 0x00835ED0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00533D50 XB1.2.1 ? PC1.2 0x00533C10 PC1.1 0x005287C0 PC1.0 0x00528CF0 XB1.0 ?.

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00943210 XB1.2.1 0x8286DF98 PC1.2 0x0079B5A0 PC1.1 0x008361B0 PC1.0 0x008360B0 XB1.0 ?.
hkReferencedObject* HK_CALL hkBuiltinTypeRegistrycreate()
{
    return new hkBuiltinTypeRegistry();
}

// GLOBAL PC1.2.1 0x00BA94BC XB1.2.1 0x82AED968 PC1.2 0x00B9DEBC PC1.1 0x00B68728 PC1.0 0x00B4EAA8 XB1.0 ? hkSingleton<hkBuiltinTypeRegistry>::s_instance. Name src: OR PDB
template<> hkBuiltinTypeRegistry* hkSingleton<hkBuiltinTypeRegistry>::s_instance = HK_NULL;

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A15980 XB1.2.1 0x82A15960 PC1.2 0x00A03B20 PC1.1 0x009ED8C0 PC1.0 0x009DC270 XB1.0 ?.
static hkSingletonInitNode hkSingletonRegisterhkBuiltinTypeRegistry(&hkBuiltinTypeRegistrycreate, (void**)&hkSingleton<hkBuiltinTypeRegistry>::s_instance);

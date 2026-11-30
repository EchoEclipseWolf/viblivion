// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWorldConstraintUtil.obj).
// ?removeConstraint@..., ?getConstraint@...). Name src: TDU PDB ?addConstraint@hkWorldConstraintUtil@@SAX.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_HKWORLDCONSTRAINTUTIL_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_HKWORLDCONSTRAINTUTIL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkConstraintInstance;
class hkEntity;
class hkWorld;

// Type location src: TDU PDB.
// CLASS hkWorldConstraintUtil. Name src: TDU PDB
class hkWorldConstraintUtil
{
public:
	// Name src: TDU PDB; body from Havok 5.1 donor hkpWorldConstraintUtil::addConstraint (3.x: no atoms/modifiers).
	// FUNCTION PC1.2.1 0x0091EF50 XB1.2.1 0x82846180 PC1.2 0x00777250 PC1.1 0x00810C60 PC1.0 0x00810B90 XB1.0 ?.
	static void HK_CALL addConstraint(hkWorld* world, hkConstraintInstance* constraint);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091ED30 XB1.2.1 0x82845EA8 PC1.2 0x00777030 PC1.1 0x00810A40 PC1.0 0x00810970 XB1.0 ?.
	static void HK_CALL removeConstraint(hkConstraintInstance* constraint);
	static hkConstraintInstance* HK_CALL getConstraint(const hkEntity* entityA, const hkEntity* entityB);
};

#endif

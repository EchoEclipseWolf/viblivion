// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/actions/angulardashpot/hkAngularDashpotAction.h).
#ifndef HK_UTILITIES2_ANGULAR_DASHPOT_ACTION_H
#define HK_UTILITIES2_ANGULAR_DASHPOT_ACTION_H

#include <hkdynamics/action/hkBinaryAction.h>

class hkRigidBody;

// Type location src: TDU PDB.
class hkAngularDashpotAction : public hkBinaryAction
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x00910240 XB1.2.1 ? PC1.2 F0x007684C0 PC1.1 F0x00802170 PC1.0 F0x00801FF0 XB1.0 ?.
	hkAngularDashpotAction(hkRigidBody* entityA = HK_NULL, hkRigidBody* entityB = HK_NULL, hkUint32 userData = 0);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkAngularDashpotAction(hkFinishLoadedObjectFlag flag) : hkBinaryAction(flag) {}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0090FE40 XB1.2.1 0x82833D48 PC1.2 0x007680C0 PC1.1 0x00801D70 PC1.0 0x00801BF0 XB1.0 ?.
	virtual void applyAction(const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0090FFD0 XB1.2.1 0x82833F68 PC1.2 0x00768250 PC1.1 0x00801F00 PC1.0 0x00801D80 XB1.0 ?.
	virtual hkAction* clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms);

	hkQuaternion m_rotation;  // Name src: OR PDB
	hkReal m_strength;  // Name src: OR PDB
	hkReal m_damping;  // Name src: OR PDB
public:
public:
public:
	hkReal getStrength() const;
public:
	void setStrength(hkReal);
public:
	hkReal getDamping() const;
public:
	void setDamping(hkReal);
};

HK_COMPILE_TIME_ASSERT(sizeof(hkAngularDashpotAction) == 0x40);

#endif

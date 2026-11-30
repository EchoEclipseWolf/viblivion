// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkReorientAction.obj).
#ifndef HK_UTILITIES2_REORIENT_ACTION_H
#define HK_UTILITIES2_REORIENT_ACTION_H

#include <hkdynamics/action/hkUnaryAction.h>

class hkRigidBody;

// Type location src: TDU PDB.
class hkReorientAction : public hkUnaryAction
{
public:
	// FUNCTION PC1.2.1 F0x008B8AB0 XB1.2.1 ? PC1.2 F0x0077F1B0 PC1.1 F0x00813A40 PC1.0 F0x0076E270 XB1.0 ?.
	hkReorientAction(hkRigidBody* body, const hkVector4& rotationAxis, const hkVector4& upAxis, hkReal strength = 0.5f, hkReal damping = 0.1f);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReorientAction(hkFinishLoadedObjectFlag flag) : hkUnaryAction(flag) {}

	// Name src: TDU PDB; body from 5.1 donor hkpReorientAction::applyAction.
	// FUNCTION PC1.2.1 0x00926EC0 XB1.2.1 ? PC1.2 0x0077F1E0 PC1.1 0x00813A70 PC1.0 0x008139A0 XB1.0 ?.
	virtual void applyAction(const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00927310 XB1.2.1 ? PC1.2 0x0077F630 PC1.1 0x00813EC0 PC1.0 0x00813DF0 XB1.0 ?.
	virtual hkAction* clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms);

	hkVector4 m_rotationAxis;  // Name src: inferred
	hkVector4 m_upAxis;  // Name src: inferred
	hkReal m_strength;  // Name src: inferred
	hkReal m_damping;  // Name src: inferred
};

#endif

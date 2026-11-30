// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/mousespring/hkMouseSpringAction.h).
#ifndef HK_UTILITIES2_MOUSE_SPRING_ACTION_H
#define HK_UTILITIES2_MOUSE_SPRING_ACTION_H

#include <hkdynamics/action/hkUnaryAction.h>

class hkRigidBody;

// Type location src: TDU PDB.
class hkMouseSpringAction : public hkUnaryAction
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
	// FUNCTION PC1.2.1 0x008B8970 XB1.2.1 0x827C8178 PC1.2 0x00710D20 PC1.1 0x0076DE40 PC1.0 0x0076E140 XB1.0 ?.
	hkMouseSpringAction(hkRigidBody* rb = HK_NULL);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008B89C0 XB1.2.1 0x827C8208 PC1.2 0x00710D70 PC1.1 0x0076DE90 PC1.0 0x0076E190 XB1.0 ?.
	hkMouseSpringAction(const hkVector4& positionInRbLocal, const hkVector4& mousePositionInWorld, hkReal springDamping,
		hkReal springElasticity, hkReal objectDamping, hkRigidBody* rb);
	// The reflection finish constructor re-runs the plain hkUnaryAction constructor.
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkMouseSpringAction(hkFinishLoadedObjectFlag flag) : hkUnaryAction(HK_NULL, 0) {}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008B8A10 XB1.2.1 ? PC1.2 0x00710DC0 PC1.1 0x0076DEE0 PC1.0 0x0076E1E0 XB1.0 ?.
	void setMousePosition(const hkVector4& mousePositionInWorld);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008B8A80 XB1.2.1 0x827C83E8 PC1.2 0x00710E30 PC1.1 0x0076DF50 PC1.0 0x0061BD20 XB1.0 ?.
	void setMaxRelativeForce(hkReal newMax);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008B8A90 XB1.2.1 0x827C83F0 PC1.2 0x00710E40 PC1.1 0x0076DF60 PC1.0 0x0076E250 XB1.0 ?.
	virtual void entityRemovedCallback(hkEntity* entity);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008B8B60 XB1.2.1 0x827C84F8 PC1.2 0x00710EE0 PC1.1 0x0076E000 PC1.0 0x0076E320 XB1.0 ?.
	virtual void applyAction(const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008B8AE0 XB1.2.1 0x827C8428 PC1.2 0x00710E60 PC1.1 0x0076DF80 PC1.0 0x0076E2A0 XB1.0 ?.
	virtual hkAction* clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms);

	hkVector4 m_positionInRbLocal;  // Name src: OR PDB
	hkVector4 m_mousePositionInWorld;  // Name src: OR PDB
	hkReal m_springDamping;  // Name src: OR PDB
	hkReal m_springElasticity;  // Name src: OR PDB
	hkReal m_maxRelativeForce;  // Name src: OR PDB
	hkReal m_objectDamping;  // Name src: OR PDB
};

HK_COMPILE_TIME_ASSERT(sizeof(hkMouseSpringAction) == 0x50);

#endif

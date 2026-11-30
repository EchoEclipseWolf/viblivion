// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/actions/motor/hkMotorAction.h).
#ifndef HK_UTILITIES2_MOTOR_ACTION_H
#define HK_UTILITIES2_MOTOR_ACTION_H

#include <hkdynamics/action/hkUnaryAction.h>

class hkRigidBody;

// Type location src: TDU PDB.
class hkMotorAction : public hkUnaryAction
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkMotorAction;
public:
	// FUNCTION PC1.2.1 0x008BE730 XB1.2.1 0x827D00E0 PC1.2 0x00716A50 PC1.1 0x0078FA20 PC1.0 0x0078FC90 XB1.0 ?.
	hkMotorAction(hkRigidBody* body = HK_NULL, const hkVector4& axis = hkVector4::getZero(), hkReal spinRate = 0.0f, hkReal gain = 2.0f);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	hkMotorAction(hkFinishLoadedObjectFlag flag);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00910330 XB1.2.1 ? PC1.2 0x007685B0 PC1.1 0x00802260 PC1.0 0x008020E0 XB1.0 ?.
	virtual void applyAction(const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00910410 XB1.2.1 0x82834508 PC1.2 0x00768690 PC1.1 0x00802340 PC1.0 0x008021C0 XB1.0 ?.
	virtual hkAction* clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const hkVector4& getAxis() const { return m_axis; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal getSpinRate() const { return m_spinRate; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setSpinRate(hkReal r) { m_spinRate = r; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal getGain() const { return m_gain; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setGain(hkReal g) { m_gain = g; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkBool isActive() const { return m_active; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setActivation(hkBool b) { m_active = b; }

protected:
	hkVector4 m_axis;  // Name src: OR PDB
	hkReal m_spinRate;  // Name src: OR PDB
	hkReal m_gain;  // Name src: OR PDB
	hkBool m_active;  // Name src: OR PDB
public:
};

// FUNCTION PC1.2.1 0x008BE730 XB1.2.1 0x827D00E0 PC1.2 0x00716A50 PC1.1 0x0078FA20 PC1.0 0x0078FC90 XB1.0 ?.
inline hkMotorAction::hkMotorAction(hkRigidBody* body, const hkVector4& axis, hkReal spinRate, hkReal gain)
	: hkUnaryAction(reinterpret_cast<hkEntity*>(body)), m_axis(axis), m_spinRate(spinRate), m_gain(gain), m_active(true)
{
	m_axis.normalizeWithLength4();
}

// FUNCTION PC1.2.1 0x008BEA80 XB1.2.1 ? PC1.2 0x00716DD0 PC1.1 0x0078FD30 PC1.0 0x0078FFC0 XB1.0 ?.

#include <hkutilities/actions/motor/hkMotorAction.inl>

#endif

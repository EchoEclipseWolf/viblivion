// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/actions/Dashpot/hkDashpotAction.h).
#ifndef HK_UTILITIES2_DASHPOT_ACTION_H
#define HK_UTILITIES2_DASHPOT_ACTION_H

#include <hkdynamics/action/hkBinaryAction.h>

class hkRigidBody;

// Type location src: TDU PDB.
class hkDashpotAction : public hkBinaryAction
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class bhkDashpotAction;
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x00910240 XB1.2.1 ? PC1.2 F0x007684C0 PC1.1 F0x00802170 PC1.0 F0x00801FF0 XB1.0 ?.
	hkDashpotAction(hkRigidBody* entityA = HK_NULL, hkRigidBody* entityB = HK_NULL, hkUint32 userData = 0);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkDashpotAction(hkFinishLoadedObjectFlag flag) : hkBinaryAction(flag) {}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00910090 XB1.2.1 0x82834090 PC1.2 0x00768310 PC1.1 0x00801FC0 PC1.0 0x00801E40 XB1.0 ?.
	virtual void applyAction(const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x00910290 XB1.2.1 0x828342C8 PC1.2 0x00768510 PC1.1 0x008021C0 PC1.0 0x00802040 XB1.0 ?.
	virtual hkAction* clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setPoints(const hkVector4& pointA, const hkVector4& pointB);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void getPoints(hkVector4& pointA, hkVector4& pointB);

protected:
	hkVector4 m_point[2];  // Name src: OR PDB
	hkReal m_strength;  // Name src: OR PDB
	hkReal m_damping;  // Name src: OR PDB
	hkVector4 m_impulse;  // Name src: OR PDB
public:
	void setInWorldSpace(const hkVector4&, const hkVector4&);
public:
	void setInBodySpace(const hkVector4&, const hkVector4&);
public:
public:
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
public:
};

#include <hkutilities/actions/dashpot/hkDashpotAction.inl>

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/actions/spring/hkSpringAction.h).
#ifndef HK_UTILITIES2_SPRING_ACTION_H
#define HK_UTILITIES2_SPRING_ACTION_H

#include <hkdynamics/action/hkBinaryAction.h>

class hkRigidBody;

// Type location src: TDU PDB.
class hkSpringAction : public hkBinaryAction
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0090FA70 XB1.2.1 0x82833848 PC1.2 0x00767CF0 PC1.1 0x008019A0 PC1.0 0x00801820 XB1.0 ?.
	hkSpringAction(hkRigidBody* entityA = HK_NULL, hkRigidBody* entityB = HK_NULL, hkUint32 userData = 0);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSpringAction(hkFinishLoadedObjectFlag flag) : hkBinaryAction(flag) {}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0090FB60 XB1.2.1 0x82833968 PC1.2 0x00767DE0 PC1.1 0x00801A90 PC1.0 0x00801910 XB1.0 ?.
	virtual void applyAction(const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0090FD50 XB1.2.1 0x82833BE0 PC1.2 0x00767FD0 PC1.1 0x00801C80 PC1.0 0x00801B00 XB1.0 ?.
	virtual hkAction* clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0090FAC0 XB1.2.1 0x828338B8 PC1.2 0x00767D40 PC1.1 0x008019F0 PC1.0 0x00801870 XB1.0 ?.
	void setPositionsInBodySpace(const hkVector4& pivotA, const hkVector4& pivotB);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const hkVector4& getLastForce();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal getRestLength();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setRestLength(hkReal restLength);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal getStrength();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setStrength(hkReal strength);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal getDamping();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setDamping(hkReal damping);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const hkVector4& getPositionAinA();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const hkVector4& getPositionBinB();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	inline void setOnCompression(hkBool onCompression);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	inline hkBool getOnCompression();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	inline void setOnExtension(hkBool onExtension);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	inline hkBool getOnExtension();

	hkVector4 m_lastForce;  // Name src: OR PDB
	hkVector4 m_positionAinA;  // Name src: OR PDB
	hkVector4 m_positionBinB;  // Name src: OR PDB
	hkReal m_restLength;  // Name src: OR PDB
	hkReal m_strength;  // Name src: OR PDB
	hkReal m_damping;  // Name src: OR PDB
	hkBool m_onCompression;  // Name src: OR PDB
	hkBool m_onExtension;  // Name src: OR PDB
public:
public:
public:
};

HK_COMPILE_TIME_ASSERT(sizeof(hkSpringAction) == 0x60);

#include <hkutilities/actions/spring/hkSpringAction.inl>

#endif

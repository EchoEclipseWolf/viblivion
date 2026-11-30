// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkconstraintsolver/accumulator/hkRigidAccumulator.h).
#ifndef HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_ACCUMULATOR_HKRIGIDACCUMULATOR_H
#define HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_ACCUMULATOR_HKRIGIDACCUMULATOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkconstraintsolver/accumulator/hkVelocityAccumulator.h>

// Type location src: TDU PDB.
// CLASS hkRigidAccumulator. Name src: TDU PDB
class hkRigidAccumulator : public hkVelocityAccumulator
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getCenterOfMassInWorld() const { return m_scratch0; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkVector4& getCenterOfMassInWorld() { return m_scratch0; }
    const hkVector4& getSumLinearVel() const;
    hkVector4& getSumLinearVel();
    const hkVector4& getSumAngularVel() const;
    hkVector4& getSumAngularVel();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkRotation& getCoreFromWorldMatrix() const { return *reinterpret_cast<const hkRotation*>(&m_scratch1); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkRotation& getCoreFromWorldMatrix() { return *reinterpret_cast<hkRotation*>(&m_scratch1); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setFixed();
    hkRigidAccumulator();
    unsigned int m_deactivationCounter;  // +0x4. Name src: TDU PDB
    unsigned int m_deactivationClass;  // +0x8. Name src: TDU PDB
    hkBool m_matrixIsIdentity;  // +0xC. Name src: TDU PDB
    hkVector4 m_linearVel;  // +0x10. Name src: TDU PDB
    hkVector4 m_angularVel;  // +0x20. Name src: TDU PDB
    hkVector4 m_invMasses;  // +0x30. Name src: TDU PDB
    hkVector4 m_scratch0;  // +0x40. Name src: TDU PDB
    hkVector4 m_scratch1;  // +0x50. Name src: TDU PDB
    hkVector4 m_scratch2;  // +0x60. Name src: TDU PDB
    hkVector4 m_scratch3;  // +0x70. Name src: TDU PDB
};


// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkRigidAccumulator::setFixed()
{
    m_type = HK_KEYFRAMED_RIGID_BODY;
    m_invMasses.setZero4();
    m_linearVel.setZero4();
    m_angularVel.setZero4();
    m_scratch0.setZero4();
    getCoreFromWorldMatrix().setZero();  // Scratch1..3 through the rotation view: the game store schedule.
}

#endif

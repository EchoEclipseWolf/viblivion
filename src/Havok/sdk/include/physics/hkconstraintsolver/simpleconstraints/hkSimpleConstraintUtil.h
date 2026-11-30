// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkconstraintsolver/hkSimpleConstraintUtil.obj).
#ifndef HK_CONSTRAINTSOLVER_SIMPLECONSTRAINTS_HKSIMPLECONSTRAINTUTIL_H
#define HK_CONSTRAINTSOLVER_SIMPLECONSTRAINTS_HKSIMPLECONSTRAINTUTIL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkRotation.h>

/* linear and angular velocity of one body */
// Type location src: inferred.
struct hkBodyVelocity
{
    hkVector4 m_linear;  // +0x00. Name src: inferred
    hkVector4 m_angular;  // +0x10. Name src: inferred
};

// The per-pair data hkSimpleConstraintUtil_InitInfo precomputes.
// Type location src: inferred.
class hkSimpleConstraintInfo
{
public:
    // Type location src: inferred.
    struct BodyInfo
    {
        hkRotation m_jacT;  // +0x00. Name src: FNV PDB
        hkMatrix3 m_invIjac;  // +0x30 impulse (constraint frame) to angular velocity change. Name src: FNV PDB
        hkReal m_invMass;  // +0x60. Name src: inferred
        hkReal m_mass;  // +0x64. Name src: FNV PDB
    };
    BodyInfo m_bodyInfo[2];  // +0x00, +0x70. Name src: inferred
    hkRotation m_base;  // +0xE0 (maps a constraint-frame impulse to world space). Name src: inferred
    hkMatrix3 m_invMassMatrix;  // +0x110. Name src: inferred
    hkMatrix3 m_massMatrix;  // +0x140. Name src: inferred
    // Name src: TDU PDB; body: 5.1 hkpSimpleConstraintUtil.h (getMass00).
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkReal& getInvDetM00() { return m_invMassMatrix.getColumn(0)(3); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkReal getInvDetM00() const { return m_invMassMatrix.getColumn(0)(3); }
    // Name src: TDU PDB; body: 5.1 hkpSimpleConstraintUtil.h.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkReal& getInvDetM12() { return m_invMassMatrix.getColumn(1)(3); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkReal getInvDetM12() const { return m_invMassMatrix.getColumn(1)(3); }
};


/* applies an impulse given in the constraint frame (m_base maps it to world space) to both bodies; clears the w lanes */
// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x0094FA50 XB1.2.1 ? PC1.2 0x007A7DF0 PC1.1 0x00843010 PC1.0 0x00842F10 XB1.0 ?.
void HK_CALL hkSimpleConstraintUtil_applyImpulse(const hkSimpleConstraintInfo& info, const hkVector4& impulse, hkBodyVelocity& velA, hkBodyVelocity& velB);

// Per-body input of hkSimpleConstraintUtil_InitInfo.
// Type location src: inferred.
struct hkSimpleConstraintInfoInitInput
{
    hkVector4 m_massRelPos;  // +0x00. Name src: inferred
    hkMatrix3 m_invInertia;  // +0x10. Name src: inferred
    hkReal m_invMass;        // +0x40. Name src: inferred
};

/* precomputes the jacobians, the inverse mass matrix and its inverse for the two bodies in the constraint frame base */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094F6B0 XB1.2.1 0x8287CE50 PC1.2 0x007A7A50 PC1.1 0x00842C70 PC1.0 0x00842B70 XB1.0 ?.
void HK_CALL hkSimpleConstraintUtil_InitInfo(const hkSimpleConstraintInfoInitInput& bodyA, const hkSimpleConstraintInfoInitInput& bodyB, const hkMatrix3& base, hkSimpleConstraintInfo& info);

struct hkSimpleConstraintUtilCollideParams;  /* hkdynamics/collide/response/simple/hkSimpleCollisionResponse.h */

/* relative velocity of the two bodies in the constraint frame */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094FB80 XB1.2.1 0x8287D2B8 PC1.2 0x007A7F20 PC1.1 0x00843140 PC1.0 0x00843040 XB1.0 ?.
void HK_CALL hkSimpleConstraintUtil_getPointVelocity(const hkSimpleConstraintInfo& info, hkBodyVelocity& velA, hkBodyVelocity& velB, hkVector4& out);
/* solves one contact with friction and applies the impulse; returns the normal impulse */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094FC90 XB1.2.1 0x8287D380 PC1.2 0x007A8030 PC1.1 0x00843250 PC1.0 0x00843150 XB1.0 ?.
hkReal HK_CALL hkSimpleConstraintUtil_Collide(const hkSimpleConstraintInfo& info, hkSimpleConstraintUtilCollideParams& params, hkBodyVelocity& velA, hkBodyVelocity& velB);

#endif

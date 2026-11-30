// File src: inferred.
// Schemas. (hkVelocityAccumulator*, hkVelocityAccumulator*, hkJacobianElement*, hkSolverResults*, int); The x86 3.1
// record layout comes from the TOI walker and the 1d builders: every schema starts with a type byte, its size and the
// jacobian kind (Godfather setType(SchemaType, int, JacobianType)), written as one dword. The concrete schemas are
// the Godfather classes with their 3.1 x86 fields; member names follow the init* parameters. Name src: Godfather PDB
// getSchemaSize / setType and hkJacobianHeaderSchema::initHeader.
#ifndef HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_JACOBIAN_HKJACOBIANSCHEMA_H
#define HK_SDK_PHYSICS_HKCONSTRAINTSOLVER_JACOBIAN_HKJACOBIANSCHEMA_H
#include <hkbase/hkBase.h>
#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>

class hkJacobianElement;
class hkSolverResults;

// Type location src: TDU PDB.
// CLASS hkJacobianSchema. Name src: Godfather PDB
class hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getSchemaType() const { return m_schemaType; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getSchemaSize() const { return m_schemaSize; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getJacobianType() const { return m_jacobianType; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setType(int schemaType, int schemaSize, int jacobianType)
    {
#if HK_ENDIAN_BIG
        /* bytes in memory order: type, size, jacobian kind */
        *reinterpret_cast<hkUint32*>(this) = (hkUint32(schemaType) << 24) | (hkUint32(schemaSize) << 16) | (hkUint32(jacobianType) << 8);
#else
        hkUint32 header = (hkUint32(jacobianType) << 8) | hkUint32(schemaSize);
        *reinterpret_cast<hkUint32*>(this) = (header << 8) | hkUint32(schemaType);
#endif
    }

    signed char m_schemaType;     // +0x0. Name src: inferred
    unsigned char m_schemaSize;   // +0x1. Name src: inferred
    signed char m_jacobianType;   // +0x2. Name src: inferred
    unsigned char m_padding;      // +0x3. Name src: inferred
};

// Type location src: inferred.
class hkJacobianHeaderSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void initHeader(hkVelocityAccumulator* bodyA, hkVelocityAccumulator* bodyB, hkJacobianElement* jacobians, hkSolverResults* sr, int solverResultStriding)
    {
        setType(0x01, sizeof(hkJacobianHeaderSchema), 1);
        m_bodyA = static_cast<const hkRigidAccumulator*>(bodyA);
        m_solverResults = sr;
        m_bodyB = static_cast<const hkRigidAccumulator*>(bodyB);
        m_solverResultStriding = solverResultStriding;
        m_jacobians = jacobians;
    }
    hkJacobianElement* m_jacobians;        // +0x4. Name src: inferred
    hkSolverResults* m_solverResults;      // +0x8. Name src: inferred
    const hkRigidAccumulator* m_bodyA;     // +0xC. Name src: inferred
    const hkRigidAccumulator* m_bodyB;     // +0x10. Name src: inferred
    int m_solverResultStriding;  // +0x14. Name src: inferred
};

/* schema type 0x0F, jacobian kind 2 (none) */
// Type location src: inferred.
class hkJacobianSetStiffnessDampingSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void initSetStiffnessAndDamping(hkReal tau, hkReal damping) { m_tau = tau; setType(0x0f, sizeof(hkJacobianSetStiffnessDampingSchema), 2); m_damping = damping; }
    hkReal m_tau;      // +0x4. Name src: inferred
    hkReal m_damping;  // +0x8. Name src: inferred
};

/* schema type 0x10, jacobian kind 2 (none) */
// Type location src: inferred.
class hkJacobianRestoreStiffnessDampingSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void initRestoreStiffnessAndDamping() { setType(0x10, sizeof(hkJacobianRestoreStiffnessDampingSchema), 2); }
};

/* schema type 0x04, jacobian kind 4 (hk2AngJacobian) */
// Type location src: inferred.
class hkJacobian1dAngularMotorSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void init1dAngularMotor() { setType(0x04, sizeof(hkJacobian1dAngularMotorSchema), 4); }
    hkReal m_maxImpulse;            // +0x04. Name src: inferred
    hkReal m_minImpulse;            // +0x08. Name src: inferred
    hkReal m_targetVelocity;        // +0x0C. Name src: inferred
    hkReal m_tau;                   // +0x10. Name src: inferred
    hkReal m_damping;               // +0x14. Name src: inferred
    hkUint32 m_onForceExceedFlags;     // +0x18 (hk1dConstraintMotorInfo::m_onForceExceedFlags). Name src: inferred
};

/* schema type 0x05, jacobian kind 3 (hk1Lin2AngJacobian) */
// Type location src: inferred.
class hkJacobian1dLinearMotorSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void init1dLinearMotor() { setType(0x05, sizeof(hkJacobian1dLinearMotorSchema), 3); }
    hkReal m_maxImpulse;            // +0x04. Name src: inferred
    hkReal m_minImpulse;            // +0x08. Name src: inferred
    hkReal m_targetVelocity;        // +0x0C. Name src: inferred
    hkReal m_tau;                   // +0x10. Name src: inferred
    hkReal m_damping;               // +0x14. Name src: inferred
    hkUint32 m_onForceExceedFlags;     // +0x18 (hk1dConstraintMotorInfo::m_onForceExceedFlags). Name src: inferred
};

/* schema type 0x09, jacobian kind 4 (hk2AngJacobian) */
// Type location src: inferred.
class hkJacobian1dAngularFrictionSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void init1dAngularFriction(hkReal maxImpulse) { m_maxImpulse = maxImpulse; setType(0x09, sizeof(hkJacobian1dAngularFrictionSchema), 4); }
    hkReal m_maxImpulse;  // +0x4. Name src: inferred
};

/* schema type 0x06, jacobian kind 3 (hk1Lin2AngJacobian) */
// Type location src: inferred.
class hkJacobian1dFrictionSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void init1dFriction(hkReal maxImpulse) { setType(0x06, sizeof(hkJacobian1dFrictionSchema), 3); m_maxImpulse = maxImpulse; }
    hkReal m_maxImpulse;  // +0x4. Name src: inferred
};

/* schema type 0x0C, jacobian kind 4 (hk2AngJacobian); the 4-byte header only */
// Type location src: inferred.
class hkJacobian1dAngularSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void init1dAngular() { setType(0x0c, sizeof(hkJacobian1dAngularSchema), 4); }
};

/* schema type 0x0D, jacobian kind 3 (hk1Lin2AngJacobian); the 4-byte header only */
// Type location src: inferred.
class hkJacobian1dBilateralSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void init1dBilateral() { setType(0x0d, sizeof(hkJacobian1dBilateralSchema), 3); }
};

/* schema type 0x0B, jacobian kind 3 (hk1Lin2AngJacobian) */
// Type location src: inferred.
class hkJacobian1dLinearLimitsSchema : public hkJacobianSchema
{
public:
    hkReal m_minRhs;  // +0x4
    hkReal m_maxRhs;  // +0x8. Name src: inferred
};

/* schema type 0x0A, jacobian kind 4 (hk2AngJacobian) */
// Type location src: inferred.
class hkJacobian1dAngularLimitsSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void init1dAngularLimits(hkReal minRhs, hkReal maxRhs, hkReal tau) { setType(0x0a, sizeof(hkJacobian1dAngularLimitsSchema), 4); m_minRhs = minRhs; m_maxRhs = maxRhs; m_tau = tau; }
    hkReal m_minRhs;  // +0x4
    hkReal m_maxRhs;  // +0x8. Name src: inferred
    hkReal m_tau;     // +0xC. Name src: inferred
};

// The friction striding int is the hkJacobianHeaderSchema::m_solverResultStriding counterpart.
/* schema type 0x02, jacobian kind 3 (hk1Lin2AngJacobian); the 4-byte header only */
// Type location src: inferred.
class hkJacobianSingleContactSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void initSingleContact() { setType(0x02, sizeof(hkJacobianSingleContactSchema), 3); }
};

/* schema type 0x03, jacobian kind 5 (two hk1Lin2AngJacobian) */
// Type location src: inferred.
class hkJacobianPairContactSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void initPairContact(hkReal invJac01) { setType(0x03, sizeof(hkJacobianPairContactSchema), 5); m_invJac01 = invJac01; }
    hkReal m_invJac01;  // +0x4. Name src: inferred
};

/* schema type 0x07, jacobian kind 5 (two hk1Lin2AngJacobian) */
// Type location src: inferred.
class hkJacobian2dFrictionSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void init2dFriction(hkReal invJac01, hkReal maxImpulse, hkSolverResults* sr, int solverResultStriding) { setType(0x07, sizeof(hkJacobian2dFrictionSchema), 5); m_solverResults = sr; m_invJac01 = invJac01; m_maxImpulse = maxImpulse; m_solverResultStriding = solverResultStriding; }
    hkSolverResults* m_solverResults;  // +0x4. Name src: inferred
    hkReal m_invJac01;                 // +0x8. Name src: inferred
    hkReal m_maxImpulse;               // +0xC. Name src: inferred
    int m_solverResultStriding;        // +0x10. Name src: inferred
};

/* schema type 0x08, jacobian kind 6 (two hk1Lin2AngJacobian + hk2AngJacobian) */
// Type location src: inferred.
class hkJacobian3dFrictionSchema : public hkJacobianSchema
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void initAngular(hkReal contactRadius) { setType(0x08, sizeof(hkJacobian3dFrictionSchema), 6); m_contactRadius = contactRadius; }
    hkSolverResults* m_solverResults;  // +0x4. Name src: inferred
    hkReal m_invJac01;                 // +0x8. Name src: inferred
    hkReal m_maxImpulse;               // +0xC. Name src: inferred
    int m_solverResultStriding;        // +0x10. Name src: inferred
    hkReal m_contactRadius;            // +0x14. Name src: inferred
};


#endif

// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSimpleCollisionResponse.obj).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_COLLIDE_RESPONSE_SIMPLE_HKSIMPLECOLLISIONRESPONSE_H
#define HK_SDK_PHYSICS_HKDYNAMICS_COLLIDE_RESPONSE_SIMPLE_HKSIMPLECOLLISIONRESPONSE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

class hkContactPoint;
class hkRigidMotion;
class hkRigidBody;
class hkVelocityAccumulator;

HK_CLASSALIGN16(struct) hkSimpleConstraintUtilCollideParams
{
public:
    hkVector4 m_direction;  // +0x0 (filled from the toi event's contact separating normal block)
    hkReal m_friction;  // +0x10 (material friction, ushort / 256)
    hkReal m_restitution;  // +0x14 (material restitution, ubyte / 128)
    hkReal m_externalSeperatingVelocity;  // +0x18 (toi event +0xC)
    hkReal m_extraSeparation;  // +0x1C (constant 0.1f in the caller)
    hkReal m_rotateNormal;  // +0x20 (hkWorld::m_toiCollisionResponseRotateNormal)
};

// Type location src: TDU PDB.
class hkSimpleCollisionResponse
{
public:
    // Type location src: inferred.
    struct SolveSingleOutput
    {
    public:
        hkReal m_impulse;  // +0x0
        hkReal m_velocityKeyframedA;  // +0x4 (sign tested by the caller: < 0 means body A would be pushed). Name src: FNV PDB
        hkReal m_velocityKeyframedB;  // +0x8. Name src: FNV PDB
    };
    // Name src: TDU PDB. Body from the Havok 5.1 donor hkpSimpleCollisionResponse::solveSingleContact (DIFF:.
    // FUNCTION PC1.2.1 0x0091F770 XB1.2.1 0x82846BF8 PC1.2 0x00777A70 PC1.1 0x00818060 PC1.0 0x00818000 XB1.0 ?.
    static void HK_CALL solveSingleContact(const hkContactPoint& cp, hkReal time, const hkSimpleConstraintUtilCollideParams& params, hkRigidMotion* motionA, hkRigidMotion* motionB, SolveSingleOutput& output);

    // Type location src: inferred.
    struct SolveSingleOutput2
    {
    public:
        hkReal m_impulse;  // +0x0
    };
    // The solver-side variant working on velocity accumulators.
    static void HK_CALL solveSingleContact2(const hkContactPoint& cp, hkSimpleConstraintUtilCollideParams& params, hkRigidBody* bodyA, hkRigidBody* bodyB, hkVelocityAccumulator* accA, hkVelocityAccumulator* accB, SolveSingleOutput2& output);
};

#endif

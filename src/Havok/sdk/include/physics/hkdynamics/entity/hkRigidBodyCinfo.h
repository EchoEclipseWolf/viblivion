// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/entity/hkRigidBodyCinfo.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKRIGIDBODYCINFO_H
#define HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKRIGIDBODYCINFO_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCollidableQualityType.h>
#include <hkdynamics/common/hkMaterial.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/entity/hkRigidBodyDeactivator.h>
class hkShape;

// Type location src: OR PDB.
// CLASS hkRigidBodyCinfo. Name src: TDU PDB
class hkRigidBodyCinfo
{
public:
    // Type location src: inferred.
    enum SolverDeactivation 
    {
        SOLVER_DEACTIVATION_INVALID = 0, SOLVER_DEACTIVATION_OFF = 1, SOLVER_DEACTIVATION_LOW = 2, SOLVER_DEACTIVATION_MEDIUM = 3, SOLVER_DEACTIVATION_HIGH = 4, SOLVER_DEACTIVATION_MAX = 5
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_ENTITY, hkRigidBodyCinfo)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DF420 XB1.2.1 0x827F75A8 PC1.2 0x00737690 PC1.1 0x007B6A40 PC1.0 0x007B6990 XB1.0 ?.
    hkRigidBodyCinfo();
    unsigned int m_collisionFilterInfo;  // +0x0. Name src: OR PDB
    const hkShape* m_shape;  // +0x4. Name src: OR PDB
    hkEnum<hkMaterial::ResponseType,signed char> m_collisionResponse;  // +0x8. Name src: OR PDB
    unsigned short m_processContactCallbackDelay;  // +0xA. Name src: OR PDB
    hkVector4 m_position;  // +0x10. Name src: OR PDB
    hkQuaternion m_rotation;  // +0x20. Name src: OR PDB
    hkVector4 m_linearVelocity;  // +0x30. Name src: OR PDB
    hkVector4 m_angularVelocity;  // +0x40. Name src: OR PDB
    hkMatrix3 m_inertiaTensor;  // +0x50. Name src: OR PDB
    hkVector4 m_centerOfMass;  // +0x80. Name src: OR PDB
    float m_mass;  // +0x90. Name src: OR PDB
    float m_linearDamping;  // +0x94. Name src: OR PDB
    float m_angularDamping;  // +0x98. Name src: OR PDB
    float m_friction;  // +0x9C. Name src: OR PDB
    float m_restitution;  // +0xA0. Name src: OR PDB
    float m_maxLinearVelocity;  // +0xA4. Name src: OR PDB
    float m_maxAngularVelocity;  // +0xA8. Name src: OR PDB
    float m_allowedPenetrationDepth;  // +0xAC. Name src: OR PDB
    hkEnum<hkMotion::MotionType,signed char> m_motionType;  // +0xB0. Name src: OR PDB
    hkEnum<hkRigidBodyDeactivator::DeactivatorType,signed char> m_rigidBodyDeactivatorType;  // +0xB1. Name src: OR PDB
    hkEnum<hkRigidBodyCinfo::SolverDeactivation,signed char> m_solverDeactivation;  // +0xB2. Name src: OR PDB
    hkEnum<hkCollidableQualityType,signed char> m_qualityType;  // +0xB3. Name src: OR PDB
    signed char m_autoRemoveLevel;  // +0xB4. Name src: OR PDB
};


#endif

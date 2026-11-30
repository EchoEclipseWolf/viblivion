// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/charactercontrol/characterproxy/hkCharacterProxyCinfo.h).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_CHARACTERCONTROL_CHARACTERPROXY_HKCHARACTERPROXYCINFO_H
#define HK_SDK_PHYSICS_HKUTILITIES_CHARACTERCONTROL_CHARACTERPROXY_HKCHARACTERPROXYCINFO_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkInternalClassMember;
class hkShapePhantom;

// Type location src: OR PDB.
// CLASS hkCharacterProxyCinfo. Name src: TDU PDB
class hkCharacterProxyCinfo
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // FUNCTION PC1.2.1 0x00890B00 XB1.2.1 0x82798BE8 PC1.2 0x006E8EF0 PC1.1 0x00719790 PC1.0 0x0071A9B0 XB1.0 ?.
    hkCharacterProxyCinfo();
    hkVector4 m_position;  // +0x0. Name src: OR PDB
    hkVector4 m_velocity;  // +0x10. Name src: OR PDB
    float m_dynamicFriction;  // +0x20. Name src: OR PDB
    float m_staticFriction;  // +0x24. Name src: OR PDB
    float m_keepContactTolerance;  // +0x28. Name src: OR PDB
    hkVector4 m_up;  // +0x30. Name src: OR PDB
    float m_extraUpStaticFriction;  // +0x40. Name src: OR PDB
    float m_extraDownStaticFriction;  // +0x44. Name src: OR PDB
    hkShapePhantom* m_shapePhantom;  // +0x48. Name src: OR PDB
    float m_keepDistance;  // +0x4C. Name src: OR PDB
    float m_characterRadius;  // +0x50. Name src: OR PDB
    unsigned int m_userPlanes;  // +0x54. Name src: OR PDB
    float m_maxCharacterSpeedForSolver;  // +0x58. Name src: OR PDB
    float m_characterStrength;  // +0x5C. Name src: OR PDB
    float m_characterMass;  // +0x60. Name src: OR PDB
    float m_maxSlope;  // +0x64. Name src: OR PDB
    float m_penetrationRecoverySpeed;  // +0x68. Name src: OR PDB
};


// FUNCTION PC1.2.1 0x00890B00 XB1.2.1 0x82798BE8 PC1.2 0x006E8EF0 PC1.1 0x00719790 PC1.0 0x0071A9B0 XB1.0 ?.
inline hkCharacterProxyCinfo::hkCharacterProxyCinfo()
{
    m_position(0) = 0.0f;
    m_position(1) = 0.0f;
    m_position(2) = 0.0f;
    m_position(3) = 0.0f;
    m_velocity(0) = 0.0f;
    m_velocity(1) = 0.0f;
    m_velocity(2) = 0.0f;
    m_velocity(3) = 0.0f;
    m_dynamicFriction = 1.0f;
    m_staticFriction = 0.0f;
    m_keepContactTolerance = 0.1f;
    m_up.set(0.0f, 1.0f, 0.0f);
    m_extraUpStaticFriction = 0.0f;
    m_extraDownStaticFriction = 0.0f;
    m_shapePhantom = 0;
    m_keepDistance = 0.05f;
    m_characterRadius = 1.0f;
    m_userPlanes = 4;
    m_maxCharacterSpeedForSolver = 10.0f;
    m_characterStrength = 3.4028234663852886e+38f;
    m_characterMass = 0.0f;
    m_maxSlope = 1.5707964f;
    m_penetrationRecoverySpeed = 1.0f;
}

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/entity/hkSpatialRigidBodyDeactivator.h).
#ifndef HK_SDK_HKDYNAMICS_ENTITY_HKSPATIALRIGIDBODYDEACTIVATOR_H
#define HK_SDK_HKDYNAMICS_ENTITY_HKSPATIALRIGIDBODYDEACTIVATOR_H
#include <hkbase/hkBase.h>
#include <hkdynamics/entity/hkRigidBodyDeactivator.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkVector4.h>
class hkEntity;
class hkFinishLoadedObjectFlag;

// Type location src: TDU PDB.
class hkSpatialRigidBodyDeactivator : public hkRigidBodyDeactivator
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Bethesda's tunable thresholds (bhkRigidBody::SetDeactivatorValues writes them). Name src: OR PDB.
    static float fHighFreqTrans;
    static float fHighFreqRot;
    static float fLowFreqTrans;
    static float fLowFreqRot;
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_DEACTIVATOR)  // Memory class: from hkRigidBody::setDeactivator.
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    // Type location src: inferred.
    struct Sample
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        // Type location src: inferred.
        struct DefaultStruct
        {
        public:
        };
        Sample(hkSpatialRigidBodyDeactivator::Sample*);
        Sample(const hkSpatialRigidBodyDeactivator::Sample&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Sample();
        hkVector4 m_refPosition;  // x64 +0x0. Name src: OR PDB
        hkQuaternion m_refRotation;  // x64 +0x10. Name src: OR PDB
    };
    hkSpatialRigidBodyDeactivator(hkSpatialRigidBodyDeactivator*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSpatialRigidBodyDeactivator(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E90A0 XB1.2.1 ? PC1.2 0x00741280 PC1.1 0x007B6800 PC1.0 0x007B6750 XB1.0 ?.
    hkSpatialRigidBodyDeactivator();
protected:
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual hkRigidBodyDeactivator::DeactivatorType getRigidBodyDeactivatorType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E9120 XB1.2.1 ? PC1.2 0x00741300 PC1.1 0x007B6880 PC1.0 0x007B67D0 XB1.0 ?.
    virtual hkBool shouldDeactivateHighFrequency(const hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E91F0 XB1.2.1 ? PC1.2 0x007413D0 PC1.1 0x007B6950 PC1.0 0x007B68A0 XB1.0 ?.
    virtual hkBool shouldDeactivateLowFrequency(const hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkSpatialRigidBodyDeactivator() {}
protected:
    hkSpatialRigidBodyDeactivator::Sample m_highFrequencySample;  // x64 +0x10. Name src: OR PDB
    hkSpatialRigidBodyDeactivator::Sample m_lowFrequencySample;  // x64 +0x30. Name src: OR PDB
public:
    float m_radiusSqrd;  // x64 +0x50. Name src: OR PDB
    float m_minHighFrequencyTranslation;  // x64 +0x54. Name src: OR PDB
    float m_minHighFrequencyRotation;  // x64 +0x58. Name src: OR PDB
    float m_minLowFrequencyTranslation;  // x64 +0x5C. Name src: OR PDB
    float m_minLowFrequencyRotation;  // x64 +0x60. Name src: OR PDB
};

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkSpatialRigidBodyDeactivator::Sample::Sample() {}

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkCollisionQualityInfo.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCOLLISIONQUALITYINFO_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCOLLISIONQUALITYINFO_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: TDU PDB.
// CLASS hkCollisionQualityInfo. Name src: TDU PDB
struct hkCollisionQualityInfo
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollisionQualityInfo() {}
    float m_keepContact;  // +0x0. Name src: OR PDB
    float m_create4dContact;  // +0x4. Name src: OR PDB
    float m_createContact;  // +0x8. Name src: OR PDB
    float m_manifoldTimDistance;  // +0xC. Name src: OR PDB
    hkBool m_useContinuousPhysics;  // +0x10. Name src: OR PDB
    float m_minSeparation;  // +0x14. Name src: OR PDB
    float m_minExtraSeparation;  // +0x18. Name src: OR PDB
    float m_minSafeDeltaTime;  // +0x1C. Name src: OR PDB
    float m_minAbsoluteSafeDeltaTime;  // +0x20. Name src: OR PDB
    float m_toiSeparation;  // +0x24. Name src: OR PDB
    float m_toiExtraSeparation;  // +0x28. Name src: OR PDB
    float m_toiAccuracy;  // +0x2C. Name src: OR PDB
    float m_maxContraintViolation;  // +0x30. Name src: OR PDB
    float m_minToiDeltaTime;  // +0x34. Name src: OR PDB
    unsigned short m_constraintPriority;  // +0x38. Name src: OR PDB
};


#endif

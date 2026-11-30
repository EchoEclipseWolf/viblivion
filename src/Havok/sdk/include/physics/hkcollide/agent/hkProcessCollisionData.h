// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkProcessCollisionData.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKPROCESSCOLLISIONDATA_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKPROCESSCOLLISIONDATA_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/basetypes/hkContactPointMaterial.h>
#include <hkcollide/agent/hkProcessCdPoint.h>

// Type location src: TDU PDB.
// CLASS hkProcessCollisionData. Name src: TDU PDB
struct hkProcessCollisionData
{
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT, hkProcessCollisionData)  /* memory class from directory: verify */
    int getNumContactPoints() const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBool isEmpty() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkContactPoint& getToiContactPoint();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getToi() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkContactPointMaterial& getToiMaterial() { return m_toiMaterial; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkProcessCollisionData();
    hkProcessCdPoint* m_firstFreeContactPoint;  // +0x0. Name src: OR PDB
    hkContactPoint m_toiContactPoint;  // +0x10. Name src: OR PDB
    hkProcessCdPoint m_contactPoints[256];  // +0x30. Name src: OR PDB
    float m_toiSeperatingVelocity;  // +0x3030. Name src: OR PDB
    float m_toi;  // +0x3034. Name src: OR PDB
    hkContactPointMaterial m_toiMaterial;  // +0x3038. Name src: OR PDB
};


#include <hkcollide/agent/hkProcessCollisionData.inl>

#endif

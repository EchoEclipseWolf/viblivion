// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkProcessCdPoint.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKPROCESSCDPOINT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKPROCESSCDPOINT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/basetypes/hkContactPoint.h>

// Type location src: TDU PDB.
// CLASS hkProcessCdPoint. Name src: TDU PDB
struct hkProcessCdPoint
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT, hkProcessCdPoint)  /* memory class from directory: verify */
    HK_FORCE_INLINE hkProcessCdPoint() {}
    hkContactPoint m_contact;  // +0x0. Name src: OR PDB
    unsigned short m_contactPointId;  // +0x20. Name src: OR PDB
    char pad[14];  // +0x22. Name src: inferred
};


#endif

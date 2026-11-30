// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkCdPoint.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCDPOINT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCDPOINT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/basetypes/hkContactPoint.h>
class hkCdBody;

// Type location src: TDU PDB.
// CLASS hkCdPoint. Name src: TDU PDB
struct hkCdPoint
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT, hkCdPoint)
    HK_FORCE_INLINE hkCdPoint(const hkCdBody& a, const hkCdBody& b) : m_cdBodyA(a), m_cdBodyB(b) {}
    hkContactPoint m_contact;  // +0x0. Name src: OR PDB
    const hkCdBody& m_cdBodyA;  // +0x20. Name src: OR PDB
    const hkCdBody& m_cdBodyB;  // +0x24. Name src: OR PDB
};


#endif

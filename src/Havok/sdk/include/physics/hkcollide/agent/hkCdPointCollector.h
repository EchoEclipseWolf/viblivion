// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkCdPointCollector.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCDPOINTCOLLECTOR_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCDPOINTCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkCdPoint;

// Type location src: OR PDB.
// CLASS hkCdPointCollector. Name src: TDU PDB
class hkCdPointCollector
{
	friend class hkHeightFieldRayForwardingCollector;
	friend class hkSymmetricAgentFlipCastCollector;
	friend class hkSymmetricAgentFlipCollector;
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT, hkCdPointCollector)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCdPointCollector();
    // FUNCTION PC1.2.1 F0x00531F30 XB1.2.1 ? PC1.2 F0x006E8F80 PC1.1 F0x007F3E30 PC1.0 F0x00526D50 XB1.0 ?.
    virtual ~hkCdPointCollector() {}
    // FUNCTION PC1.2.1 F0x00531F30 XB1.2.1 ? PC1.2 F0x006E8F80 PC1.1 F0x007F3E30 PC1.0 F0x00526D50 XB1.0 ?.
    virtual void addCdPoint(const hkCdPoint&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void reset();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getEarlyOutDistance() const { return m_earlyOutDistance; }
protected:
    float m_earlyOutDistance;  // +0x4. Name src: OR PDB
};


// FUNCTION PC1.2.1 0x00531F30 XB1.2.1 0x82799440 PC1.2 0x006E8F80 PC1.1 0x007F3E30 PC1.0 0x00526D50 XB1.0 ?.

// FUNCTION PC1.2.1 0x008F6600 XB1.2.1 0x82812838 PC1.2 0x0074E800 PC1.1 F0x007F3E30 PC1.0 F0x00526D50 XB1.0 ?.

#include <hkcollide/agent/hkCdPointCollector.inl>

#endif

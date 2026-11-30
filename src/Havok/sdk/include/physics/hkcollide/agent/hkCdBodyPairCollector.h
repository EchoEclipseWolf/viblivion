// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkCdBodyPairCollector.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCDBODYPAIRCOLLECTOR_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCDBODYPAIRCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCdBody;

// Type location src: OR PDB.
// CLASS hkCdBodyPairCollector. Name src: TDU PDB
class hkCdBodyPairCollector
{
	friend class hkBvTreeAgent;
	friend class hkCachingShapePhantom;
	friend class hkListAgent;
	friend class hkMultiSphereAgent;
	friend class hkShapeCollectionAgent;
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT, hkCdBodyPairCollector)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCdBodyPairCollector();
    // FUNCTION PC1.2.1 F0x0088D8D0 XB1.2.1 ? PC1.2 F0x00536A00 PC1.1 F0x007F3E00 PC1.0 F0x0052BA70 XB1.0 ?.
    // FUNCTION PC1.2.1 F0x0088D8D0 XB1.2.1 ? PC1.2 F0x00536A00 PC1.1 F0x007F3E00 PC1.0 F0x0052BA70 XB1.0 ?.
    virtual ~hkCdBodyPairCollector() {}
    virtual void addCdBodyPair(const hkCdBody&, const hkCdBody&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void reset() { m_earlyOut = false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool getEarlyOut() const;
protected:
    hkBool m_earlyOut;  // +0x4. Name src: OR PDB
};


// FUNCTION PC1.2.1 0x0088D8D0 XB1.2.1 0x8228C3C0 PC1.2 0x00536A00 PC1.1 0x007F3E00 PC1.0 0x0052BA70 XB1.0 ?.

// FUNCTION PC1.2.1 0x008F6630 XB1.2.1 ? PC1.2 0x0074E830 PC1.1 F0x007F3E00 PC1.0 F0x0052BA70 XB1.0 ?.

#include <hkcollide/agent/hkCdBodyPairCollector.inl>

#endif

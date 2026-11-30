// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_BODYPAIRCOLLECTOR_HKALLCDBODYPAIRCOLLECTOR_H
#define HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_BODYPAIRCOLLECTOR_HKALLCDBODYPAIRCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/collector/bodypaircollector/hkRootCdBodyPair.h>
class hkCdBody;

// Type location src: OR PDB.
// CLASS hkAllCdBodyPairCollector. Name src: TDU PDB
class hkAllCdBodyPairCollector : public hkCdBodyPairCollector
{
	friend class BSTreeNode;
	friend class bhkCharacterController;
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	hkAllCdBodyPairCollector();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void reset();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00536F90 XB1.2.1 0x8228B470 PC1.2 0x00536E70 PC1.1 0x0052BB10 PC1.0 0x0052C080 XB1.0 ?.
    virtual ~hkAllCdBodyPairCollector();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkRootCdBodyPair>& getHits() const;
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B20F0 XB1.2.1 0x827BF198 PC1.2 0x0070A530 PC1.1 0x007598E0 PC1.0 0x007598E0 XB1.0 ?.
    virtual void addCdBodyPair(const hkCdBody&, const hkCdBody&);
    hkInplaceArray<hkRootCdBodyPair,16> m_hits;  // +0x8. Name src: OR PDB
};


// FUNCTION PC1.2.1 0x00536F70 XB1.2.1 ? PC1.2 0x00536E50 PC1.1 0x0052BAE0 PC1.0 0x0052C050 XB1.0 ?.

#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.inl>

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/bodypaircollector/hkFirstCdBodyPairCollector.h).
#ifndef HK_SDK_HKCOLLIDE_COLLECTOR_BODYPAIRCOLLECTOR_HKFIRSTCDBODYPAIRCOLLECTOR_H
#define HK_SDK_HKCOLLIDE_COLLECTOR_BODYPAIRCOLLECTOR_HKFIRSTCDBODYPAIRCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/collector/bodypaircollector/hkRootCdBodyPair.h>
class hkCdBody;

// Type location src: OR PDB.
class hkFirstCdBodyPairCollector : public hkCdBodyPairCollector
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkFirstCdBodyPairCollector();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool hasHit() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkRootCdBodyPair& getHit() const;
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0088D8D0 XB1.2.1 ? PC1.2 F0x00536A00 PC1.1 0x00704EB0 PC1.0 0x00705100 XB1.0 ?.
    virtual void addCdBodyPair(const hkCdBody&,const hkCdBody&);
    hkRootCdBodyPair m_cdBodyPair;  // x64 +0x10. Name src: OR PDB
};

#include <hkcollide/collector/bodypaircollector/hkFirstCdBodyPairCollector.inl>

#endif

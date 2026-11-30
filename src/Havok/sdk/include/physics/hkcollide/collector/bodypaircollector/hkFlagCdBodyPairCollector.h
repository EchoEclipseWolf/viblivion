// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkFlagCdBodyPairCollector.obj).
// Records only that some pair was found, through the base early-out flag. Name src: TDU PDB.
#ifndef HK_COLLIDE_FLAG_CD_BODY_PAIR_COLLECTOR_H
#define HK_COLLIDE_FLAG_CD_BODY_PAIR_COLLECTOR_H
#include <hkcollide/agent/hkCdBodyPairCollector.h>

// Type location src: TDU PDB.
// CLASS hkFlagCdBodyPairCollector. Name src: TDU PDB
class hkFlagCdBodyPairCollector : public hkCdBodyPairCollector
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkFlagCdBodyPairCollector() { m_earlyOut = false; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool hasHit() const { return m_earlyOut; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0093FAF0 XB1.2.1 ? PC1.2 0x00797E20 PC1.1 0x00832A20 PC1.0 0x008329A0 XB1.0 ?.
    virtual void addCdBodyPair(const hkCdBody& bodyA, const hkCdBody& bodyB);
    // FUNCTION PC1.2.1 F0x008F6630 XB1.2.1 ? PC1.2 F0x0074E830 PC1.1 F0x007F3E00 PC1.0 F0x0052BA70 XB1.0 ?.
    virtual ~hkFlagCdBodyPairCollector() { m_earlyOut = false; }
};

#endif

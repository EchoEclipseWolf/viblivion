// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkNullAgent.obj).

#include <hkcollide/agent/null/hkNullAgent.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E0970 XB1.2.1 ? PC1.2 0x00738BE0 PC1.1 0x007C8D70 PC1.0 0x007C8D00 XB1.0 ?.
hkCollisionAgent* HK_CALL hkNullAgent::createNullAgent(const hkCdBody&, const hkCdBody&, const hkCollisionInput&, hkContactMgr*)
{
    return &m_nullAgent;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkNullAgent::hkNullAgent() : hkCollisionAgent(HK_NULL)
{
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12C10 XB1.2.1 ? PC1.2 0x00A03B20 PC1.1 F0x009ED8E0 PC1.0 F0x009DC290 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A27B80 XB1.2.1 ? PC1.2 0x00A26650 PC1.1 0x009D60D0 PC1.0 0x009C56C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B2FC48 XB1.2.1 ? PC1.2 0x00B25A58 PC1.1 0x00AE6C20 PC1.0 0x00AD1610 XB1.0 ? hkNullAgent::m_nullAgent. Name src: inferred
hkNullAgent hkNullAgent::m_nullAgent;

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void HK_CALL hkNullAgent::staticGetClosestPoints(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdPointCollector& collector)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void HK_CALL hkNullAgent::staticGetPenetrations(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkCollisionInput& input, hkCdBodyPairCollector& collector)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void HK_CALL hkNullAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, const hkLinearCastCollisionInput& input, hkCdPointCollector& collector, hkCdPointCollector* startCollector)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008E0970 XB1.2.1 ? PC1.2 F0x00738BE0 PC1.1 F0x007C8D70 PC1.0 F0x007C8D00 XB1.0 ?.
hkNullAgent* HK_CALL hkNullAgent::getNullAgent()
{
    return &m_nullAgent;
}

// File src: inferred.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCOLLISIONAGENTCONFIG_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCOLLISIONAGENTCONFIG_H
#include <hkbase/hkBase.h>

// Type location src: TDU PDB.
struct hkCollisionAgentConfig
{
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT, hkCollisionAgentConfig)
    HK_FORCE_INLINE hkCollisionAgentConfig() : m_iterativeLinearCastEarlyOutDistance(0.01f), m_iterativeLinearCastMaxIterations(20) {}
    float m_iterativeLinearCastEarlyOutDistance;  // +0x0. Name src: inferred
    int m_iterativeLinearCastMaxIterations;  // +0x4. Name src: inferred
};

#endif

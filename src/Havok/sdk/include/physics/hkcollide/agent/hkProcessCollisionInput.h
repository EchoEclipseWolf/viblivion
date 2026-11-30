// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkProcessCollisionInput.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKPROCESSCOLLISIONINPUT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKPROCESSCOLLISIONINPUT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkmath/basetypes/hkStepInfo.h>
class hkCollisionAgentConfig;
struct hkCollisionQualityInfo;

// Type location src: TDU PDB.
// CLASS hkProcessCollisionInput. Name src: TDU PDB
struct hkProcessCollisionInput : public hkCollisionInput
{
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT, hkProcessCollisionInput)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkProcessCollisionInput();
    hkStepInfo m_stepInfo;  // +0x10. Name src: OR PDB
    hkCollisionAgentConfig* m_config;  // +0x20. Name src: OR PDB
    void* m_dynamicsInfo;  // +0x24. Name src: OR PDB
    mutable hkCollisionQualityInfo* m_collisionQualityInfo;  // +0x28 (mutable: 5.1 hkpProcessCollisionInput). Name src: OR PDB
};


#endif

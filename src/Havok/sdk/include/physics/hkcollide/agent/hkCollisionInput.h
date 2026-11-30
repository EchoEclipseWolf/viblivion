// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkCollisionInput.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCOLLISIONINPUT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_AGENT_HKCOLLISIONINPUT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkCollisionDispatcher;
class hkShapeCollectionFilter;

// Type location src: TDU PDB.
// CLASS hkCollisionInput. Name src: TDU PDB
struct hkCollisionInput
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT, hkCollisionInput)  /* memory class from directory: verify */
    HK_FORCE_INLINE float getTolerance() const { return m_tolerance; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setTolerance(float v) { m_tolerance = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCollisionInput();
    hkCollisionDispatcher* m_dispatcher;  // +0x0. Name src: OR PDB
    const hkShapeCollectionFilter* m_filter;  // +0x4. Name src: OR PDB
    float m_tolerance;  // +0x8. Name src: OR PDB
    mutable hkBool m_createPredictiveAgents;  // +0xC. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkCollisionInput::hkCollisionInput() {}

#endif

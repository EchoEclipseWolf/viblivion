// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkLinearCastCollisionInput.h).
#ifndef HK_SDK_HKCOLLIDE_AGENT_HKLINEARCASTCOLLISIONINPUT_H
#define HK_SDK_HKCOLLIDE_AGENT_HKLINEARCASTCOLLISIONINPUT_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
class hkCollisionAgentConfig;
struct hkProcessCollisionInput;

// Type location src: TDU PDB.
struct hkLinearCastCollisionInput : public hkCollisionInput
{
    hkLinearCastCollisionInput(hkLinearCastCollisionInput*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkLinearCastCollisionInput();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void set(const hkProcessCollisionInput&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D9870 XB1.2.1 ? PC1.2 0x00731AB0 PC1.1 0x007C2D40 PC1.0 0x007C2CC0 XB1.0 ?.
    void setPathAndTolerance(const hkVector4&,float);
    hkVector4 m_path;  // +0x10. Name src: OR PDB
    float m_maxExtraPenetration;  // +0x20. Name src: OR PDB
    float m_cachedPathLength;  // +0x24. Name src: OR PDB
    hkCollisionAgentConfig* m_config;  // +0x28. Name src: OR PDB
};

#include <hkcollide/agent/hkLinearCastCollisionInput.inl>

#endif

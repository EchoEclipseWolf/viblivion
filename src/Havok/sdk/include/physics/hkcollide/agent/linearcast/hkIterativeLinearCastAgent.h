// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/linearcast/hkIterativeLinearCastAgent.h).
#ifndef HK_SDK_HKCOLLIDE_AGENT_LINEARCAST_HKITERATIVELINEARCASTAGENT_H
#define HK_SDK_HKCOLLIDE_AGENT_LINEARCAST_HKITERATIVELINEARCASTAGENT_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkmath/hkMath.h>
class hkCdBody;
class hkCdPointCollector;
class hkContactMgr;
struct hkLinearCastCollisionInput;

// Type location src: TDU PDB.
class hkIterativeLinearCastAgent : public hkCollisionAgent
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT)
    HK_FORCE_INLINE hkIterativeLinearCastAgent(hkContactMgr* mgr) : hkCollisionAgent(mgr) {}
    static void HK_CALL staticLinearCast(const hkCdBody&,const hkCdBody&,const hkLinearCastCollisionInput&,hkCdPointCollector&,hkCdPointCollector*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00936050 XB1.2.1 0x8285F300 PC1.2 0x0078E370 PC1.1 0x00828F80 PC1.0 0x00828F00 XB1.0 ?.
    virtual void linearCast(const hkCdBody&,const hkCdBody&,const hkLinearCastCollisionInput&,hkCdPointCollector&,hkCdPointCollector*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkIterativeLinearCastAgent() {}
};

#endif

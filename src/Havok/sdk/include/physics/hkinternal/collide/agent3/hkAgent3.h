// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkinternal/collide/agent3/hkAgent3.h).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_HKAGENT3_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_HKAGENT3_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
typedef void hkAgentData;
class hkCdBody;
class hkContactMgr;
struct hkProcessCollisionInput;
struct hkCollisionInput;
struct hkProcessCollisionOutput;
/* hkAgentEntry, hkAgent3Input, hkAgent3ProcessInput: formerly inferred headers; the PDBs list hkagent3.h as the only agent3/ header */
// Type location src: inferred.
struct hkAgentEntry
{
    unsigned char m_streamCommand;  // +0x0. Name src: OR PDB
    unsigned char m_agentType;  // +0x1. Name src: OR PDB
    unsigned char m_numContactPoints;  // +0x2. Name src: OR PDB
    unsigned char m_size;  // +0x3. Name src: OR PDB
    hkUlong m_userData;  // +0x4. Name src: OR PDB
};


// Type location src: inferred.
struct hkAgent3Input
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3Input() {}
    const hkCdBody* m_bodyA;  // +0x0. Name src: OR PDB
    const hkCdBody* m_bodyB;  // +0x4. Name src: OR PDB
    const hkProcessCollisionInput* m_input;  // +0x8. Name src: OR PDB
    hkContactMgr* m_contactMgr;  // +0xC. Name src: OR PDB
    hkTransform m_aTb;  // +0x10. Name src: OR PDB
};


// Type location src: inferred.
struct hkAgent3ProcessInput : public hkAgent3Input
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent3ProcessInput() {}
    float m_distAtT1;  // +0x50. Name src: OR PDB
    hkVector4 m_linearTimInfo;  // +0x60. Name src: OR PDB
};


// Type location src: TDU PDB.
// CLASS hkAgent3. Name src: TDU PDB
struct hkAgent3
{
    // Signatures are the 3.1 ones the game and the dispatcher's Agent3Funcs fields use.
    typedef hkAgentData* (HK_CALL *CreateFunc)(const hkAgent3Input& input, hkAgentEntry* entry, hkAgentData* freeMemory);
    typedef void (HK_CALL *DestroyFunc)(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr);
    typedef hkAgentData* (HK_CALL *CleanupFunc)(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr);
    typedef void (HK_CALL *RemovePointFunc)(hkAgentEntry* entry, hkAgentData* agentData, hkUint16 idToRemove);
    typedef void (HK_CALL *CommitPotentialFunc)(hkAgentEntry* entry, hkAgentData* agentData, hkUint16 newId);
    typedef void (HK_CALL *CreateZombieFunc)(hkAgentEntry* entry, hkAgentData* agentData, hkUint16 idTobecomeZombie);
    typedef void (HK_CALL *UpdateFilterFunc)(hkAgentEntry* entry, hkAgentData* agentData, hkCdBody& bodyA, hkCdBody& bodyB, const hkCollisionInput& input);
    typedef void (HK_CALL *InvalidateTimFunc)(hkAgentEntry* entry, hkAgentData* agentData, hkCollisionInput& input);
    typedef void (HK_CALL *WarpTimeFunc)(hkAgentEntry* entry, hkAgentData* agentData, float oldTime, float newTime, hkCollisionInput& input);
    typedef void (HK_CALL *SepNormalFunc)(const hkAgent3Input& input, hkAgentData* agentData, hkVector4& separatingNormalOut);
    typedef hkAgentData* (HK_CALL *ProcessFunc)(const hkAgent3ProcessInput& input, hkAgentEntry* entry, hkAgentData* agentData, hkVector4* separatingNormalOut, hkProcessCollisionOutput& result);
    enum 
    {
        MIN_TOTAL_SIZE = 16, MAX_MEMORY_INCREASE = 80, MAX_INITIAL_SIZE = 96
    };
    // Type location src: inferred.
    enum StreamCommand 
    {
        STREAM_NULL = 0, STREAM_END = 1, STREAM_CALL = 2, STREAM_CALL_FLIPPED = 3, STREAM_CALL_WITH_TIM = 4, STREAM_CALL_WITH_TIM_FLIPPED = 5, STREAM_CALL_AGENT = 6
    };
    // Type location src: inferred.
    enum Symmetric 
    {
        IS_SYMMETRIC = 0, IS_NOT_SYMMETRIC = 1, IS_NOT_SYMMETRIC_AND_FLIPPED = 2
    };
};
#endif

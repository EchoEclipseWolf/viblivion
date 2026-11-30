// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkAgentNnMachine.obj).
// The streamed agent-track machine. All entry points are extern "C". Bodies: hkAgentNnMachine.cpp.
#ifndef HK_INTERNAL_AGENTNNMACHINE_H
#define HK_INTERNAL_AGENTNNMACHINE_H
#include <hkbase/hkBase.h>

struct hkAgentEntry;
struct hkAgentNnEntry;
struct hkAgentNnTrack;
struct hkLinkedCollidable;
class hkCdBody;
class hkCollisionDispatcher;
struct hkCollisionInput;
struct hkProcessCollisionInput;
struct hkProcessCollisionOutput;
class hkContactMgr;

extern "C"
{
    void HK_CALL hkAgentNnMachine_GetAgentType(const hkCdBody* cdBodyA, const hkCdBody* cdBodyB, const hkCollisionInput* input, int* agentTypeOut, int* isFlippedOut);
    void HK_CALL hkAgentNnMachine_UpdateShapeCollectionFilter(hkAgentNnEntry* entry, const hkCollisionInput& input);
    void HK_CALL hkAgentNnMachine_InvalidateTimInAgent(hkAgentEntry* entry, hkCollisionInput& input);
    void HK_CALL hkAgentNnMachine_WarpTimeInAgent(hkAgentEntry* entry, float oldTime, float newTime, hkCollisionInput* input);
    hkAgentNnEntry* HK_CALL hkAgentNnMachine_FindAgent(hkLinkedCollidable* collA, hkLinkedCollidable* collB);
    void HK_CALL hkAgentNnMachine_InternalDeallocateEntry(hkAgentNnTrack& track, hkAgentNnEntry* entry);
    hkAgentNnEntry* HK_CALL hkAgentNnMachine_InternalStealAgent(hkAgentNnTrack& track, hkAgentNnEntry* source);
    hkAgentNnEntry* HK_CALL hkAgentNnMachine_CreateAgent(hkAgentNnTrack& track, hkLinkedCollidable* collA, hkLinkedCollidable* collB, int agentType, hkProcessCollisionInput* input, hkContactMgr* mgr);
    void HK_CALL hkAgentNnMachine_DestroyAgent(hkAgentNnTrack& track, hkAgentNnEntry* entry, hkCollisionDispatcher* dispatch);
    void HK_CALL hkAgentNnMachine_AppendTrack(hkAgentNnTrack& track, hkAgentNnTrack& appendee);
    void HK_CALL hkAgentNnMachine_ProcessAgent(hkAgentNnEntry* entry, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output);
    void HK_CALL hkAgentNnMachine_ProcessTrack(hkAgentNnTrack& track, const hkProcessCollisionInput& input);
}

#endif

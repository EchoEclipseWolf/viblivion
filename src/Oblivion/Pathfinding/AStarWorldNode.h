// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/AStarWorldNode.h).
#ifndef OBLIVION_ASTARWORLDNODE_H
#define OBLIVION_ASTARWORLDNODE_H

#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"
#include "BSShared/BSAssert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTListBase.h"

class AStarWorldNode;
template <class T0, class T1> class NiTListBase;
template <class T0, class T1> class NiTPointerListBase;
template <class T0> class DFALL;
template <class T0> class NiTList;

// Type location src: inferred.
// CLASS NiTListBase. Name src: EXE
template <>
class NiTListBase<DFALL<AStarWorldNode * >, AStarWorldNode * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTListBase()
    {
        m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTListBase() {}
    virtual void* NewNode() = 0;
    virtual void DeleteNode(void* apNode) = 0;
    // Folded with every other NiTListBase::Remove.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00776690 XB1.2.1 ? PC1.2 F0x007FD640 PC1.1 F0x006FEBC0 PC1.0 F0x005B2CB0 XB1.0 ?.
    AStarWorldNode* Remove(AStarWorldNode* const& element);
    // Folded with every other NiTListBase::RemoveAll.
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x00573880 XB1.2.1 ? PC1.2 F0x0057D1F0 PC1.1 F0x00570F30 PC1.0 F0x00564B40 XB1.0 ?.
    void RemoveAll();

    void* m_pkHead;                 // 04. Name src: Gamebryo 1.2.2.6
    void* m_pkTail;                 // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCount;               // 0C. Name src: Gamebryo 1.2.2.6
};

// Type location src: inferred.
// CLASS NiTPointerListBase. Name src: EXE
template <>
class NiTPointerListBase<DFALL<AStarWorldNode * >, AStarWorldNode * > : public NiTListBase<DFALL<AStarWorldNode * >, AStarWorldNode * >
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0067FB10 XB1.2.1 0x82436520 PC1.2 0x0067F4A0 PC1.1 0x00669C70 PC1.0 0x00669860 XB1.0 ?.
    virtual ~NiTPointerListBase() { RemoveAll(); }
    // Folded with the other pointer lists' node allocators.
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x0046C0D0 XB1.2.1 ? PC1.2 F0x0057E200 PC1.1 F0x00861720 PC1.0 F0x006E13F0 XB1.0 ?.
    virtual void* NewNode()
    {
        NiTListItem<AStarWorldNode*>* pNode = (NiTListItem<AStarWorldNode*>*)FormHeap_Allocate(sizeof(NiTListItem<AStarWorldNode*>));
        pNode->m_element = 0;
        return pNode;
    }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x00573D00 XB1.2.1 ? PC1.2 F0x004CD230 PC1.1 F0x00567AB0 PC1.0 F0x00861610 XB1.0 ?.
    virtual void DeleteNode(void* apNode)
    {
        ((NiTListItem<AStarWorldNode*>*)apNode)->m_element = 0;
        operator delete(apNode);
    }
};

// Type location src: inferred.
// CLASS NiTList. Name src: EXE
template <>
class NiTList<AStarWorldNode * > : public NiTPointerListBase<DFALL<AStarWorldNode * >, AStarWorldNode * >
{
public:
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 0x006AA320 XB1.2.1 0x825F3688 PC1.2 0x004FB570 PC1.1 - PC1.0 - XB1.0 ?.
    void AddHead(AStarWorldNode* const& rpItem);
    void AddTail(AStarWorldNode* const& rpItem);
    void InsertBefore(void* apPosition, AStarWorldNode* const& rpItem);
};

// Open list of the world search, sorted by goal.
// Type location src: inferred.
// CLASS AStarWorldNodeList. Name src: OR PDB
class AStarWorldNodeList : public NiTList<AStarWorldNode * >
{
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00680BB0 XB1.2.1 0x82436CC8 PC1.2 0x00680540 PC1.1 0x0066A830 PC1.0 0x0066AB40 XB1.0 ?.
    void AddNode(AStarWorldNode* apNode);
    // Re-sorts a node after its goal changed.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680C60 XB1.2.1 ? PC1.2 0x006805F0 PC1.1 0x0066A8D0 PC1.0 0x0066AC20 XB1.0 ?.
    void UpdateNodePosition(AStarWorldNode* apNode);
    // Pops the head node when its goal is below the limit.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680B40 XB1.2.1 0x82436E90 PC1.2 0x006804D0 PC1.1 0x0066A7C0 PC1.0 0x0066AAB0 XB1.0 ?.
    AStarWorldNode* PopBestGoal(float afGoal);
};

class TESForm;
class TESObjectREFR;
class NiPoint3;
class Actor;

// Node of AStarWorldNodeList.
// Type location src: inferred.
struct AStarWorldListNode
{
    AStarWorldListNode* pNext;      // 00. Name src: inferred
    AStarWorldListNode* pPrev;      // 04. Name src: inferred
    AStarWorldNode* pItem;          // 08. Name src: inferred
};

// Per-node search state, kept in one shared array indexed by AStarWorldNode::sDataIndex.
// Type location src: inferred.
// CLASS AStarWorldData. Name src: OR PDB
struct AStarWorldData
{
    float fGoal;                    // 00. Name src: OR PDB
    AStarWorldNode* pParentNode;                 // 04. Name src: OR PDB
    TESForm* pParentConnectionSpace;                 // 08. Name src: OR PDB
    char cAstarFlags;                  // 0C 1 = open, 2 = closed, 4 = in use. Name src: OR PDB
    UInt8 pad0D[3];                 // 0D. Name src: inferred
};

// Type location src: OR PDB.
// CLASS AStarWorldNode. Name src: OR PDB
class AStarWorldNode
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AStarWorldNode()
    {
        pDoor1 = 0;
        pSpace1 = 0;
        pDoor2 = 0;
        pSpace2 = 0;
        sDataIndex = 0xFFFF;
    }
public:
    // FUNCTION PC1.2.1 0x00680340 XB1.2.1 ? PC1.2 0x0067FCD0 PC1.1 0x00669F80 PC1.0 0x0066A170 XB1.0 ?.
    ~AStarWorldNode();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AStarWorldData* GetAStarData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680930 XB1.2.1 0x824368B0 PC1.2 0x006802C0 PC1.1 0x0066A2D0 PC1.0 0x0066A500 XB1.0 ?.
    void SetGoal(float afVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006804B0 XB1.2.1 ? PC1.2 0x0067FE40 PC1.1 0x0066A2A0 PC1.0 0x0066A4C0 XB1.0 ?.
    float GetGoal();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006803F0 XB1.2.1 ? PC1.2 0x0067FD80 PC1.1 0x0066A040 PC1.0 0x0066A220 XB1.0 ?.
    TESForm* GetTeleportSpace(TESForm* apSpace);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006803A0 XB1.2.1 0x824365A8 PC1.2 0x0067FD30 PC1.1 0x00669FF0 PC1.0 0x0066A1D0 XB1.0 ?.
    bool GetCoordForSpace(TESForm* apSpace, NiPoint3& aOutCoord);
    // Door penalty of the node for an actor.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006807F0 XB1.2.1 0x824366B0 PC1.2 0x00680180 PC1.1 0x0066A0E0 PC1.0 0x0066A2C0 XB1.0 ?.
    float GetActorConnectionPenalty(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680AA0 XB1.2.1 0x82436A58 PC1.2 0x00680430 PC1.1 0x0066A4A0 PC1.0 0x0066A770 XB1.0 ?.
    static float CalcCost(TESForm* apSpace, const NiPoint3& aCoord, AStarWorldNode* apNode, Actor* apActor, bool abUseConnectionPenalty);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680460 XB1.2.1 ? PC1.2 0x0067FDF0 PC1.1 0x0066A240 PC1.0 0x0066A430 XB1.0 ?.
    void SetParentNode(AStarWorldNode* apParent, TESForm* apSpace);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006804D0 XB1.2.1 ? PC1.2 0x0067FE60 PC1.1 0x0066A3A0 PC1.0 0x0066A5F0 XB1.0 ?.
    bool IsClosed();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680570 XB1.2.1 ? PC1.2 0x0067FF00 PC1.1 0x0066A450 PC1.0 0x0066A6F0 XB1.0 ?.
    void SetOpen(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006805C0 XB1.2.1 ? PC1.2 0x0067FF50 PC1.1 0x0066A540 PC1.0 0x0066A810 XB1.0 ?.
    static void InitAllData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006805F0 XB1.2.1 ? PC1.2 0x0067FF80 PC1.1 0x0066A570 PC1.0 0x0066A840 XB1.0 ?.
    static void ReleaseAllData();
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00680620 XB1.2.1 0x82436B38 PC1.2 0x0067FFB0 PC1.1 0x0066A5A0 PC1.0 0x0066A870 XB1.0 ?.
    static void ResizeAllDataArray(UInt16 asNewSize);
    // Claims the next free data index and advances the free index.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006806B0 XB1.2.1 0x82436BE8 PC1.2 0x00680040 PC1.1 0x0066A640 PC1.0 0x0066A910 XB1.0 ?.
    static UInt16 UseNextDataArrayItem();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680500 XB1.2.1 ? PC1.2 0x0067FE90 PC1.1 0x0066A3D0 PC1.0 0x0066A630 XB1.0 ?.
    void SetClosed(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680790 XB1.2.1 ? PC1.2 0x00680120 PC1.1 0x0066A080 PC1.0 0x0066A260 XB1.0 ?.
    bool ValidFromSpace(TESForm* apSpace);
    // Out-of-line door lookup that also rejects a null space.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00680380 XB1.2.1 ? PC1.2 0x0067FD10 PC1.1 0x00669FD0 PC1.0 0x0066A1B0 XB1.0 ?.
    TESObjectREFR* GetDoorForValidSpace(TESForm* apSpace);
    // Whether the reference is one of the doors.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680410 XB1.2.1 ? PC1.2 0x0067FDA0 PC1.1 0x0066A060 PC1.0 0x0066A240 XB1.0 ?.
    bool HasDoor(TESObjectREFR* apDoor);
    // Getters of the first and second space; they share their code with other getters.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    TESForm* GetSpace1Folded();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 ? PC1.2 F0x00810390 PC1.1 0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
    TESForm* GetSpace2Folded();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680430 XB1.2.1 ? PC1.2 0x0067FDC0 PC1.1 0x0066A210 PC1.0 0x0066A3F0 XB1.0 ?.
    AStarWorldNode* GetParentNode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680760 XB1.2.1 ? PC1.2 0x006800F0 PC1.1 0x0066A6F0 PC1.0 0x0066A9C0 XB1.0 ?.
    TESForm* GetParentConnectionSpace();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00680550 XB1.2.1 ? PC1.2 0x0067FEE0 PC1.1 0x0066A420 PC1.0 0x0066A6B0 XB1.0 ?.
    bool IsOpen();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetDoorForSpace(TESForm* apSpace);

protected:
    // GLOBAL PC1.2.1 0x00B3BF00 XB1.2.1 ? PC1.2 0x00B3BF00 PC1.1 0x00AFE848 PC1.0 0x00AE500C XB1.0 ?. Name src: OR PDB
    static AStarWorldData* pAllDataArray;
    // GLOBAL PC1.2.1 0x00B3BF04 XB1.2.1 ? PC1.2 0x00B3BF04 PC1.1 0x00AFE84C PC1.0 0x00AE5010 XB1.0 ?. Name src: OR PDB
    static UInt16 iAllDataSize;
    // GLOBAL PC1.2.1 0x00B3BF08 XB1.2.1 ? PC1.2 0x00B3BF08 PC1.1 0x00AFE850 PC1.0 0x00AE5014 XB1.0 ?. Name src: OR PDB
    static UInt16 iNextDataIndex;

    UInt16 sDataIndex;              // 00. Name src: OR PDB
public:
    UInt16 pad02;                   // 02. Name src: inferred
protected:
    TESObjectREFR* pDoor1;          // 04. Name src: OR PDB
    TESForm* pSpace1;               // 08. Name src: OR PDB
    TESObjectREFR* pDoor2;          // 0C. Name src: OR PDB
    TESForm* pSpace2;               // 10. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00680A00 XB1.2.1 0x82436978 PC1.2 0x00680390 PC1.1 0x0066A720 PC1.0 0x0066AA00 XB1.0 ?.
    static AStarWorldNode* CreateNodeForTeleportDoor(TESObjectREFR* apDoor);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline AStarWorldData* AStarWorldNode::GetAStarData()
{
    AStarWorldData* pData = 0;
    if (sDataIndex < iAllDataSize)
        pData = &pAllDataArray[sDataIndex];
    BS_ASSERT_LINE(pData, "C:\\Projects\\tes4\\Oblivion\\pathfinding\\AStarWorldNode.cpp", 247);
    return pData;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESObjectREFR* AStarWorldNode::GetDoorForSpace(TESForm* apSpace)
{
    if (pSpace1 == apSpace)
        return pDoor1;
    if (pSpace2 == apSpace)
        return pDoor2;
    return 0;
}

#endif

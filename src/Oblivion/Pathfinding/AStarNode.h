// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/AStarNode.h).
#ifndef OBLIVION_ASTARNODE_H
#define OBLIVION_ASTARNODE_H

#include "SDK/BSMemory/MemoryHeap.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "Types.h"

class AStarNode;
template <class T0, class T1> class NiTListBase;
template <class T0, class T1> class NiTPointerListBase;
template <class T0> class DFALL;
template <class T0> class NiTList;

// Type location src: OR PDB.
// CLASS AStarNode. Name src: OR PDB
class AStarNode
{
    template <class T> friend class NiTList;
    friend class AStarNodeList;
public:
    // FUNCTION PC1.2.1 0x0067EDC0 XB1.2.1 ? PC1.2 0x0067E7A0 PC1.1 0x00668CB0 PC1.0 0x00668E00 XB1.0 ?.
    AStarNode();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~AStarNode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067EDA0 XB1.2.1 ? PC1.2 0x0067E780 PC1.1 0x00668B00 PC1.0 0x00668C50 XB1.0 ?.
    void ClearAStarData();
    // A* costs between two path points. The 2006 build passes both points;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067EDE0 XB1.2.1 0x82434628 PC1.2 0x0067E7C0 PC1.1 0x00668B20 PC1.0 0x00668C70 XB1.0 ?.
    static float CalcCost(class TESPathGridPoint* apStartPoint, class TESPathGridPoint* apDestPoint, class Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067EEC0 XB1.2.1 ? PC1.2 0x0067E930 PC1.1 0x00668C50 PC1.0 0x00668D40 XB1.0 ?.
    static float CalcHeuristic(class TESPathGridPoint* apPoint, class TESPathGridPoint* apDestPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067EF50 XB1.2.1 ? PC1.2 0x0067E8A0 PC1.1 0x00668BF0 PC1.0 0x00668DA0 XB1.0 ?.
    static float CalcHeuristicRoad(class TESConnectedPoint* apPoint, class TESConnectedPoint* apDestPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0067EF50 XB1.2.1 ? PC1.2 F0x0067E8A0 PC1.1 F0x00668BF0 PC1.0 F0x00668DA0 XB1.0 ?.
    static float CalcCostRoad(class TESConnectedPoint* apFrom, class TESConnectedPoint* apTo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067ED50 XB1.2.1 ? PC1.2 0x0067E730 PC1.1 0x00668AB0 PC1.0 0x00668C00 XB1.0 ?.
    void SetSpaceNode(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsSpaceNode();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067ED00 XB1.2.1 ? PC1.2 0x0067E6E0 PC1.1 0x00668A60 PC1.0 0x00668BB0 XB1.0 ?.
    void SetWadeNode(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067ED30 XB1.2.1 ? PC1.2 0x0067E710 PC1.1 0x00668A90 PC1.0 0x00668BE0 XB1.0 ?.
    void SetSwimNode(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067ED20 XB1.2.1 ? PC1.2 0x0067E700 PC1.1 0x00668A80 PC1.0 0x00668BD0 XB1.0 ?.
    bool IsSwimNode();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067ED80 XB1.2.1 ? PC1.2 0x0067E760 PC1.1 0x00668AE0 PC1.0 0x00668C30 XB1.0 ?.
    void SetDisabled(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067ED70 XB1.2.1 ? PC1.2 0x0067E750 PC1.1 0x00668AD0 PC1.0 0x00668C20 XB1.0 ?.
    bool IsDisabled();
    // Cost and flag accessors.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067EC40 XB1.2.1 ? PC1.2 0x0067E620 PC1.1 0x006689C0 PC1.0 0x00668AF0 XB1.0 ?.
    float GetFitness();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067EC50 XB1.2.1 ? PC1.2 0x0067E630 PC1.1 0x006689D0 PC1.0 0x00668B00 XB1.0 ?.
    void SetFitness();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067EC60 XB1.2.1 ? PC1.2 0x0067E640 PC1.1 0x006689E0 PC1.0 0x00668B10 XB1.0 ?.
    float GetGoal();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067EC70 XB1.2.1 ? PC1.2 0x0067E650 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
    void SetGoal(float afVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067EC80 XB1.2.1 ? PC1.2 0x0067E660 PC1.1 F0x00461E50 PC1.0 F0x00668B30 XB1.0 ?.
    void SetHeuristic(float afVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067EC90 XB1.2.1 ? PC1.2 0x0067E670 PC1.1 0x006689F0 PC1.0 0x00668B40 XB1.0 ?.
    bool IsClosed();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067ECA0 XB1.2.1 ? PC1.2 0x0067E680 PC1.1 0x00668A00 PC1.0 0x00668B50 XB1.0 ?.
    void SetClosed(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067ECC0 XB1.2.1 ? PC1.2 0x0067E6A0 PC1.1 0x00668A20 PC1.0 0x00668B70 XB1.0 ?.
    bool IsOpen();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067ECD0 XB1.2.1 ? PC1.2 0x0067E6B0 PC1.1 0x00668A30 PC1.0 0x00668B80 XB1.0 ?.
    void SetOpen(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067ECF0 XB1.2.1 ? PC1.2 0x0067E6D0 PC1.1 0x00668A50 PC1.0 0x00668BA0 XB1.0 ?.
    bool IsWadeNode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    AStarNode* GetParentNode();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A2FC0 XB1.2.1 ? PC1.2 F0x009008D0 PC1.1 F0x0068B350 PC1.0 F0x00668AE0 XB1.0 ?.
    void SetParentNode(AStarNode* apParent);

private:
    float fFitness;                 // 00. Name src: OR PDB
    float fGoal;                    // 04. Name src: OR PDB
    float fHeuristic;               // 08. Name src: OR PDB
    AStarNode* pParentNode;         // 0C. Name src: OR PDB
    union
    {
        char cAstarFlags;          // 10. Name src: OR PDB
        struct
        {
            UInt8 bOpen : 1;  // Name src: inferred
            UInt8 bClosed : 1;  // Name src: inferred
            UInt8 bFlag2 : 1;  // Name src: inferred
            UInt8 bWadeNode : 1;  // Name src: inferred
            UInt8 bSwimNode : 1;  // Name src: inferred
            UInt8 bDisabled : 1;  // Name src: inferred
            UInt8 bSpaceNode : 1;  // Name src: inferred
            UInt8 bFlag7 : 1;  // Name src: inferred
        };
    };
    UInt8 pad11;                    // 11. Name src: inferred
    UInt16 pad12;                   // 12. Name src: inferred
};

// Type location src: inferred.
// CLASS NiTListBase. Name src: EXE
template <>
class NiTListBase<DFALL<AStarNode * >, AStarNode * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTListBase() { m_uiCount = 0; m_pkHead = 0; m_pkTail = 0; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTListBase() {}
    virtual void* NewNode() = 0;
    virtual void DeleteNode(void* apNode) = 0;
    // Folded with every other NiTListBase::RemoveAll.
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x00573880 XB1.2.1 ? PC1.2 F0x0057D1F0 PC1.1 F0x00570F30 PC1.0 F0x00564B40 XB1.0 ?.
    void RemoveAll();

    // Type location src: inferred.
    struct Node
    {
        Node* m_pkNext;             // 00. Name src: inferred
        Node* m_pkPrev;             // 04. Name src: inferred
        AStarNode* m_element;       // 08. Name src: inferred
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007AA860 XB1.2.1 ? PC1.2 F0x008D43B0 PC1.1 F0x004340B0 PC1.0 F0x006D28B0 XB1.0 ?.
    AStarNode* RemovePos(Node*& rkPos);

    void* m_pkHead;                 // 04. Name src: Gamebryo 1.2.2.6
    void* m_pkTail;                 // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCount;               // 0C. Name src: Gamebryo 1.2.2.6
};

// Type location src: inferred.
// CLASS NiTPointerListBase. Name src: EXE
template <>
class NiTPointerListBase<DFALL<AStarNode * >, AStarNode * > : public NiTListBase<DFALL<AStarNode * >, AStarNode * >
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0067E0E0 XB1.2.1 0x824345A0 PC1.2 0x0067DAC0 PC1.1 0x006683A0 PC1.0 0x006684C0 XB1.0 ?.
    virtual ~NiTPointerListBase() { RemoveAll(); }
    // Folded with the other pointer lists' node allocators.
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x0046C0D0 XB1.2.1 ? PC1.2 F0x0057E200 PC1.1 F0x00861720 PC1.0 F0x006E13F0 XB1.0 ?.
    virtual void* NewNode()
    {
        Node* pNode = (Node*)FormHeap_Allocate(sizeof(Node));
        pNode->m_element = 0;
        return pNode;
    }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x00573D00 XB1.2.1 ? PC1.2 F0x004CD230 PC1.1 F0x00567AB0 PC1.0 F0x00861610 XB1.0 ?.
    virtual void DeleteNode(void* apNode)
    {
        ((Node*)apNode)->m_element = 0;
        operator delete(apNode);
    }
};

// Type location src: inferred.
// CLASS NiTList. Name src: EXE
template <>
class NiTList<AStarNode * > : public NiTPointerListBase<DFALL<AStarNode * >, AStarNode * >
{
public:
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 0x0067EFE0 XB1.2.1 0x82434728 PC1.2 0x0067E9C0 PC1.1 0x00668CD0 PC1.0 0x00668E20 XB1.0 ?.
    void AddHead(AStarNode* apElement);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x0067E0E0 XB1.2.1 F0x824345A0 PC1.2 F0x0067DAC0 PC1.1 0x006683A0 PC1.0 0x006684C0 XB1.0 ?.
    virtual ~NiTList();
#endif
};

// Open list of the grid search.
// Type location src: inferred.
// CLASS AStarNodeList. Name src: OR PDB
class AStarNodeList : public NiTList<AStarNode * >
{
public:
    // Removes and returns the node with the lowest fitness.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067F030 XB1.2.1 0x824347B0 PC1.2 0x0067EA10 PC1.1 0x00668D20 PC1.0 0x00668E70 XB1.0 ?.
    AStarNode* PopBestFitness();
};

// The pathing flag accessors are AStarWorld statics (TESShared/AStarWorld.h).

#endif

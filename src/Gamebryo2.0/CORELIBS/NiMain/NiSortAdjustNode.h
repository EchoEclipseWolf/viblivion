// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSortAdjustNode.h).
#ifndef GAMEBRYO_NISORTADJUSTNODE_H
#define GAMEBRYO_NISORTADJUSTNODE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include <stddef.h>

// Type location src: OR PDB.
// CLASS NiSortAdjustNode. Name src: EXE
class NiSortAdjustNode : public NiNode
{
public:
    // Type location src: OR PDB.
    enum SortingMode
        {
            SORTING_INHERIT,
            SORTING_OFF,
            SORTING_MAX
        };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SortingMode GetSortingMode() const { return m_eSortingMode; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSortingMode(SortingMode v) { m_eSortingMode = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073D790 XB1.2.1 0x826396B0 PC1.2 0x0090AFF0 PC1.1 0x007E4560 PC1.0 0x007E43D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D810 XB1.2.1 0x826395E0 PC1.2 0x0090B070 PC1.1 0x007E45F0 PC1.0 0x007E4460 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSortAdjustNode() : NiNode(0)
    {
        m_eSortingMode = SORTING_INHERIT;
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007E4570 PC1.0 0x007E43E0 XB1.0 ?.
    virtual ~NiSortAdjustNode() {}

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D920 XB1.2.1 0x826397B0 PC1.2 0x0090B190 PC1.1 0x007E4700 PC1.0 0x007E4560 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073D9C0 XB1.2.1 0x82639868 PC1.2 0x0090B230 PC1.1 0x007E4790 PC1.0 0x007E45F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073D890 XB1.2.1 0x82639820 PC1.2 0x0090B0F0 PC1.1 0x007E4670 PC1.0 0x007E44E0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073DA30 XB1.2.1 0x82639900 PC1.2 0x0090B2A0 PC1.1 0x007E4800 PC1.0 0x007E4660 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073D8C0 XB1.2.1 0x82639650 PC1.2 0x0090B130 PC1.1 0x007E46B0 PC1.0 0x007E4510 XB1.0 ?.
    virtual bool IsEqual(NiObject* pObject);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073D800 XB1.2.1 0x826395D8 PC1.2 0x0090B060 PC1.1 0x007E45E0 PC1.0 0x007E4450 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073D7A0 XB1.2.1 0x82639720 PC1.2 0x0090B000 PC1.1 0x007E4580 PC1.0 0x007E43F0 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& kCuller);

protected:
    SortingMode m_eSortingMode;                       // DC. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00721A50 XB1.2.1 ? PC1.2 0x0090B120 PC1.1 0x007E46A0 PC1.0 F0x007E6D00 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiSortAdjustNode* pkDest, NiCloningProcess& kCloning);
};

#endif

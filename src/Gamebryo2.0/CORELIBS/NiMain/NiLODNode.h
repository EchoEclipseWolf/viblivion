// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiLODNode.h).
#ifndef GAMEBRYO_NILODNODE_H
#define GAMEBRYO_NILODNODE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSwitchNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include <stddef.h>

// Type location src: OR PDB.
// CLASS NiLODNode. Name src: EXE
class NiLODNode : public NiSwitchNode
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetLODActive() const { return m_bLODActive; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLODActive(bool v) { m_bLODActive = v; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723BF0 XB1.2.1 0x82619258 PC1.2 0x008EF530 PC1.1 0x00742820 PC1.0 0x007429B0 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00742740 PC1.0 0x007428D0 XB1.0 ?.
    NiLODNode();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00723870 XB1.2.1 0x826191A8 PC1.2 0x008EF1B0 PC1.1 0x00742440 PC1.0 0x007425D0 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007237A0 XB1.2.1 ? PC1.2 0x008EF0E0 PC1.1 0x00742380 PC1.0 0x00742510 XB1.0 ?.
    virtual ~NiLODNode();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723B50 XB1.2.1 0x826193F0 PC1.2 0x008EF490 PC1.1 0x00742790 PC1.0 0x00742920 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723C80 XB1.2.1 0x826194A0 PC1.2 0x008EF5C0 PC1.1 0x007428B0 PC1.0 0x00742A40 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723A20 XB1.2.1 0x82619088 PC1.2 0x008EF360 PC1.1 0x007425F0 PC1.0 0x00742780 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723A60 XB1.2.1 0x826190E8 PC1.2 0x008EF3A0 PC1.1 0x00742660 PC1.0 0x007427F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723A90 XB1.2.1 0x82619158 PC1.2 0x008EF3D0 PC1.1 0x00742690 PC1.0 0x00742820 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723AC0 XB1.2.1 0x826192D0 PC1.2 0x008EF400 PC1.1 0x007426C0 PC1.0 0x00742850 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00723E50 XB1.2.1 0x82619630 PC1.2 0x008EF790 PC1.1 0x00742A80 PC1.0 0x00742C10 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723880 XB1.2.1 0x82618EB8 PC1.2 0x008EF1C0 PC1.1 0x00742450 PC1.0 0x007425E0 XB1.0 ?.
    virtual void UpdateWorldData();
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007238A0 XB1.2.1 0x82618F08 PC1.2 0x008EF1E0 PC1.1 0x00742470 PC1.0 0x00742600 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& kCuller);

    // GLOBAL PC1.2.1 0x00B273FC XB1.2.1 0x82A4FF0C PC1.2 0x00B2E0EC PC1.1 0x00AE6460 PC1.0 0x00AD0E50 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static SInt32 ms_iGlobalLOD;

public:
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00723930 XB1.2.1 0x82618FF0 PC1.2 0x008EF270 PC1.1 0x00742500 PC1.0 0x00742690 XB1.0 ?.
    void UpdateAllChildren();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006B9510 XB1.2.1 ? PC1.2 0x006B8EF0 PC1.1 ? PC1.0 ? XB1.0 ?.
    NiLODData* GetLODData() const { return m_spLODData; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723750 XB1.2.1 ? PC1.2 0x008EF090 PC1.1 0x00432A20 PC1.0 0x00432AD0 XB1.0 ?.
    void SetLODData(NiLODData* pkLODData);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007239B0 XB1.2.1 0x8261A188 PC1.2 0x008EF2F0 PC1.1 0x00742580 PC1.0 0x00742710 XB1.0 ?.
    void CopyMembers(NiLODNode* dest, NiCloningProcess& cloning);

    NiPointer<NiLODData> m_spLODData;    // FC. Name src: Gamebryo 1.2.2.6
    bool m_bLODActive;                  // 100. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetGlobalLOD();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetGlobalLOD(int iNewLOD);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiLODNode::GetGlobalLOD()
{
    return ms_iGlobalLOD;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiLODNode::SetGlobalLOD(int iNewLOD)
{
    ms_iGlobalLOD = iNewLOD;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723750 XB1.2.1 ? PC1.2 0x008EF090 PC1.1 0x00432A20 PC1.0 0x00432AD0 XB1.0 ?.
inline void NiLODNode::SetLODData(NiLODData* pkLODData)
{
    m_spLODData = pkLODData;
}

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSScissorNode.h).
#ifndef GAMEBRYO_BSSCISSORNODE_H
#define GAMEBRYO_BSSCISSORNODE_H

#ifndef GENERATED_SKELETONS_H
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#endif

// Type location src: OR PDB.
// CLASS BSScissorNode. Name src: EXE
class BSScissorNode : public NiNode
{
public:
    // FUNCTION PC1.2.1 0x004A15F0 XB1.2.1 ? PC1.2 0x004A1470 PC1.1 0x004999C0 PC1.0 0x00499A50 XB1.0 ?.
    BSScissorNode();
    // FUNCTION PC1.2.1 0x004A1620 XB1.2.1 0x821CF770 PC1.2 0x004A14A0 PC1.1 0x00499A70 PC1.0 0x00499B00 XB1.0 ?.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004A1610 XB1.2.1 0x821CF8C8 PC1.2 0x004A1490 PC1.1 0x004999E0 PC1.0 0x00499A70 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1650 XB1.2.1 0x821CF7D8 PC1.2 0x004A14D0 PC1.1 0x00499A90 PC1.0 0x00499B20 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(BSScissorNode* pkDest, NiCloningProcess& kCloning);
public:
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1710 XB1.2.1 0x821CF870 PC1.2 0x004A1590 PC1.1 0x00499A10 PC1.0 0x00499AA0 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& process);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004999F0 PC1.0 0x00499A80 XB1.0 ?.
    virtual ~BSScissorNode() {}

protected:
    RECT kRect;                // DC. Name src: OR PDB
public:
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A0020 XB1.2.1 ? PC1.2 F0x0049FEA0 PC1.1 0x00499A00 PC1.0 0x00499A90 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
};

#endif

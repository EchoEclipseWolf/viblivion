// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSClearZNode.h).
#ifndef GAMEBRYO_BSCLEARZNODE_H
#define GAMEBRYO_BSCLEARZNODE_H

#ifndef GENERATED_SKELETONS_H
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#endif

// Type location src: OR PDB.
// CLASS BSClearZNode. Name src: EXE
class BSClearZNode : public NiNode
{
public:
    // FUNCTION PC1.2.1 0x0049FFE0 XB1.2.1 ? PC1.2 0x0049FE60 PC1.1 0x004984F0 PC1.0 0x004985F0 XB1.0 ?.
    BSClearZNode();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004A0030 XB1.2.1 0x821CE3F0 PC1.2 0x0049FEB0 PC1.1 0x00498530 PC1.0 0x00498630 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A0090 XB1.2.1 0x821CE300 PC1.2 0x0049FF10 PC1.1 0x00498590 PC1.0 0x00498690 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A0020 XB1.2.1 0x821CE370 PC1.2 0x0049FEA0 PC1.1 F0x00499A00 PC1.0 F0x00499A90 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A0140 XB1.2.1 0x821CE378 PC1.2 0x0049FFC0 PC1.1 0x00498630 PC1.0 0x00498730 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& arCuller);
    virtual ~BSClearZNode();

#ifndef XENON // the Xbox node carries no clip planes (0xF4 = sizeof(NiNode); ctor and dtor only set the vtable)
protected:
    bool bChangeFarClip;                 // DC. Name src: OR PDB
    bool bChangeNearClip;               // DD. Name src: OR PDB
public:
    UInt8 padDE[2];  // Name src: inferred
protected:
    float fFarClip;                     // E0 (target default 283840.0f). Name src: OR PDB
    float fNearClip;                     // E4 (target default 100.0f). Name src: OR PDB
#endif
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(BSClearZNode* pDest, NiCloningProcess& arCloneData);
};

#endif

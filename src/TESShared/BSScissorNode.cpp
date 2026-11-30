// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSScissorNode.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "TESShared/BSScissorNode.h"

// FUNCTION PC1.2.1 0x004A15F0 XB1.2.1 ? PC1.2 0x004A1470 PC1.1 0x004999C0 PC1.0 0x00499A50 XB1.0 ?.
BSScissorNode::BSScissorNode() : NiNode(0)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSScissorNode::CopyMembers(BSScissorNode* pkDest, NiCloningProcess& kCloning)
{
    pkDest->kRect = kRect;
    NiNode::CopyMembers(pkDest, kCloning);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A1650 XB1.2.1 0x821CF7D8 PC1.2 0x004A14D0 PC1.1 0x00499A90 PC1.0 0x00499B20 XB1.0 ?.
NiObject* BSScissorNode::CreateClone(NiCloningProcess& arCloneData)
{
    BSScissorNode* pNode = new BSScissorNode;
    CopyMembers(pNode, arCloneData);
    return pNode;
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A1710 XB1.2.1 0x821CF870 PC1.2 0x004A1590 PC1.1 0x00499A10 PC1.0 0x00499AA0 XB1.0 ?.
void BSScissorNode::OnVisible(NiCullingProcess& arCuller)
{
    NiDX9Renderer* pRenderer = (NiDX9Renderer*)NiRenderer::GetRenderer();
    pRenderer->GetD3DDevice()->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
    pRenderer->GetD3DDevice()->SetScissorRect(&kRect);
    NiNode::OnVisible(arCuller);
    pRenderer->GetD3DDevice()->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
}

// INIT PC1.2.1 0x009E0150 XB1.2.1 ? PC1.2 0x009DFE70 PC1.1 0x009A6490 PC1.0 0x0099EF30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3529C XB1.2.1 0x82AF1E44 PC1.2 0x00B3529C PC1.1 0x00AF0CE4 PC1.0 0x00AD9A18 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSScissorNode, NiNode);

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x004A0020 XB1.2.1 ? PC1.2 F0x0049FEA0 PC1.1 0x00499A00 PC1.0 0x00499A90 XB1.0 ?.
void BSScissorNode::GetViewerStrings(NiViewerStringsArray* pkStrings)
{ NiNode::GetViewerStrings(pkStrings); }

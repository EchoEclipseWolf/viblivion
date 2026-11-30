// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSClearZNode.cpp).
#include "BSShader/BSShaderAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "TESShared/BSClearZNode.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"

// FUNCTION PC1.2.1 0x0049FFE0 XB1.2.1 ? PC1.2 0x0049FE60 PC1.1 0x004984F0 PC1.0 0x004985F0 XB1.0 ?.
BSClearZNode::BSClearZNode()
    : NiNode(0)
{
#ifndef XENON
    bChangeNearClip = false;
    bChangeFarClip = false;
    fNearClip = 100.0f;
    fFarClip = 283840.0f;
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A0040 XB1.2.1 0x821CE298 PC1.2 0x0049FEC0 PC1.1 0x00498570 PC1.0 0x00498670 XB1.0 ?.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00498540 PC1.0 0x00498640 XB1.0 ?.
BSClearZNode::~BSClearZNode()
{
#ifndef XENON
    fNearClip = 100.0f;
    fFarClip = 283840.0f;
    bChangeNearClip = false;
    bChangeFarClip = false;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSClearZNode::CopyMembers(BSClearZNode* pDest, NiCloningProcess& arCloneData)
{
    NiNode::CopyMembers(pDest, arCloneData);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A0090 XB1.2.1 0x821CE300 PC1.2 0x0049FF10 PC1.1 0x00498590 PC1.0 0x00498690 XB1.0 ?.
NiObject* BSClearZNode::CreateClone(NiCloningProcess& arCloneData)
{
    BSClearZNode* pNode = new BSClearZNode;
    CopyMembers(pNode, arCloneData);
    return pNode;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A0020 XB1.2.1 0x821CE370 PC1.2 0x0049FEA0 PC1.1 F0x00499A00 PC1.0 F0x00499A90 XB1.0 ?.
void BSClearZNode::GetViewerStrings(NiViewerStringsArray* pkStrings)
{ NiNode::GetViewerStrings(pkStrings); }

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A0140 XB1.2.1 0x821CE378 PC1.2 0x0049FFC0 PC1.1 0x00498630 PC1.0 0x00498730 XB1.0 ?.
void BSClearZNode::OnVisible(NiCullingProcess& arCuller)
{
    NiAccumulator* paccum = NiRenderer::GetRenderer()->GetAccumulator();
    BSShaderAccumulator* pshaderaccum = static_cast<BSShaderAccumulator*>(paccum);
    if (paccum)
    {
        pshaderaccum = paccum->IsKindOf(&BSShaderAccumulator::ms_RTTI)
            ? static_cast<BSShaderAccumulator*>(paccum) : 0;
        if (pshaderaccum)
            pshaderaccum->m_bClearZEnabled = false;
    }
    NiNode::OnVisible(arCuller);
    if (pshaderaccum)
        pshaderaccum->m_bClearZEnabled = true;
}

// INIT PC1.2.1 0x009E0080 XB1.2.1 ? PC1.2 0x009DFDA0 PC1.1 0x009A6140 PC1.0 0x0099ED40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35280 XB1.2.1 0x82AF1E28 PC1.2 0x00B35280 PC1.1 0x00AF0C20 PC1.0 0x00AD9960 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSClearZNode, NiNode);

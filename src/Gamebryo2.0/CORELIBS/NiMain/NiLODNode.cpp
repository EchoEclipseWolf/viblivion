// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiLODNode.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRangeLODData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A040 XB1.2.1 ? PC1.2 0x00A06050 PC1.1 0x009DD720 PC1.0 0x009CC0D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD68 XB1.2.1 0x82A85590 PC1.2 0x00BA4C68 PC1.1 0x00B6304C PC1.0 0x00B493CC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiLODNode, NiSwitchNode);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00742740 PC1.0 0x007428D0 XB1.0 ?.
NiLODNode::NiLODNode() : m_spLODData(0)
{
    m_iIndex = 0;
    m_bLODActive = true;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007237A0 XB1.2.1 ? PC1.2 0x008EF0E0 PC1.1 0x00742380 PC1.0 0x00742510 XB1.0 ?.
// FUNCTION PC1.2.1 0x007237D0 XB1.2.1 0x826191B8 PC1.2 0x008EF110 PC1.1 0x007423B0 PC1.0 0x00742540 XB1.0 ?.
NiLODNode::~NiLODNode()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723880 XB1.2.1 0x82618EB8 PC1.2 0x008EF1C0 PC1.1 0x00742450 PC1.0 0x007425E0 XB1.0 ?.
void NiLODNode::UpdateWorldData()
{
    NiSwitchNode::UpdateWorldData();
    
    if (m_spLODData)
    {
        m_spLODData->UpdateWorldData(this);
    }
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007238A0 XB1.2.1 0x82618F08 PC1.2 0x008EF1E0 PC1.1 0x00742470 PC1.0 0x00742600 XB1.0 ?.
void NiLODNode::OnVisible(NiCullingProcess& kCuller)
{
    if (m_bLODActive && m_spLODData)
    {
        m_iIndex = m_spLODData->GetLODLevel(
            const_cast<NiCamera*>(static_cast<const NiCamera*>(kCuller.GetCamera())), this);
        if (ms_iGlobalLOD >= 0)
            m_iIndex = m_spLODData->GetLODIndex(ms_iGlobalLOD);
        while (m_iIndex >= 0 &&
            (m_iIndex >= static_cast<SInt32>(m_kChildren.m_usSize) ||
                m_kChildren.GetAt(m_iIndex) == NULL))
            --m_iIndex;
    }
    NiSwitchNode::OnVisible(kCuller);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00723930 XB1.2.1 0x82618FF0 PC1.2 0x008EF270 PC1.1 0x00742500 PC1.0 0x00742690 XB1.0 ?.
void NiLODNode::UpdateAllChildren()
{
    // Loop thourgh all of the children updating them with the last
    // time the LOD node was updted with
    for (int iLoop = 0; iLoop < (int)m_kChildren.GetSize(); iLoop++)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(iLoop);

        if (pkChild != NULL)
        {
            // Only update the child if it hasn't already been updated
            if (m_kChildRevID.GetAt(iLoop) != m_uiRevID)
            {
                m_kChildRevID.SetAt(iLoop, m_uiRevID);
                pkChild->UpdateDownwardPass(m_fSavedTime,
                    GetUpdateControllers());
            }
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007239B0 XB1.2.1 0x8261A188 PC1.2 0x008EF2F0 PC1.1 0x00742580 PC1.0 0x00742710 XB1.0 ?.
void NiLODNode::CopyMembers(NiLODNode* pkDest, NiCloningProcess& kCloning)
{
    NiSwitchNode::CopyMembers(pkDest, kCloning);

    if (m_spLODData)
        pkDest->SetLODData(m_spLODData->Duplicate());
    else
        pkDest->SetLODData(NULL);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723B50 XB1.2.1 0x826193F0 PC1.2 0x008EF490 PC1.1 0x00742790 PC1.0 0x00742920 XB1.0 ?.
NiObject* NiLODNode::CreateClone(NiCloningProcess& kCloning)
{
    NiLODNode* pNode = new NiLODNode;
    assert(pNode);
    CopyMembers(pNode, kCloning);
    return pNode;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723C80 XB1.2.1 0x826194A0 PC1.2 0x008EF5C0 PC1.1 0x007428B0 PC1.0 0x00742A40 XB1.0 ?.
void NiLODNode::LoadBinary(NiStream& kStream)
{
    NiSwitchNode::LoadBinary(kStream);

    if (kStream.GetFileVersion() <= NiStream::GetVersion(10, 0, 1, 11))
    {
        // Convert to NiRangeLODData

        NiRangeLODData* pkRange = new NiRangeLODData;

        NiPoint3 kCenter;
        kCenter.LoadBinary(kStream);
        pkRange->SetCenter(kCenter);

        // Read the number of Ranges
        unsigned int uiRanges;
        NiStreamLoadBinary(kStream, uiRanges);

        if (uiRanges > 0)
        {
            float fNear;
            float fFar;
            pkRange->SetNumRanges(uiRanges);

            for (unsigned int i = 0; i < uiRanges; i++)
            {
                NiStreamLoadBinary(kStream, fNear);
                NiStreamLoadBinary(kStream, fFar);
    
                pkRange->SetRange(i, fNear, fFar);
            }

        }

        m_spLODData = (NiLODData*)pkRange;
    }
    else
    {
        // Read the Link ID for the 
        kStream.ReadLinkID();
    }

}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723A20 XB1.2.1 0x82619088 PC1.2 0x008EF360 PC1.1 0x007425F0 PC1.0 0x00742780 XB1.0 ?.
void NiLODNode::LinkObject(NiStream& kStream)
{
    NiSwitchNode::LinkObject(kStream);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 12))
    {
        m_spLODData = (NiLODData*)kStream.GetObjectFromLinkID();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723A60 XB1.2.1 0x826190E8 PC1.2 0x008EF3A0 PC1.1 0x00742660 PC1.0 0x007427F0 XB1.0 ?.
bool NiLODNode::RegisterStreamables(NiStream& kStream)
{
    if(!NiSwitchNode::RegisterStreamables(kStream))
        return false;

    if (m_spLODData)
    {
        m_spLODData->RegisterStreamables(kStream);
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723A90 XB1.2.1 0x82619158 PC1.2 0x008EF3D0 PC1.1 0x00742690 PC1.0 0x00742820 XB1.0 ?.
void NiLODNode::SaveBinary(NiStream& kStream)
{
    NiSwitchNode::SaveBinary(kStream);

    kStream.SaveLinkID(m_spLODData);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723AC0 XB1.2.1 0x826192D0 PC1.2 0x008EF400 PC1.1 0x007426C0 PC1.0 0x00742850 XB1.0 ?.
bool NiLODNode::IsEqual(NiObject* pkObject)
{
    if (!NiSwitchNode::IsEqual(pkObject))
        return false;

    NiLODNode* pkLOD = (NiLODNode*)pkObject;
    NiLODData* pkObjectData = pkLOD->GetLODData();

    if ((m_spLODData && !pkObjectData) ||
        (!m_spLODData && pkObjectData))
    {
        return false;
    }

    if (m_spLODData && pkObjectData &&
        (m_spLODData->GetRTTI() == pkObjectData->GetRTTI()) &&
        !m_spLODData->IsEqual(pkObjectData))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00723E50 XB1.2.1 0x82619630 PC1.2 0x008EF790 PC1.1 0x00742A80 PC1.0 0x00742C10 XB1.0 ?.
void NiLODNode::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiSwitchNode::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiLODNode::ms_RTTI.GetName()));

    if (m_spLODData)
    {
        m_spLODData->GetViewerStrings(pkStrings);
    }
    else
    {
        pkStrings->Add("NULL LOD Data");
    }
}
SInt32 NiLODNode::ms_iGlobalLOD = -1;

// FUNCTION PC1.2.1 0x00723B30 XB1.2.1 0x826193A0 PC1.2 0x008EF470 PC1.1 0x00742770 PC1.0 0x00742900 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00723BF0 XB1.2.1 0x82619258 PC1.2 0x008EF530 PC1.1 0x00742820 PC1.0 0x007429B0 XB1.0 ?.
NiObject* NiLODNode::CreateObject()
{
    return new NiLODNode;
}

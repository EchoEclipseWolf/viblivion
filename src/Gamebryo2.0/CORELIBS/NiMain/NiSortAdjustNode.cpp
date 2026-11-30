// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSortAdjustNode.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSortAdjustNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// GLOBAL PC1.2.1 0x00B401A4 XB1.2.1 0x82A85A48 PC1.2 0x00BA50E8 PC1.1 0x00B6719C PC1.0 0x00B4D514 XB1.0 ? NiSortAdjustNode::ms_RTTI. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSortAdjustNode, NiNode);

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073D7A0 XB1.2.1 0x82639720 PC1.2 0x0090B000 PC1.1 0x007E4580 PC1.0 0x007E43F0 XB1.0 ?.
void NiSortAdjustNode::OnVisible(NiCullingProcess& kCuller)
{
    // determine whether we are clearing or setting the no sort flag
    bool bUseSorting = (m_eSortingMode != SORTING_OFF);

    // Store the index in which the next visible object will be stored
    unsigned int uiNextIndexPre = kCuller.GetVisibleSet()->GetCount();

    // cull normally
    NiNode::OnVisible(kCuller);

    NiVisibleArray* pkVisible = kCuller.GetVisibleSet();

    // Store the index in which the next visible object will be stored
    unsigned int uiNextIndexPost = pkVisible->GetCount();

    // turn on/off sorting on each object that was added while culling the
    // subtree under these items
    unsigned int i;
    for (i = uiNextIndexPre; i < uiNextIndexPost; i++)
        pkVisible->GetAt(i).SetSortObject(bUseSorting);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D920 XB1.2.1 0x826397B0 PC1.2 0x0090B190 PC1.1 0x007E4700 PC1.0 0x007E4560 XB1.0 ?.
NiObject* NiSortAdjustNode::CreateClone(NiCloningProcess& kCloning)
{
    NiSortAdjustNode* pSortNode = new NiSortAdjustNode;
    CopyMembers(pSortNode, kCloning);
    return pSortNode;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073D800 XB1.2.1 0x826395D8 PC1.2 0x0090B060 PC1.1 0x007E45E0 PC1.0 0x007E4450 XB1.0 ?.
void NiSortAdjustNode::ProcessClone(NiCloningProcess& kCloning)
{
    NiNode::ProcessClone(kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D810 XB1.2.1 0x826395E0 PC1.2 0x0090B070 PC1.1 0x007E45F0 PC1.0 0x007E4460 XB1.0 ?.
NiObject* NiSortAdjustNode::CreateObject()
{
    return new NiSortAdjustNode;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073D9C0 XB1.2.1 0x82639868 PC1.2 0x0090B230 PC1.1 0x007E4790 PC1.0 0x007E45F0 XB1.0 ?.
void NiSortAdjustNode::LoadBinary(NiStream& stream)
{
    NiNode::LoadBinary(stream);
    UInt32 val;
    NiStreamLoadBinary(stream, val);
    m_eSortingMode = (SortingMode)val;
    if ((SInt32)val >= 2)
        m_eSortingMode = SORTING_INHERIT;
    if (stream.GetFileVersion() < 0x14000004)
        stream.ReadLinkID();
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073D890 XB1.2.1 0x82639820 PC1.2 0x0090B0F0 PC1.1 0x007E4670 PC1.0 0x007E44E0 XB1.0 ?.
void NiSortAdjustNode::LinkObject(NiStream& stream)
{
    NiNode::LinkObject(stream);

// --- Begin NIF conversion code
    // The accumulator has been removed, but older NIFs will still include it
    if (stream.GetFileVersion() < NiStream::GetVersion(20, 0, 0, 4))
    {
        // Old version of code.  This throws a warning on PS3, so it
        // was changed to not declare the local variable.  If there are
        // side effects, it should be changed back.
        //NiAccumulator* pkAccum 
        //    = (NiAccumulator*) stream.GetObjectFromLinkID();
        
        stream.GetObjectFromLinkID();
    }
// --- End NIF conversion code
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073DA30 XB1.2.1 0x82639900 PC1.2 0x0090B2A0 PC1.1 0x007E4800 PC1.0 0x007E4660 XB1.0 ?.
void NiSortAdjustNode::SaveBinary(NiStream& stream)
{
    NiNode::SaveBinary(stream);

    NiStreamSaveEnum(stream, m_eSortingMode);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073D8C0 XB1.2.1 0x82639650 PC1.2 0x0090B130 PC1.1 0x007E46B0 PC1.0 0x007E4510 XB1.0 ?.
bool NiSortAdjustNode::IsEqual(NiObject* pObject)
{
    if ( !NiNode::IsEqual(pObject) )
        return false;

    NiSortAdjustNode* pSortNode = (NiSortAdjustNode*) pObject;

    if(m_eSortingMode != pSortNode->m_eSortingMode)
        return false;

    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiSortAdjustNode::CopyMembers(NiSortAdjustNode* pkDest, NiCloningProcess& kCloning)
{
    NiNode::CopyMembers(pkDest, kCloning);
    pkDest->m_eSortingMode = m_eSortingMode;
}

// FUNCTION PC1.2.1 0x0073D8F0 XB1.2.1 0x826396C0 PC1.2 0x0090B160 PC1.1 0x007E46E0 PC1.0 0x007E4540 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00721A50 XB1.2.1 ? PC1.2 0x0090B120 PC1.1 0x007E46A0 PC1.0 F0x007E6D00 XB1.0 ?.
bool NiSortAdjustNode::RegisterStreamables(NiStream& stream)
{
    return NiNode::RegisterStreamables(stream);
}

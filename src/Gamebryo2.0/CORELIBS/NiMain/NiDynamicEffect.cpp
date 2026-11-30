// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"

// INIT PC1.2.1 0x00A09C20 XB1.2.1 ? PC1.2 0x00A05C30 PC1.1 0x009DBA50 PC1.0 0x009CA400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FA88 XB1.2.1 0x82A85080 PC1.2 0x00BA4988 PC1.1 0x00B62008 PC1.0 0x00B48388 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiDynamicEffect, NiAVObject);

// FUNCTION PC1.2.1 0x00708D10 XB1.2.1 ? PC1.2 0x008D4350 PC1.1 0x006FE830 PC1.0 0x006FEA30 XB1.0 ?.
template <>
inline NiTPointerListBase<NiTPointerAllocator<UInt32>, NiNode * >::~NiTPointerListBase()
{
    this->RemoveAll();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00708E40 XB1.2.1 ? PC1.2 0x008D4560 PC1.1 0x00702090 PC1.0 0x007022F0 XB1.0 ?.
void NiDynamicEffect::AttachAffectedNode(NiNode* pkAffectedNode)
{
    if (m_kAffectedNodeList.FindPos(pkAffectedNode))
        return;
    m_kAffectedNodeList.AddHead(pkAffectedNode);
    pkAffectedNode->AttachEffect(this);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0070B930 XB1.2.1 ? PC1.2 F0x008D4880 PC1.1 0x006FECB0 PC1.0 0x006FEE60 XB1.0 ?.
void NiDynamicEffect::DetachAffectedNode(NiNode* pkAffectedNode)
{
    NiNodeList::NiTListIterator position =
        m_kAffectedNodeList.FindPos(pkAffectedNode);
    if (!position)
        return;
    m_kAffectedNodeList.RemovePos(position);
    pkAffectedNode->DetachEffect(this);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00708B00 XB1.2.1 0x825F33B8 PC1.2 0x008D41A0 PC1.1 0x006FE620 PC1.0 0x006FE810 XB1.0 ?.
void NiDynamicEffect::CopyMembers(NiDynamicEffect* pkDest, NiCloningProcess& kCloning)
{
    NiAVObject::CopyMembers(pkDest, kCloning);

    // DO NOT copy the index - this must be unique across all lights, or the
    // renderers will get confused...
    // pDest->m_iIndex = m_iIndex;

    // This should be 0, as we should not be cloning during a Click pass...
    pkDest->m_uiPushCount = m_uiPushCount;

    // This is dubious - it should be safe, but the Rev ID could simply be
    // incremented, since these are two different lights.
    pkDest->m_uiRevID = m_uiRevID;

    // Copy m_bOn so that effects will retain the state.
    pkDest->m_bOn = m_bOn;

    // The list m_illuminatedNodeList is not processed.  The application
    // has the responsibility for cloning the relationships between the
    // lights and nodes.
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00708C30 XB1.2.1 0x825F3538 PC1.2 0x008D4270 PC1.1 0x006FE750 PC1.0 0x006FE950 XB1.0 ?.
bool NiDynamicEffect::IsEqual(NiObject* pkObject)
{
    if ( !NiAVObject::IsEqual(pkObject) )
        return false;

    NiDynamicEffect* pkEffect = (NiDynamicEffect*) pkObject;

    // node pointers
    unsigned int uiCount0 = m_kAffectedNodeList.GetSize();
    unsigned int uiCount1 = pkEffect->m_kAffectedNodeList.GetSize();
    if ( uiCount0 != uiCount1 )
        return false;

    if ( uiCount0 > 0 )
    {
        NiTListIterator kPos0 = m_kAffectedNodeList.GetHeadPos();
        NiTListIterator kPos1 = pkEffect->m_kAffectedNodeList.GetHeadPos();
        while ( kPos0 )
        {
            NiNode* pkNode0 = m_kAffectedNodeList.GetNext(kPos0);
            NiNode* pkNode1 = pkEffect->m_kAffectedNodeList.GetNext(kPos1);

            if ( (pkNode0 && !pkNode1) || (!pkNode0 && pkNode1) )
                return false;

            // Do not compare pkNode0 and pkNode1 for equality here.  Same
            // recursive loop problem as in RegisterStreamables.  The
            // comparisons of lights in NiNode::IsEqual will catch any
            // nonequalities.

        }
    }

        // node pointers
    uiCount0 = m_kUnaffectedNodeList.GetSize();
    uiCount1 = pkEffect->m_kUnaffectedNodeList.GetSize();
    if ( uiCount0 != uiCount1 )
        return false;

    if ( uiCount0 > 0 )
    {
        NiTListIterator kPos0 = m_kUnaffectedNodeList.GetHeadPos();
        NiTListIterator kPos1 = pkEffect->m_kUnaffectedNodeList.GetHeadPos();
        while ( kPos0 )
        {
            NiNode* pkNode0 = m_kUnaffectedNodeList.GetNext(kPos0);
            NiNode* pkNode1 = pkEffect->m_kUnaffectedNodeList.GetNext(kPos1);

            if ( (pkNode0 && !pkNode1) || (!pkNode0 && pkNode1) )
                return false;

            // Do not compare pkNode0 and pkNode1 for equality here.  Same
            // recursive loop problem as in RegisterStreamables.  The
            // comparisons of lights in NiNode::IsEqual will catch any
            // nonequalities.

        }
    }
    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00709160 XB1.2.1 0x825F3B28 PC1.2 0x008D48D0 PC1.1 0x006FED00 PC1.0 0x006FEEB0 XB1.0 ?.
void NiDynamicEffect::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiAVObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiDynamicEffect::ms_RTTI.GetName()));

    if ( !m_kAffectedNodeList.IsEmpty())
    {
        int i = 0;
        char acPrefix[64];

        NiTListIterator kPos = m_kAffectedNodeList.GetHeadPos();
        while ( kPos )
        {
            NiNode* pkNode = m_kAffectedNodeList.GetNext(kPos);
            NiSprintf(acPrefix, 64, "affected node[%d]", i);
            pkStrings->Add(NiGetViewerString(acPrefix,pkNode));
            i++;
        }

        kPos = m_kUnaffectedNodeList.GetHeadPos();
        while ( kPos )
        {
            NiNode* pkNode = m_kUnaffectedNodeList.GetNext(kPos);
            NiSprintf(acPrefix, 64, "unaffected node[%d]", i);
            pkStrings->Add(NiGetViewerString(acPrefix,pkNode));
            i++;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00708CE0 XB1.2.1 0x825F3650 PC1.2 0x008D4320 PC1.1 0x006FE800 PC1.0 0x006FEA00 XB1.0 ?.
bool NiDynamicEffect::IsUnaffectedNode(NiNode* pkPossibleNode)
{
    NiTListIterator kPos = m_kUnaffectedNodeList.GetHeadPos();
    while ( kPos )
    {
        NiNode* pkNode = m_kUnaffectedNodeList.GetNext(kPos);
        if (pkNode == pkPossibleNode)
            return true;
    }
    return false;
}

int NiDynamicEffect::ms_iNextIndex = 1;

// FUNCTION PC1.2.1 0x007090C0 XB1.2.1 0x825F3850 PC1.2 0x008D47E0 PC1.1 0x006FEC10 PC1.0 0x006FEDC0 XB1.0 ?.
NiDynamicEffect::NiDynamicEffect() : m_bOn(true), m_uiPushCount(0),
    m_uiRevID(1)
{
    // bookkeeping
#if !defined(WIN32) && !defined(_XENON)
    ms_kCritSec.Lock();
    m_iIndex = ms_iNextIndex++;
    ms_kCritSec.Unlock();
#else
    m_iIndex = InterlockedIncrement((LONG*)&ms_iNextIndex);
#endif
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00708DA0 XB1.2.1 0x825F3710 PC1.2 0x008D44C0 PC1.1 0x006FE8A0 PC1.0 0x006FEAA0 XB1.0 ?.
NiDynamicEffect::~NiDynamicEffect()
{
    DetachAllAffectedNodes();
    DetachAllUnaffectedNodes();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00708B80 XB1.2.1 ? PC1.2 F0x008D6350 PC1.1 0x007011B0 PC1.0 0x00701410 XB1.0 ?.
void NiDynamicEffect::DetachAllAffectedNodes()
{
    while (m_kAffectedNodeList.m_uiCount)
    {
        NiNode* pkNode = m_kAffectedNodeList.m_pkHead->m_element;
        NiNodeList* list = &m_kAffectedNodeList;
        NiTListItem<NiNode*>* item = list->m_pkHead;
        list->m_pkHead = item->m_pkNext;
        if (list->m_pkHead)
            list->m_pkHead->m_pkPrev = 0;
        else
            list->m_pkTail = 0;
        list->DeleteItem(item);
        --list->m_uiCount;
        pkNode->DetachEffect(this);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00708BE0 XB1.2.1 0x825F34B0 PC1.2 0x008D4220 PC1.1 0x006FE700 PC1.0 0x006FE900 XB1.0 ?.
void NiDynamicEffect::DetachAllUnaffectedNodes()
{
    while(!m_kUnaffectedNodeList.IsEmpty())
    {
        m_kUnaffectedNodeList.RemoveHead();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00708EB0 XB1.2.1 0x825F3948 PC1.2 0x008D45D0 PC1.1 0x006FE9C0 PC1.0 0x006FEBC0 XB1.0 ?.
void NiDynamicEffect::LoadBinary(NiStream& kStream)
{
    NiAVObject::LoadBinary(kStream);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 102))
    {
        NiBool bValue;
        NiStreamLoadBinary(kStream, bValue);
        m_bOn = (bValue != 0);
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(4, 1, 0, 0))
    {
        // read affected node pointers (no need to process)
        int iListSize;
        NiStreamLoadBinary(kStream,iListSize);
        for (int i = 0; i < iListSize; i++)
        {
            NiNode* pkNode;
            NiStreamLoadBinary(kStream,pkNode);
        }
    }
    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 14))
    {
        kStream.ReadMultipleLinkIDs();  // m_kUnaffectedNodeList
    }

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00708F90 XB1.2.1 0x825F3790 PC1.2 0x008D46B0 PC1.1 0x006FEAA0 PC1.0 0x006FECA0 XB1.0 ?.
void NiDynamicEffect::LinkObject(NiStream& kStream)
{
    NiAVObject::LinkObject(kStream);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 14))
    {
        // link lights in reverse order (for IsEqual to work properly)
        unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    
        while (uiSize--)
        {
            NiNode* pkNode = 
                (NiNode*) kStream.GetObjectFromLinkID();

            if (pkNode)
            {
                m_kUnaffectedNodeList.AddHead(pkNode);
            }
        }
    }
    // Affected nodes will be linked by the nodes themselves.  They
    // should not be linked here (else you get a recursive loop).
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709020 XB1.2.1 0x825F3A50 PC1.2 0x008D4740 PC1.1 0x006FEB20 PC1.0 0x006FED20 XB1.0 ?.
void NiDynamicEffect::SaveBinary(NiStream& kStream)
{
    NiAVObject::SaveBinary(kStream);

    // Save switch starting with version 10.1.0.102
    NiBool bValue = m_bOn;
    NiStreamSaveBinary(kStream, bValue);
        
    // save unaffected nodes
    int iListSize = m_kUnaffectedNodeList.GetSize();
    NiStreamSaveBinary(kStream, iListSize);
    if (iListSize > 0)
    {
        // save in reverse order because lights will link faster that way
        NiTListIterator kPos = m_kUnaffectedNodeList.GetTailPos();
        while (kPos)
        {
            kStream.SaveLinkID(m_kUnaffectedNodeList.GetPrev(kPos));
        }
    }
}

// FUNCTION PC1.2.1 0x00708D80 XB1.2.1 ? PC1.2 0x008D44A0 PC1.1 0x006FE880 PC1.0 0x006FEA80 XB1.0 ?.


// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00708B40 XB1.2.1 ? PC1.2 F0x008D41E0 PC1.1 F0x007078B0 PC1.0 F0x006FE850 XB1.0 ?.
bool NiDynamicEffect::RegisterStreamables(NiStream& kStream)
{
    return NiAVObject::RegisterStreamables(kStream);
}

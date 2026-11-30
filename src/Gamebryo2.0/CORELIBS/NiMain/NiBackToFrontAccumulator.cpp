// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBackToFrontAccumulator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBackToFrontAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007332B0 XB1.2.1 ? PC1.2 F0x007B8500 PC1.1 0x00858460 PC1.0 0x00858390 XB1.0 ?.
template <>
inline NiTListBase<NiTPointerAllocator<unsigned int >, NiGeometry * >::~NiTListBase()
{
}
// FUNCTION PC1.2.1 0x007332C0 XB1.2.1 ? PC1.2 F0x007B85F0 PC1.1 0x007B6C20 PC1.0 0x007B6B70 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiGeometry * >;

// INIT PC1.2.1 0x00A0A440 XB1.2.1 ? PC1.2 F0x00A06310 PC1.1 0x009E9190 PC1.0 0x009D7B40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40110 XB1.2.1 0x82A859A0 PC1.2 0x00BA4E80 PC1.1 0x00B66D14 PC1.0 0x00B4D08C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBackToFrontAccumulator, NiAccumulator);

// FUNCTION PC1.2.1 0x00733440 XB1.2.1 ? PC1.2 0x007B90B0 PC1.1 0x007B6D80 PC1.0 0x007B6CD0 XB1.0 ?.
template <>
inline NiTPointerListBase<NiTPointerAllocator<UInt32>, NiGeometry * >::~NiTPointerListBase()
{
    this->RemoveAll();
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBackToFrontAccumulator::RemoveAllItems()
{
    GeometryList* list = &m_kItems;
    if (!list->m_uiCount)
        return;
    do
    {
        NiTListItem<NiGeometry*>* listItem = list->m_pkHead;
        list->m_pkHead = listItem->m_pkNext;
        if (list->m_pkHead)
            list->m_pkHead->m_pkPrev = 0;
        else
            list->m_pkTail = 0;
        list->DeleteItem(listItem);
        --list->m_uiCount;
    } while (m_kItems.m_uiCount);
}

// FUNCTION PC1.2.1 0x00733710 XB1.2.1 0x8262CE00 PC1.2 0x008FE580 PC1.1 0x007B7030 PC1.0 0x007B6F80 XB1.0 ?.
NiBackToFrontAccumulator::NiBackToFrontAccumulator()
    : m_kItemsToSortAndRender(0), m_iNumItems(0), m_iMaxItems(0), m_ppkItems(0),
      m_pfDepths(0)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007331B0 XB1.2.1 ? PC1.2 0x008FE0C0 PC1.1 0x007B6B00 PC1.0 0x007B6A50 XB1.0 ?.
// FUNCTION PC1.2.1 0x007334D0 XB1.2.1 0x8262CB50 PC1.2 0x008FE340 PC1.1 0x007B6DF0 PC1.0 0x007B6D40 XB1.0 ?.
NiBackToFrontAccumulator::~NiBackToFrontAccumulator()
{
    delete[] m_ppkItems;
    delete[] m_pfDepths;

    // DO NOT delete the NiGeometries!
    while (m_kItems.GetSize())
        m_kItems.RemoveHead();
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007335A0 XB1.2.1 0x8262CC30 PC1.2 0x008FE410 PC1.1 0x007B6EC0 PC1.0 0x007B6E10 XB1.0 ?.
void NiBackToFrontAccumulator::RegisterObjectArray(NiVisibleArray& kArray)
{
    const unsigned int uiQuantity = kArray.GetCount();
    for (unsigned int i = 0; i < uiQuantity; i++)
    {
        NiGeometry* pkObject = &kArray.GetAt(i);
        // All geometry gets added to the list
        m_kItems.AddTail(pkObject);
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00733200 XB1.2.1 ? PC1.2 0x008FE120 PC1.1 0x007B6B40 PC1.0 0x007B6A90 XB1.0 ?.
float NiBackToFrontAccumulator::ChoosePivot(SInt32 l, SInt32 r) const
{
    // Check the first, middle, and last element. Choose the one which falls
    // between the other two. This has a good chance of discouraging 
    // quadratic behavior from qsort.
    // In the case when all three are equal, this code chooses the middle
    // element, which will prevent quadratic behavior for a list with 
    // all elements equal.

    int m = (l + r) >> 1;

    if (m_pfDepths[l] < m_pfDepths[m])
    {
        if (m_pfDepths[m] < m_pfDepths[r])
        {
            return m_pfDepths[m];
        }
        else
        {
            if (m_pfDepths[l] < m_pfDepths[r])
                return m_pfDepths[r];
            else
                return m_pfDepths[l];
        }
    }
    else
    {
        if (m_pfDepths[l] < m_pfDepths[r])
        {
            return m_pfDepths[l];
        }
        else
        {
            if (m_pfDepths[m] < m_pfDepths[r])
                return m_pfDepths[r];
            else
                return m_pfDepths[m];
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x007332E0 XB1.2.1 0x8262C968 PC1.2 0x008FE1E0 PC1.1 0x007B6C40 PC1.0 0x007B6B90 XB1.0 ?.
void NiBackToFrontAccumulator::FinishAccumulating()
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    assert(pkRenderer);
    if (!pkRenderer)
        return;

    Sort();
    m_iCurrItem = m_iNumItems;

    NiGeometry* pkItem =  m_iCurrItem ? m_ppkItems[--m_iCurrItem] : 0;

    while (pkItem)
    {
        pkItem->RenderImmediate(pkRenderer);
        pkItem = m_iCurrItem ? m_ppkItems[--m_iCurrItem] : 0;
    }

    // DO NOT delete the NiGeometries!
    while (m_kItems.GetSize())
        m_kItems.RemoveHead();

    NiAccumulator::FinishAccumulating();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00733600 XB1.2.1 0x8262CCC8 PC1.2 0x008FE470 PC1.1 0x007B6F20 PC1.0 0x007B6E70 XB1.0 ?.
void NiBackToFrontAccumulator::Sort()
{
    if (!m_kItemsToSortAndRender)
        m_kItemsToSortAndRender = &m_kItems;
    m_iNumItems = m_kItemsToSortAndRender->m_uiCount;
    if (!m_iNumItems)
        return;

    if (m_iNumItems > m_iMaxItems)
    {
        NiFree(m_ppkItems);

        m_iMaxItems = m_iNumItems;
        m_ppkItems = new NiGeometry*[m_iMaxItems];
        delete[] m_pfDepths;
        m_pfDepths = new float[m_iMaxItems];
    }

    NiTListItem<NiGeometry*>* kPos = m_kItemsToSortAndRender->GetHeadPos();
    NiPoint3 kViewDir = m_pkCamera->GetWorldDirection();

    for (int i = 0; i < m_iNumItems; i++)
    {
        NiGeometry*& pkItem = kPos->m_element;
        kPos = kPos->m_pkNext;
        m_ppkItems[i] = pkItem;
        m_pfDepths[i] = m_ppkItems[i]->GetWorldBound().m_kCenter * kViewDir;
    }

    SortObjectsByDepth(0, m_iNumItems - 1);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00733380 XB1.2.1 0x8262CA70 PC1.2 0x008FE280 PC1.1 0x007B6CD0 PC1.0 0x007B6C20 XB1.0 ?.
void NiBackToFrontAccumulator::SortObjectsByDepth(SInt32 l, SInt32 r)
{
    if (r > l)
    {
        int i, j;

        i = l - 1;
        j = r + 1;
        float fPivot = ChoosePivot(l, r);

        for (;;)
        {
            do 
            {
                j--;
            } while (fPivot < m_pfDepths[j]);

            do
            {
                i++;
            } while (m_pfDepths[i] < fPivot);

            if (i < j)
            {
                NiGeometry* pkObjTemp = m_ppkItems[i];
                m_ppkItems[i] = m_ppkItems[j];
                m_ppkItems[j] = pkObjTemp;
                float fTemp = m_pfDepths[i];
                m_pfDepths[i] = m_pfDepths[j];
                m_pfDepths[j] = fTemp;
            }
            else
            {
                break;
            }
        }

        if (j == r)
        {
            SortObjectsByDepth(l, j - 1);
        }
        else
        {
            SortObjectsByDepth(l, j);
            SortObjectsByDepth(j + 1, r);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00733770 XB1.2.1 0x8262CEC0 PC1.2 0x008FE5E0 PC1.1 0x007B7090 PC1.0 0x007B6FE0 XB1.0 ?.
NiObject* NiBackToFrontAccumulator::CreateClone(NiCloningProcess& kCloning)
{
    NiBackToFrontAccumulator* pkAccum = new NiBackToFrontAccumulator;
    CopyMembers(pkAccum, kCloning);
    return pkAccum;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00733290 XB1.2.1 0x8262C8C8 PC1.2 0x008FE1C0 PC1.1 0x007B6BF0 PC1.0 0x007B6B40 XB1.0 ?.
bool NiBackToFrontAccumulator::IsEqual(NiObject* pkObject)
{
    if (!NiAccumulator::IsEqual(pkObject))
        return false;

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2A0 XB1.2.1 ? PC1.2 F0x00986AE0 PC1.1 F0x007B6BD0 PC1.0 F0x007B6B20 XB1.0 ?.
void NiBackToFrontAccumulator::CopyMembers(NiBackToFrontAccumulator* pkDest, NiCloningProcess& kCloning)
{
    NiAccumulator::CopyMembers(pkDest, kCloning);
}

// FUNCTION PC1.2.1 0x007334B0 XB1.2.1 ? PC1.2 0x007B9310 PC1.1 0x007B6DD0 PC1.0 0x007B6D20 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiBackToFrontAccumulator::RegisterStreamables(NiStream& kStream)
{
    return NiAccumulator::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x007334A0 XB1.2.1 ? PC1.2 0x007B9300 PC1.1 F0x007B6D80 PC1.0 F0x007B6CD0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
void NiBackToFrontAccumulator::SaveBinary(NiStream& kStream)
{
    NiAccumulator::SaveBinary(kStream);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E8550 XB1.2.1 ? PC1.2 F0x0096F530 PC1.1 F0x00788290 PC1.0 F0x00788520 XB1.0 ?.
void NiBackToFrontAccumulator::LoadBinary(NiStream& kStream)
{
    NiAccumulator::LoadBinary(kStream);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
void NiBackToFrontAccumulator::LinkObject(NiStream& kStream)
{
    NiAccumulator::LinkObject(kStream);
}

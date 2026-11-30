// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESCondition.cpp).
#include <float.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include "TESShared/TESCondition.h"
#include "TESShared/TESConditionItem.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectREFR.h"
#include <time.h>
#include <stdio.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESCondition::AddConditionItem(TESConditionItem* apCondItem)
{
    listConditions.Append(apCondItem);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056A7B0 XB1.2.1 0x822C3CF8 PC1.2 0x0056A730 PC1.1 0x0055DF50 PC1.0 0x0055E5A0 XB1.0 ?.
void TESCondition::Load(TESFile* apFile)
{
    if (!apFile)
        return;
    if (apFile->GetTESChunk() == 'TDTC' || apFile->GetTESChunk() == 'ADTC')
    {
        TESConditionItem* pCondItem = new TESConditionItem;
        pCondItem->Load(apFile);
        AddConditionItem(pCondItem);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056A4B0 XB1.2.1 ? PC1.2 0x0056A430 PC1.1 0x0055DC20 PC1.0 0x0055E270 XB1.0 ?.
bool TESCondition::Compare(TESCondition* apCompare)
{
    BSSimpleList<TESConditionItem*>* pCompList = &apCompare->listConditions;
    BSSimpleList<TESConditionItem*>* pList = &listConditions;
    while (pCompList)
    {
        if (pCompList->IsEmpty())
            break;
        if (!pList || (pList->IsEmpty()))
            return true;
        if (pList->m_item->Compare(pCompList->m_item))
            return true;
        pCompList = pCompList->m_pkNext;
        pList = pList->m_pkNext;
    }
    if (pList && (pList->m_pkNext || pList->m_item))
        return true;
    return false;
}

// Number of parameters of a condition function.
// Whether a parameter of a condition function is a form.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056A750 XB1.2.1 ? PC1.2 0x0056A6D0 PC1.1 0x0055DEE0 PC1.0 0x0055E530 XB1.0 ?.
void TESCondition::ClearAllConditionItems()
{
    for (BSSimpleList<TESConditionItem*>* node = &listConditions; node && !node->IsEmpty(); )
    {
        delete node->m_item;
        BSSimpleList<TESConditionItem*>* pList = node->m_pkNext;
        if (pList)
        {
            node->m_pkNext = pList->m_pkNext;
            node->m_item = pList->m_item;
            // A plain list node: the TESCondition destructor is not run.
            operator delete(pList);
        }
        else
            node->m_item = 0;
    }
}

// FUNCTION PC1.2.1 0x0056A7A0 XB1.2.1 ? PC1.2 0x0056A720 PC1.1 0x0055DF40 PC1.0 0x0055E590 XB1.0 ?.
TESCondition::~TESCondition()
{
    ClearAllConditionItems();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056A450 XB1.2.1 0x822C3C88 PC1.2 0x0056A3D0 PC1.1 0x0055DBC0 PC1.0 0x0055E210 XB1.0 ?.
void TESCondition::Save()
{
    for (BSSimpleList<TESConditionItem*>* pList = &listConditions; pList; pList = pList->m_pkNext)
    {
        if (pList->IsEmpty())
            break;
        pList->m_item->Save();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056A480 XB1.2.1 0x822C3E28 PC1.2 0x0056A400 PC1.1 0x0055DBF0 PC1.0 0x0055E240 XB1.0 ?.
void TESCondition::InitItem(TESForm* apOwner)
{
    for (BSSimpleList<TESConditionItem*>* pList = &listConditions; pList && (!pList->IsEmpty()); pList = pList->m_pkNext)
        pList->m_item->InitItem(apOwner);
}

// FUNCTION PC1.2.1 0x00434920 XB1.2.1 ? PC1.2 0x00568E90 PC1.1 F0x0055C6E0 PC1.0 F0x0055CD30 XB1.0 ?.
TESCondition::TESCondition()
{
    listConditions.m_item = 0;
    listConditions.m_pkNext = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056A510 XB1.2.1 0x822C40B0 PC1.2 0x0056A490 PC1.1 0x0055DC90 PC1.0 0x0055E2E0 XB1.0 ?.
bool TESCondition::IsTrue(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, bool& abDispositionFailure, TESCondition* apExtraCondition)
{
    BSSimpleList<TESConditionItem*>* pList = &listConditions;
    bool bLast = false;
    bool bTrue = true;
    bool bOrBlock = false;
    bool bOrAnyRunOnTarget = false;
    bool bOrNoneTrue = false;
    bool bUsedExtraList = false;
    abDispositionFailure = false;
    bool bFailed = false;
    if (apTargetRef)
    {
        TESObjectREFR* pxtarg = apTargetRef->GetXTarget();
        if (pxtarg)
            apTargetRef = pxtarg;
    }
    while (pList)
    {
        if (pList->IsEmpty())
            break;
        TESConditionItem* pCond = pList->m_item;
        bool bRunOnTarget = false;
        if (!bOrBlock)
        {
            if (!pCond->GetOr())
            {
                bLast = pCond->IsTrue(apActionRef, apTargetRef, bRunOnTarget);
                if (bTrue && bLast)
                    bTrue = true;
                else
                    bTrue = false;
                if (bRunOnTarget)
                    abDispositionFailure = true;
                else if (!bLast)
                    bFailed = true;
            }
            else
            {
                bLast = pCond->IsTrue(apActionRef, apTargetRef, bRunOnTarget);
                bOrBlock = true;
                bOrNoneTrue = false;
                bOrAnyRunOnTarget = bRunOnTarget;
                if (!bRunOnTarget && !bLast)
                    bOrNoneTrue = true;
            }
        }
        else
        {
            if (!bLast)
            {
                bLast = pCond->IsTrue(apActionRef, apTargetRef, bRunOnTarget);
                if (bOrAnyRunOnTarget || bRunOnTarget)
                {
                    bOrAnyRunOnTarget = true;
                }
                else
                    bOrAnyRunOnTarget = bRunOnTarget;
                if (!bRunOnTarget && !bLast)
                    bOrNoneTrue = true;
            }
            if (!(*(UInt8*)pCond & 1))
            {
                bOrBlock = false;
                if (bTrue && bLast)
                    bTrue = true;
                else
                {
                    bTrue = false;
                    if (bOrAnyRunOnTarget && !bOrNoneTrue)
                        abDispositionFailure = true;
                    else
                        bFailed = true;
                }
            }
        }
        if (!bTrue && !bOrBlock && !abDispositionFailure)
            break;
        pList = pList->m_pkNext;
        if (apExtraCondition && !bUsedExtraList && (!pList || (pList->IsEmpty())))
        {
            pList = &apExtraCondition->listConditions;
            bUsedExtraList = true;
        }
    }
    if (bOrBlock)
    {
        if (bTrue && bLast)
            bTrue = true;
        else
        {
            bTrue = false;
            if (bOrAnyRunOnTarget && !bOrNoneTrue)
                abDispositionFailure = true;
            else
                bFailed = true;
        }
    }
    if (bTrue || bFailed)
        abDispositionFailure = false;
    return bTrue;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056A950 XB1.2.1 ? PC1.2 0x0056A8D0 PC1.1 0x0055E0D0 PC1.0 0x0055E720 XB1.0 ?.
bool TESCondition::IsTrue(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef)
{
    bool bIgnoreMe;
    return IsTrue(apActionRef, apTargetRef, bIgnoreMe, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056A850 XB1.2.1 0x822C3EA8 PC1.2 0x0056A7D0 PC1.1 0x0055DFE0 PC1.0 0x0055E630 XB1.0 ?.
void TESCondition::Copy(TESCondition* apCopy)
{
    ClearAllConditionItems();
    BSSimpleList<TESConditionItem*>* pList = &listConditions;
    for (BSSimpleList<TESConditionItem*>* pCopyList = &apCopy->listConditions; pCopyList && (!pCopyList->IsEmpty()); pCopyList = pCopyList->m_pkNext)
    {
        TESConditionItem* pCondItem = new TESConditionItem;
        pCondItem->Copy(pCopyList->m_item);
        if (pCondItem)
        {
            BSSimpleList<TESConditionItem*>* tail = pList;
            while (tail->m_pkNext)
                tail = tail->m_pkNext;
            if (tail->m_item)
            {
                BSSimpleList<TESConditionItem*>* node = (BSSimpleList<TESConditionItem*>*)FormHeap_Allocate(sizeof(BSSimpleList<TESConditionItem*>));
                if (node)
                {
                    node->m_item = pCondItem;
                    node->m_pkNext = 0;
                }
                else
                    node = 0;
                tail->m_pkNext = node;
            }
            else
                tail->m_item = pCondItem;
        }
        if (pList->m_pkNext)
            pList = pList->m_pkNext;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056A3B0 XB1.2.1 ? PC1.2 0x0056A330 PC1.1 0x0055DB20 PC1.0 0x0055E170 XB1.0 ?.
bool TESCondition::CheckValue(ENUM_COMPARISON_CONDITION aiCondition, float afVal1, float afVal2)
{
    switch (aiCondition)
    {
    case CC_EQUAL:
        if (afVal1 == afVal2)
            return true;
        return false;
    case CC_NOT_EQUAL:
        if (afVal1 != afVal2)
            return true;
        return false;
    case CC_GREATER_THAN:
        if (!(afVal1 <= afVal2))
            return true;
        return false;
    case CC_GREATER_THAN_EQUAL:
        if (!(afVal1 < afVal2))
            return true;
        return false;
    case CC_LESS_THAN:
        if (!(afVal1 >= afVal2))
            return true;
        return false;
    case CC_LESS_THAN_EQUAL:
        if (!(afVal1 > afVal2))
            return true;
        return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESConditionItem::GetOr()
{
    return (Data.iFlags & 1) ? true : false;
}

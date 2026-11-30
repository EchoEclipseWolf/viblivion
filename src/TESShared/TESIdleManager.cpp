// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESIdleManager.cpp).
#include <ctype.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <intrin.h>
#include <malloc.h>
#include "TESShared/BSTCaseInsensitiveStringMap.h"
#include "BSShared/BSTPersistentList.h"
#include "TESShared/MessageHandler.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectREFR.h"
#include <time.h>
template <>
bool NiTMapBase<NiTPointerAllocator<UInt32>, const char*, IDLE_ANIM_ROOT*>::GetAt(const char* key, IDLE_ANIM_ROOT*& val) const;

template <>
void NiTMapBase<NiTPointerAllocator<UInt32>, const char*, IDLE_ANIM_ROOT*>::SetAt(const char* key, IDLE_ANIM_ROOT* value);


// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005216A0 XB1.2.1 ? PC1.2 0x005218D0 PC1.1 0x00516690 PC1.0 0x00516C20 XB1.0 ?.
NiFormArray* TESIdleManager::AddRootIdleArray(TESForm* apForm)
{
    NiFormArray* pretarray = 0;
    if (apForm)
    {
        BSStringT<char> idledir;
        TESIdleManager::GetIdleDirName(TESModel::GetModel(apForm), idledir);
        pretarray = AddRootIdleArray(idledir.m_data);
    }
    return pretarray;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFormArray* TESIdleManager::GetRootIdleArray(const char* apIdleDir)
{
    NiFormArray* pretarray = 0;
    if (apIdleDir && *apIdleDir)
    {
        IDLE_ANIM_ROOT* proot = 0;
        if (IdleArrayMap.GetAt((const char*)apIdleDir, proot) && proot)
            pretarray = &proot->IdleArray;
    }
    return pretarray;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005215C0 XB1.2.1 0x82271628 PC1.2 0x005217F0 PC1.1 0x005165C0 PC1.0 0x00516B50 XB1.0 ?.
NiFormArray* TESIdleManager::AddRootIdleArray(const char* apIdleDir)
{
    NiFormArray* pretarray = 0;
    if (apIdleDir && *apIdleDir)
    {
        pretarray = GetRootIdleArray(apIdleDir);
        if (!pretarray)
        {
            IDLE_ANIM_ROOT* proot = new IDLE_ANIM_ROOT;
            proot->IdleDir.Set(apIdleDir, 0);
            proot->IdleArray.SetSize(1);
            proot->IdleArray.m_uiGrowBy = 1;
            proot->pKFFileList = pModelLoader->BuildKFFileList(apIdleDir, 1);
            IdleArrayMap.SetAt(apIdleDir, proot);
            pretarray = &proot->IdleArray;
        }
    }
    return pretarray;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00521730 XB1.2.1 ? PC1.2 0x00521960 PC1.1 0x005163F0 PC1.0 0x00516980 XB1.0 ?.
NiFormArray* TESIdleManager::GetRootIdleArray(TESForm* apForm)
{
    NiFormArray* pretarray = 0;
    if (apForm)
    {
        BSStringT<char> idledir;
        TESIdleManager::GetIdleDirName(TESModel::GetModel(apForm), idledir);
        pretarray = GetRootIdleArray(idledir.m_data);
    }
    return pretarray;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00521340 XB1.2.1 ? PC1.2 0x00521570 PC1.1 0x005163C0 PC1.0 0x00516950 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00521370 XB1.2.1 0x82271860 PC1.2 0x005215A0 PC1.1 0x00516260 PC1.0 0x005167F0 XB1.0 ?.
void TESIdleManager::GetIdleDirName(const char* apInDir, BSStringT<char>& aOutDir)
{
    char ptempstring[260];
    aOutDir.Free();
    if (!apInDir || !*apInDir)
        return;
    strcpy(ptempstring, apInDir);
    char* pfind = strstr(ptempstring, "IdleAnims");
    if (pfind)
    {
        pfind[9] = 0;
        aOutDir.Set(ptempstring, 0);
        return;
    }
    pfind = strrchr(ptempstring, '\\');
    if (pfind)
    {
        pfind[1] = 0;
        aOutDir.Set(ptempstring, 0);
        aOutDir.operator+=("IdleAnims");
    }
}

// GLOBAL PC1.2.1 0x00B362C4 XB1.2.1 ? PC1.2 0x00B362C4 PC1.1 0x00AF467C PC1.0 0x00ADBC7C XB1.0 ?. Name src: OR PDB
TESObject* TESIdleManager::pUsedItem;
// GLOBAL PC1.2.1 0x00B10A6C XB1.2.1 ? PC1.2 0x00B10A6C PC1.1 0x00AD1A3C PC1.0 0x00ABC43C XB1.0 ?. Name src: OR PDB
SInt32 TESIdleManager::iUsedItemLevel = -1;

// GLOBAL PC1.2.1 0x00B362C0 XB1.2.1 0x82AF14D8 PC1.2 0x00B362C0 PC1.1 0x00AF4678 PC1.0 0x00ADBC78 XB1.0 ?. Name src: OR PDB
TESIdleManager* pIdleManager;
// GLOBAL PC1.2.1 0x00B362C8 XB1.2.1 ? PC1.2 0x00B362C8 PC1.1 0x00AF4680 PC1.0 0x00ADBC80 XB1.0 ?. Name src: OR PDB
bool TESIdleManager::bActivate;

// FUNCTION PC1.2.1 0x00521950 XB1.2.1 ? PC1.2 0x00521B80 PC1.1 0x00516710 PC1.0 0x00516CA0 XB1.0 ?.
TESIdleManager::TESIdleManager()
{
}

// FUNCTION PC1.2.1 0x005219B0 XB1.2.1 ? PC1.2 0x00521BE0 PC1.1 0x005168A0 PC1.0 0x00516E30 XB1.0 ?.
TESIdleManager::~TESIdleManager()
{
    DestroyRootIdleArrays();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00520EB0 XB1.2.1 0x822710E0 PC1.2 0x005210E0 PC1.1 0x00515D50 PC1.0 0x005162C0 XB1.0 ?.
void TESIdleManager::InitIdle(TESIdleForm* apIdle)
{
    if (!apIdle)
        return;
    apIdle->InitItem();
    UInt32 icount = apIdle->GetChildCount();
    for (UInt32 i = 0; i < icount; i++)
    {
        TESIdleForm* pidle = apIdle->GetChildByIndex(i);
        InitIdle(pidle);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00520EF0 XB1.2.1 ? PC1.2 0x00521120 PC1.1 0x00515D90 PC1.0 0x00516300 XB1.0 ?.
TESForm* TESIdleManager::GetUsedItem()
{
    return TESIdleManager::pUsedItem;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00520FA0 XB1.2.1 0x82271190 PC1.2 0x005211D0 PC1.1 0x00515DF0 PC1.0 0x00516360 XB1.0 ?.
void TESIdleManager::InitRootIdleArrays()
{
    NiTMapIterator iter = IdleArrayMap.GetFirstPos();
    while (iter)
    {
        const char* pName;
        IDLE_ANIM_ROOT* proot = 0;
        IdleArrayMap.GetNext(iter, pName, proot);
        if (!proot)
            continue;
        UInt32 icount = proot->IdleArray.m_uiSize;
        for (UInt32 i = 0; i < icount; i++)
        {
            TESIdleForm* pidle = dynamic_cast<TESIdleForm*>((TESForm*)proot->IdleArray.GetFormAt(i));
            InitIdle(pidle);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005217E0 XB1.2.1 0x822712A8 PC1.2 0x00521A10 PC1.1 0x00516760 PC1.0 0x00516CF0 XB1.0 ?.
void TESIdleManager::DestroyRootIdleArrays()
{
    NiTMapIterator iter = IdleArrayMap.GetFirstPos();
    while (iter)
    {
        const char* pName;
        IDLE_ANIM_ROOT* proot = 0;
        IdleArrayMap.GetNext(iter, pName, proot);
        if (!proot)
            continue;
        UInt32 icount = proot->IdleArray.m_uiSize;
        for (UInt32 i = 0; i < icount; i++)
        {
            TESIdleForm* pidle = dynamic_cast<TESIdleForm*>((TESForm*)proot->IdleArray.GetFormAt(i));
            if (pidle)
                delete pidle;
        }
        if (proot->pKFFileList)
        {
            while (!proot->pKFFileList->IsEmpty())
            {
                delete proot->pKFFileList->m_item;
                proot->pKFFileList->RemoveHead();
            }
            delete proot->pKFFileList;
        }
        delete proot;
    }
    IdleArrayMap.RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005210A0 XB1.2.1 0x822714B8 PC1.2 0x005212D0 PC1.1 0x00515EF0 PC1.0 0x00516460 XB1.0 ?.
void TESIdleManager::DestroyRootIdleArrayForms()
{
    NiTMapIterator iter = IdleArrayMap.GetFirstPos();
    while (iter)
    {
        const char* pName;
        IDLE_ANIM_ROOT* proot = 0;
        IdleArrayMap.GetNext(iter, pName, proot);
        if (!proot)
            continue;
        UInt32 icount = proot->IdleArray.m_uiSize;
        for (UInt32 i = 0; i < icount; i++)
        {
            TESIdleForm* pidle = dynamic_cast<TESIdleForm*>((TESForm*)proot->IdleArray.GetFormAt(i));
            if (pidle)
                delete pidle;
        }
        for (UInt32 i = 0; i < proot->IdleArray.m_uiSize; i++)
            proot->IdleArray.m_pBase[i] = 0;
        proot->IdleArray.m_uiSize = 0;
        proot->IdleArray.m_uiESize = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00521190 XB1.2.1 0x82271780 PC1.2 0x005213C0 PC1.1 0x00515FE0 PC1.0 0x00516550 XB1.0 ?.
BSSimpleList<const char*>* TESIdleManager::GetRootFilenameList(const char* apIdleDir)
{
    char searchPath[0x80];
    BSSimpleList<const char*>* pResult = 0;
    if (apIdleDir && *apIdleDir)
    {
        IDLE_ANIM_ROOT* proot = 0;
        strcpy(searchPath, apIdleDir);
        char* plastSlash = strrchr(searchPath, '\\');
        strcpy(plastSlash + 1, "IdleAnims");
        if (IdleArrayMap.GetAt(searchPath, proot) && proot)
            pResult = proot->pKFFileList;
    }
    return pResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00520F00 XB1.2.1 ? PC1.2 0x00521130 PC1.1 0x00515DA0 PC1.0 0x00516310 XB1.0 ?.
void TESIdleManager::SetUsedItem(TESObject* apObject)
{
    pUsedItem = apObject;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00520F10 XB1.2.1 ? PC1.2 0x00521140 PC1.1 0x00515DB0 PC1.0 0x00516320 XB1.0 ?.
SInt32 TESIdleManager::GetUsedItemLevel()
{
    return iUsedItemLevel;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00520F20 XB1.2.1 ? PC1.2 0x00521150 PC1.1 0x00515DC0 PC1.0 0x00516330 XB1.0 ?.
void TESIdleManager::SetUsedItemLevel(SInt32 aiLevel)
{
    iUsedItemLevel = aiLevel;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00520F30 XB1.2.1 ? PC1.2 0x00521160 PC1.1 0x00515DD0 PC1.0 0x00516340 XB1.0 ?.
bool TESIdleManager::GetUsedItemActivate()
{
    return bActivate;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00520F40 XB1.2.1 ? PC1.2 0x00521170 PC1.1 0x00515DE0 PC1.0 0x00516350 XB1.0 ?.
void TESIdleManager::SetUsedItemActivate(bool abactive)
{
    bActivate = abactive;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00521450 XB1.2.1 0x82271950 PC1.2 0x00521680 PC1.1 0x00516490 PC1.0 0x00516A20 XB1.0 ?.
TESIdleForm* TESIdleManager::GetIdleToPlay(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef)
{
    TESIdleForm* pretidle = 0;
    if (apActionRef)
    {
        BSStringT<char> idledir;
        TESIdleManager::GetIdleDirName(TESModel::GetModel(((TESObjectREFR*)apActionRef)->GetObjectReference()), idledir);
        char* data = idledir.m_data;
        if (data && *data)
        {
            IDLE_ANIM_ROOT* pRoot = 0;
            if (IdleArrayMap.GetAt(data, pRoot) && pRoot)
            {
                NiFormArray* pArray = &pRoot->IdleArray;
                UInt32 icount = pArray->m_uiSize;
                for (UInt32 i = 0; i < icount; i++)
                {
                    TESIdleForm* pidle = (TESIdleForm*)pArray->GetFormAt(i);
                    if (!pidle)
                        continue;
                    pretidle = pidle->GetIdleToPlay(apActionRef, (TESObjectREFR*)apTargetRef);
                    if (pretidle)
                        break;
                }
            }
        }
    }
    if (pretidle && pretidle->GetAllowNoFile() && !pretidle->CheckIdleFile())
        pretidle = 0;
    return pretidle;
}

struct IDLE_ANIM_ROOT;
template <class T0, class T1> class BSTPersistentList;
template <class T0, class T1> class NiTMap;
template <class T0> class DFALL;

// FUNCTION PC1.2.1 0x00520F70 XB1.2.1 0x82271A70 PC1.2 0x005211A0 PC1.1 0x005161E0 PC1.0 0x00516770 XB1.0 ?.
// FUNCTION PC1.2.1 0x00520F50 XB1.2.1 ? PC1.2 0x00521180 PC1.1 0x005160A0 PC1.0 0x00516610 XB1.0 ?.
template class NiTMapBase<DFALL<IDLE_ANIM_ROOT * >, char const *, IDLE_ANIM_ROOT * >;

// FUNCTION PC1.2.1 0x00521300 XB1.2.1 0x82271AD8 PC1.2 0x00521530 PC1.1 0x00516220 PC1.0 0x005167B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00521240 XB1.2.1 0x82271B98 PC1.2 0x00521470 PC1.1 0x005160C0 PC1.0 0x00516630 XB1.0 ?.
template class NiTMap<char const *, IDLE_ANIM_ROOT * >;

// FUNCTION PC1.2.1 0x00521320 XB1.2.1 0x82271B38 PC1.2 0x00521550 PC1.1 0x00516240 PC1.0 0x005167D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005212B0 XB1.2.1 0x82271C00 PC1.2 0x005214E0 PC1.1 0x00516130 PC1.0 0x005166A0 XB1.0 ?.
template class NiTStringTemplateMap<NiTMap<char const *, IDLE_ANIM_ROOT * >, IDLE_ANIM_ROOT * >;

// FUNCTION PC1.2.1 0x00521590 XB1.2.1 0x82271CD0 PC1.2 0x005217C0 PC1.1 0x00516340 PC1.0 0x005168D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00521580 XB1.2.1 ? PC1.2 0x005217B0 PC1.1 0x00516330 PC1.0 0x005168C0 XB1.0 ?.


// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00515720 PC1.0 0x00515C90 XB1.0 ?.

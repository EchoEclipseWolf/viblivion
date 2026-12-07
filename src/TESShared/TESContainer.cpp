// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESContainer.cpp).
#include "BSShared/BSAssert.h"
#include <float.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/BSString.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESTexture.h"
#include <time.h>

// FUNCTION PC1.2.1 0x00469690 XB1.2.1 ? PC1.2 0x00469550 PC1.1 0x00463280 PC1.0 0x004632C0 XB1.0 ?.
TESContainer::TESContainer()
{
    contFlag = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
ContainerObject::~ContainerObject()
{
}

// FUNCTION PC1.2.1 0x0046A010 XB1.2.1 0x82190778 PC1.2 0x00469ED0 PC1.1 0x00463B90 PC1.0 0x00463BE0 XB1.0 ?.
TESContainer::~TESContainer()
{
    FreeObjectList();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00469D00 XB1.2.1 0x82190770 PC1.2 0x00469BC0 PC1.1 0x00463AE0 PC1.0 0x00463B30 XB1.0 ?.
void TESContainer::ClearDataComponent()
{
    FreeObjectList();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00463530 PC1.0 0x00463580 XB1.0 ?.
inline void TESContainer::AddDuplicateObject(ContainerObject* pCObj)
{
    if (!pCObj)
        return;
    ContainerObject* pnewobj = new ContainerObject;
    objectList.AddHead(pnewobj);
    pnewobj->i_count = pCObj->i_count;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00469500 XB1.2.1 ? PC1.2 0x004693C0 PC1.1 0x004631D0 PC1.0 0x00463210 XB1.0 ?.
void TESContainer::SetContainerInitialized(bool isInit)
{
    if (isInit)
        contFlag |= 1;
    else
        contFlag &= ~1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004696B0 XB1.2.1 ? PC1.2 0x00469570 PC1.1 0x004632A0 PC1.0 0x004632E0 XB1.0 ?.
void TESContainer::FreeObjectList()
{
    BSSimpleList<ContainerObject*>* pkList = &objectList;
    ContainerObject* pCObj;
    while ((pCObj = pkList->GetItem()) != 0)
    {
        if (pCObj)
            delete pCObj;
        pkList->RemoveHead();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004696F0 XB1.2.1 ? PC1.2 0x004695B0 PC1.1 0x004632E0 PC1.0 0x00463320 XB1.0 ?.
void TESContainer::RemoveObjectIndex(UInt32 aiObjIndex)
{
    BSSimpleList<ContainerObject*>* plist = &objectList;
    SInt32 iindex = 0;
    while (plist && iindex < aiObjIndex)
    {
        plist = plist->m_pkNext;
        iindex++;
    }
    if (!plist)
        return;
    ContainerObject* pCObj = plist->m_item;
    plist->RemoveHead();
    if (pCObj)
        delete pCObj;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004697D0 XB1.2.1 ? PC1.2 0x00469690 PC1.1 0x00463570 PC1.0 0x004635C0 XB1.0 ?.
void TESContainer::Save()
{
    BSSimpleList<ContainerObject*>* pkList = &objectList;
    if (!pkList->m_item)
        return;
    do
    {
        ContainerObject* obj = pkList->m_item;
        if (!obj->pObj->GetDelete())
        {
            CONTAINER_OBJECT_FILE entry;
            entry.iCount = obj->i_count;
            entry.iObjectID = obj->pObj->GetFormIDForSave();
            TESForm::AddChunk(CNTO_ID, &entry, 8);
        }
        pkList = pkList->m_pkNext;
    } while (pkList);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469E90 XB1.2.1 0x82190B48 PC1.2 0x00469D50 PC1.1 0x004635C0 PC1.0 0x00463610 XB1.0 ?.
void TESContainer::InitItem(TESForm* apOwner)
{
    if (GetContainerInitialized())
        return;
    BSSimpleList<ContainerObject*>* plastlist = 0;
    BSSimpleList<ContainerObject*>* pkList = &objectList;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the walk no longer stops early when the first entry is empty.
    if (pkList->m_item)
#endif
    while (pkList)
    {
        ContainerObject* obj = pkList->m_item;
        if (obj)
        {
            obj->InitItem(apOwner);
            if (!obj->pObj)
            {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                if (plastlist)
                {
                    plastlist->Remove(obj);
                    pkList = plastlist->m_pkNext;
                    delete obj;
                }
                else
#else
                // 1.2 change: entries after the first are unlinked through the previous node; before, every entry was removed in place.
#endif
                {
                    pkList->RemoveHead();
                    delete obj;
                }
                continue;
            }
            plastlist = pkList;
        }
        pkList = pkList->m_pkNext;
    }
    contFlag |= 1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469750 XB1.2.1 0x821907E8 PC1.2 0x00469610 PC1.1 0x00463340 PC1.0 0x00463380 XB1.0 ?.
void TESContainer::AddObject(CONTAINER_OBJECT_FILE* apCOFile)
{
    if (!apCOFile || GetContainerInitialized())
        return;
    BSSimpleList<ContainerObject*>* pList = &objectList;
    while (pList)
    {
        if (!pList->GetItem())
            break;
        ContainerObject* pCO = pList->m_item;
        if ((UInt32)(uintptr_t)pCO->pObj == apCOFile->iObjectID)
        {
            pCO->i_count = apCOFile->iCount;
            return;
        }
        pList = pList->m_pkNext;
    }
    ContainerObject* pCO = new ContainerObject;
    pCO->pObj = (TESBoundObject*)(uintptr_t)apCOFile->iObjectID;
    pCO->i_count = apCOFile->iCount;
    objectList.AddHead(pCO);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469820 XB1.2.1 0x82190C40 PC1.2 0x004696E0 PC1.1 0x00463640 PC1.0 0x00463690 XB1.0 ?.
void TESContainer::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESContainer* pCopy = dynamic_cast<TESContainer*>(apCopyFC);
    if (pCopy)
    {
        FreeObjectList();
        if (pCopy->GetContainerInitialized())
            contFlag |= 1;
        else
            contFlag &= ~1;
        for (BSSimpleList<ContainerObject*>* pList = &pCopy->objectList; pList; pList = pList->m_pkNext)
        {
            ContainerObject* obj = pList->m_item;
            if (GetContainerInitialized() && obj) // 1.0/1.1 skip null items
            {
                AddDuplicateObject(obj);
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00469F30 XB1.2.1 0x82190D38 PC1.2 0x00469DF0 PC1.1 0x00463AF0 PC1.0 0x00463B40 XB1.0 ?.
bool TESContainer::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESContainer* pCompare = dynamic_cast<TESContainer*>(apCompareFC);
    if (!pCompare) return true;
    UInt32 iCount = 0;
    for (BSSimpleList<ContainerObject*>* pList = &objectList; pList; pList = pList->m_pkNext)
    {
        ContainerObject* pCO = pList->m_item;
        if (pCO)
        {
            ContainerObject* found = pCompare->GetContainerObject(pCO->pObj);
            if (!found || !pCO->Compare(found))
                return true;
            ++iCount;
        }
    }
    bool different = pCompare->objectList.ItemsInList() != iCount;
    return different;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004698B0 XB1.2.1 0x82190E88 PC1.2 0x00469770 PC1.1 0x004636B0 PC1.0 0x00463700 XB1.0 ?.
float TESContainer::GetContainerWeight()
{
    float weight = 0.0f;
    if (!GetContainerInitialized())
        return 0.0f;
    BSSimpleList<ContainerObject*>* pkList = &objectList;
    if (pkList->GetItem())
    {
        while (pkList)
        {
            ContainerObject* obj = pkList->m_item;
            TESForm* form = obj->pObj;
            pkList = pkList->m_pkNext;
            if (!form->GetDelete())
                weight += TESWeightForm::GetFormWeight(form) * abs(obj->i_count);
        }
    }
    return weight;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469920 XB1.2.1 0x82190F20 PC1.2 0x004697E0 PC1.1 0x00463720 PC1.0 0x00463770 XB1.0 ?.
bool TESContainer::HasObject(TESObject* pObj)
{
    if (!GetContainerInitialized())
        return false;
    BSSimpleList<ContainerObject*>* pkList = &objectList;
    if (pkList->GetItem())
    {
        do
        {
            if (pkList->GetItem()->pObj == pObj)
                return true;
            pkList = pkList->m_pkNext;
        } while (pkList);
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469950 XB1.2.1 ? PC1.2 0x00469810 PC1.1 0x00463750 PC1.0 0x004637A0 XB1.0 ?.
ContainerObject* TESContainer::GetContainerObject(TESObject* pObj)
{
    if (GetContainerInitialized())
    {
        BSSimpleList<ContainerObject*>* pkList = &objectList;
        if (pkList->m_item)
        {
            do
            {
                ContainerObject* obj = pkList->m_item;
                if (obj->pObj == pObj)
                    return obj;
                pkList = pkList->m_pkNext;
            } while (pkList);
        }
    }
    return 0;
}

// Whether the form is gold (form ID 0xF).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00469980 XB1.2.1 ? PC1.2 0x00469840 PC1.1 0x004631F0 PC1.0 0x00463230 XB1.0 ?.
bool TESContainer::IsGold(TESObject* pObj)
{
    bool result = pObj->GetFormID() == 0xF;
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00469520 XB1.2.1 0x82190F70 PC1.2 0x004693E0 PC1.1 0x00463200 PC1.0 0x00463240 XB1.0 ?.
bool TESContainer::ContainerCanHoldType(UInt8 aType)
{
    switch (aType)
    {
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x21:
    case 0x22:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x2A:
    case 0x2B:
        return true;
    default:
        return false;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469FD0 XB1.2.1 ? PC1.2 0x00469E90 PC1.1 0x00463780 PC1.0 0x004637D0 XB1.0 ?.
void TESContainer::AddContainerContents(TESContainer* apAddCont)
{
    if (apAddCont)
    {
        for (BSSimpleList<ContainerObject*>* paddlist = &apAddCont->objectList; paddlist; paddlist = paddlist->m_pkNext)
        {
            if (paddlist->m_item)
                AddObject(paddlist->m_item->pObj, paddlist->m_item->i_count, 0);
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469990 XB1.2.1 ? PC1.2 0x00469850 PC1.1 0x004637C0 PC1.0 0x00463810 XB1.0 ?.
void TESContainer::MultiplyContainerCounts(SInt32 aiMult)
{
    for (BSSimpleList<ContainerObject*>* plist = &objectList; plist; plist = plist->m_pkNext)
    {
        ContainerObject* pcont = plist->m_item;
        if (pcont)
            pcont->i_count *= aiMult;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004699C0 XB1.2.1 0x821913C0 PC1.2 0x00469880 PC1.1 0x004637F0 PC1.0 0x00463840 XB1.0 ?.
void TESContainer::AddLevItemContainerToChanges(SInt32 aiLevItemIndex, InventoryChanges* apChanges)
{
    bool bhadChanges = false;
    if (apChanges)
    {
        BSSimpleList<ContainerObject*>* plist = &objectList;
        if (plist)
        {
            do
            {
                if (plist->IsEmpty())
                    break;
                ContainerObject* pcont = plist->m_item;
                if (pcont)
                {
                    bhadChanges = true;
                    ExtraDataList* pext = new ExtraDataList;
                    pext->SetLevelItemExtra(aiLevItemIndex);
                    pext->SetCount(pcont->i_count);
                    apChanges->AddItem(pcont->pObj, pext, pcont->i_count);
                }
                plist = plist->m_pkNext;
            } while (plist);
            if (bhadChanges)
            {
                if (apChanges->GetRef())
                    apChanges->GetRef()->ForceChange(0x8000000);
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00469D10 XB1.2.1 0x821908C8 PC1.2 0x00469BD0 PC1.1 0x004633C0 PC1.0 0x00463400 XB1.0 ?.
SInt32 TESContainer::AddObject(TESObject* pObjIn, SInt32 count, bool forceCount)
{
    switch (pObjIn->GetFormType())
    {
    case ENCH_ID:
    case SPEL_ID:
    case ACTI_ID:
    case CONT_ID:
    case DOOR_ID:
    case STAT_ID:
    case TREE_ID:
    case LVSP_ID:
        return 0;
    case REFR_ID:
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESContainer.cpp", 355);
        Warning("Never call the third addobject with a reference. This item will not be added!");
        return 0;
    }
    if (!count)
    {
        Warning("Count of 0 not allowed on items. Fix the count on \"%s\".", pObjIn->GetFormEditorID());
        count = 1;
    }
    SetContainerInitialized(true);
    TESEnchantableForm* pEnchantable = 0;
    switch (pObjIn->GetFormType())
    {
    case ARMO_ID:
    case LIGH_ID:
    case WEAP_ID:
        pEnchantable = (TESEnchantableForm*)pObjIn;
        break;
    case BOOK_ID:
    case CLOT_ID:
        pEnchantable = (TESEnchantableForm*)TESEnchantableForm::GetFormEnchanting(pObjIn);
        break;
    }
    ContainerObject* pCO = 0;
    BSSimpleList<ContainerObject*>* pList = GetObjectList();
    if (pList->GetItem())
    {
        do
        {
            pCO = pList->GetItem();
            if (pCO->pObj == pObjIn)
                break;
            pList = pList->GetNext();
        } while (pList);
    }
    if (pCO && pCO->pObj == pObjIn)
    {
        if (forceCount)
            pCO->i_count = count;
        else
        {
            if (count < 0)
            {
                if (pCO->i_count > 0)
                    pCO->i_count = -pCO->i_count;
                count = -count;
            }
            if (pCO->i_count >= 0)
                pCO->i_count += count;
            else
                pCO->i_count -= count;
        }
    }
    else
    {
        pCO = new ContainerObject();
        pCO->i_count = count;
        pCO->pObj = (TESBoundObject*)pObjIn;
        GetObjectList()->AddHead(pCO);
    }
    return pCO->i_count;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469AB0 XB1.2.1 ? PC1.2 0x00469970 PC1.1 0x004638E0 PC1.0 0x00463930 XB1.0 ?.
TESObjectWEAP* TESContainer::GetBestWeapon(TESActorBase* apActorBase)
{
    float fHighDesire = -FLT_MAX;
    TESObjectWEAP* pBest = 0;
    for (BSSimpleList<ContainerObject*>* pList = &objectList; pList; pList = pList->m_pkNext)
    {
        ContainerObject* pcont = pList->m_item;
        if (pcont)
        {
            TESObjectWEAP* pObj = dynamic_cast<TESObjectWEAP*>((TESBoundObject*)pcont->pObj);
            if (!pObj)
                continue;
            float fDesire = apActorBase->GetDesirability(pObj);
            if (fDesire > fHighDesire)
            {
                fHighDesire = fDesire;
                pBest = pObj;
            }
        }
    }
    return pBest;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469B30 XB1.2.1 0x821914E8 PC1.2 0x004699F0 PC1.1 0x00463960 PC1.0 0x004639B0 XB1.0 ?.
TESObjectARMO* TESContainer::GetBestArmor(TESActorBase* apActorBase, BIPED_OBJECT aeBodySlot)
{
    float fHighDesire = -FLT_MAX;
    TESObjectARMO* pBest = 0;
    for (BSSimpleList<ContainerObject*>* pList = &objectList; pList; pList = pList->m_pkNext)
    {
        ContainerObject* pcont = pList->m_item;
        if (pcont)
        {
            TESObjectARMO* pObj = dynamic_cast<TESObjectARMO*>((TESBoundObject*)pcont->pObj);
            if (!pObj)
                continue;
            if (aeBodySlot == 0xFFFFFFFF || !static_cast<TESBipedModelForm*>(pObj)->FillsBipedSlot(aeBodySlot, false))
                continue;
            float fDesire = apActorBase->GetDesirability(pObj);
            if (fDesire > fHighDesire)
            {
                fHighDesire = fDesire;
                pBest = pObj;
            }
        }
    }
    return pBest;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469BD0 XB1.2.1 0x821915A8 PC1.2 0x00469A90 PC1.1 0x004639F0 PC1.0 0x00463A40 XB1.0 ?.
TESObjectCLOT* TESContainer::GetBestClothing(TESActorBase* apActorBase, BIPED_OBJECT aeBodySlot)
{
    float fHighDesire = -FLT_MAX;
    TESObjectCLOT* pBest = 0;
    for (BSSimpleList<ContainerObject*>* pList = &objectList; pList; pList = pList->m_pkNext)
    {
        ContainerObject* pcont = pList->m_item;
        if (pcont)
        {
            TESObjectCLOT* pObj = dynamic_cast<TESObjectCLOT*>((TESBoundObject*)pcont->pObj);
            if (!pObj)
                continue;
            if (aeBodySlot == 0xFFFFFFFF || !static_cast<TESBipedModelForm*>(pObj)->FillsBipedSlot(aeBodySlot, false))
                continue;
            float fDesire = apActorBase->GetDesirability(pObj);
            if (fDesire > fHighDesire)
            {
                fHighDesire = fDesire;
                pBest = pObj;
            }
        }
    }
    return pBest;
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x004695D0 XB1.2.1 0x82190698 PC1.2 0x00469490 PC1.1 0x004630D0 PC1.0 0x00463120 XB1.0 ?.
void ContainerObject::InitItem(TESForm* apOwner)
{
    UInt32 tempint = (UInt32)(uintptr_t)pObj;
    TESForm::AddCompileIndex(tempint, apOwner->GetFile(-1));
    this->pObj = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(tempint));
    if (pObj)
        return;
    if (apOwner)
    {
        if (apOwner->GetFormEditorIDLength())
            Warning("Unable to find container object (%08X) on owner object \"%s\".", tempint, apOwner->GetFormEditorID());
        else
            Warning("Unable to find container object (%08X) on owner object (%08X).", tempint, apOwner->GetFormID());
    }
    else
        Warning("Unable to find container object (%08X) on unknown owner.", tempint);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469C70 XB1.2.1 ? PC1.2 0x00469B30 PC1.1 0x00463A80 PC1.0 0x00463AD0 XB1.0 ?.
TESObject* TESContainer::GetObjectbyIndex(SInt32 aiIndex)
{
    SInt32 inumber = 0;
    BSSimpleList<ContainerObject*>* pkList = &objectList;
    if (pkList->GetItem())
    {
        do
        {
            if (inumber == aiIndex)
                return pkList->m_item->pObj;
            pkList = pkList->m_pkNext;
            inumber++;
        } while (pkList);
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469CA0 XB1.2.1 ? PC1.2 0x00469B60 PC1.1 0x00463AB0 PC1.0 0x00463B00 XB1.0 ?.
SInt32 TESContainer::GetObjectCount(TESObject* apObject)
{
    BSSimpleList<ContainerObject*>* pkList = &objectList;
    if (pkList->GetItem())
    {
        do
        {
            if (pkList->m_item->pObj == apObject)
                return pkList->m_item->i_count;
            pkList = pkList->m_pkNext;
        } while (pkList);
    }
    return 0;
}

// Item added message settings.
// GLOBAL PC1.2.1 0x00B38298 XB1.2.1 ? PC1.2 0x00B38298 PC1.1 0x00AF81C0 PC1.0 0x00ADEF20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPlural;
// GLOBAL PC1.2.1 0x00B382A0 XB1.2.1 ? PC1.2 0x00B382A0 PC1.1 0x00AF7F18 PC1.0 0x00ADEFA0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAddItemtoInventory;

// Icon file of an item without a texture component, such as worn armor.

// Refreshes the inventory menus.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046A020 XB1.2.1 0x82191010 PC1.2 0x00469EE0 PC1.1 0x00463BA0 PC1.0 0x00463BF0 XB1.0 ?.
void TESContainer::AddContainerToReference(TESObjectREFR* apRef)
{
    if (!apRef)
        return;
    Actor* pactor = dynamic_cast<Actor*>(apRef);
    ContainerObject* plast = 0;
    for (BSSimpleList<ContainerObject*>* plist = &objectList; plist; plist = plist->m_pkNext)
    {
        ContainerObject* pcont = plist->m_item;
        if (!pcont)
            continue;
        TESScriptableForm* scriptable = dynamic_cast<TESScriptableForm*>((TESForm*)pcont->pObj);
        Script* pscript = scriptable ? scriptable->GetFormScript() : 0;
        plast = pcont;
        if (pscript)
        {
            if (pcont->i_count > 0)
            {
            SInt32 inum = pcont->i_count;
            do
            {
                ExtraDataList* pextra = new ExtraDataList;
                pextra->SetCount(1);
                if (pextra && !pextra->GetScript())
                {
                    pextra->SetScript(pscript);
                    pextra->SetScriptLocals(pscript->CloneLocals());
                    TESObjectREFR* pref = new TESObjectREFR;
                    pref->SetTemporary();
                    pscript->Run(pref, pextra->GetScriptLocals(), 0, false);
                    if (pref)
                        delete pref;
                }
                if (!pactor)
                    apRef->AddBoundObjectItem(pcont->pObj, pextra, 1);
                else
                    pactor->AddObjecttoContainer(pcont->pObj, pextra, 1);
            } while (--inum);
            }
        }
        else if (!pactor)
            apRef->AddBoundObjectItem(pcont->pObj, 0, pcont->i_count);
        else
            pactor->AddObjecttoContainer(pcont->pObj, 0, pcont->i_count);
    }
    if (pactor != (Actor*)pPlayer || !plast)
        return;
    BSStringT<char> pstring;
    const char* added = sAddItemtoInventory.String();
    if (plast->i_count > 1)
    {
        const char* plural = sPlural.String();
        TESFullName* fullName = dynamic_cast<TESFullName*>((TESForm*)plast->pObj);
        pstring.SPrintF("%i %s%s %s", plast->i_count, fullName ? fullName->GetFullName() : "", plural, added);
    }
    else
    {
        TESFullName* fullName = dynamic_cast<TESFullName*>((TESForm*)plast->pObj);
        pstring.SPrintF("%s %s", fullName ? fullName->GetFullName() : "", added);
    }
    char icon[MAX_PATH];
    sprintf(icon, "%s\\%s", "Icons", TESTexture::GetTextureName(plast->pObj, (Actor*)pPlayer));
    Interface::ShowNotify(pstring.m_data, 2.0f, (const char*)icon, (const char*)((Actor*)pPlayer)->GetPickUpSoundName((TESBoundObject*)plast->pObj, 1, 0));
    Interface::UpdateInventory(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00470320 XB1.2.1 ? PC1.2 F0x004693B0 PC1.1 0x004631C0 PC1.0 F0x004698C0 XB1.0 ?.
void TESContainer::InitializeDataComponent()
{
    contFlag = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESContainer::GetContainerInitialized()
{
    return (contFlag & 1) != 0;
}

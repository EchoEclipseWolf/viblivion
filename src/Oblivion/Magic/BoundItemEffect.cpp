// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/BoundItemEffect.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include <intrin.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/BoundItemEffect.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DispelEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/GlobalFunc.h"
// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006918B0 XB1.2.1 0x824485C0 PC1.2 0x00691450 PC1.1 0x0067A2B0 PC1.0 0x0067A520 XB1.0 ?.
// FUNCTION PC1.2.1 0x0068FC60 XB1.2.1 0x82448540 PC1.2 0x0068F800 PC1.1 0x00679840 PC1.0 0x00679AB0 XB1.0 ?.
BoundItemEffect::BoundItemEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : AssociatedItemEffect(apCaster, apSpell, apEffect)
{
    pDisplacedWeapon = 0;
    for (SInt32 i = 0; i < 16; i++)
        pDisplacedItems[i] = 0;
    fAppearTime = 0.0f;
    bItemSummoned = 0;
    bSpellModelCached = 0;
    bWeaponCached = 0;
    bWornCached = 0;
    bSetupItem = 0;
}

// FUNCTION PC1.2.1 0x006904B0 XB1.2.1 0x82448620 PC1.2 0x00690050 PC1.1 0x006798C0 PC1.0 0x00679B30 XB1.0 ?.
BoundItemEffect::~BoundItemEffect()
{
    ItemChange* weaponChange = (ItemChange*)pDisplacedWeapon;
    if (weaponChange && this->bWeaponCached)
    {
        TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>((TESBoundObject*)weaponChange->GetContainerObject());
        if (pweapon && pweapon->cModel.Length() > 0)
            pModelLoader->ReleaseModel(pweapon->GetModel(), 0, 1);
    }
    if (this->bWornCached)
    {
        UInt32 esex = 0;
        if (GetTarget() && pTarget->GetTargetStatsObject())
        {
            TESNPC* pnpc = dynamic_cast<TESNPC*>((TESBoundObject*)this->pTarget->GetTargetStatsObject()->GetObjectReference());
            if (pnpc)
                esex = pnpc->GetSex();
        }
        for (UInt32 i = 0; i < 16; i++)
        {
            ItemChange* change = pDisplacedItems[i];
            if (change && change->GetContainerObject())
            {
                TESBipedModelForm* pbipModel = dynamic_cast<TESBipedModelForm*>((TESBoundObject*)change->GetContainerObject());
                if (pbipModel)
                {
                    this->bWornCached = 1;
                    pModelLoader->ReleaseModel(pbipModel->GetBipedModel((SEX)esex), 0, 1);
                }
            }
        }
    }
    if (pDisplacedWeapon)
    {
        ExtraDataList* pextra = ((ItemChange*)pDisplacedWeapon)->pExtraObjectList ? ((ItemChange*)pDisplacedWeapon)->pExtraObjectList->GetItem() : 0;
        if (pextra)
            pextra->ClearScriptLocals();
        ((ItemChange*)pDisplacedWeapon)->DeleteAllExtra();
        delete (ItemChange*)pDisplacedWeapon;
    }
    for (UInt32 i = 0; i < 16; i++)
    {
        ItemChange* change = pDisplacedItems[i];
        if (change)
        {
            ExtraDataList* pextra = pDisplacedItems[i]->pExtraObjectList ? pDisplacedItems[i]->pExtraObjectList->GetItem() : 0;
            if (pextra)
                pextra->ClearScriptLocals();
            pDisplacedItems[i]->DeleteAllExtra();
            delete pDisplacedItems[i];
        }
    }
    if (this->bSpellModelCached && pSpell && pEffect)
    {
        EffectSetting* pavEffect = this->pSpell->GetAVEffect((MagicSystem::Range)0);
        EffectItem* pdominantEffect = GetSpell()->GetCostliestEffect(GetEffectItem()->GetRange(), false);
        if (pavEffect->cModel.Length() > 0 && pEffect == pdominantEffect)
            pModelLoader->ReleaseModel(pavEffect->GetModel(), 0, 1);
        this->bSpellModelCached = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00690730 XB1.2.1 0x82448990 PC1.2 0x006902D0 PC1.1 0x00679B20 PC1.0 0x00679D90 XB1.0 ?.
ActiveEffect* BoundItemEffect::Copy()
{
    BoundItemEffect* presult = new BoundItemEffect(pCaster, pSpell, pEffect);
    AssociatedItemEffect::CopyData(presult);
    if (pDisplacedWeapon)
        presult->pDisplacedWeapon = new ItemChange(*pDisplacedWeapon);
    for (SInt32 i = 0; i < 16; i++)
    {
        if (pDisplacedItems[i])
            presult->pDisplacedItems[i] = new ItemChange(*pDisplacedItems[i]);
    }
    if (pDisplacedWeapon && bWeaponCached)
    {
        TESBoundObject* type = (TESBoundObject*)((ItemChange*)pDisplacedWeapon)->GetContainerObject();
        TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>(type);
        if (pweapon && pweapon->cModel.Length() > 0)
        {
            presult->bWeaponCached = 1;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            pModelLoader->PrecacheModelFlagged(pweapon->GetModel(), true, 0xA);
#else
            NiPointer<QueuedModel> file = pModelLoader->QueueModel(pweapon->GetModel(), IO_TASK_PRIORITY_CRITICAL, 0, NiBSLODNode::LOD_MULT_NONE, 0, true, 1);
#endif
        }
    }
    if (bWornCached)
    {
        SInt32 esex = 0;
        if (pTarget->GetTargetStatsObject())
        {
            TESNPC* pnpc = dynamic_cast<TESNPC*>((TESBoundObject*)this->pTarget->GetTargetStatsObject()->GetObjectReference());
            if (pnpc)
                esex = pnpc->GetSex();
        }
        for (SInt32 i = 0; i < 16; i++)
        {
            if (pDisplacedItems[i] && pDisplacedItems[i]->GetContainerObject())
            {
                TESBipedModelForm* pbipModel = dynamic_cast<TESBipedModelForm*>(pDisplacedItems[i]->GetContainerObject());
                if (pbipModel)
                {
                    presult->bWornCached = 1;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    pModelLoader->PrecacheModelFlagged(pbipModel->GetBipedModel((SEX)esex), true, 0xA);
#else
                    NiPointer<QueuedModel> file = pModelLoader->QueueModel(pbipModel->GetBipedModel((SEX)esex), IO_TASK_PRIORITY_CRITICAL, 0, NiBSLODNode::LOD_MULT_NONE, 0, true, 1);
#endif
                }
            }
        }
    }
    presult->bItemSummoned = bItemSummoned;
    return presult;
}

// Hands a bound armor piece to another bound item effect that covers one of its slots.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00690310 XB1.2.1 0x8244A870 PC1.2 0x0068FEB0 PC1.1 0x0067A130 PC1.0 0x0067A3A0 XB1.0 ?.
bool BoundItemEffect::FindConflictingBoundItems(Actor* apTarget, ItemChange* apDisplacedItem, BoundItemEffect* apSource)
{
    TESBipedModelForm* biped;
    if (apDisplacedItem)
        biped = dynamic_cast<TESBipedModelForm*>(apDisplacedItem->GetContainerObject());
    else
        biped = 0;
    if (!apTarget || !biped)
        return false;
    MagicTarget* magicTarget = apTarget;
    BSSimpleList<ActiveEffect*>* plist = magicTarget->GetActiveEffectList();
    if (!plist)
        return false;
    for (;;)
    {
        if (plist->IsEmpty())
            return false;
        BoundItemEffect* other = dynamic_cast<BoundItemEffect*>(plist->GetItem());
        if (other && other != apSource)
        {
            TESObjectARMO* armor = dynamic_cast<TESObjectARMO*>((TESForm*)other->GetAssociatedItem());
            if (armor)
            {
                for (SInt32 i = 0; i < 16; i++)
                {
                    if (biped->FillsBipedSlot((BIPED_OBJECT)i, false) && static_cast<TESBipedModelForm*>(armor)->FillsBipedSlot((BIPED_OBJECT)i, false) && !other->pDisplacedItems[i])
                    {
                        other->pDisplacedItems[i] = new ItemChange(*apDisplacedItem);
                        return true;
                    }
                }
            }
        }
        plist = plist->m_pkNext;
        if (!plist)
            return false;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00690A00 XB1.2.1 0x82448CC8 PC1.2 0x006905A0 PC1.1 0x00679D60 PC1.0 0x00679FD0 XB1.0 ?.
void BoundItemEffect::Start()
{
    Actor* pactor = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    if (!GetAssociatedItem() || !pactor)
    {
        Dispel(false);
        return;
    }
    if (!GetSpell() || !GetEffectItem())
        return;
    EffectSetting* pavEffect = this->pSpell->GetAVEffect((MagicSystem::Range)0);
    UInt32 range = this->pEffect->data.iRange;
    EffectItem* pdominantEffect = pSpell->GetCostliestEffect((MagicSystem::Range)range, false);
    if (pavEffect->GetModelLength() > 0)
    {
        NiNode* peffectModel = pModelLoader->LoadFile(pavEffect->GetModel(), false, NiBSLODNode::LOD_MULT_NONE, 1);
        if (pSpell->GetSpellType() != MagicSystem::ABILITY)
        {
            if (peffectModel)
                fAppearTime = FindTimeForNoteKey(peffectModel, "SpecialIdle_HitEffect", "Hit");
        }
        else
            this->fAppearTime = 0.0f;
        if (pEffect != pdominantEffect)
            pModelLoader->ReleaseModel(pavEffect->GetModel(), 0, 1);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006918D0 XB1.2.1 0x82448E60 PC1.2 0x00691470 PC1.1 0x0067ACC0 PC1.0 0x0067AF30 XB1.0 ?.
void BoundItemEffect::Update(float afSecondsElapsed)
{
    if (!bItemSummoned)
    {
        if (fElapsedSeconds >= fAppearTime)
        {
            DoSummon();
            this->bItemSummoned = 1;
        }
        return;
    }
    Actor* pactor = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    TESForm* pForm = GetAssociatedItem();
    TESObjectWEAP* pboundWeapon = dynamic_cast<TESObjectWEAP*>(pForm);
    if (pactor && pactor->GetCurrentAIProcess() && pboundWeapon)
    {
        pactor->GetCurrentAIProcess()->SetLastBoundWeapon(pboundWeapon);
        if (bSetupItem)
        {
            if (pactor->GetCurrentAIProcess()->GetCurrentWeapon(true))
            {
                ItemChange* pitem = pactor->GetCurrentAIProcess()->GetCurrentWeapon(true);
                if (pboundWeapon == pitem->GetContainerObject() && pitem->GetExtraDataList())
                {
                    this->bSetupItem = 0;
                    ExtraDataList* pextra = pitem->GetExtraDataList()->GetItem();
                    pextra->SetCanNotWear(true);
                    pextra->AddBoundArmor();
                }
            }
        }
        if (pactor == pPlayer && !pactor->GetCurrentAIProcess()->GetWeaponDrawn() && !pactor->GetCurrentAIProcess()->GetWantWeaponDrawn())
            Dispel(false);
    }
    else if (this->bSetupItem)
    {
        TESForm* pArmorForm = this->GetAssociatedItem();
        TESObjectARMO* pboundArmor = dynamic_cast<TESObjectARMO*>(pArmorForm);
        if (pboundArmor)
        {
            InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pactor, pactor->HasContainer());
            ExtraDataList* pextra = pinventory->WearingObject(pboundArmor, true);
            if (pextra)
            {
                this->bSetupItem = 0;
                pextra->SetCanNotWear(true);
                pextra->AddBoundArmor();
            }
        }
    }
}

// Gives the bound item to the target: a bound weapon replaces the equipped weapon (kept to give back later,
// with its extra data when it was a stack), a bound armor replaces whatever it covers in each biped slot. The
// item is added, equipped, marked bound and can't be unequipped; when it isn't worn yet the update retries.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00690AF0 XB1.2.1 0x82449070 PC1.2 0x00690690 PC1.1 0x0067A2D0 PC1.0 0x0067A540 XB1.0 ?.
void BoundItemEffect::DoSummon()
{
    Actor* pactor = GetTarget() ? GetTarget()->GetTargetAsActor() : 0;
    TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>(GetAssociatedItem());
    TESObjectARMO* pboundArmor = dynamic_cast<TESObjectARMO*>(GetAssociatedItem());
    if (pweapon)
    {
        if (pactor->GetCurrentAIProcess()->GetCurrentWeapon(true))
        {
            ExtraDataList* pStack = pactor->GetCurrentAIProcess()->GetCurrentWeapon(true)->pExtraObjectList->GetItem();
            if (pStack->ItemsInList() < 2 || (pStack->ItemsInList() == 2 && pStack->GetCount() > 1))
                pStack = 0;
            TESBoundObject* pobject = pactor->GetCurrentAIProcess()->GetCurrentWeapon(true)->GetItemChangeObject();
            if (pobject && !bWeaponCached)
            {
                TESObjectWEAP* pboundWeapon = dynamic_cast<TESObjectWEAP*>(pobject);
                if (pboundWeapon && pboundWeapon->TESModel::GetModelLength() > 0)
                {
                    pModelLoader->LoadFile(((TESModel*)pboundWeapon)->GetModel(), false, NiBSLODNode::LOD_MULT_NONE, 1);
                    this->bWeaponCached = 1;
                }
            }
            BaseProcess* pProcess = pactor->GetCurrentAIProcess();
            ExtraDataList* pOldStack = pProcess->GetCurrentWeapon(false)->pExtraObjectList->GetItem();
            TESBoundObject* pOld = pProcess->GetCurrentWeapon(false)->GetItemChangeObject();
            pactor->UnEquipObject(pOld, 1, pOldStack, false, false, false);
            pDisplacedWeapon = new ItemChange(pobject, 0);
            if (pStack)
            {
                ExtraDataList* pcopyExtra = new ExtraDataList();
                pcopyExtra->DuplicateExtraListForContainer(pStack);
                ((ItemChange*)pDisplacedWeapon)->pExtraObjectList->AddHead(pcopyExtra);
            }
        }
        pactor->AddObjecttoContainer(pweapon, 0, 1);
        if (!pactor->GetCurrentAIProcess()->GetCurrentWeapon(true) || pactor->GetCurrentAIProcess()->GetCurrentWeapon(true)->GetItemChangeObject() != pweapon)
            pactor->EquipObject(pweapon, 1, 0, 1, true);
        if (pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->GetCurrentWeapon(true)
            && pactor->GetCurrentAIProcess()->GetCurrentWeapon(true)->pExtraObjectList)
        {
            ExtraDataList* pextra = pactor->GetCurrentAIProcess()->GetCurrentWeapon(true)->pExtraObjectList->m_item;
            pextra->SetCanNotWear(true);
            pextra->AddBoundArmor();
        }
        else
            bSetupItem = 1;
        pactor->GetCurrentAIProcess()->SetWantWeaponDrawn(1);
        pactor->GetCurrentAIProcess()->SetLastBoundWeapon(pweapon);
        return;
    }
    if (pboundArmor)
    {
        SEX esex = SEX_MALE;
        TESNPC* pnpc = dynamic_cast<TESNPC*>(pactor->GetObjectReference());
        if (pnpc)
            esex = (SEX)pnpc->GetSex();
        bool balreadyCached = bWornCached;
        for (BIPED_OBJECT ebip = (BIPED_OBJECT)0; ebip < 16; ebip = (BIPED_OBJECT)(ebip + 1))
        {
            if (!pboundArmor->TESBipedModelForm::FillsBipedSlot(ebip, false))
                continue;
            InventoryChanges* pChanges = pactor->GetExtra()->GetContainerChanges();
            if (!pChanges)
                continue;
            ItemChange* pitem = pChanges->GetWornItem(ebip, false);
            if (!pitem)
                continue;
            if (pitem->GetContainerObject() && !balreadyCached)
            {
                TESBipedModelForm* pbipModel = dynamic_cast<TESBipedModelForm*>(pitem->GetContainerObject());
                if (pbipModel)
                {
                    pModelLoader->LoadFile(pbipModel->GetBipedModel(esex), false, NiBSLODNode::LOD_MULT_NONE, 1);
                    this->bWornCached = 1;
                }
            }
            ExtraDataList* pextra = pitem->pExtraObjectList->GetItem();
            if (pextra)
            {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                // 1.2 change: armor displaced by bound armor fires the unequip script events.
                Script::SetActionFlag(pactor, pextra, 8);
                Script::SetActionFlag(pitem->GetContainerObject(), pactor->GetExtra(), 8);
#endif
                pextra->RemoveWorn(false);
                if (pextra->IsExtraListEmpty())
                    pitem->pExtraObjectList->Remove(pextra);
            }
            pDisplacedItems[ebip] = new ItemChange(*pitem);
            delete pitem;
        }
        ExtraDataList* pBound = new ExtraDataList();
        pBound->AddBoundArmor();
        pactor->AddObjecttoContainer(pboundArmor, pBound, 1);
        pactor->EquipObject(pboundArmor, 1, 0, 1, false);
        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pactor, pactor->HasContainer());
        ExtraDataList* pWornList = pinventory->WearingObject(pboundArmor, true);
        if (pWornList)
            pWornList->SetCanNotWear(true);
        else
            this->bSetupItem = 1;
    }
    else
        Dispel(false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00691030 XB1.2.1 0x82449740 PC1.2 0x00690BD0 PC1.1 0x0067A7C0 PC1.0 0x0067AA30 XB1.0 ?.
void BoundItemEffect::Finish()
{
    Actor* pactor = GetTarget() ? pTarget->GetTargetAsActor() : 0;
    if (!bItemSummoned || !pactor)
        return;
    TESObjectWEAP* pboundWeapon = dynamic_cast<TESObjectWEAP*>(GetAssociatedItem());
    TESObjectARMO* pboundArmor = dynamic_cast<TESObjectARMO*>(this->GetAssociatedItem());
    if (pboundWeapon)
    {
        InventoryChanges* pchanges = InventoryChanges::GetInventoryChanges(pactor, (TESContainer*)pactor->GetActorBase(false));
        ExtraDataList* pextra = pchanges->WearingObject(pboundWeapon, false);
        if (pextra)
            pextra->RemoveCannotWearExtra();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        if ((UInt32)pactor->GetAnimAction() <= ANIM_ACTION_BLOCK)
            pactor->SetAnimAction(ANIM_ACTION_NONE, 0);
#endif
        pactor->UnEquipObject(pboundWeapon, 1, 0, false, false, false);
        pactor->RemoveItem(pboundWeapon, 0, 1, 0, 0, 0, 0, 0, 1, 0);
        if (pDisplacedWeapon)
        {
            ItemChange* change = (ItemChange*)pDisplacedWeapon;
            ExtraDataList* extra = ((ItemChange*)pDisplacedWeapon)->pExtraObjectList ? ((ItemChange*)pDisplacedWeapon)->pExtraObjectList->GetItem() : 0;
            if (pactor->GetItemCountinContainer(change->GetContainerObject()) >= 1)
                pactor->EquipObject(((ItemChange*)pDisplacedWeapon)->GetContainerObject(), 1, extra, 1, 0);
            if (bWeaponCached)
            {
                TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>((TESBoundObject*)((ItemChange*)pDisplacedWeapon)->GetContainerObject());
                if (pweapon && pweapon->GetModelLength() > 0)
                    pModelLoader->ReleaseModel(pweapon->GetModel(), 0, 1);
                this->bWeaponCached = 0;
            }
            if (extra)
                extra->ClearScriptLocals();
            ((ItemChange*)pDisplacedWeapon)->DeleteAllExtra();
            delete (ItemChange*)pDisplacedWeapon;
            pDisplacedWeapon = 0;
            pactor->GetCurrentAIProcess()->SetWantWeaponDrawn(1);
        }
    }
    else if (pboundArmor)
    {
        SEX esex = SEX_MALE;
        TESNPC* pnpc = dynamic_cast<TESNPC*>(pactor->GetObjectReference());
        if (pnpc)
            esex = (SEX)pnpc->GetSex();
        InventoryChanges* pchanges = InventoryChanges::GetInventoryChanges(pactor, (TESContainer*)pactor->GetActorBase(false));
        ExtraDataList* pextra = pchanges->WearingObject(pboundArmor, false);
        if (pextra)
            pextra->RemoveCannotWearExtra();
        pactor->UnEquipObject(pboundArmor, 1, 0, false, false, false);
        pactor->RemoveItem(pboundArmor, 0, 1, 0, 0, 0, 0, 0, 1, 0);
        for (BIPED_OBJECT ebip = BO_HEAD; ebip < BIPED_OBJECT_COUNT; ebip = (BIPED_OBJECT)(ebip + 1))
        {
            if (!pboundArmor->FillsBipedSlot(ebip, false))
                continue;
            ItemChange* pitem = pDisplacedItems[ebip];
            if (!pitem)
                continue;
            ExtraDataList* pExtraArmor = 0;
            if (pitem->pExtraObjectList)
                pExtraArmor = pitem->pExtraObjectList->m_item;
            bool bmoved = false;
            if (pactor->GetItemCountinContainer(pitem->GetContainerObject()) >= 1)
            {
                pactor->EquipObject(pitem->GetContainerObject(), 1, pExtraArmor, 1, 0);
                ItemChange* pcurrentItem = pactor->GetExtra()->GetContainerChanges()->GetWornItem(ebip, false);
                if (!pcurrentItem || pcurrentItem->GetContainerObject() != pitem->GetContainerObject())
                    bmoved = FindConflictingBoundItems(pactor, pitem, this);
                if (pcurrentItem)
                    delete pcurrentItem;
            }
            if (bWornCached && pitem->GetContainerObject() && !bmoved)
            {
                TESBipedModelForm* pbipModel = dynamic_cast<TESBipedModelForm*>((TESBoundObject*)pitem->GetContainerObject());
                if (pbipModel)
                    pModelLoader->ReleaseModel(pbipModel->GetBipedModel(esex), 0, 1);
            }
            if (pExtraArmor)
                pExtraArmor->ClearScriptLocals();
            pitem->DeleteAllExtra();
            delete pitem;
            pDisplacedItems[ebip] = 0;
        }
        this->bWornCached = 0;
    }
    if (pactor->Get3D() && pactor->GetCurrentAIProcess() && !pactor->GetCurrentAIProcess()->GetProcessLevel() && pSpell && pEffect)
    {
        EffectSetting* pavEffect = this->pSpell->GetAVEffect((MagicSystem::Range)0);
        EffectItem* pdominantEffect = pSpell->GetCostliestEffect(GetEffectItem()->GetRange(), false);
        if (this->pEffect == pdominantEffect)
        {
            if (this->pEffect->GetEffectSetting()->GetModelLength() > 0)
            {
                MagicModelHitEffect* peffect = new MagicModelHitEffect(pactor, pavEffect->GetModel(), -1.0f);
                if (peffect->Init())
                    g_processManager.AddTempEffect(peffect);
                else
                    delete peffect;
                if (bSpellModelCached)
                {
                    pModelLoader->ReleaseModel(pavEffect->GetModel(), 0, 1);
                    this->bSpellModelCached = 0;
                }
            }
            TESGameSoundHandle* psound = pactor->PlaySoundByEditorName("ITMBoundDisappear", 0, 0x102, true);
            if (psound)
            {
                delete psound;
            }
        }
    }
    this->pTarget = 0;
    this->bItemSummoned = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006A8AA0 XB1.2.1 ? PC1.2 F0x006935D0 PC1.1 F0x006902A0 PC1.0 F0x00679450 XB1.0 ?.
bool BoundItemEffect::CheckTarget(MagicTarget* apTarget)
{
    Character* pActor = dynamic_cast<Character*>(apTarget);
    return pActor != 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068FCE0 XB1.2.1 0x82449E90 PC1.2 0x0068F880 PC1.1 0x00679210 PC1.0 0x00679480 XB1.0 ?.
UInt16 BoundItemEffect::GetSaveSize(Actor* apActor)
{
    UInt16 isize = AssociatedItemEffect::GetSaveSize(apActor);
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    isize += 1;
    if (pDisplacedWeapon)
        isize += ((ItemChange*)pDisplacedWeapon)->GetSaveSize();
    for (SInt32 i = 0; i < 16; i++)
    {
        isize += 1;
        if (pDisplacedItems[i])
            isize += pDisplacedItems[i]->GetSaveSize();
    }
    LOG_SAVE_SIZE((UInt16)isize - base, OBLIVION_SRC_LINE(0x2A5, 0x28E, 0x28E), ".\\Magic\\BoundItemEffect.cpp");
    if (pSaveLoadGame->GetCurrentVersion() >= 0x41)
        isize += 5;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6B)
        isize += 1;
    return isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068FDF0 XB1.2.1 0x82449FE0 PC1.2 0x0068F990 PC1.1 0x00679300 PC1.0 0x00679570 XB1.0 ?.
void BoundItemEffect::SaveGame(Actor* apActor)
{
    AssociatedItemEffect::SaveGame(apActor);
    SAVE_BLOCK_BEGIN_LOG();
    bool bdisplaced = false;
    if (pDisplacedWeapon)
        bdisplaced = true;
    pSaveLoadGame->SaveGameData(&bdisplaced, 1);
    if (bdisplaced)
        ((ItemChange*)pDisplacedWeapon)->SaveGame();
    for (SInt32 i = 0; i < 16; i++)
    {
        bdisplaced = false;
        if (pDisplacedItems[i])
            bdisplaced = true;
        pSaveLoadGame->SaveGameData(&bdisplaced, 1);
        if (bdisplaced)
            pDisplacedItems[i]->SaveGame();
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x41)
    {
        pSaveLoadGame->SaveGameData(&fAppearTime, 4);
        pSaveLoadGame->SaveGameData(&bItemSummoned, 1);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6B)
        pSaveLoadGame->SaveGameData(&bSetupItem, 1);
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x2DB, 0x2C4, 0x2C4), ".\\Magic\\BoundItemEffect.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068FFE0 XB1.2.1 0x8244A1C0 PC1.2 0x0068FB80 PC1.1 0x006794E0 PC1.0 0x00679750 XB1.0 ?.
void BoundItemEffect::LoadGame(Actor* apActor)
{
    AssociatedItemEffect::LoadGame(apActor);
    LOAD_BLOCK_BEGIN(OBLIVION_SRC_LINE(0x2E4, 0x2CD, 0x2CD), ".\\Magic\\BoundItemEffect.cpp");
    bool bdisplaced;
    pSaveLoadGame->LoadGameData(&bdisplaced, 1);
    if (bdisplaced)
    {
        pDisplacedWeapon = new ItemChange();
        ((ItemChange*)pDisplacedWeapon)->LoadGame();
    }
    for (SInt32 i = 0; i < 16; i++)
    {
        pSaveLoadGame->LoadGameData(&bdisplaced, 1);
        if (bdisplaced)
        {
            pDisplacedItems[i] = new ItemChange();
            pDisplacedItems[i]->LoadGame();
            if (!pDisplacedItems[i]->GetContainerObject())
            {
                delete pDisplacedItems[i];
                pDisplacedItems[i] = 0;
            }
        }
    }
    bItemSummoned = 1;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x41)
    {
        pSaveLoadGame->LoadGameData(&fAppearTime, 4);
        pSaveLoadGame->LoadGameData(&this->bItemSummoned, 1);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6B)
        pSaveLoadGame->LoadGameData(&bSetupItem, 1);
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x30C, 0x2F5, 0x2F5),".\\Magic\\BoundItemEffect.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00691570 XB1.2.1 0x8244A480 PC1.2 0x00691110 PC1.1 0x00679E50 PC1.0 0x0067A0C0 XB1.0 ?.
void BoundItemEffect::InitLoadGame(Actor* apActor)
{
    AssociatedItemEffect::InitLoadGame(apActor);
    Actor* pactor = GetTarget() ? GetTarget()->GetTargetAsActor() : 0;
    if (bItemSummoned)
    {
        if (pDisplacedWeapon)
        {
            TESBoundObject* pbound = (TESBoundObject*)((ItemChange*)pDisplacedWeapon)->GetContainerObject();
            TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>(pbound);
            if (pweapon && pweapon->cModel.Length() > 0)
            {
                bWeaponCached = 1;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                pModelLoader->PrecacheModelFlagged(pweapon->GetModel(), true, 0xA);
#else
                pModelLoader->QueueModel(pweapon->GetModel(), IO_TASK_PRIORITY_CRITICAL, 0, NiBSLODNode::LOD_MULT_NONE, 0, true, 1);
#endif
            }
        }
        SInt32 esex = 0;
        if (pactor)
        {
            TESNPC* pnpc = dynamic_cast<TESNPC*>(pactor->GetObjectReference());
            if (pnpc)
                esex = pnpc->GetSex();
        }
        for (SInt32 i = 0; i < 16; i++)
        {
            if (pDisplacedItems[i] && pDisplacedItems[i]->GetContainerObject())
            {
                TESBipedModelForm* pbipModel = dynamic_cast<TESBipedModelForm*>((TESBoundObject*)pDisplacedItems[i]->GetContainerObject());
                if (pbipModel)
                {
                    bWornCached = 1;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    pModelLoader->PrecacheModelFlagged(pbipModel->GetBipedModel((SEX)esex), true, 0xA);
#else
                    NiPointer<QueuedModel> file = pModelLoader->QueueModel(pbipModel->GetBipedModel((SEX)esex), IO_TASK_PRIORITY_CRITICAL, 0, NiBSLODNode::LOD_MULT_NONE, 0, true, 1);
#endif
                }
            }
        }
    }
    if (pDisplacedWeapon)
    {
        ((ItemChange*)pDisplacedWeapon)->InitLoadGame();
        if (pSaveLoadGame->GetCurrentVersion() < 0x61)
        {
            ItemChange* pcopy = new ItemChange(*pDisplacedWeapon);
            if (pDisplacedWeapon)
                delete (ItemChange*)pDisplacedWeapon;
            pDisplacedWeapon = pcopy;
        }
        TESForm* pWeaponObj = ((ItemChange*)pDisplacedWeapon)->GetContainerObject();
        pactor->UnEquipObject((TESBoundObject*)pWeaponObj, 1, 0, false, false, false);
    }
    for (SInt32 i = 0; i < 16; i++)
    {
        if (pDisplacedItems[i])
        {
            pDisplacedItems[i]->InitLoadGame();
            if (pSaveLoadGame->GetCurrentVersion() < 0x61)
            {
                ItemChange* pcopy = new ItemChange(*pDisplacedItems[i]);
                if (pDisplacedItems[i])
                    delete pDisplacedItems[i];
                pDisplacedItems[i] = pcopy;
            }
            pactor->UnEquipObject(pDisplacedItems[i]->GetContainerObject(), 1, 0, false, false, false);
        }
    }
    if (this->bItemSummoned)
    {
        InventoryChanges* pinventory = pactor->GetExtra()->GetContainerChanges();
        TESBoundObject* object = dynamic_cast<TESBoundObject*>(GetAssociatedItem());
        if (pinventory && !pinventory->GetObjectCount(object))
        {
            pactor->AddObjecttoContainer(object, 0, 1);
            pactor->EquipObject(object, 1, 0, 1, 0);
        }
    }
}

// Shared by BoundItemEffect, SunDamageEffect and VampirismEffect.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A8AA0 XB1.2.1 0x82464700 PC1.2 0x006935D0 PC1.1 F0x006902A0 PC1.0 0x00679450 XB1.0 ?.
bool DispelEffect::CheckTarget(MagicTarget* apTarget)
{
    return dynamic_cast<Character*>(apTarget) != 0;
}

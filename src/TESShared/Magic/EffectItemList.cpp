// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/EffectItemList.cpp).
#include "BSShared/BSUtilities.h"
#include "BSShared/BSAssert.h"
#include <float.h>
#include <intrin.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/MessageHandler.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Magic/EffectItem.h"
#ifdef VIBLIVION_OBSE
#include "TESShared/Magic/MagicExtensions.h"
#endif
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectWEAP.h"
#include <time.h>
#include <windows.h>
#include "TESShared/BSString.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESLevCreature.h"

// FUNCTION PC1.2.1 0x00414A00 XB1.2.1 ? PC1.2 0x004149D0 PC1.1 0x004140A0 PC1.0 0x004142D0 XB1.0 ?.
EffectItemList::EffectItemList()
{
    iHostileCount = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414DC0 XB1.2.1 0x82126BE8 PC1.2 0x00414D90 PC1.1 0x00414990 PC1.0 0x00414BD0 XB1.0 ?.
void EffectItemList::Copy(EffectItemList* apCopy)
{
    RemoveAllEffects();
    EffectItemList* potherList = apCopy;
    while (potherList)
    {
        EffectItem* pitem = potherList->m_item;
        if (pitem)
        {
            EffectItem* pcopy = new EffectItem(pitem);
            AddEffect(pcopy);
        }
        potherList = static_cast<EffectItemList*>(potherList->m_pkNext);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00414B90 XB1.2.1 0x82126D58 PC1.2 0x00414B60 PC1.1 0x00414230 PC1.0 0x00414460 XB1.0 ?.
bool EffectItemList::AddItem(EffectItem* apEffect)
{
    Append(apEffect);
    bool hostile = apEffect->IsHostile();
    if (hostile)
        iHostileCount++;
    return hostile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00414BC0 XB1.2.1 0x82126E28 PC1.2 0x00414B90 PC1.1 0x00414260 PC1.0 0x00414490 XB1.0 ?.
void EffectItemList::RemoveEffect(EffectItem* apEffect)
{
    if (IsInList(apEffect))
    {
        Remove(apEffect);
        if (apEffect->IsHostile())
            iHostileCount--;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004150D0 XB1.2.1 ? PC1.2 0x004150A0 PC1.1 0x00414520 PC1.0 0x00414750 XB1.0 ?.
bool EffectItemList::HasAreaEffect()
{
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return false;
    bool bfound = false;
    for (; plist && !bfound; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        if (pitem && pitem->GetArea() > 1 && !(pitem->GetEffectSetting()->IsDisabled()))
            bfound = true;
    }
    return bfound;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414C70 XB1.2.1 0x821273E0 PC1.2 0x00414C40 PC1.1 0x00414610 PC1.0 0x00414840 XB1.0 ?.
void EffectItemList::RemoveAllEffects()
{
    EffectItemList* plist = this;
    while (plist)
    {
        EffectItem* pitem = plist->m_item;
        if (pitem)
        {
            delete pitem;
            plist->RemoveHead();
        }
        else
            plist = static_cast<EffectItemList*>(plist->m_pkNext);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00415240 XB1.2.1 0x82127580 PC1.2 0x00415210 PC1.1 0x00414720 PC1.0 0x00414950 XB1.0 ?.
float EffectItemList::GetRawCost()
{
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return 0.0f;
    float fcost = 0.0f;
    while (plist)
    {
        EffectItem* pitem = plist->m_item;
        if (!pitem->GetEffectSetting()->IsDisabled())
            fcost += pitem->GetRawCost();
        plist = static_cast<EffectItemList*>(plist->m_pkNext);
    }
    if (fcost < 0.0f)
        fcost = 0.0f;
    else
        fcost = FloorValue(fcost);
    return fcost;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004152C0 XB1.2.1 0x82127668 PC1.2 0x00415290 PC1.1 0x00414850 PC1.0 0x00414A80 XB1.0 ?.
EffectItem* EffectItemList::GetCostliestEffect(MagicSystem::Range aeRange, bool abAreaOnly)
{
    EffectItem* pcostliestItem = 0;
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return 0;
    SInt32 imaxCost = -1;
    for (; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        SInt32 ithisCost = (SInt32)pitem->GetCost(0);
        if (pitem->GetEffectSetting()->IsDisabled())
            continue;
        if (ithisCost <= imaxCost)
            continue;
        SInt32 bAreaOK = abAreaOnly ? pitem->GetArea() > 0 : 1;
        if (!bAreaOK)
            continue;
        if (aeRange == 3 || pitem->data.iRange == aeRange)
        {
            pcostliestItem = pitem;
            imaxCost = ithisCost;
        }
    }
    return pcostliestItem;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00415360 XB1.2.1 0x821277C0 PC1.2 0x00415330 PC1.1 0x004148F0 PC1.0 0x00414B20 XB1.0 ?.
ActorValue::Index EffectItemList::GetAssociatedSkill()
{
    UInt32 eresult = -1;
    EffectItem* peffect = GetCostliestEffect((MagicSystem::Range)3, false);
    if (peffect)
        eresult = MagicSystem::MagicSchoolToSkill(peffect->GetMagicSchool());
    BS_ASSERT_LINE(eresult != -1, "C:\\Projects\\tes4\\TES Shared\\Magic\\EffectItemList.cpp", 764);
    return (ActorValue::Index)eresult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414D50 XB1.2.1 ? PC1.2 0x00414D20 PC1.1 0x00414920 PC1.0 0x00414B60 XB1.0 ?.
UInt8 EffectItemList::GetEffectItemIndex(EffectItem* apEffect)
{
    UInt8 iindex = 0;
    for (BSSimpleList<EffectItem*>* plist = this; plist; plist = plist->m_pkNext)
    {
        if (apEffect == plist->m_item)
            return iindex;
        iindex++;
    }
    Warning("When trying to get an effect item index, the effect item was not found in the effect item list.");
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414D80 XB1.2.1 ? PC1.2 0x00414D50 PC1.1 0x00414950 PC1.0 0x00414B90 XB1.0 ?.
EffectItem* EffectItemList::GetEffectItemByIndex(UInt8 aiIndex)
{
    UInt8 iindex = 0;
    for (BSSimpleList<EffectItem*>* plist = this; plist; plist = plist->m_pkNext)
    {
        if (iindex == aiIndex)
            return plist->m_item;
        iindex++;
    }
    Warning("When trying to get an effect item by its index, the index was larger than the size of the list.");
    return 0;
}

// GLOBAL PC1.2.1 0x00B33500 XB1.2.1 ? PC1.2 0x00B33500 PC1.1 0x00AEB2A8 PC1.0 0x00AD5718 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMagicSchool;

// GLOBAL PC1.2.1 0x00B334F0 XB1.2.1 ? PC1.2 0x00B334F0 PC1.1 0x00AEB2C0 PC1.0 0x00AD5710 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMagicCostliestEffectRequires;
// GLOBAL PC1.2.1 0x00B334F8 XB1.2.1 ? PC1.2 0x00B334F8 PC1.1 0x00AEB2C8 PC1.0 0x00AD5720 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMagicCostliestEffectSkillOf;
namespace SkillLevel { SInt32 GetSkillLevelMinimum(Value aeLevel); }

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414A20 XB1.2.1 0x821268D0 PC1.2 0x004149F0 PC1.1 0x004140C0 PC1.0 0x004142F0 XB1.0 ?.
void EffectItemList::Save()
{
    for (EffectItemList* plist = this; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        if (pitem)
        {
            UInt32 ieffectID = pitem->data.iEffectID;
            TESForm::AddChunk(EFID_ID, &ieffectID, 4);
            pitem->Save();
        }
    }
}

// Reads one effect (EFID and its EFIT/SCIT data) into the list.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004154B0 XB1.2.1 0x82126968 PC1.2 0x00415480 PC1.1 0x00414A70 PC1.0 0x00414CB0 XB1.0 ?.
void EffectItemList::Load(TESFile* apFile, const char* apSpellName)
{
    MagicSystem::EffectID ieffectID = MagicSystem::NO_EFFECT;
    apFile->GetChunkData(ieffectID);
#ifdef VIBLIVION_OBSE
    ieffectID = static_cast<MagicSystem::EffectID>(MagicExtensions::EffectCode(apFile, ieffectID));
#endif
    EffectSetting* peffectSetting = EffectSettingCollection::GetEffectSetting(ieffectID);
    if (peffectSetting)
    {
        EffectItem* peffect = new EffectItem(peffectSetting);
        if (!peffect)
            return;
        if (peffect->Load(apFile, apSpellName))
        {
            Append(peffect);
            if (peffect->IsHostile())
                iHostileCount++;
            return;
        }
        TESForm* pthisform = dynamic_cast<TESForm*>(this);
        if (pthisform)
            Warning("Unable to load EffectItem '%s' in spell '%s' (%08X).", peffectSetting->GetEffectName().String(), pthisform->GetFormEditorID(), pthisform->GetFormID());
        else
        {
            const char* pcName = "{unknown}";
            if (apSpellName)
                pcName = apSpellName;
            Warning("Unable to load EffectItem '%s' in spell '%s'", peffectSetting->GetEffectName().String(), pcName);
        }
        delete peffect;
        return;
    }
    TESForm* pthisform = dynamic_cast<TESForm*>(this);
    if (pthisform)
        Warning("Unable to find EffectSetting %d in spell '%s' (%08X).", ieffectID, pthisform->GetFormEditorID(), pthisform->GetFormID());
    else
        Warning("Unable to find EffectSetting %d in spell '%s'.", ieffectID, apSpellName ? apSpellName : "{unknown}");
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414F00 XB1.2.1 ? PC1.2 0x00414ED0 PC1.1 0x004142F0 PC1.0 0x00414520 XB1.0 ?.
bool EffectItemList::HasEffect(MagicSystem::EffectID aiEffectID, ActorValue::Index aiActorValue)
{
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return false;
    bool bresult = false;
    for (; plist && !bresult; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        bool bavMatch = true;
        if (pitem)
        {
            if (aiActorValue != ActorValue::ACTOR_VALUE_COUNT && pitem->GetEffectSetting()->IsFlagSetAny(0x180000))
                bavMatch = pitem->data.iActorValue == aiActorValue;
            if (pitem->data.iEffectID == aiEffectID && !pitem->GetEffectSetting()->IsDisabled() && bavMatch)
                bresult = true;
        }
    }
    return bresult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414A70 XB1.2.1 0x82126AB8 PC1.2 0x00414A40 PC1.1 0x00414110 PC1.0 0x00414340 XB1.0 ?.
bool EffectItemList::Compare(EffectItemList* apCompare)
{
    if (apCompare->ItemsInList() != ItemsInList())
        return true;
    if (IsEmpty())
        return false;
    EffectItemList* pthisList = this;
    EffectItemList* potherList = apCompare;
    while (pthisList)
    {
        EffectItem* pthisItem = pthisList->m_item;
        EffectItem* potherItem = potherList->m_item;
        if (pthisItem && potherItem && pthisItem->Compare(potherItem))
            return true;
        pthisList = static_cast<EffectItemList*>(pthisList->m_pkNext);
        potherList = static_cast<EffectItemList*>(potherList->m_pkNext);
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00414B10 XB1.2.1 0x82126C90 PC1.2 0x00414AE0 PC1.1 0x004141B0 PC1.0 0x004143E0 XB1.0 ?.
EffectItem* EffectItemList::GetEffectItem(SInt32 aiIndex)
{
    EffectItem* presult = 0;
    if (aiIndex >= 0 && aiIndex < (SInt32)ItemsInList())
    {
        SInt32 i = 0;
        EffectItemList* plist = this;
        while (plist && plist->ItemsInList() && i <= aiIndex && !presult)
        {
            if (i == aiIndex)
                presult = plist->m_item;
            else
            {
                i++;
                BSSimpleList<EffectItem*>* next = plist->m_pkNext;
                if (!next)
                    break;
                plist = static_cast<EffectItemList*>(next);
            }
        }
    }
    return presult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414EB0 XB1.2.1 0x82126F80 PC1.2 0x00414E80 PC1.1 0x004142A0 PC1.0 0x004144D0 XB1.0 ?.
bool EffectItemList::CanBePoison()
{
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return false;
    for (; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        if (pitem && !pitem->GetEffectSetting()->IsDisabled() && !pitem->IsHostile())
            return false;
    }
    return true;
}

// Whether any enabled script effect runs the script.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414F80 XB1.2.1 ? PC1.2 0x00414F50 PC1.1 0x004143D0 PC1.0 0x00414600 XB1.0 ?.
bool EffectItemList::HasScript(Script* apScript)
{
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return false;
    bool bfound = false;
    for (; plist && !bfound; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        if (pitem && pitem->GetScript() == apScript && !pitem->GetEffectSetting()->IsDisabled())
            bfound = true;
    }
    return bfound;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414FE0 XB1.2.1 0x82127208 PC1.2 0x00414FB0 PC1.1 0x00414430 PC1.0 0x00414660 XB1.0 ?.
bool EffectItemList::HasTargetEffect()
{
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return false;
    bool bfound = false;
    for (; plist && !bfound; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        if (pitem && pitem->data.iRange == MagicSystem::TARGET && !pitem->GetEffectSetting()->IsDisabled())
            bfound = true;
    }
    return bfound;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00415030 XB1.2.1 0x821272A0 PC1.2 0x00415000 PC1.1 0x00414480 PC1.0 0x004146B0 XB1.0 ?.
bool EffectItemList::HasTouchEffect()
{
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return false;
    bool bfound = false;
    for (; plist && !bfound; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        if (pitem && pitem->data.iRange == MagicSystem::TOUCH && !(pitem->GetEffectSetting()->IsDisabled()))
            bfound = true;
    }
    return bfound;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00415080 XB1.2.1 ? PC1.2 0x00415050 PC1.1 0x004144D0 PC1.0 0x00414700 XB1.0 ?.
bool EffectItemList::HasSelfEffect()
{
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return false;
    bool bfound = false;
    for (; plist && !bfound; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        if (pitem && pitem->data.iRange == MagicSystem::SELF && !pitem->GetEffectSetting()->IsDisabled())
            bfound = true;
    }
    return bfound;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00415130 XB1.2.1 ? PC1.2 0x00415100 PC1.1 0x00414580 PC1.0 0x004147B0 XB1.0 ?.
bool EffectItemList::HasEffect(EffectSetting::EffectFlag aeFlag)
{
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return false;
    bool bfound = false;
    for (; plist && !bfound; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        if (pitem && pitem->GetEffectSetting()->IsFlagSet(aeFlag) && !pitem->GetEffectSetting()->IsDisabled())
            bfound = true;
    }
    return bfound;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00415180 XB1.2.1 ? PC1.2 0x00415150 PC1.1 0x004145D0 PC1.0 0x00414800 XB1.0 ?.
bool EffectItemList::IsDisabled()
{
    EffectItemList* plist = this;
    bool bresult = false;
    if (plist->IsEmpty())
        return bresult;
    for (; plist && !bresult; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectItem* pitem = plist->m_item;
        if (pitem)
        {
            if (pitem->GetEffectSetting()->IsDisabled())
                bresult = true;
        }
    }
    return bresult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004149F0 XB1.2.1 ? PC1.2 0x004149C0 PC1.1 0x00414090 PC1.0 0x004142C0 XB1.0 ?.
bool EffectItemList::IsHostile()
{
    return (SInt32)iHostileCount > 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004151C0 XB1.2.1 0x82127488 PC1.2 0x00415190 PC1.1 0x00414670 PC1.0 0x004148A0 XB1.0 ?.
float EffectItemList::GetCost(Actor* apActor)
{
    EffectItemList* plist = this;
    if (plist->IsEmpty())
        return 0.0f;
    float fcost = 0.0f;
    while (plist)
    {
        EffectItem* pitem = plist->m_item;
        if (!(pitem->GetEffectSetting()->IsDisabled()))
            fcost += pitem->GetCost(apActor);
        plist = static_cast<EffectItemList*>(plist->m_pkNext);
    }
    float fResult;
    if (fcost < 0.0f)
        fResult = 0.0f;
    else
        fResult = FloatFloor(fcost);
    return fResult;
}

// Whether any effect is an associated-actor (summon creature) effect.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00414CD0 XB1.2.1 ? PC1.2 0x00414CA0 PC1.1 0x004147D0 PC1.0 0x00414A00 XB1.0 ?.
bool EffectItemList::HasSummonedActorEffect()
{
    EffectItemList* plist = this;
    bool bflag = false;
    if (plist->IsEmpty())
        return bflag;
    for (; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        if (bflag)
            break;
        EffectSetting* psetting = plist->m_item->GetEffectSetting();
        if (psetting)
        {
            bool bCreature = psetting->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE);
            if (bCreature)
                bflag = true;
        }
    }
    return bflag;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414D10 XB1.2.1 ? PC1.2 0x00414CE0 PC1.1 0x00414810 PC1.0 0x00414A40 XB1.0 ?.
bool EffectItemList::HasAssociatedItemEffect()
{
    EffectItemList* plist = this;
    bool bflag = false;
    if (plist->IsEmpty())
        return bflag;
    for (; plist && !bflag; plist = static_cast<EffectItemList*>(plist->m_pkNext))
    {
        EffectSetting* psetting = plist->m_item->GetEffectSetting();
        if (psetting && psetting->IsAssociatedItemUsed())
            bflag = true;
    }
    return bflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004156B0 XB1.2.1 ? PC1.2 0x00415680 PC1.1 0x00414C90 PC1.0 0x00414ED0 XB1.0 ?.
BSStringT<char> EffectItemList::GetMagicSchoolString()
{
    BSStringT<char> resultString;
    EffectItem* peffect = GetCostliestEffect((MagicSystem::Range)3, false);
    if (peffect)
    {
        const char* pLabel = sMagicSchool.String();
        resultString.SPrintF("%s: %s", pLabel, ActorValue::GetActorValueName(MagicSystem::MagicSchoolToSkill(peffect->GetMagicSchool())));
    }
    return resultString;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00415390 XB1.2.1 0x82127848 PC1.2 0x00415360 PC1.1 0x00414D40 PC1.0 0x00414F80 XB1.0 ?.
BSStringT<char> EffectItemList::GetCostliestEffectString()
{
    BSStringT<char> resultString;
    resultString.Free();
    EffectItem* peffect = GetCostliestEffect((MagicSystem::Range)3, false);
    if (peffect)
    {
        const char* pSkillOf = sMagicCostliestEffectSkillOf.uValue.str;
        const char* pRequires = sMagicCostliestEffectRequires.uValue.str;
        char ptemp[0x64];
        sprintf(ptemp, "%s%s%s%d", pRequires, ActorValue::GetActorValueName(MagicSystem::MagicSchoolToSkill(peffect->GetMagicSchool())), pSkillOf,
                SkillLevel::GetSkillLevelMinimum(GetLevel()));
        resultString.Set(ptemp, 0);
    }
    return resultString;
}

// INIT PC1.2.1 0x009DA000 XB1.2.1 ? PC1.2 0x009D9D20 PC1.1 0x0099B390 PC1.0 0x00999AB0 XB1.0 ?.
// DEST PC1.2.1 0x00A175A0 XB1.2.1 ? PC1.2 0x00A172C0 PC1.1 0x009EF7B0 PC1.0 0x009DE160 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334F0 XB1.2.1 ? PC1.2 0x00B334F0 PC1.1 0x00AEB2C0 PC1.0 0x00AD5710 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCostliestEffectRequires("sMagicCostliestEffectRequires", "Requires ");

// INIT PC1.2.1 0x009DA020 XB1.2.1 ? PC1.2 0x009D9D40 PC1.1 0x0099B3B0 PC1.0 0x00999AD0 XB1.0 ?.
// DEST PC1.2.1 0x00A175B0 XB1.2.1 ? PC1.2 0x00A172D0 PC1.1 0x009EF7C0 PC1.0 0x009DE170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334F8 XB1.2.1 ? PC1.2 0x00B334F8 PC1.1 0x00AEB2C8 PC1.0 0x00AD5720 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCostliestEffectSkillOf("sMagicCostliestEffectSkillOf", " Skill of ");

// INIT PC1.2.1 0x009DA040 XB1.2.1 ? PC1.2 0x009D9D60 PC1.1 0x0099B3D0 PC1.0 0x00999AF0 XB1.0 ?.
// DEST PC1.2.1 0x00A175C0 XB1.2.1 ? PC1.2 0x00A172E0 PC1.1 0x009EF7D0 PC1.0 0x009DE180 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33500 XB1.2.1 ? PC1.2 0x00B33500 PC1.1 0x00AEB2A8 PC1.0 0x00AD5718 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicSchool("sMagicSchool", "Magic School");

// Whether any effect has one of the variadic effect codes.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00414C00 XB1.2.1 0x82127110 PC1.2 0x00414BD0 PC1.1 0x00414360 PC1.0 0x00414590 XB1.0 ?.
bool HasAnyEffectID(EffectItemList* apList, SInt32 aiCount, ...)
{
    bool result = false;
    if (aiCount > 0)
    {
        EffectItemList* list = apList;
        if (list->IsEmpty())
            return result;
        for (; list && !result; list = static_cast<EffectItemList*>(list->m_pkNext))
        {
            EffectItem* item = list->m_item;
            if (item)
            {
                va_list args;
                va_start(args, aiCount);
                for (SInt32 i = 0; i < aiCount && !result; i++)
                {
                    if (item->GetEffectID() == va_arg(args, UInt32))
                        result = true;
                }
            }
        }
    }
    return result;
}

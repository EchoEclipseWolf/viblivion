// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/EffectSettingCollection.cpp).
#include <float.h>
#include <fstream>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <locale>
#include <malloc.h>
#include <math.h>
#include <new>
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SpeedTree/LibRandom_Source/RobertDavies_Random.h"
#include <stdarg.h>
#include <stdexcept>
#include <stdlib.h>
#include <streambuf>
#include <string>
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/TES.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTexture.h"
#include <time.h>

#ifdef __clang__
// MSVC folds this onto a twin NiTMapBase instance (LinkFixes.cpp); clang needs a body.
void NiTMapBase<DFALL<EffectSetting*>, MagicSystem::EffectID, EffectSetting*>::SetAt(MagicSystem::EffectID key, EffectSetting* val)
{
    const UInt32 uiIndex = KeyToHashIndex(key);
    for (Item* p = (Item*)buckets[uiIndex]; p; p = p->next)
    {
        if (IsKeysEqual(key, p->key))
        {
            p->val = val;
            return;
        }
    }
    Item* pkItem = (Item*)NewItem();
    SetValue((decltype(NewItem()))pkItem, key, val);
    pkItem->next = (Item*)buckets[uiIndex];
    buckets[uiIndex] = pkItem;
    ++count;
}
#endif

// INIT PC1.2.1 0x009DA060 XB1.2.1 0x829DBED0 PC1.2 0x009D9D80 PC1.1 0x0099B6B0 PC1.0 0x00999B10 XB1.0 ?.
// DEST PC1.2.1 0x00A175D0 XB1.2.1 0x82A16F48 PC1.2 0x00A172F0 PC1.1 0x009EF7E0 PC1.0 0x009DE190 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33508 XB1.2.1 0x82A6FE84 PC1.2 0x00B33508 PC1.1 0x00AEB380 PC1.0 0x00AD5728 XB1.0 ?. Name src: OR PDB
EffectSettingCollection EffectSettingCollection::Instance;

template <class T0, class T1> class NiTMap;
template <class T0> class DFALL;

// FUNCTION PC1.2.1 0x00416710 XB1.2.1 ? PC1.2 0x00416620 PC1.1 0x00416300 PC1.0 0x00416530 XB1.0 ?.
NiTMapBase<DFALL<EffectSetting * >, MagicSystem::EffectID, EffectSetting * >::~NiTMapBase()
{
    RemoveAll();
    delete buckets;
}

// FUNCTION PC1.2.1 0x00416990 XB1.2.1 0x8212C408 PC1.2 0x004168A0 PC1.1 0x00416320 PC1.0 0x00416550 XB1.0 ?.
NiTMap<MagicSystem::EffectID, EffectSetting * >::~NiTMap()
{
    RemoveAll();
}

// FUNCTION PC1.2.1 0x00416730 XB1.2.1 0x8212C2E0 PC1.2 0x00416640 PC1.1 0x00416390 PC1.0 0x004165C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00416A00 XB1.2.1 0x8212C348 PC1.2 0x00416910 PC1.1 0x004167D0 PC1.0 0x00416A00 XB1.0 ?.

// FUNCTION PC1.2.1 0x00417090 XB1.2.1 0x821288F0 PC1.2 0x00416FA0 PC1.1 0x004167F0 PC1.0 0x00416A20 XB1.0 ?.

// FUNCTION PC1.2.1 0x00418DB0 XB1.2.1 0x829DBED0 PC1.2 0x00418C70 PC1.1 0x00417BA0 PC1.0 0x00417DD0 XB1.0 ?.
EffectSettingCollection::EffectSettingCollection()
{
    RegisterAllEffects();
}

// FUNCTION PC1.2.1 0x004171D0 XB1.2.1 ? PC1.2 0x0068E440 PC1.1 0x008B0FF0 PC1.0 0x00414030 XB1.0 ?.

// Rebuilds the effect settings with their defaults.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00418E50 XB1.2.1 ? PC1.2 0x00418D10 PC1.1 0x00417C30 PC1.0 0x00417E60 XB1.0 ?.
void EffectSettingCollection::Reset()
{
    EffectSettingCollection::Instance.ClearData();
    EffectSettingCollection::Instance.RegisterAllEffects();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00416870 XB1.2.1 0x82129018 PC1.2 0x00416780 PC1.1 0x00416190 PC1.0 0x004163C0 XB1.0 ?.
EffectSetting* EffectSettingCollection::GetEffectSetting(MagicSystem::EffectID aiEffectID)
{
    EffectSetting* ieffectID = 0;
    EffectSettingCollection::Instance.GetAt((MagicSystem::EffectID)aiEffectID, ieffectID);
    return ieffectID;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004168A0 XB1.2.1 ? PC1.2 0x004167B0 PC1.1 0x004161C0 PC1.0 0x004163F0 XB1.0 ?.
EffectSetting* EffectSettingCollection::GetEffectSetting(char* apEffectID)
{
    if (strlen(apEffectID) < 4)
        return 0;
    EffectSetting* ieffectID = 0;
    EffectSettingCollection::Instance.GetAt((MagicSystem::EffectID)((((apEffectID[3] << 8 | apEffectID[2]) << 8 | apEffectID[1]) << 8) | apEffectID[0]), ieffectID);
    return ieffectID;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00416760 XB1.2.1 0x82128960 PC1.2 0x00416670 PC1.1 0x00415D50 PC1.0 0x00415F80 XB1.0 ?.
void EffectSettingCollection::ClearData()
{
    {
        void* IT = GetFirstPos();
        while (IT)
        {
            MagicSystem::EffectID code;
            EffectSetting* peffect = 0;
            GetNext(IT, code, peffect);
            if (peffect)
                delete peffect;
        }
    }
    RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004170B0 XB1.2.1 0x82129120 PC1.2 0x00416FC0 PC1.1 0x004166C0 PC1.0 0x004168F0 XB1.0 ?.
BSSimpleList<EffectSetting*>* EffectSettingCollection::GetEffectSettings(EffectSetting* apFilter, bool abAnyFlags, UInt32 aiFlagsNotSet, bool abSortByEffectName)
{
    BSSimpleList<EffectSetting*>* presult = new BSSimpleList<EffectSetting*>;
    void* pos = GetInstance()->GetFirstPos();
    while (pos)
    {
        MagicSystem::EffectID code;
        EffectSetting* peffect;
        GetInstance()->GetNext(pos, code, peffect);
        if (apFilter && !peffect->FilterCompare(apFilter, abAnyFlags, aiFlagsNotSet))
            continue;
        if (abSortByEffectName)
            presult->Insert(peffect, SortByName);
        else
            presult->AddHead(peffect);
    }
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00416900 XB1.2.1 ? PC1.2 0x00416810 PC1.1 0x00416280 PC1.0 0x004164B0 XB1.0 ?.
void EffectSettingCollection::InitItems()
{
    void* pos = GetInstance()->GetFirstPos();
    while (pos)
    {
        MagicSystem::EffectID code;
        EffectSetting* peffect;
        GetInstance()->GetNext(pos, code, peffect);
        peffect->InitItem();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00417040 XB1.2.1 ? PC1.2 0x00416F50 PC1.1 0x00416220 PC1.0 0x00416450 XB1.0 ?.
int EffectSettingCollection::SortByName(EffectSetting* apEffect1, EffectSetting* apEffect2)
{
    return strcmp(apEffect1->GetFullName(), apEffect2->GetFullName());
}

// The copy constructors are compiler-generated for the throws below.
// FUNCTION PC1.2.1 0x00418E70 XB1.2.1 ? PC1.2 0x00418D30 PC1.1 0x00417C50 PC1.0 0x00417E80 XB1.0 ?.
class EffectSettingCollection::exNoRangeFlags : public std::logic_error
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline exNoRangeFlags(const std::string& msg) : std::logic_error(msg) {}
};

// FUNCTION PC1.2.1 0x00417400 XB1.2.1 ? PC1.2 0x004172C0 PC1.1 0x004169B0 PC1.0 0x00416BE0 XB1.0 ?.
class EffectSettingCollection::exMultipleAssociatedFlags : public std::logic_error
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline exMultipleAssociatedFlags(const std::string& msg) : std::logic_error(msg) {}
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004167E0 XB1.2.1 0x82128A28 PC1.2 0x004166F0 PC1.1 0x00415DD0 PC1.0 0x00416000 XB1.0 ?.
void EffectSettingCollection::ClearKnownEffects()
{
    void* pos = GetInstance()->GetFirstPos();
    while (pos)
    {
        MagicSystem::EffectID code;
        EffectSetting* psetting;
        GetInstance()->GetNext(pos, code, psetting);
        if (psetting)
            psetting->SetFlag(EffectSetting::PLAYER_KNOWS, false);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00416A80 XB1.2.1 0x82128AF8 PC1.2 0x00416990 PC1.1 0x00415E50 PC1.0 0x00416080 XB1.0 ?.
SInt32 EffectSettingCollection::GetKnownEffectsSaveSize()
{
    UInt32 size = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        size = 6;
    size += 4;
    void* pos = GetInstance()->GetFirstPos();
    while (pos)
    {
        MagicSystem::EffectID code;
        EffectSetting* effect;
        GetInstance()->GetNext(pos, code, effect);
        if (effect)
        {
            if (effect->IsFlagSet(EffectSetting::PLAYER_KNOWS))
                size += 4;
        }
    }
    LOG_SAVE_SIZE(size, 0x6D, "..\\TES Shared\\Magic\\EffectSettingCollection.cpp");
    return size;
}

// Saves the codes of the effects the player knows: a count, then the codes.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00416BA0 XB1.2.1 0x82128C20 PC1.2 0x00416AB0 PC1.1 0x00415F60 PC1.0 0x00416190 XB1.0 ?.
void EffectSettingCollection::SaveKnownEffects()
{
    SAVE_BLOCK_BEGIN_LOG();
    SInt32 icount = 0;
    for (SInt32 ipass = 0; ipass < 2; ipass++)
    {
        NiTMapIterator IT = GetInstance()->GetFirstPos();
        while (IT)
        {
            MagicSystem::EffectID eeffectID = MagicSystem::NO_EFFECT;
            EffectSetting* peffect;
            GetInstance()->GetNext(IT, eeffectID, peffect);
            if (!peffect || !peffect->IsFlagSet(EffectSetting::PLAYER_KNOWS))
                continue;
            if (!ipass)
                icount++;
            else
                pSaveLoadGame->SaveGameData(&eeffectID, 4);
        }
        if (!ipass)
        {
            pSaveLoadGame->SaveGameData(&icount, 4);
            if (!icount)
                break;
        }
    }
    SAVE_BLOCK_END(0x9D, "..\\TES Shared\\Magic\\EffectSettingCollection.cpp");
}

// Loads the player's known effect settings from the save game.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00416DE0 XB1.2.1 0x82128E40 PC1.2 0x00416CF0 PC1.1 0x00416420 PC1.0 0x00416650 XB1.0 ?.
void EffectSettingCollection::LoadKnownEffects()
{
    LOAD_BLOCK_BEGIN_OUTER(0xA4, "..\\TES Shared\\Magic\\EffectSettingCollection.cpp");
    SInt32 icount = 0;
    pSaveLoadGame->LoadGameData(&icount, 4);
    for (SInt32 i = 0; i < icount; i++)
    {
        MagicSystem::EffectID eeffectID;
        pSaveLoadGame->LoadGameData(&eeffectID, 4);
        EffectSetting* psetting = 0;
        EffectSettingCollection::Instance.GetAt(eeffectID, psetting);
        if (psetting)
            psetting->SetFlag(EffectSetting::PLAYER_KNOWS, true);
        else
            Warning("Player Load: Failed to find known effect setting ID %08X", eeffectID);
    }
    LOAD_BLOCK_END(0xB8, "..\\TES Shared\\Magic\\EffectSettingCollection.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00417220 XB1.2.1 0x82129290 PC1.2 0x004170E0 PC1.1 0x00416810 PC1.0 0x00416A40 XB1.0 ?.
void EffectSettingCollection::RegisterEffect(MagicSystem::EffectID aiEffectID, char* apEffectName, MagicSystem::School aiMagicSchool,
                                             float afBaseCost, UInt32 aiAssociatedItemID, UInt32 aiFlags,
                                             ActorValue::Index aiResistVariable, UInt16 aiNumCounterEffects, ...)
{
    EffectSetting* psettings = new EffectSetting();
    psettings->SetFlags((MagicSystem::EffectID)aiFlags);
    if (aiEffectID != 'FFES' && !((UInt8)(aiFlags >> 23) & 1) && !(aiFlags & (EffectSetting::RANGE_SELF | EffectSetting::RANGE_TOUCH | EffectSetting::RANGE_TARGET)))
        throw EffectSettingCollection::exNoRangeFlags("Registered EffectSetting does not allow any range!");
    bool bMultiple = false;
    if (!((UInt8)(aiFlags >> 20) & 1) && !((UInt8)(aiFlags >> 19) & 1) && !((UInt8)(aiFlags >> 16) & 1) && !((UInt8)(aiFlags >> 17) & 1) && !((UInt8)(aiFlags >> 18) & 1))
    {
        int iAssoc = (aiFlags >> 24) & 1;
        if (iAssoc > 1)
            bMultiple = true;
    }
    if (bMultiple)
        throw EffectSettingCollection::exMultipleAssociatedFlags(std::string("Registered EffectSetting contains multiple ASSOCIATED flags!"));
    psettings->SetEffectID(aiEffectID);
    psettings->SetEffectName(apEffectName);
    psettings->SetBaseCost(afBaseCost);
    psettings->SetAssociatedItemID(aiAssociatedItemID);
    psettings->SetMagicSchool(aiMagicSchool);
    psettings->SetResistanceVariable(aiResistVariable);
    if (aiNumCounterEffects > 0)
    {
        va_list args;
        va_start(args, aiNumCounterEffects);
        psettings->SetCounterEffects(aiNumCounterEffects, args);
    }
    EffectSettingCollection::Instance.SetAt((MagicSystem::EffectID)aiEffectID, psettings);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00417420 XB1.2.1 0x82129418 PC1.2 0x004172E0 PC1.1 0x004169D0 PC1.0 0x00416C00 XB1.0 ?.
void EffectSettingCollection::RegisterAllEffects()
{
    EffectSettingCollection::RegisterEffect(MagicSystem::WATER_BREATHING, "Water Breathing", MagicSystem::ALTERATION, 0.0f, 0x37, 0x1000172, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::WATER_WALKING, "Water Walking", MagicSystem::ALTERATION, 0.0f, 0x38, 0x1000172, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SHIELD, "Shield", MagicSystem::ALTERATION, 0.0f, 0x2b, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::FIRE_SHIELD, "Fire Shield", MagicSystem::ALTERATION, 0.0f, 0x3d, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::LIGHTNING_SHIELD, "Lightning Shield", MagicSystem::ALTERATION, 0.0f, 0x44, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::FROST_SHIELD, "Frost Shield", MagicSystem::ALTERATION, 0.0f, 0x3e, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BURDEN, "Burden", MagicSystem::ALTERATION, 0.0f, 0xb, 0x1000073, ActorValue::RESIST_MAGIC, 2, MagicSystem::DISPEL, MagicSystem::FEATHER);
    EffectSettingCollection::RegisterEffect(MagicSystem::FEATHER, "Feather", MagicSystem::ALTERATION, 0.0f, 0xb, 0x1000076, ActorValue::RESIST_MAGIC, 1, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::LOCK, "Lock", MagicSystem::ALTERATION, 0.0f, 0, 0xe0, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::OPEN, "Open", MagicSystem::ALTERATION, 0.0f, 0, 0xc0, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::FIRE_DAMAGE, "Fire Damage", MagicSystem::DESTRUCTION, 0.0f, 8, 0x21000475, ActorValue::RESIST_FIRE, 3, MagicSystem::DISPEL, MagicSystem::RESIST_FIRE, MagicSystem::FIRE_SHIELD);
    EffectSettingCollection::RegisterEffect(MagicSystem::SHOCK_DAMAGE, "Shock Damage", MagicSystem::DESTRUCTION, 0.0f, 8, 0x21000075, ActorValue::RESIST_SHOCK, 3, MagicSystem::DISPEL, MagicSystem::RESIST_SHOCK, MagicSystem::LIGHTNING_SHIELD);
    EffectSettingCollection::RegisterEffect(MagicSystem::FROST_DAMAGE, "Frost Damage", MagicSystem::DESTRUCTION, 0.0f, 8, 0x1000075, ActorValue::RESIST_FROST, 3, MagicSystem::DISPEL, MagicSystem::RESIST_FROST, MagicSystem::FROST_SHIELD);
    EffectSettingCollection::RegisterEffect(MagicSystem::DAMAGE_ATTRIBUTE, "Damage Attribute", MagicSystem::DESTRUCTION, 0.0f, 0, 0x100075, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::RESTORE_ATTRIBUTE, MagicSystem::FORTIFY_ATTRIBUTE, MagicSystem::ABSORB_ATTRIBUTE);
    EffectSettingCollection::RegisterEffect(MagicSystem::DAMAGE_HEALTH, "Damage Health", MagicSystem::DESTRUCTION, 0.0f, 8, 0x21000075, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::RESTORE_HEALTH, MagicSystem::FORTIFY_HEALTH, MagicSystem::ABSORB_HEALTH);
    EffectSettingCollection::RegisterEffect(MagicSystem::DAMAGE_SPELL_POINTS, "Damage Spell Points", MagicSystem::DESTRUCTION, 0.0f, 9, 0x1000075, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::RESTORE_SPELL_POINTS, MagicSystem::FORTIFY_SPELL_POINTS, MagicSystem::ABSORB_SPELL_POINTS);
    EffectSettingCollection::RegisterEffect(MagicSystem::DAMAGE_FATIGUE, "Damage Fatigue", MagicSystem::DESTRUCTION, 0.0f, 0xa, 0x1000075, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::RESTORE_FATIGUE, MagicSystem::FORTIFY_FATIGUE, MagicSystem::ABSORB_FATIGUE);
    EffectSettingCollection::RegisterEffect(MagicSystem::DRAIN_ATTRIBUTE, "Drain Attribute", MagicSystem::DESTRUCTION, 0.0f, 0, 0x100077, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::RESTORE_ATTRIBUTE, MagicSystem::FORTIFY_ATTRIBUTE, MagicSystem::ABSORB_ATTRIBUTE);
    EffectSettingCollection::RegisterEffect(MagicSystem::DRAIN_SKILL, "Drain Skill", MagicSystem::DESTRUCTION, 0.0f, 0, 0x80077, ActorValue::RESIST_MAGIC, 3, MagicSystem::DISPEL, MagicSystem::FORTIFY_SKILL, MagicSystem::ABSORB_SKILL);
    EffectSettingCollection::RegisterEffect(MagicSystem::DRAIN_HEALTH, "Drain Health", MagicSystem::DESTRUCTION, 0.0f, 8, 0x1000077, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::RESTORE_HEALTH, MagicSystem::FORTIFY_HEALTH, MagicSystem::ABSORB_HEALTH);
    EffectSettingCollection::RegisterEffect(MagicSystem::DRAIN_SPELL_POINTS, "Drain Spell Points", MagicSystem::DESTRUCTION, 0.0f, 9, 0x1000077, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::RESTORE_SPELL_POINTS, MagicSystem::FORTIFY_SPELL_POINTS, MagicSystem::ABSORB_SPELL_POINTS);
    EffectSettingCollection::RegisterEffect(MagicSystem::DRAIN_FATIGUE, "Drain Fatigue", MagicSystem::DESTRUCTION, 0.0f, 0xa, 0x1000077, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::RESTORE_FATIGUE, MagicSystem::FORTIFY_FATIGUE, MagicSystem::ABSORB_FATIGUE);
    EffectSettingCollection::RegisterEffect(MagicSystem::WEAKNESS_TO_FIRE, "Weakness to Fire", MagicSystem::DESTRUCTION, 0.0f, 0x3d, 0x100007f, ActorValue::RESIST_MAGIC, 3, MagicSystem::FIRE_SHIELD, MagicSystem::RESIST_FIRE, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::WEAKNESS_TO_FROST, "Weakness to Frost", MagicSystem::DESTRUCTION, 0.0f, 0x3e, 0x100007f, ActorValue::RESIST_MAGIC, 3, MagicSystem::FROST_SHIELD, MagicSystem::RESIST_FROST, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::WEAKNESS_TO_SHOCK, "Weakness to Shock", MagicSystem::DESTRUCTION, 0.0f, 0x44, 0x100007f, ActorValue::RESIST_MAGIC, 3, MagicSystem::LIGHTNING_SHIELD, MagicSystem::RESIST_SHOCK, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::WEAKNESS_TO_MAGIC, "Weakness to Magic", MagicSystem::DESTRUCTION, 0.0f, 0x40, 0x100007f, ActorValue::RESIST_MAGIC, 2, MagicSystem::RESIST_MAGIC, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::WEAKNESS_TO_DISEASE, "Weakness to Disease", MagicSystem::DESTRUCTION, 0.0f, 0x3f, 0x100007f, ActorValue::RESIST_MAGIC, 2, MagicSystem::RESIST_DISEASE, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::WEAKNESS_TO_POISON, "Weakness to Poison", MagicSystem::DESTRUCTION, 0.0f, 0x43, 0x100007f, ActorValue::RESIST_MAGIC, 2, MagicSystem::RESIST_POISON, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::WEAKNESS_TO_NORMAL_WEAPONS, "Weakness to Normal Weapons", MagicSystem::DESTRUCTION, 0.0f, 0x41, 0x100007f, ActorValue::RESIST_MAGIC, 2, MagicSystem::RESIST_NORMAL_WEAPONS, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::DISINTEGRATE_ARMOR, "Disintegrate Armor", MagicSystem::DESTRUCTION, 0.0f, 0, 0x75, ActorValue::RESIST_MAGIC, 5, MagicSystem::DISPEL, MagicSystem::SHIELD, MagicSystem::FIRE_SHIELD, MagicSystem::LIGHTNING_SHIELD, MagicSystem::FROST_SHIELD);
    EffectSettingCollection::RegisterEffect(MagicSystem::DISINTEGRATE_WEAPON, "Disintegrate Weapons", MagicSystem::DESTRUCTION, 0.0f, 0, 0x75, ActorValue::RESIST_MAGIC, 5, MagicSystem::DISPEL, MagicSystem::SHIELD, MagicSystem::FIRE_SHIELD, MagicSystem::LIGHTNING_SHIELD, MagicSystem::FROST_SHIELD);
    EffectSettingCollection::RegisterEffect(MagicSystem::VAMPIRISM, "Vampirism", MagicSystem::DESTRUCTION, 0.0f, 0, 0x10000092, ActorValue::RESIST_DISEASE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUN_DAMAGE, "Sun Damage", MagicSystem::DESTRUCTION, 0.0f, 0, 0x14, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::STUNTED_MAGICKA, "Stunted Magicka", MagicSystem::DESTRUCTION, 0.0f, 0x39, 0x1000112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::POISON_INFO, "Poison Info", MagicSystem::DESTRUCTION, 0.0f, 0, 0x800000, ActorValue::RESIST_POISON, 1, MagicSystem::CURE_POISON);
    EffectSettingCollection::RegisterEffect(MagicSystem::DISEASE_INFO, "Disease Info", MagicSystem::DESTRUCTION, 0.0f, 0, 0x800000, ActorValue::RESIST_DISEASE, 1, MagicSystem::CURE_DISEASE);
    EffectSettingCollection::RegisterEffect(MagicSystem::MEHRUNES_DAGON_CUSTOM, "Mehrunes Dagon Custom Effect", MagicSystem::DESTRUCTION, 0.0f, 8, 0x21000075, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::RESTORE_HEALTH, MagicSystem::FORTIFY_HEALTH, MagicSystem::ABSORB_HEALTH);
    EffectSettingCollection::RegisterEffect(MagicSystem::INVISIBILITY, "Invisibility", MagicSystem::ILLUSION, 0.0f, 0x2f, 0x1000172, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::CHAMELEON, "Chameleon", MagicSystem::ILLUSION, 0.0f, 0x2e, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::PARALYZE, "Paralyze", MagicSystem::ILLUSION, 0.0f, 0x30, 0x1000173, ActorValue::RESIST_PARALYSIS, 2, MagicSystem::CURE_PARALYSIS, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::SILENCE, "Silence", MagicSystem::ILLUSION, 0.0f, 0x31, 0x1000173, ActorValue::RESIST_MAGIC, 1, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::CHARM, "Charm", MagicSystem::ILLUSION, 0.0f, 6, 0x1000062, ActorValue::RESIST_MAGIC, 1, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::DEMORALIZE, "Demoralize", MagicSystem::ILLUSION, 0.0f, 0x22, 0x41000066, ActorValue::RESIST_MAGIC, 2, MagicSystem::DISPEL, MagicSystem::RALLY);
    EffectSettingCollection::RegisterEffect(MagicSystem::RALLY, "Rally", MagicSystem::ILLUSION, 0.0f, 0x22, 0x1000062, ActorValue::RESIST_MAGIC, 2, MagicSystem::DISPEL, MagicSystem::DEMORALIZE);
    EffectSettingCollection::RegisterEffect(MagicSystem::FRENZY, "Frenzy", MagicSystem::ILLUSION, 0.0f, 0x21, 0x41000062, ActorValue::RESIST_MAGIC, 2, MagicSystem::DISPEL, MagicSystem::CALM);
    EffectSettingCollection::RegisterEffect(MagicSystem::CALM, "Calm", MagicSystem::ILLUSION, 0.0f, 0x21, 0x41000066, ActorValue::RESIST_MAGIC, 2, MagicSystem::DISPEL, MagicSystem::FRENZY);
    EffectSettingCollection::RegisterEffect(MagicSystem::NIGHT_EYE, "Night-Eye", MagicSystem::ILLUSION, 0.0f, 0x29, 0x1000112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::LIGHT, "Light", MagicSystem::ILLUSION, 0.0f, 0, 0x80000072, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::DARKNESS, "Darkness", MagicSystem::ILLUSION, 0.0f, 0x46, 0x81000072, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::DISPEL, "Dispel", MagicSystem::MYSTICISM, 0.0f, 0, 0xf0, ActorValue::RESIST_MAGIC, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SOUL_TRAP, "Soul Trap", MagicSystem::MYSTICISM, 0.0f, 0, 0x163, ActorValue::RESIST_MAGIC, 1, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::TELEKINESIS, "Telekinesis", MagicSystem::MYSTICISM, 0.0f, 0x3c, 0x81000242, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::DETECT_LIFE, "Detect Life", MagicSystem::MYSTICISM, 0.0f, 0x3a, 0x81000012, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SPELL_ABSORPTION, "Spell Absorption", MagicSystem::MYSTICISM, 0.0f, 0x34, 0x1000072, ActorValue::RESIST_MAGIC, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::REFLECT, "Reflect", MagicSystem::MYSTICISM, 0.0f, 0x35, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::REFLECT_DAMAGE, "Reflect Damage", MagicSystem::MYSTICISM, 0.0f, 0x3b, 0x100001a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESTORE_ATTRIBUTE, "Restore Attribute", MagicSystem::RESTORATION, 0.0f, 0, 0x100070, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESTORE_HEALTH, "Restore Health", MagicSystem::RESTORATION, 0.0f, 8, 0x1000070, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESTORE_SPELL_POINTS, "Restore Spell Points", MagicSystem::RESTORATION, 0.0f, 9, 0x1000070, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESTORE_FATIGUE, "Restore Fatigue", MagicSystem::RESTORATION, 0.0f, 0xa, 0x1000070, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::FORTIFY_ATTRIBUTE, "Fortify Attribute", MagicSystem::RESTORATION, 0.0f, 0, 0x100072, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::FORTIFY_SKILL, "Fortify Skill", MagicSystem::RESTORATION, 0.0f, 0, 0x80072, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::FORTIFY_HEALTH, "Fortify Health", MagicSystem::RESTORATION, 0.0f, 8, 0x1000072, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::FORTIFY_SPELL_POINTS, "Fortify Spell Points", MagicSystem::RESTORATION, 0.0f, 9, 0x1000072, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::FORTIFY_FATIGUE, "Fortify Fatigue", MagicSystem::RESTORATION, 0.0f, 0xa, 0x1000072, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::ABSORB_SKILL, "Absorb Skill", MagicSystem::RESTORATION, 0.0f, 0, 0x80027, ActorValue::RESIST_MAGIC, 3, MagicSystem::DISPEL, MagicSystem::ABSORB_SKILL, MagicSystem::DRAIN_SKILL);
    EffectSettingCollection::RegisterEffect(MagicSystem::ABSORB_ATTRIBUTE, "Absorb Attribute", MagicSystem::RESTORATION, 0.0f, 0, 0x100027, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::ABSORB_ATTRIBUTE, MagicSystem::DRAIN_ATTRIBUTE, MagicSystem::DAMAGE_ATTRIBUTE);
    EffectSettingCollection::RegisterEffect(MagicSystem::ABSORB_HEALTH, "Absorb Health", MagicSystem::RESTORATION, 0.0f, 8, 0x1000025, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::ABSORB_HEALTH, MagicSystem::DRAIN_HEALTH, MagicSystem::DAMAGE_HEALTH, MagicSystem::MEHRUNES_DAGON_CUSTOM);
    EffectSettingCollection::RegisterEffect(MagicSystem::ABSORB_FATIGUE, "Absorb Fatigue", MagicSystem::RESTORATION, 0.0f, 0xa, 0x1000025, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::ABSORB_FATIGUE, MagicSystem::DRAIN_FATIGUE, MagicSystem::DAMAGE_FATIGUE);
    EffectSettingCollection::RegisterEffect(MagicSystem::ABSORB_SPELL_POINTS, "Absorb Spell Points", MagicSystem::RESTORATION, 0.0f, 9, 0x1000025, ActorValue::RESIST_MAGIC, 4, MagicSystem::DISPEL, MagicSystem::ABSORB_SPELL_POINTS, MagicSystem::DRAIN_SPELL_POINTS, MagicSystem::DAMAGE_SPELL_POINTS);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESIST_FIRE, "Resist Fire", MagicSystem::RESTORATION, 0.0f, 0x3d, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESIST_FROST, "Resist Frost", MagicSystem::RESTORATION, 0.0f, 0x3e, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESIST_SHOCK, "Resist Shock", MagicSystem::RESTORATION, 0.0f, 0x44, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESIST_MAGIC, "Resist Magic", MagicSystem::RESTORATION, 0.0f, 0x40, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESIST_DISEASE, "Resist Disease", MagicSystem::RESTORATION, 0.0f, 0x3f, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESIST_POISON, "Resist Poison", MagicSystem::RESTORATION, 0.0f, 0x43, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESIST_PARALYSIS, "Resist Paralysis", MagicSystem::RESTORATION, 0.0f, 0x42, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESIST_NORMAL_WEAPONS, "Resist Normal Weapons", MagicSystem::RESTORATION, 0.0f, 0x41, 0x100007a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::RESIST_WATER_DAMAGE, "Resist Water Damage", MagicSystem::RESTORATION, 0.0f, 0x47, 0x100017a, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::CURE_DISEASE, "Cure Disease", MagicSystem::RESTORATION, 0.0f, 0, 0x1f0, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::CURE_POISON, "Cure Poison", MagicSystem::RESTORATION, 0.0f, 0, 0x1f0, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::CURE_PARALYSIS, "Cure Paralysis", MagicSystem::RESTORATION, 0.0f, 0, 0x1f0, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::FORTIFY_MAGICKA_MULTIPLIER, "Fortify Magicka Multiplier", MagicSystem::RESTORATION, 0.0f, 0x28, 0x1000012, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_GHOST, "Summon Ghost", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_LICH, "Summon Lich", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_SKELETON, "Summon Skeleton", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_SKELETON_ARCHER, "Summon Skeleton Archer", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_SKELETON_CHAMPION, "Summon Skeleton Champion", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_SKELETON_HERO, "Summon Skeleton Hero", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_WRAITH, "Summon Wraith", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_WRAITH_LORD, "Summon Wraith Lord", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_ZOMBIE, "Summon Zombie", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_HEADLESS_ZOMBIE, "Summon Headless Zombie", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_FIRE_ATRONACH, "Summon Fire Atronach", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_FROST_ATRONACH, "Summon Frost Atronach", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_STORM_ATRONACH, "Summon Storm Atronach", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_DAEDROTH, "Summon Daedroth", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_DREMORA, "Summon Dremora", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_DREMORA_LORD, "Summon Dremora Lord", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_SCAMP, "Summon Scamp", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_CLANNFEAR, "Summon Clannfear", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_SPIDER_DAEDRA, "Summon Spider Daedra", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_XIVILAI, "Summon Xivilai", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_01, "Extra Summon 01", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_02, "Extra Summon 02", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_03, "Extra Summon 03", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_04, "Extra Summon 04", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_05, "Extra Summon 05", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1 stop at Extra Summon 05
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_06, "Extra Summon 06", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_07, "Extra Summon 07", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_08, "Extra Summon 08", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_09, "Extra Summon 09", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_10, "Extra Summon 10", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_11, "Extra Summon 11", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_12, "Extra Summon 12", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_13, "Extra Summon 13", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_14, "Extra Summon 14", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_15, "Extra Summon 15", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_16, "Extra Summon 16", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_17, "Extra Summon 17", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_18, "Extra Summon 18", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_19, "Extra Summon 19", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::SUMMON_EXTRA_20, "Extra Summon 20", MagicSystem::CONJURATION, 0.0f, 0, 0x40112, ActorValue::RESIST_NONE, 0);
#endif
    EffectSettingCollection::RegisterEffect(MagicSystem::COMMAND_HUMANOID, "Command Humanoid", MagicSystem::ILLUSION, 0.0f, 0, 0x40000062, ActorValue::RESIST_NONE, 1, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::COMMAND_CREATURE, "Command Creature", MagicSystem::ILLUSION, 0.0f, 0, 0x40000062, ActorValue::RESIST_NONE, 1, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUND_AXE, "Bound Axe", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUND_BOW, "Bound Bow", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUND_DAGGER, "Bound Dagger", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUND_MACE, "Bound Mace", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUND_SWORD, "Bound Sword", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUND_BOOTS, "Bound Boots", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUND_CUIRASS, "Bound Cuirass", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUND_GAUNTLETS, "Bound Gauntlets", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUND_GREAVES, "Bound Greaves", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUND_HELMET, "Bound Helmet", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUND_SHIELD, "Bound Shield", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1 have no extra bound armor/weapon effects
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDA_EXTRA_01, "Bound Armor Extra 01", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDA_EXTRA_02, "Bound Armor Extra 02", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDA_EXTRA_03, "Bound Armor Extra 03", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDA_EXTRA_04, "Bound Armor Extra 04", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDA_EXTRA_05, "Bound Armor Extra 05", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDA_EXTRA_06, "Bound Armor Extra 06", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDA_EXTRA_07, "Bound Armor Extra 07", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDA_EXTRA_08, "Bound Armor Extra 08", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDA_EXTRA_09, "Bound Armor Extra 09", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDA_EXTRA_10, "Bound Armor Extra 10", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDW_EXTRA_01, "Bound Weapon Extra 01", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDW_EXTRA_02, "Bound Weapon Extra 02", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDW_EXTRA_03, "Bound Weapon Extra 03", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDW_EXTRA_04, "Bound Weapon Extra 04", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDW_EXTRA_05, "Bound Weapon Extra 05", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDW_EXTRA_06, "Bound Weapon Extra 06", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDW_EXTRA_07, "Bound Weapon Extra 07", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDW_EXTRA_08, "Bound Weapon Extra 08", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDW_EXTRA_09, "Bound Weapon Extra 09", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::BOUNDW_EXTRA_10, "Bound Weapon Extra 10", MagicSystem::CONJURATION, 0.0f, 0, 0x10112, ActorValue::RESIST_NONE, 0);
#endif
    EffectSettingCollection::RegisterEffect(MagicSystem::TURN_UNDEAD, "Turn Undead", MagicSystem::CONJURATION, 0.0f, 0, 0x40000063, ActorValue::RESIST_MAGIC, 2, MagicSystem::DISPEL, MagicSystem::RALLY);
    EffectSettingCollection::RegisterEffect(MagicSystem::SCRIPT_EFFECT, "Script Effect", MagicSystem::SCHOOL_COUNT, 0.0f, 0, 0x170, ActorValue::RESIST_NONE, 1, MagicSystem::DISPEL);
    EffectSettingCollection::RegisterEffect(MagicSystem::MYTHIC_DAWN_ARMOR, "Summon Mythic Dawn Armor", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
    EffectSettingCollection::RegisterEffect(MagicSystem::MYTHIC_DAWN_HELM, "Summon Mythic Dawn Helm", MagicSystem::CONJURATION, 0.0f, 0, 0x20112, ActorValue::RESIST_NONE, 0);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1 also set 0x20000
    EffectSettingCollection::RegisterEffect(MagicSystem::REANIMATE, "Reanimate", MagicSystem::CONJURATION, 0.0f, 0, 0x10000360, ActorValue::RESIST_NONE, 0);
#else
    EffectSettingCollection::RegisterEffect(MagicSystem::REANIMATE, "Reanimate", MagicSystem::CONJURATION, 0.0f, 0, 0x10020360, ActorValue::RESIST_NONE, 0);
#endif
}

// FUNCTION PC1.2.1 0x00416A20 XB1.2.1 ? PC1.2 0x00416930 PC1.1 0x004163D0 PC1.0 0x00416600 XB1.0 ?.
EffectSettingCollection::~EffectSettingCollection()
{
    ClearData();
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void EffectSetting::SetAssociatedItemID(UInt32 aiID)
{
    data.iAssociatedItem = aiID;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void EffectSetting::SetBaseCost(float afCost)
{
    data.fBaseCost = afCost;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void EffectSetting::SetResistanceVariable(ActorValue::Index aeValue)
{
    data.iResistVariable = aeValue;
}

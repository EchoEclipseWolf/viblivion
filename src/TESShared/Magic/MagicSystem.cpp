// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/MagicSystem.cpp).
#include <float.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SpeedTree/LibRandom_Source/RobertDavies_Random.h"
#include <stdarg.h>
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/TES.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTexture.h"
#include <time.h>
#include <windows.h>
#include "BSHavok/bhkRigidBody.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/phantom/hkPhantom.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "BSHavok/bhkRefObject.h"
#include "TESShared/ActorValue.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include <vector>
#include <xmmintrin.h>

extern SettingT<GameSettingCollection> fMagicBallMaximumDistance, fMagicBallOptimalDistance, fMagicBoltMaximumDistance, fMagicBoltOptimalDistance, fMagicFogMaximumDistance, fMagicFogOptimalDistance, fMagicSprayMaximumDistance, fMagicSprayOptimalDistance;
extern SettingT<GameSettingCollection> iWortcraftMaxEffectsApprentice, iWortcraftMaxEffectsExpert, iWortcraftMaxEffectsJourneyman, iWortcraftMaxEffectsMaster, iWortcraftMaxEffectsNovice;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 GetBoundItemID(EffectSetting* setting)
{
    return (setting->data.iFlags & (EffectSetting::USE_ASSOCIATED_WEAPON | EffectSetting::USE_ASSOCIATED_ARMOR | EffectSetting::USE_ASSOCIATED_CREATURE)) ? setting->data.iAssociatedItem : 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsBoundItem(EffectSetting* setting)
{
    return setting->IsFlagSet(EffectSetting::USE_ASSOCIATED_ARMOR);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsSummon(EffectSetting* setting)
{
    return setting->IsFlagSet(EffectSetting::USE_ASSOCIATED_WEAPON);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041CAC0 XB1.2.1 0x821313F8 PC1.2 0x0041C880 PC1.1 0x0041A610 PC1.0 0x0041A760 XB1.0 ?.
bool MagicSystem::CheckBoundItemEffects(EffectItem* apEffectToAdd, EffectItem* apEffectToCheck)
{
    if (!apEffectToAdd || !apEffectToCheck)
        return false;
    EffectSetting* settingA = apEffectToAdd->GetEffectSetting();
    if (settingA->IsFlagSet(EffectSetting::USE_ASSOCIATED_ARMOR) && IsBoundItem(apEffectToCheck->GetEffectSetting()))
    {
        TESForm* pitemToAdd = pDataHandler->LookupForm(settingA->IsAssociatedItemUsed() ? settingA->GetAssociatedItemID() : 0);
        TESForm* pitemToCheck = pDataHandler->LookupForm(GetBoundItemID(apEffectToCheck->GetEffectSetting()));
        TESBipedModelForm* pmodelToAdd = dynamic_cast<TESBipedModelForm*>(pitemToAdd);
        TESBipedModelForm* pmodelToCheck = dynamic_cast<TESBipedModelForm*>(pitemToCheck);
        if (pmodelToAdd && pmodelToCheck)
            return pmodelToAdd->FillsMatchingBipedSlots(pmodelToCheck);
    }
    if (IsSummon(apEffectToAdd->GetEffectSetting()) && IsSummon(apEffectToCheck->GetEffectSetting()))
        return true;
    return false;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DA180 XB1.2.1 0x829DC148 PC1.2 0x009D9EA0 PC1.1 0x0099C010 PC1.0 0x00999EF0 XB1.0 ?.
// DEST PC1.2.1 0x00A17660 XB1.2.1 0x82A17010 PC1.2 0x00A17380 PC1.1 0x009EF870 PC1.0 0x009DE220 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B335BC XB1.2.1 ? PC1.2 0x00B335BC PC1.1 0x00AEB6FC PC1.0 0x00AD5924 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicSchoolAlteration("sMagicSchoolAlteration", "Alteration");
// INIT PC1.2.1 0x009DA1A0 XB1.2.1 0x829DC188 PC1.2 0x009D9EC0 PC1.1 0x0099C030 PC1.0 0x00999F10 XB1.0 ?.
// DEST PC1.2.1 0x00A17670 XB1.2.1 0x82A17020 PC1.2 0x00A17390 PC1.1 0x009EF880 PC1.0 0x009DE230 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B335C4 XB1.2.1 ? PC1.2 0x00B335C4 PC1.1 0x00AEB744 PC1.0 0x00AD596C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicSchoolConjuration("sMagicSchoolConjuration", "Conjuration");
// INIT PC1.2.1 0x009DA1C0 XB1.2.1 0x829DC1C8 PC1.2 0x009D9EE0 PC1.1 0x0099C050 PC1.0 0x00999F30 XB1.0 ?.
// DEST PC1.2.1 0x00A17680 XB1.2.1 0x82A17030 PC1.2 0x00A173A0 PC1.1 0x009EF890 PC1.0 0x009DE240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B335CC XB1.2.1 ? PC1.2 0x00B335CC PC1.1 0x00AEB6B4 PC1.0 0x00AD58DC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicSchoolDestruction("sMagicSchoolDestruction", "Destruction");
// INIT PC1.2.1 0x009DA1E0 XB1.2.1 0x829DC208 PC1.2 0x009D9F00 PC1.1 0x0099C070 PC1.0 0x00999F50 XB1.0 ?.
// DEST PC1.2.1 0x00A17690 XB1.2.1 0x82A17040 PC1.2 0x00A173B0 PC1.1 0x009EF8A0 PC1.0 0x009DE250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B335D4 XB1.2.1 ? PC1.2 0x00B335D4 PC1.1 0x00AEB634 PC1.0 0x00AD585C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicSchoolIllusion("sMagicSchoolIllusion", "Illusion");
// INIT PC1.2.1 0x009DA200 XB1.2.1 0x829DC248 PC1.2 0x009D9F20 PC1.1 0x0099C090 PC1.0 0x00999F70 XB1.0 ?.
// DEST PC1.2.1 0x00A176A0 XB1.2.1 0x82A17050 PC1.2 0x00A173C0 PC1.1 0x009EF8B0 PC1.0 0x009DE260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B335DC XB1.2.1 ? PC1.2 0x00B335DC PC1.1 0x00AEB60C PC1.0 0x00AD5834 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicSchoolMysticism("sMagicSchoolMysticism", "Mysticism");
// INIT PC1.2.1 0x009DA220 XB1.2.1 0x829DC288 PC1.2 0x009D9F40 PC1.1 0x0099C0B0 PC1.0 0x00999F90 XB1.0 ?.
// DEST PC1.2.1 0x00A176B0 XB1.2.1 0x82A17060 PC1.2 0x00A173D0 PC1.1 0x009EF8C0 PC1.0 0x009DE270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B335E4 XB1.2.1 ? PC1.2 0x00B335E4 PC1.1 0x00AEB6AC PC1.0 0x00AD58D4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicSchoolRestoration("sMagicSchoolRestoration", "Restoration");
// INIT PC1.2.1 0x009DA240 XB1.2.1 0x829DC2C8 PC1.2 0x009D9F60 PC1.1 0x0099C0D0 PC1.0 0x00999FB0 XB1.0 ?.
// DEST PC1.2.1 0x00A176C0 XB1.2.1 0x82A17070 PC1.2 0x00A173E0 PC1.1 0x009EF8D0 PC1.0 0x009DE280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B335EC XB1.2.1 ? PC1.2 0x00B335EC PC1.1 0x00AEB648 PC1.0 0x00AD5870 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicTypeSpell("sMagicTypeSpell", "Spell");
// INIT PC1.2.1 0x009DA260 XB1.2.1 0x829DC308 PC1.2 0x009D9F80 PC1.1 0x0099C0F0 PC1.0 0x00999FD0 XB1.0 ?.
// DEST PC1.2.1 0x00A176D0 XB1.2.1 0x82A17080 PC1.2 0x00A173F0 PC1.1 0x009EF8E0 PC1.0 0x009DE290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B335F4 XB1.2.1 ? PC1.2 0x00B335F4 PC1.1 0x00AEB6E4 PC1.0 0x00AD590C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicTypeAbility("sMagicTypeAbility", "Ability");
// INIT PC1.2.1 0x009DA280 XB1.2.1 0x829DC348 PC1.2 0x009D9FA0 PC1.1 0x0099C110 PC1.0 0x00999FF0 XB1.0 ?.
// DEST PC1.2.1 0x00A176E0 XB1.2.1 0x82A17090 PC1.2 0x00A17400 PC1.1 0x009EF8F0 PC1.0 0x009DE2A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B335FC XB1.2.1 ? PC1.2 0x00B335FC PC1.1 0x00AEB62C PC1.0 0x00AD5854 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicTypeDisease("sMagicTypeDisease", "Disease");
// INIT PC1.2.1 0x009DA2A0 XB1.2.1 0x829DC388 PC1.2 0x009D9FC0 PC1.1 0x0099C130 PC1.0 0x0099A010 XB1.0 ?.
// DEST PC1.2.1 0x00A176F0 XB1.2.1 0x82A170A0 PC1.2 0x00A17410 PC1.1 0x009EF900 PC1.0 0x009DE2B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33604 XB1.2.1 ? PC1.2 0x00B33604 PC1.1 0x00AEB798 PC1.0 0x00AD59C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicTypeLesserPower("sMagicTypeLesserPower", "Lesser Power");
// INIT PC1.2.1 0x009DA2C0 XB1.2.1 0x829DC3C8 PC1.2 0x009D9FE0 PC1.1 0x0099C150 PC1.0 0x0099A030 XB1.0 ?.
// DEST PC1.2.1 0x00A17700 XB1.2.1 0x82A170B0 PC1.2 0x00A17420 PC1.1 0x009EF910 PC1.0 0x009DE2C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3360C XB1.2.1 ? PC1.2 0x00B3360C PC1.1 0x00AEB614 PC1.0 0x00AD583C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicTypePower("sMagicTypePower", "Power");
// INIT PC1.2.1 0x009DA2E0 XB1.2.1 0x829DC408 PC1.2 0x009DA000 PC1.1 0x0099C170 PC1.0 0x0099A050 XB1.0 ?.
// DEST PC1.2.1 0x00A17710 XB1.2.1 0x82A170C0 PC1.2 0x00A17430 PC1.1 0x009EF920 PC1.0 0x009DE2D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33614 XB1.2.1 ? PC1.2 0x00B33614 PC1.1 0x00AEB72C PC1.0 0x00AD5954 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicTypePoison("sMagicTypePoison", "Poison");
// INIT PC1.2.1 0x009DA300 XB1.2.1 0x829DC448 PC1.2 0x009DA020 PC1.1 0x0099C190 PC1.0 0x0099A070 XB1.0 ?.
// DEST PC1.2.1 0x00A17720 XB1.2.1 0x82A170D0 PC1.2 0x00A17440 PC1.1 0x009EF930 PC1.0 0x009DE2E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3361C XB1.2.1 ? PC1.2 0x00B3361C PC1.1 0x00AEB660 PC1.0 0x00AD5888 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicTypeEnchantment("sMagicTypeEnchantment", "Enchantment");
// INIT PC1.2.1 0x009DA320 XB1.2.1 0x829DC488 PC1.2 0x009DA040 PC1.1 0x0099C1B0 PC1.0 0x0099A090 XB1.0 ?.
// DEST PC1.2.1 0x00A17730 XB1.2.1 0x82A170E0 PC1.2 0x00A17450 PC1.1 0x009EF940 PC1.0 0x009DE2F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33624 XB1.2.1 ? PC1.2 0x00B33624 PC1.1 0x00AEB71C PC1.0 0x00AD5944 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicTypePotion("sMagicTypePotion", "Potion");
// INIT PC1.2.1 0x009DA340 XB1.2.1 0x829DC4C8 PC1.2 0x009DA060 PC1.1 0x0099C1D0 PC1.0 0x0099A0B0 XB1.0 ?.
// DEST PC1.2.1 0x00A17740 XB1.2.1 0x82A170F0 PC1.2 0x00A17460 PC1.1 0x009EF950 PC1.0 0x009DE300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3362C XB1.2.1 ? PC1.2 0x00B3362C PC1.1 0x00AEB678 PC1.0 0x00AD58A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicTypeWortcraft("sMagicTypeWortcraft", "Wortcraft");
// INIT PC1.2.1 0x009DA360 XB1.2.1 0x829DC508 PC1.2 0x009DA080 PC1.1 0x0099C1F0 PC1.0 0x0099A0D0 XB1.0 ?.
// DEST PC1.2.1 0x00A17750 XB1.2.1 0x82A17100 PC1.2 0x00A17470 PC1.1 0x009EF960 PC1.0 0x009DE310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33634 XB1.2.1 ? PC1.2 0x00B33634 PC1.1 0x00AEB754 PC1.0 0x00AD597C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCastOnce("sMagicCastOnce", "Scroll");
// INIT PC1.2.1 0x009DA380 XB1.2.1 0x829DC548 PC1.2 0x009DA0A0 PC1.1 0x0099C210 PC1.0 0x0099A0F0 XB1.0 ?.
// DEST PC1.2.1 0x00A17760 XB1.2.1 0x82A17110 PC1.2 0x00A17480 PC1.1 0x009EF970 PC1.0 0x009DE320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3363C XB1.2.1 ? PC1.2 0x00B3363C PC1.1 0x00AEB724 PC1.0 0x00AD594C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCastWhenStrikes("sMagicCastWhenStrikes", "Weapon");
// INIT PC1.2.1 0x009DA3A0 XB1.2.1 0x829DC588 PC1.2 0x009DA0C0 PC1.1 0x0099C230 PC1.0 0x0099A110 XB1.0 ?.
// DEST PC1.2.1 0x00A17770 XB1.2.1 0x82A17120 PC1.2 0x00A17490 PC1.1 0x009EF980 PC1.0 0x009DE330 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33644 XB1.2.1 ? PC1.2 0x00B33644 PC1.1 0x00AEB6D0 PC1.0 0x00AD58F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCastWhenUsed("sMagicCastWhenUsed", "Staff");
// INIT PC1.2.1 0x009DA3C0 XB1.2.1 0x829DC5C8 PC1.2 0x009DA0E0 PC1.1 0x0099C250 PC1.0 0x0099A130 XB1.0 ?.
// DEST PC1.2.1 0x00A17780 XB1.2.1 0x82A17130 PC1.2 0x00A174A0 PC1.1 0x009EF990 PC1.0 0x009DE340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3364C XB1.2.1 ? PC1.2 0x00B3364C PC1.1 0x00AEB774 PC1.0 0x00AD599C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicCastConstant("sMagicCastConstant", "Apparel");
// INIT PC1.2.1 0x009DA3E0 XB1.2.1 0x829DC608 PC1.2 0x009DA100 PC1.1 0x0099C270 PC1.0 0x0099A150 XB1.0 ?.
// DEST PC1.2.1 0x00A17790 XB1.2.1 0x82A17140 PC1.2 0x00A174B0 PC1.1 0x009EF9A0 PC1.0 0x009DE350 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33654 XB1.2.1 ? PC1.2 0x00B33654 PC1.1 0x00AEB6BC PC1.0 0x00AD58E4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicRangeSelf("sMagicRangeSelf", "Self");
// INIT PC1.2.1 0x009DA400 XB1.2.1 0x829DC648 PC1.2 0x009DA120 PC1.1 0x0099C290 PC1.0 0x0099A170 XB1.0 ?.
// DEST PC1.2.1 0x00A177A0 XB1.2.1 0x82A17150 PC1.2 0x00A174C0 PC1.1 0x009EF9B0 PC1.0 0x009DE360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3365C XB1.2.1 ? PC1.2 0x00B3365C PC1.1 0x00AEB61C PC1.0 0x00AD5844 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicRangeTouch("sMagicRangeTouch", "Touch");
// INIT PC1.2.1 0x009DA420 XB1.2.1 0x829DC688 PC1.2 0x009DA140 PC1.1 0x0099C2B0 PC1.0 0x0099A190 XB1.0 ?.
// DEST PC1.2.1 0x00A177B0 XB1.2.1 0x82A17160 PC1.2 0x00A174D0 PC1.1 0x009EF9C0 PC1.0 0x009DE370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33664 XB1.2.1 ? PC1.2 0x00B33664 PC1.1 0x00AEB6C4 PC1.0 0x00AD58EC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicRangeTarget("sMagicRangeTarget", "Target");
// INIT PC1.2.1 0x009DA440 XB1.2.1 0x829DC6C8 PC1.2 0x009DA160 PC1.1 0x0099C2D0 PC1.0 0x0099A1B0 XB1.0 ?.
// DEST PC1.2.1 0x00A177C0 XB1.2.1 0x82A17170 PC1.2 0x00A174E0 PC1.1 0x009EF9D0 PC1.0 0x009DE380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3366C XB1.2.1 ? PC1.2 0x00B3366C PC1.1 0x00AEB680 PC1.0 0x00AD58A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicProjectileTypeBall("sMagicProjectileTypeBall", "Ball");
// INIT PC1.2.1 0x009DA460 XB1.2.1 0x829DC708 PC1.2 0x009DA180 PC1.1 0x0099C2F0 PC1.0 0x0099A1D0 XB1.0 ?.
// DEST PC1.2.1 0x00A177D0 XB1.2.1 0x82A17180 PC1.2 0x00A174F0 PC1.1 0x009EF9E0 PC1.0 0x009DE390 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33674 XB1.2.1 ? PC1.2 0x00B33674 PC1.1 0x00AEB658 PC1.0 0x00AD5880 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicProjectileTypeBolt("sMagicProjectileTypeBolt", "Bolt");
// INIT PC1.2.1 0x009DA480 XB1.2.1 0x829DC748 PC1.2 0x009DA1A0 PC1.1 0x0099C310 PC1.0 0x0099A1F0 XB1.0 ?.
// DEST PC1.2.1 0x00A177E0 XB1.2.1 0x82A17190 PC1.2 0x00A17500 PC1.1 0x009EF9F0 PC1.0 0x009DE3A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3367C XB1.2.1 ? PC1.2 0x00B3367C PC1.1 0x00AEB698 PC1.0 0x00AD58C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicProjectileTypeSpray("sMagicProjectileTypeSpray", "Spray");
// INIT PC1.2.1 0x009DA4A0 XB1.2.1 0x829DC788 PC1.2 0x009DA1C0 PC1.1 0x0099C330 PC1.0 0x0099A210 XB1.0 ?.
// DEST PC1.2.1 0x00A177F0 XB1.2.1 0x82A171A0 PC1.2 0x00A17510 PC1.1 0x009EFA00 PC1.0 0x009DE3B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33684 XB1.2.1 ? PC1.2 0x00B33684 PC1.1 0x00AEB77C PC1.0 0x00AD59A4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicProjectileTypeFog("sMagicProjectileTypeFog", "Fog");
// INIT PC1.2.1 0x009DA6E0 XB1.2.1 0x829DCB08 PC1.2 0x009DA400 PC1.1 0x0099C4F0 PC1.0 0x0099A3D0 XB1.0 ?.
// DEST PC1.2.1 0x00A178D0 XB1.2.1 0x82A17280 PC1.2 0x00A175F0 PC1.1 0x009EFAE0 PC1.0 0x009DE490 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336F4 XB1.2.1 ? PC1.2 0x00B336F4 PC1.1 0x00AEB768 PC1.0 0x00AD5990 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fChameleonMaxRefraction("fChameleonMaxRefraction", 1.0f);
// INIT PC1.2.1 0x009DA710 XB1.2.1 0x829DCB48 PC1.2 0x009DA430 PC1.1 0x0099C510 PC1.0 0x0099A3F0 XB1.0 ?.
// DEST PC1.2.1 0x00A178E0 XB1.2.1 0x82A17290 PC1.2 0x00A17600 PC1.1 0x009EFAF0 PC1.0 0x009DE4A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336FC XB1.2.1 ? PC1.2 0x00B336FC PC1.1 0x00AEB6A0 PC1.0 0x00AD58C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fChameleonMinRefraction("fChameleonMinRefraction", 0.01f);


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041B880 XB1.2.1 ? PC1.2 0x0041B640 PC1.1 0x0041A430 PC1.0 0x0041A580 XB1.0 ?.
SpellItem* MagicSystem::GetDefaultMarksmanParalyzeSpell()
{
    return MagicSystem::pDefaultMarksmanParalyzeSpell;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041B770 XB1.2.1 0x8212FDC8 PC1.2 0x0041B530 PC1.1 0x0041A2D0 PC1.0 0x0041A420 XB1.0 ?.
ActorValue::Index MagicSystem::MagicSchoolToSkill(MagicSystem::School aeSchool)
{
    UInt32 eresult = 0xFFFFFFFF;
    switch (aeSchool)
    {
    case MagicSystem::ALTERATION:
        eresult = 0x14;
        break;
    case MagicSystem::CONJURATION:
        eresult = 0x15;
        break;
    case MagicSystem::DESTRUCTION:
        eresult = 0x16;
        break;
    case MagicSystem::ILLUSION:
        eresult = 0x17;
        break;
    case MagicSystem::MYSTICISM:
        eresult = 0x18;
        break;
    case MagicSystem::RESTORATION:
        eresult = 0x19;
        break;
    }
    return (ActorValue::Index)eresult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041B7C0 XB1.2.1 0x8212FE50 PC1.2 0x0041B580 PC1.1 0x0041A320 PC1.0 0x0041A470 XB1.0 ?.
MagicSystem::School MagicSystem::MagicSkillToSchool(ActorValue::Index aeSkill)
{
    UInt32 eresult = 6;
    switch (aeSkill)
    {
    case ActorValue::ALTERATION:
        eresult = 0;
        break;
    case ActorValue::CONJURATION:
        eresult = 1;
        break;
    case ActorValue::DESTRUCTION:
        eresult = 2;
        break;
    case ActorValue::ILLUSION:
        eresult = 3;
        break;
    case ActorValue::MYSTICISM:
        eresult = 4;
        break;
    case ActorValue::RESTORATION:
        eresult = 5;
        break;
    }
    return (MagicSystem::School)eresult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041B820 XB1.2.1 0x82131160 PC1.2 0x0041B5E0 PC1.1 0x0041A3D0 PC1.0 0x0041A520 XB1.0 ?.
TESSound* MagicSystem::GetMagicFailureSound(MagicSystem::School aeSchool)
{
    switch (aeSchool)
    {
    case MagicSystem::ALTERATION:
        return pAlterationFailureSound;
    case MagicSystem::CONJURATION:
        return pConjurationFailureSound;
    case MagicSystem::DESTRUCTION:
        return pDestructionFailureSound;
    case MagicSystem::ILLUSION:
        return pIllusionFailureSound;
    case MagicSystem::MYSTICISM:
        return pMysticismFailureSound;
    case MagicSystem::RESTORATION:
        return pRestorationFailureSound;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041B870 XB1.2.1 ? PC1.2 0x0041B630 PC1.1 0x0041A420 PC1.0 0x0041A570 XB1.0 ?.
SpellItem* MagicSystem::GetDefaultPlayerSpell()
{
    return MagicSystem::pDefaultPlayerSpell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041B890 XB1.2.1 ? PC1.2 0x0041B650 PC1.1 0x0041A460 PC1.0 0x0041A5B0 XB1.0 ?.
TESEffectShader* MagicSystem::GetAbsorbShaderEffect()
{
    return MagicSystem::pAbsorbShaderEffect;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041B8A0 XB1.2.1 ? PC1.2 0x0041B660 PC1.1 0x0041A470 PC1.0 0x0041A5C0 XB1.0 ?.
TESEffectShader* MagicSystem::GetReflectShaderEffect()
{
    return MagicSystem::pReflectShaderEffect;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041B8B0 XB1.2.1 ? PC1.2 0x0041B670 PC1.1 0x0041A480 PC1.0 0x0041A5D0 XB1.0 ?.
TESEffectShader* MagicSystem::GetDetectLifeShaderEffect()
{
    return MagicSystem::pDetectLifeShaderEffect;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041B8C0 XB1.2.1 ? PC1.2 0x0041B680 PC1.1 0x0041A500 PC1.0 0x0041A650 XB1.0 ?.
bool MagicSystem::ShouldEffectFlare(MagicSystem::FlareType aeFlareType, MagicSystem::EffectID aeID)
{
    switch (aeFlareType)
    {
    case MagicSystem::FLARE_FIRE:
        return aeID == 'HSIF';
    case MagicSystem::FLARE_FROST:
        return aeID == 'HSRF';
    case MagicSystem::FLARE_SHOCK:
        return aeID == 'HSIL';
    case MagicSystem::FLARE_WEAPON:
        return aeID == 'DLHS' || aeID == 'WNSR' || aeID == 'GDER';
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041B950 XB1.2.1 0x82131368 PC1.2 0x0041B710 PC1.1 0x0041A590 PC1.0 0x0041A6E0 XB1.0 ?.
MagicSystem::FlareType MagicSystem::CheckEffectFlares(MagicSystem::EffectID aeID)
{
    switch ((SInt32)aeID)
    {
    case 'HSIF':
        return MagicSystem::FLARE_FIRE;
    case 'HSRF':
        return MagicSystem::FLARE_FROST;
    case 'HSIL':
        return MagicSystem::FLARE_SHOCK;
    case 'DLHS':
    case 'GDER':
    case 'WNSR':
        return MagicSystem::FLARE_WEAPON;
    }
    return MagicSystem::FLARE_NONE;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041B9A0 XB1.2.1 ? PC1.2 0x0041B760 PC1.1 0x0041A5E0 PC1.0 0x0041A730 XB1.0 ?.
MagicSystem::FlareType MagicSystem::CheckEffectTriggersFlare(MagicSystem::EffectID aeID)
{
    switch (aeID)
    {
    case 'GDHS':
        return MagicSystem::FLARE_SHOCK;
    case 'GDIF':
        return MagicSystem::FLARE_FIRE;
    }
    return (MagicSystem::FlareType)(aeID == 'GDRF' ? 2 : 0);
}


// Looks up the default magic sounds, spells and effect shaders, creating any the masters lack.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041BB80 XB1.2.1 0x8212FF80 PC1.2 0x0041B940 PC1.1 0x0041AD00 PC1.0 0x0041AE50 XB1.0 ?.
void MagicSystem::GenerateDefaultObjects()
{
    pAlterationFailureSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x12C));
    if (!pAlterationFailureSound)
    {
        pAlterationFailureSound = new TESSound();
        pAlterationFailureSound->SetFormID(0x12C, true);
        pAlterationFailureSound->SetFormEditorID("MagicFailureSoundAlteration");
        pAlterationFailureSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(pAlterationFailureSound);
    }
    pConjurationFailureSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x12D));
    if (!pConjurationFailureSound)
    {
        pConjurationFailureSound = new TESSound();
        pConjurationFailureSound->SetFormID(0x12D, true);
        pConjurationFailureSound->SetFormEditorID("MagicFailureSoundConjuration");
        pConjurationFailureSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(pConjurationFailureSound);
    }
    pDestructionFailureSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x12E));
    if (!pDestructionFailureSound)
    {
        pDestructionFailureSound = new TESSound();
        pDestructionFailureSound->SetFormID(0x12E, true);
        pDestructionFailureSound->SetFormEditorID("MagicFailureSoundDestruction");
        pDestructionFailureSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(pDestructionFailureSound);
    }
    pIllusionFailureSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x12F));
    if (!pIllusionFailureSound)
    {
        pIllusionFailureSound = new TESSound();
        pIllusionFailureSound->SetFormID(0x12F, true);
        pIllusionFailureSound->SetFormEditorID("MagicFailureSoundIllusion");
        pIllusionFailureSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(pIllusionFailureSound);
    }
    pMysticismFailureSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x130));
    if (!pMysticismFailureSound)
    {
        pMysticismFailureSound = new TESSound();
        pMysticismFailureSound->SetFormID(0x130, true);
        pMysticismFailureSound->SetFormEditorID("MagicFailureSoundMysticism");
        pMysticismFailureSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(pMysticismFailureSound);
    }
    pRestorationFailureSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x131));
    if (!pRestorationFailureSound)
    {
        pRestorationFailureSound = new TESSound();
        pRestorationFailureSound->SetFormID(0x131, true);
        pRestorationFailureSound->SetFormEditorID("MagicFailureSoundRestoration");
        pRestorationFailureSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(pRestorationFailureSound);
    }
    MagicSystem::pAlterationEnchantDrawSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x138));
    if (!MagicSystem::pAlterationEnchantDrawSound)
    {
        MagicSystem::pAlterationEnchantDrawSound = new TESSound();
        MagicSystem::pAlterationEnchantDrawSound->SetFormID(0x138, true);
        MagicSystem::pAlterationEnchantDrawSound->SetFormEditorID("MagicEnchantDrawSoundAlteration");
        MagicSystem::pAlterationEnchantDrawSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pAlterationEnchantDrawSound);
    }
    MagicSystem::pConjurationEnchantDrawSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x139));
    if (!MagicSystem::pConjurationEnchantDrawSound)
    {
        MagicSystem::pConjurationEnchantDrawSound = new TESSound();
        MagicSystem::pConjurationEnchantDrawSound->SetFormID(0x139, true);
        MagicSystem::pConjurationEnchantDrawSound->SetFormEditorID("MagicEnchantDrawSoundConjuration");
        MagicSystem::pConjurationEnchantDrawSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pConjurationEnchantDrawSound);
    }
    MagicSystem::pDestructionEnchantDrawSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x13A));
    if (!MagicSystem::pDestructionEnchantDrawSound)
    {
        MagicSystem::pDestructionEnchantDrawSound = new TESSound();
        MagicSystem::pDestructionEnchantDrawSound->SetFormID(0x13A, true);
        MagicSystem::pDestructionEnchantDrawSound->SetFormEditorID("MagicEnchantDrawSoundDestruction");
        MagicSystem::pDestructionEnchantDrawSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pDestructionEnchantDrawSound);
    }
    MagicSystem::pIllusionEnchantDrawSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x13B));
    if (!MagicSystem::pIllusionEnchantDrawSound)
    {
        MagicSystem::pIllusionEnchantDrawSound = new TESSound();
        MagicSystem::pIllusionEnchantDrawSound->SetFormID(0x13B, true);
        MagicSystem::pIllusionEnchantDrawSound->SetFormEditorID("MagicEnchantDrawSoundIllusion");
        MagicSystem::pIllusionEnchantDrawSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pIllusionEnchantDrawSound);
    }
    MagicSystem::pMysticismEnchantDrawSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x13C));
    if (!MagicSystem::pMysticismEnchantDrawSound)
    {
        MagicSystem::pMysticismEnchantDrawSound = new TESSound();
        MagicSystem::pMysticismEnchantDrawSound->SetFormID(0x13C, true);
        MagicSystem::pMysticismEnchantDrawSound->SetFormEditorID("MagicEnchantDrawSoundMysticism");
        MagicSystem::pMysticismEnchantDrawSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pMysticismEnchantDrawSound);
    }
    MagicSystem::pRestorationEnchantDrawSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x13D));
    if (!MagicSystem::pRestorationEnchantDrawSound)
    {
        MagicSystem::pRestorationEnchantDrawSound = new TESSound();
        MagicSystem::pRestorationEnchantDrawSound->SetFormID(0x13D, true);
        MagicSystem::pRestorationEnchantDrawSound->SetFormEditorID("MagicEnchantDrawSoundRestoration");
        MagicSystem::pRestorationEnchantDrawSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pRestorationEnchantDrawSound);
    }
    MagicSystem::pAlterationEnchantHitSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x13E));
    if (!MagicSystem::pAlterationEnchantHitSound)
    {
        MagicSystem::pAlterationEnchantHitSound = new TESSound();
        MagicSystem::pAlterationEnchantHitSound->SetFormID(0x13E, true);
        MagicSystem::pAlterationEnchantHitSound->SetFormEditorID("MagicEnchantHitSoundAlteration");
        MagicSystem::pAlterationEnchantHitSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pAlterationEnchantHitSound);
    }
    MagicSystem::pConjurationEnchantHitSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x13F));
    if (!MagicSystem::pConjurationEnchantHitSound)
    {
        MagicSystem::pConjurationEnchantHitSound = new TESSound();
        MagicSystem::pConjurationEnchantHitSound->SetFormID(0x13F, true);
        MagicSystem::pConjurationEnchantHitSound->SetFormEditorID("MagicEnchantHitSoundConjuration");
        MagicSystem::pConjurationEnchantHitSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pConjurationEnchantHitSound);
    }
    MagicSystem::pDestructionEnchantHitSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x140));
    if (!MagicSystem::pDestructionEnchantHitSound)
    {
        MagicSystem::pDestructionEnchantHitSound = new TESSound();
        MagicSystem::pDestructionEnchantHitSound->SetFormID(0x140, true);
        MagicSystem::pDestructionEnchantHitSound->SetFormEditorID("MagicEnchantHitSoundDestruction");
        MagicSystem::pDestructionEnchantHitSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pDestructionEnchantHitSound);
    }
    MagicSystem::pIllusionEnchantHitSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x141));
    if (!MagicSystem::pIllusionEnchantHitSound)
    {
        MagicSystem::pIllusionEnchantHitSound = new TESSound();
        MagicSystem::pIllusionEnchantHitSound->SetFormID(0x141, true);
        MagicSystem::pIllusionEnchantHitSound->SetFormEditorID("MagicEnchantHitSoundIllusion");
        MagicSystem::pIllusionEnchantHitSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pIllusionEnchantHitSound);
    }
    MagicSystem::pMysticismEnchantHitSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x142));
    if (!MagicSystem::pMysticismEnchantHitSound)
    {
        MagicSystem::pMysticismEnchantHitSound = new TESSound();
        MagicSystem::pMysticismEnchantHitSound->SetFormID(0x142, true);
        MagicSystem::pMysticismEnchantHitSound->SetFormEditorID("MagicEnchantHitSoundMysticism");
        MagicSystem::pMysticismEnchantHitSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pMysticismEnchantHitSound);
    }
    MagicSystem::pRestorationEnchantHitSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(0x143));
    if (!MagicSystem::pRestorationEnchantHitSound)
    {
        MagicSystem::pRestorationEnchantHitSound = new TESSound();
        MagicSystem::pRestorationEnchantHitSound->SetFormID(0x143, true);
        MagicSystem::pRestorationEnchantHitSound->SetFormEditorID("MagicEnchantHitSoundRestoration");
        MagicSystem::pRestorationEnchantHitSound->SetAltered(false);
        pDataHandler->GetSoundList()->AddHead(MagicSystem::pRestorationEnchantHitSound);
    }
    MagicSystem::pDefaultPlayerSpell = dynamic_cast<SpellItem*>(pDataHandler->LookupForm(0x136));
    if (!MagicSystem::pDefaultPlayerSpell)
    {
        MagicSystem::pDefaultPlayerSpell = SpellItem::CreateDefaultPlayerSpell();
        if (MagicSystem::pDefaultPlayerSpell)
        {
            MagicSystem::pDefaultPlayerSpell->SetFormID(0x136, true);
            MagicSystem::pDefaultPlayerSpell->SetFormEditorID("DefaultPlayerSpell");
            MagicSystem::pDefaultPlayerSpell->SetAltered(false);
            pDataHandler->GetSpellItemList()->AddHead(MagicSystem::pDefaultPlayerSpell);
        }
    }
    MagicSystem::pDefaultMarksmanParalyzeSpell = dynamic_cast<SpellItem*>(pDataHandler->LookupForm(0x137));
    if (!MagicSystem::pDefaultMarksmanParalyzeSpell)
    {
        MagicSystem::pDefaultMarksmanParalyzeSpell = SpellItem::CreateDefaultMarksmanParalyzeSpell();
        if (MagicSystem::pDefaultMarksmanParalyzeSpell)
        {
            MagicSystem::pDefaultMarksmanParalyzeSpell->SetFormID(0x137, true);
            MagicSystem::pDefaultMarksmanParalyzeSpell->SetFormEditorID("DefaultMarksmanParalyzeSpell");
            MagicSystem::pDefaultMarksmanParalyzeSpell->SetAltered(false);
            pDataHandler->GetSpellItemList()->AddHead(MagicSystem::pDefaultMarksmanParalyzeSpell);
        }
    }
    MagicSystem::pAbsorbShaderEffect = dynamic_cast<TESEffectShader*>(pDataHandler->LookupForm(0x144));
    if (!MagicSystem::pAbsorbShaderEffect)
    {
        MagicSystem::pAbsorbShaderEffect = new TESEffectShader();
        if (MagicSystem::pAbsorbShaderEffect)
        {
            MagicSystem::pAbsorbShaderEffect->SetFormID(0x144, true);
            MagicSystem::pAbsorbShaderEffect->SetFormEditorID("effectAbsorb");
            MagicSystem::pAbsorbShaderEffect->SetAltered(false);
            pDataHandler->GetEffectShaderList()->AddHead(MagicSystem::pAbsorbShaderEffect);
        }
    }
    MagicSystem::pReflectShaderEffect = dynamic_cast<TESEffectShader*>(pDataHandler->LookupForm(0x145));
    if (!MagicSystem::pReflectShaderEffect)
    {
        MagicSystem::pReflectShaderEffect = new TESEffectShader();
        if (MagicSystem::pReflectShaderEffect)
        {
            MagicSystem::pReflectShaderEffect->SetFormID(0x145, true);
            MagicSystem::pReflectShaderEffect->SetFormEditorID("effectReflect");
            MagicSystem::pReflectShaderEffect->SetAltered(false);
            pDataHandler->GetEffectShaderList()->AddHead(MagicSystem::pReflectShaderEffect);
        }
    }
    MagicSystem::pDetectLifeShaderEffect = dynamic_cast<TESEffectShader*>(pDataHandler->LookupForm(0x146));
    if (!MagicSystem::pDetectLifeShaderEffect)
    {
        MagicSystem::pDetectLifeShaderEffect = new TESEffectShader();
        if (MagicSystem::pDetectLifeShaderEffect)
        {
            MagicSystem::pDetectLifeShaderEffect->SetFormID(0x146, true);
            MagicSystem::pDetectLifeShaderEffect->SetFormEditorID("LifeDetected");
            MagicSystem::pDetectLifeShaderEffect->SetAltered(false);
            pDataHandler->GetEffectShaderList()->AddHead(MagicSystem::pDetectLifeShaderEffect);
        }
    }
}

// Draw sound of Alteration enchantments.
// GLOBAL PC1.2.1 0x00B33578 XB1.2.1 ? PC1.2 0x00B33578 PC1.1 0x00AEB5C8 PC1.0 0x00AD57F0 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pAlterationEnchantDrawSound;

// Draw sound of Conjuration enchantments.
// GLOBAL PC1.2.1 0x00B3357C XB1.2.1 ? PC1.2 0x00B3357C PC1.1 0x00AEB5CC PC1.0 0x00AD57F4 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pConjurationEnchantDrawSound;

// Draw sound of Destruction enchantments.
// GLOBAL PC1.2.1 0x00B33580 XB1.2.1 ? PC1.2 0x00B33580 PC1.1 0x00AEB5D0 PC1.0 0x00AD57F8 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pDestructionEnchantDrawSound;

// Draw sound of Illusion enchantments.
// GLOBAL PC1.2.1 0x00B33584 XB1.2.1 ? PC1.2 0x00B33584 PC1.1 0x00AEB5D4 PC1.0 0x00AD57FC XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pIllusionEnchantDrawSound;

// Draw sound of Mysticism enchantments.
// GLOBAL PC1.2.1 0x00B33588 XB1.2.1 ? PC1.2 0x00B33588 PC1.1 0x00AEB5D8 PC1.0 0x00AD5800 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pMysticismEnchantDrawSound;

// Draw sound of Restoration enchantments.
// GLOBAL PC1.2.1 0x00B3358C XB1.2.1 ? PC1.2 0x00B3358C PC1.1 0x00AEB5DC PC1.0 0x00AD5804 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pRestorationEnchantDrawSound;

// Hit sound of Alteration enchantments.
// GLOBAL PC1.2.1 0x00B33590 XB1.2.1 ? PC1.2 0x00B33590 PC1.1 0x00AEB5E0 PC1.0 0x00AD5808 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pAlterationEnchantHitSound;

// Hit sound of Conjuration enchantments.
// GLOBAL PC1.2.1 0x00B33594 XB1.2.1 ? PC1.2 0x00B33594 PC1.1 0x00AEB5E4 PC1.0 0x00AD580C XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pConjurationEnchantHitSound;

// Hit sound of Destruction enchantments.
// GLOBAL PC1.2.1 0x00B33598 XB1.2.1 ? PC1.2 0x00B33598 PC1.1 0x00AEB5E8 PC1.0 0x00AD5810 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pDestructionEnchantHitSound;

// Hit sound of Illusion enchantments.
// GLOBAL PC1.2.1 0x00B3359C XB1.2.1 ? PC1.2 0x00B3359C PC1.1 0x00AEB5EC PC1.0 0x00AD5814 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pIllusionEnchantHitSound;

// Hit sound of Mysticism enchantments.
// GLOBAL PC1.2.1 0x00B335A0 XB1.2.1 ? PC1.2 0x00B335A0 PC1.1 0x00AEB5F0 PC1.0 0x00AD5818 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pMysticismEnchantHitSound;

// Hit sound of Restoration enchantments.
// GLOBAL PC1.2.1 0x00B335A4 XB1.2.1 ? PC1.2 0x00B335A4 PC1.1 0x00AEB5F4 PC1.0 0x00AD581C XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pRestorationEnchantHitSound;

// GLOBAL PC1.2.1 0x00B335A8 XB1.2.1 ? PC1.2 0x00B335A8 PC1.1 0x00AEB5F8 PC1.0 0x00AD5820 XB1.0 ?. Name src: OR PDB
SpellItem* MagicSystem::pDefaultPlayerSpell;

// GLOBAL PC1.2.1 0x00B335AC XB1.2.1 ? PC1.2 0x00B335AC PC1.1 0x00AEB5FC PC1.0 0x00AD5824 XB1.0 ?. Name src: OR PDB
SpellItem* MagicSystem::pDefaultMarksmanParalyzeSpell;

// GLOBAL PC1.2.1 0x00B335B0 XB1.2.1 ? PC1.2 0x00B335B0 PC1.1 0x00AEB600 PC1.0 0x00AD5828 XB1.0 ?. Name src: OR PDB
TESEffectShader* MagicSystem::pAbsorbShaderEffect;

// GLOBAL PC1.2.1 0x00B335B4 XB1.2.1 ? PC1.2 0x00B335B4 PC1.1 0x00AEB604 PC1.0 0x00AD582C XB1.0 ?. Name src: OR PDB
TESEffectShader* MagicSystem::pReflectShaderEffect;

// GLOBAL PC1.2.1 0x00B335B8 XB1.2.1 ? PC1.2 0x00B335B8 PC1.1 0x00AEB608 PC1.0 0x00AD5830 XB1.0 ?. Name src: OR PDB
TESEffectShader* MagicSystem::pDetectLifeShaderEffect;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041BA00 XB1.2.1 0x8212FEC0 PC1.2 0x0041B7C0 PC1.1 0x0041A380 PC1.0 0x0041A4D0 XB1.0 ?.
SInt32 MagicSystem::GetWortcraftEffectCount(SInt32 aiSkillLevel)
{
    switch (SkillLevel::GetSkillLevel(aiSkillLevel))
    {
    case SkillLevel::APPRENTICE:
        return iWortcraftMaxEffectsApprentice.uValue.i;
    case SkillLevel::JOURNEYMAN:
        return iWortcraftMaxEffectsJourneyman.uValue.i;
    case SkillLevel::EXPERT:
        return iWortcraftMaxEffectsExpert.uValue.i;
    case SkillLevel::MASTER:
        return iWortcraftMaxEffectsMaster.uValue.i;
    }
    return iWortcraftMaxEffectsNovice.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041BA50 XB1.2.1 ? PC1.2 0x0041B810 PC1.1 0x0041A440 PC1.0 0x0041A5A0 XB1.0 ?.
float MagicSystem::GetChameleonMaxRefraction()
{
    return fChameleonMaxRefraction.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041BA60 XB1.2.1 ? PC1.2 0x0041B820 PC1.1 0x0041A450 PC1.0 0x0041A590 XB1.0 ?.
float MagicSystem::GetChameleonMinRefraction()
{
    return fChameleonMinRefraction.uValue.f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041BA70 XB1.2.1 ? PC1.2 0x0041B830 PC1.1 0x0041A490 PC1.0 0x0041A5E0 XB1.0 ?.
void MagicSystem::GetProjectileDistance(MagicSystem::ProjectileType aeProjectileType, float& afOptimalDistance, float& afMaximumDistance)
{
    afOptimalDistance = 1000.0f;
    afMaximumDistance = 2000.0f;
    switch (aeProjectileType)
    {
    case MagicSystem::BOLT:
        afOptimalDistance = fMagicBoltOptimalDistance.uValue.f;
        afMaximumDistance = fMagicBoltMaximumDistance.uValue.f;
        break;
    case MagicSystem::SPRAY:
        afOptimalDistance = fMagicSprayOptimalDistance.uValue.f;
        afMaximumDistance = fMagicSprayMaximumDistance.uValue.f;
        break;
    case MagicSystem::FOG:
        afOptimalDistance = fMagicFogOptimalDistance.uValue.f;
        afMaximumDistance = fMagicFogMaximumDistance.uValue.f;
        break;
    default:
        afOptimalDistance = fMagicBallOptimalDistance.uValue.f;
        afMaximumDistance = fMagicBallMaximumDistance.uValue.f;
        break;
    }
}

// INIT PC1.2.1 0x009DA740 XB1.2.1 0x829DCB88 PC1.2 0x009DA460 PC1.1 0x0099C530 PC1.0 0x0099A410 XB1.0 ?.
// DEST PC1.2.1 0x00A178F0 XB1.2.1 0x82A172A0 PC1.2 0x00A17610 PC1.1 0x009EFB00 PC1.0 0x009DE4B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33704 XB1.2.1 ? PC1.2 0x00B33704 PC1.1 0x00AEB6D8 PC1.0 0x00AD5900 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicDefaultCEEnchantFactor("fMagicDefaultCEEnchantFactor", 1.0f);

// INIT PC1.2.1 0x009DA770 XB1.2.1 0x829DCBC8 PC1.2 0x009DA490 PC1.1 0x0099C550 PC1.0 0x0099A430 XB1.0 ?.
// DEST PC1.2.1 0x00A17900 XB1.2.1 0x82A172B0 PC1.2 0x00A17620 PC1.1 0x009EFB10 PC1.0 0x009DE4C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3370C XB1.2.1 ? PC1.2 0x00B3370C PC1.1 0x00AEB7A4 PC1.0 0x00AD59CC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicDefaultCEBarterFactor("fMagicDefaultCEBarterFactor", 1.0f);

// INIT PC1.2.1 0x009DA4C0 XB1.2.1 0x829DC7C8 PC1.2 0x009DA1E0 PC1.1 0x0099C350 PC1.0 0x0099A230 XB1.0 ?.
// DEST PC1.2.1 0x00A17800 XB1.2.1 0x82A171B0 PC1.2 0x00A17520 PC1.1 0x009EFA10 PC1.0 0x009DE3C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3368C XB1.2.1 ? PC1.2 0x00B3368C PC1.1 0x00AEB70C PC1.0 0x00AD5934 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicBallOptimalDistance("fMagicBallOptimalDistance", 1e+03f);

// INIT PC1.2.1 0x009DA4F0 XB1.2.1 0x829DC808 PC1.2 0x009DA210 PC1.1 0x0099C370 PC1.0 0x0099A250 XB1.0 ?.
// DEST PC1.2.1 0x00A17810 XB1.2.1 0x82A171C0 PC1.2 0x00A17530 PC1.1 0x009EFA20 PC1.0 0x009DE3D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33694 XB1.2.1 ? PC1.2 0x00B33694 PC1.1 0x00AEB68C PC1.0 0x00AD58B4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicBallMaximumDistance("fMagicBallMaximumDistance", 2e+03f);

// INIT PC1.2.1 0x009DA520 XB1.2.1 0x829DC848 PC1.2 0x009DA240 PC1.1 0x0099C390 PC1.0 0x0099A270 XB1.0 ?.
// DEST PC1.2.1 0x00A17820 XB1.2.1 0x82A171D0 PC1.2 0x00A17540 PC1.1 0x009EFA30 PC1.0 0x009DE3E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3369C XB1.2.1 ? PC1.2 0x00B3369C PC1.1 0x00AEB788 PC1.0 0x00AD59B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicBoltOptimalDistance("fMagicBoltOptimalDistance", 1e+03f);

// INIT PC1.2.1 0x009DA550 XB1.2.1 0x829DC888 PC1.2 0x009DA270 PC1.1 0x0099C3B0 PC1.0 0x0099A290 XB1.0 ?.
// DEST PC1.2.1 0x00A17830 XB1.2.1 0x82A171E0 PC1.2 0x00A17550 PC1.1 0x009EFA40 PC1.0 0x009DE3F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336A4 XB1.2.1 ? PC1.2 0x00B336A4 PC1.1 0x00AEB6F4 PC1.0 0x00AD591C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicBoltMaximumDistance("fMagicBoltMaximumDistance", 2e+03f);

// INIT PC1.2.1 0x009DA580 XB1.2.1 0x829DC8C8 PC1.2 0x009DA2A0 PC1.1 0x0099C3D0 PC1.0 0x0099A2B0 XB1.0 ?.
// DEST PC1.2.1 0x00A17840 XB1.2.1 0x82A171F0 PC1.2 0x00A17560 PC1.1 0x009EFA50 PC1.0 0x009DE400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336AC XB1.2.1 ? PC1.2 0x00B336AC PC1.1 0x00AEB63C PC1.0 0x00AD5864 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSprayOptimalDistance("fMagicSprayOptimalDistance", 5e+02f);

// INIT PC1.2.1 0x009DA5B0 XB1.2.1 0x829DC908 PC1.2 0x009DA2D0 PC1.1 0x0099C3F0 PC1.0 0x0099A2D0 XB1.0 ?.
// DEST PC1.2.1 0x00A17850 XB1.2.1 0x82A17200 PC1.2 0x00A17570 PC1.1 0x009EFA60 PC1.0 0x009DE410 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336B4 XB1.2.1 ? PC1.2 0x00B336B4 PC1.1 0x00AEB624 PC1.0 0x00AD584C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicSprayMaximumDistance("fMagicSprayMaximumDistance", 1e+03f);

// INIT PC1.2.1 0x009DA5E0 XB1.2.1 0x829DC948 PC1.2 0x009DA300 PC1.1 0x0099C410 PC1.0 0x0099A2F0 XB1.0 ?.
// DEST PC1.2.1 0x00A17860 XB1.2.1 0x82A17210 PC1.2 0x00A17580 PC1.1 0x009EFA70 PC1.0 0x009DE420 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336BC XB1.2.1 ? PC1.2 0x00B336BC PC1.1 0x00AEB73C PC1.0 0x00AD5964 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicFogOptimalDistance("fMagicFogOptimalDistance", 3e+02f);

// INIT PC1.2.1 0x009DA610 XB1.2.1 0x829DC988 PC1.2 0x009DA330 PC1.1 0x0099C430 PC1.0 0x0099A310 XB1.0 ?.
// DEST PC1.2.1 0x00A17870 XB1.2.1 0x82A17220 PC1.2 0x00A17590 PC1.1 0x009EFA80 PC1.0 0x009DE430 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336C4 XB1.2.1 ? PC1.2 0x00B336C4 PC1.1 0x00AEB734 PC1.0 0x00AD595C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMagicFogMaximumDistance("fMagicFogMaximumDistance", 5e+02f);

// INIT PC1.2.1 0x009DA640 XB1.2.1 0x829DC9C8 PC1.2 0x009DA360 PC1.1 0x0099C450 PC1.0 0x0099A330 XB1.0 ?.
// DEST PC1.2.1 0x00A17880 XB1.2.1 0x82A17230 PC1.2 0x00A175A0 PC1.1 0x009EFA90 PC1.0 0x009DE440 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336CC XB1.2.1 ? PC1.2 0x00B336CC PC1.1 0x00AEB74C PC1.0 0x00AD5974 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iWortcraftMaxEffectsNovice("iWortcraftMaxEffectsNovice", 1);

// INIT PC1.2.1 0x009DA660 XB1.2.1 0x829DCA08 PC1.2 0x009DA380 PC1.1 0x0099C470 PC1.0 0x0099A350 XB1.0 ?.
// DEST PC1.2.1 0x00A17890 XB1.2.1 0x82A17240 PC1.2 0x00A175B0 PC1.1 0x009EFAA0 PC1.0 0x009DE450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336D4 XB1.2.1 ? PC1.2 0x00B336D4 PC1.1 0x00AEB704 PC1.0 0x00AD592C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iWortcraftMaxEffectsApprentice("iWortcraftMaxEffectsApprentice", 2);

// INIT PC1.2.1 0x009DA680 XB1.2.1 0x829DCA48 PC1.2 0x009DA3A0 PC1.1 0x0099C490 PC1.0 0x0099A370 XB1.0 ?.
// DEST PC1.2.1 0x00A178A0 XB1.2.1 0x82A17250 PC1.2 0x00A175C0 PC1.1 0x009EFAB0 PC1.0 0x009DE460 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336DC XB1.2.1 ? PC1.2 0x00B336DC PC1.1 0x00AEB714 PC1.0 0x00AD593C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iWortcraftMaxEffectsJourneyman("iWortcraftMaxEffectsJourneyman", 3);

// INIT PC1.2.1 0x009DA6A0 XB1.2.1 0x829DCA88 PC1.2 0x009DA3C0 PC1.1 0x0099C4B0 PC1.0 0x0099A390 XB1.0 ?.
// DEST PC1.2.1 0x00A178B0 XB1.2.1 0x82A17260 PC1.2 0x00A175D0 PC1.1 0x009EFAC0 PC1.0 0x009DE470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336E4 XB1.2.1 ? PC1.2 0x00B336E4 PC1.1 0x00AEB7B0 PC1.0 0x00AD59D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iWortcraftMaxEffectsExpert("iWortcraftMaxEffectsExpert", 4);

// INIT PC1.2.1 0x009DA6C0 XB1.2.1 0x829DCAC8 PC1.2 0x009DA3E0 PC1.1 0x0099C4D0 PC1.0 0x0099A3B0 XB1.0 ?.
// DEST PC1.2.1 0x00A178C0 XB1.2.1 0x82A17270 PC1.2 0x00A175E0 PC1.1 0x009EFAD0 PC1.0 0x009DE480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B336EC XB1.2.1 ? PC1.2 0x00B336EC PC1.1 0x00AEB790 PC1.0 0x00AD59B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iWortcraftMaxEffectsMaster("iWortcraftMaxEffectsMaster", 5);

// GLOBAL PC1.2.1 0x00B037AC XB1.2.1 ? PC1.2 0x00B037AC PC1.1 0x00AC53BC PC1.0 0x00AAFDC4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* MagicSystem::pSpellTypeNames[10] = { &sMagicTypeSpell, &sMagicTypeDisease, &sMagicTypePower, &sMagicTypeLesserPower, &sMagicTypeAbility, &sMagicTypePoison, &sMagicTypeEnchantment, &sMagicTypePotion, &sMagicTypeWortcraft, 0 };

// GLOBAL PC1.2.1 0x00B037E4 XB1.2.1 ? PC1.2 0x00B037E4 PC1.1 0x00AC53F4 PC1.0 0x00AAFDFC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* MagicSystem::pRangeNames[3] = { &sMagicRangeSelf, &sMagicRangeTouch, &sMagicRangeTarget };

// GLOBAL PC1.2.1 0x00B3355C XB1.2.1 ? PC1.2 0x00B3355C PC1.1 0x00AEB5AC PC1.0 0x00AD57D4 XB1.0 ?. Name src: OR PDB
bool MagicSystem::bShowMagicStats;

// GLOBAL PC1.2.1 0x00B33560 XB1.2.1 ? PC1.2 0x00B33560 PC1.1 0x00AEB5B0 PC1.0 0x00AD57D8 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pAlterationFailureSound;

// GLOBAL PC1.2.1 0x00B33564 XB1.2.1 ? PC1.2 0x00B33564 PC1.1 0x00AEB5B4 PC1.0 0x00AD57DC XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pConjurationFailureSound;

// GLOBAL PC1.2.1 0x00B33568 XB1.2.1 ? PC1.2 0x00B33568 PC1.1 0x00AEB5B8 PC1.0 0x00AD57E0 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pDestructionFailureSound;

// GLOBAL PC1.2.1 0x00B3356C XB1.2.1 ? PC1.2 0x00B3356C PC1.1 0x00AEB5BC PC1.0 0x00AD57E4 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pIllusionFailureSound;

// GLOBAL PC1.2.1 0x00B33570 XB1.2.1 ? PC1.2 0x00B33570 PC1.1 0x00AEB5C0 PC1.0 0x00AD57E8 XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pMysticismFailureSound;

// GLOBAL PC1.2.1 0x00B33574 XB1.2.1 ? PC1.2 0x00B33574 PC1.1 0x00AEB5C4 PC1.0 0x00AD57EC XB1.0 ?. Name src: OR PDB
TESSound* MagicSystem::pRestorationFailureSound;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<TESEffectShader*>* TESDataHandler::GetEffectShaderList()
{
    return &listEffectShaders;
}

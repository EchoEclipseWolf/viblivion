// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/SkillLevel.cpp).
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkConvert.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSFurnitureMarker.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <intrin.h>
#include <math.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/LipSynchAnim.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>
#include <xmmintrin.h>
#include <mbstring.h>
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include <string.h>

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FAA70 XB1.2.1 0x82A072C8 PC1.2 0x009FA790 PC1.1 0x009C7900 PC1.0 0x009B87B0 XB1.0 ?.
// DEST PC1.2.1 0x00A241D0 XB1.2.1 0x82A20AD8 PC1.2 0x00A23EF0 PC1.1 0x009F94E0 PC1.0 0x009E7E60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A4D0 XB1.2.1 ? PC1.2 0x00B3A4D0 PC1.1 0x00AFA3A4 PC1.0 0x00AE1070 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillLevelNovice("sSkillLevelNovice", "Novice");
// INIT PC1.2.1 0x009FAA90 XB1.2.1 0x82A07308 PC1.2 0x009FA7B0 PC1.1 0x009C7920 PC1.0 0x009B87D0 XB1.0 ?.
// DEST PC1.2.1 0x00A241E0 XB1.2.1 0x82A20AE8 PC1.2 0x00A23F00 PC1.1 0x009F94F0 PC1.0 0x009E7E70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A4D8 XB1.2.1 ? PC1.2 0x00B3A4D8 PC1.1 0x00AFA37C PC1.0 0x00AE1068 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillLevelApprentice("sSkillLevelApprentice", "Apprentice");
// INIT PC1.2.1 0x009FAAB0 XB1.2.1 0x82A07348 PC1.2 0x009FA7D0 PC1.1 0x009C7940 PC1.0 0x009B87F0 XB1.0 ?.
// DEST PC1.2.1 0x00A241F0 XB1.2.1 0x82A20AF8 PC1.2 0x00A23F10 PC1.1 0x009F9500 PC1.0 0x009E7E80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A4E0 XB1.2.1 ? PC1.2 0x00B3A4E0 PC1.1 0x00AFA374 PC1.0 0x00AE1080 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillLevelJourneyman("sSkillLevelJourneyman", "Journeyman");
// INIT PC1.2.1 0x009FAAD0 XB1.2.1 0x82A07388 PC1.2 0x009FA7F0 PC1.1 0x009C7960 PC1.0 0x009B8810 XB1.0 ?.
// DEST PC1.2.1 0x00A24200 XB1.2.1 0x82A20B08 PC1.2 0x00A23F20 PC1.1 0x009F9510 PC1.0 0x009E7E90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A4E8 XB1.2.1 ? PC1.2 0x00B3A4E8 PC1.1 0x00AFA34C PC1.0 0x00AE1060 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillLevelExpert("sSkillLevelExpert", "Expert");
// INIT PC1.2.1 0x009FAAF0 XB1.2.1 0x82A073C8 PC1.2 0x009FA810 PC1.1 0x009C7980 PC1.0 0x009B8830 XB1.0 ?.
// DEST PC1.2.1 0x00A24210 XB1.2.1 0x82A20B18 PC1.2 0x00A23F30 PC1.1 0x009F9520 PC1.0 0x009E7EA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A4F0 XB1.2.1 ? PC1.2 0x00B3A4F0 PC1.1 0x00AFA340 PC1.0 0x00AE1088 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSkillLevelMaster("sSkillLevelMaster", "Master");
// INIT PC1.2.1 0x009FAB10 XB1.2.1 0x82A07408 PC1.2 0x009FA830 PC1.1 0x009C79A0 PC1.0 0x009B8850 XB1.0 ?.
// DEST PC1.2.1 0x00A24220 XB1.2.1 0x82A20B28 PC1.2 0x00A23F40 PC1.1 0x009F9530 PC1.0 0x009E7EB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A4F8 XB1.2.1 ? PC1.2 0x00B3A4F8 PC1.1 0x00AFA384 PC1.0 0x00AE1058 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iSkillApprenticeMin("iSkillApprenticeMin", 25);
// INIT PC1.2.1 0x009FAB30 XB1.2.1 0x82A07448 PC1.2 0x009FA850 PC1.1 0x009C79C0 PC1.0 0x009B8870 XB1.0 ?.
// DEST PC1.2.1 0x00A24230 XB1.2.1 0x82A20B38 PC1.2 0x00A23F50 PC1.1 0x009F9540 PC1.0 0x009E7EC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A500 XB1.2.1 ? PC1.2 0x00B3A500 PC1.1 0x00AFA338 PC1.0 0x00AE1098 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iSkillJourneymanMin("iSkillJourneymanMin", 50);
// INIT PC1.2.1 0x009FAB50 XB1.2.1 0x82A07488 PC1.2 0x009FA870 PC1.1 0x009C79E0 PC1.0 0x009B8890 XB1.0 ?.
// DEST PC1.2.1 0x00A24240 XB1.2.1 0x82A20B48 PC1.2 0x00A23F60 PC1.1 0x009F9550 PC1.0 0x009E7ED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A508 XB1.2.1 ? PC1.2 0x00B3A508 PC1.1 0x00AFA394 PC1.0 0x00AE1078 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iSkillExpertMin("iSkillExpertMin", 75);
// INIT PC1.2.1 0x009FAB70 XB1.2.1 0x82A074C8 PC1.2 0x009FA890 PC1.1 0x009C7A00 PC1.0 0x009B88B0 XB1.0 ?.
// DEST PC1.2.1 0x00A24250 XB1.2.1 0x82A20B58 PC1.2 0x00A23F70 PC1.1 0x009F9560 PC1.0 0x009E7EE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A510 XB1.2.1 ? PC1.2 0x00B3A510 PC1.1 0x00AFA3AC PC1.0 0x00AE1090 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iSkillMasterMin("iSkillMasterMin", 100);

namespace SkillLevel { Value GetSkillLevel(SInt32 value); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056A300 XB1.2.1 0x822C3BB0 PC1.2 0x0056A280 PC1.1 0x0055DA70 PC1.0 0x0055E0C0 XB1.0 ?.
SkillLevel::Value SkillLevel::GetSkillLevel(SInt32 aiBaseSkillValue)
{
    if (aiBaseSkillValue < iSkillApprenticeMin.uValue.i)
        return NOVICE;
    if (aiBaseSkillValue < iSkillJourneymanMin.uValue.i)
        return APPRENTICE;
    if (aiBaseSkillValue < iSkillExpertMin.uValue.i)
        return JOURNEYMAN;
    return aiBaseSkillValue < iSkillMasterMin.uValue.i ? EXPERT : MASTER;
}

// Mastery level needed for a mastery rank.
namespace SkillLevel { SInt32 GetSkillLevelMinimum(Value aeLevel); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056A360 XB1.2.1 ? PC1.2 0x0056A2E0 PC1.1 0x0055DAD0 PC1.0 0x0055E120 XB1.0 ?.
SInt32 SkillLevel::GetSkillLevelMinimum(Value aeWhich)
{
    switch (aeWhich)
    {
    case NOVICE:
        return 0;
    case APPRENTICE:
        return iSkillApprenticeMin.uValue.i;
    case JOURNEYMAN:
        return iSkillJourneymanMin.uValue.i;
    case EXPERT:
        return iSkillExpertMin.uValue.i;
    case MASTER:
        return iSkillMasterMin.uValue.i;
    }
    return 100;
}

// GLOBAL PC1.2.1 0x00B12B38 XB1.2.1 ? PC1.2 0x00B12B38 PC1.1 0x00AD3780 PC1.0 0x00ABE190 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* SkillLevel::pGameSettings[5] = { &sSkillLevelNovice, &sSkillLevelApprentice, &sSkillLevelJourneyman, &sSkillLevelExpert, &sSkillLevelMaster };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056A340 XB1.2.1 ? PC1.2 0x0056A2C0 PC1.1 0x0055DAB0 PC1.0 0x0055E100 XB1.0 ?.
const char* SkillLevel::GetSkillLevelName(Value aeWhich)
{
    if (aeWhich < NOVICE || aeWhich >= SKILL_LEVEL_COUNT || !SkillLevel::pGameSettings[aeWhich]) return 0;
    return SkillLevel::pGameSettings[aeWhich]->String();
}

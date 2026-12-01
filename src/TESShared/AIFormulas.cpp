// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/AIFormulas.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E6310 XB1.2.1 0x829E7858 PC1.2 0x009E6030 PC1.1 0x009B4A60 PC1.0 0x009A69C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D4E0 XB1.2.1 0x82A1A130 PC1.2 0x00A1D200 PC1.1 0x009F2B30 PC1.0 0x009E14B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366E0 XB1.2.1 ? PC1.2 0x00B366E0 PC1.1 0x00AF5CB0 PC1.0 0x00ADCD20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakTargetAttackBonus("fSneakTargetAttackBonus", 1e+02f);
// INIT PC1.2.1 0x009E6340 XB1.2.1 0x829E7898 PC1.2 0x009E6060 PC1.1 0x009B4A80 PC1.0 0x009A69E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D4F0 XB1.2.1 0x82A1A140 PC1.2 0x00A1D210 PC1.1 0x009F2B40 PC1.0 0x009E14C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366E8 XB1.2.1 ? PC1.2 0x00B366E8 PC1.1 0x00AF5BC8 PC1.0 0x00ADCC40 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakTargetInCombatBonus("fSneakTargetInCombatBonus", 25.0f);
// INIT PC1.2.1 0x009E6370 XB1.2.1 0x829E78D8 PC1.2 0x009E6090 PC1.1 0x009B4AA0 PC1.0 0x009A6A00 XB1.0 ?.
// DEST PC1.2.1 0x00A1D500 XB1.2.1 0x82A1A150 PC1.2 0x00A1D220 PC1.1 0x009F2B50 PC1.0 0x009E14D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366F0 XB1.2.1 ? PC1.2 0x00B366F0 PC1.1 0x00AF5BC0 PC1.0 0x00ADCE80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakBootWeightBase("fSneakBootWeightBase", 7.0f);
// INIT PC1.2.1 0x009E63A0 XB1.2.1 0x829E7918 PC1.2 0x009E60C0 PC1.1 0x009B4AC0 PC1.0 0x009A6A20 XB1.0 ?.
// DEST PC1.2.1 0x00A1D510 XB1.2.1 0x82A1A160 PC1.2 0x00A1D230 PC1.1 0x009F2B60 PC1.0 0x009E14E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B366F8 XB1.2.1 ? PC1.2 0x00B366F8 PC1.1 0x00AF5A00 PC1.0 0x00ADCB70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakBootWeightMult("fSneakBootWeightMult", 1.0f);
// INIT PC1.2.1 0x009E63D0 XB1.2.1 0x829E7958 PC1.2 0x009E60F0 PC1.1 0x009B4AE0 PC1.0 0x009A6A40 XB1.0 ?.
// DEST PC1.2.1 0x00A1D520 XB1.2.1 0x82A1A170 PC1.2 0x00A1D240 PC1.1 0x009F2B70 PC1.0 0x009E14F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36700 XB1.2.1 ? PC1.2 0x00B36700 PC1.1 0x00AF5CC8 PC1.0 0x00ADCEB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakBaseValue("fSneakBaseValue", -25.0f);
// INIT PC1.2.1 0x009E6400 XB1.2.1 0x829E7998 PC1.2 0x009E6120 PC1.1 0x009B4B00 PC1.0 0x009A6A60 XB1.0 ?.
// DEST PC1.2.1 0x00A1D530 XB1.2.1 0x82A1A180 PC1.2 0x00A1D250 PC1.1 0x009F2B80 PC1.0 0x009E1500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36708 XB1.2.1 ? PC1.2 0x00B36708 PC1.1 0x00AF5BF8 PC1.0 0x00ADCD68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakMaxDistance("fSneakMaxDistance", 1.5e+03f);
// INIT PC1.2.1 0x009E6430 XB1.2.1 0x829E79D8 PC1.2 0x009E6150 PC1.1 0x009B4B20 PC1.0 0x009A6A80 XB1.0 ?.
// DEST PC1.2.1 0x00A1D540 XB1.2.1 0x82A1A190 PC1.2 0x00A1D260 PC1.1 0x009F2B90 PC1.0 0x009E1510 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36710 XB1.2.1 ? PC1.2 0x00B36710 PC1.1 0x00AF5DC8 PC1.0 0x00ADCFB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakSkillMult("fSneakSkillMult", 0.75f);
// INIT PC1.2.1 0x009E6460 XB1.2.1 0x829E7A18 PC1.2 0x009E6180 PC1.1 0x009B4B40 PC1.0 0x009A6AA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D550 XB1.2.1 0x82A1A1A0 PC1.2 0x00A1D270 PC1.1 0x009F2BA0 PC1.0 0x009E1520 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36718 XB1.2.1 ? PC1.2 0x00B36718 PC1.1 0x00AF5C70 PC1.0 0x00ADCCE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakSoundLosMult("fSneakSoundLosMult", 0.5f);
// INIT PC1.2.1 0x009E6490 XB1.2.1 0x829E7A58 PC1.2 0x009E61B0 PC1.1 0x009B4B60 PC1.0 0x009A6AC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D560 XB1.2.1 0x82A1A1B0 PC1.2 0x00A1D280 PC1.1 0x009F2BB0 PC1.0 0x009E1530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36720 XB1.2.1 ? PC1.2 0x00B36720 PC1.1 0x00AF5A4C PC1.0 0x00ADCF98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakRunningMult("fSneakRunningMult", 1.5f);
// INIT PC1.2.1 0x009E64C0 XB1.2.1 0x829E7A98 PC1.2 0x009E61E0 PC1.1 0x009B4B80 PC1.0 0x009A6AE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D570 XB1.2.1 0x82A1A1C0 PC1.2 0x00A1D290 PC1.1 0x009F2BC0 PC1.0 0x009E1540 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36728 XB1.2.1 ? PC1.2 0x00B36728 PC1.1 0x00AF5B74 PC1.0 0x00ADCBD0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakSleepBonus("fSneakSleepBonus", -25.0f);
// INIT PC1.2.1 0x009E64F0 XB1.2.1 0x829E7AD8 PC1.2 0x009E6210 PC1.1 0x009B4BA0 PC1.0 0x009A6B00 XB1.0 ?.
// DEST PC1.2.1 0x00A1D580 XB1.2.1 0x82A1A1D0 PC1.2 0x00A1D2A0 PC1.1 0x009F2BD0 PC1.0 0x009E1550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36730 XB1.2.1 ? PC1.2 0x00B36730 PC1.1 0x00AF5DD0 PC1.0 0x00ADCF68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakSwimmingLightMult("fSneakSwimmingLightMult", 0.5f);
// INIT PC1.2.1 0x009E6520 XB1.2.1 0x829E7B18 PC1.2 0x009E6240 PC1.1 0x009B4BC0 PC1.0 0x009A6B20 XB1.0 ?.
// DEST PC1.2.1 0x00A1D590 XB1.2.1 0x82A1A1E0 PC1.2 0x00A1D2B0 PC1.1 0x009F2BE0 PC1.0 0x009E1560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36738 XB1.2.1 ? PC1.2 0x00B36738 PC1.1 0x00AF5D90 PC1.0 0x00ADD030 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakLightMult("fSneakLightMult", 1.2f);
// INIT PC1.2.1 0x009E6550 XB1.2.1 0x829E7B58 PC1.2 0x009E6270 PC1.1 0x009B4BE0 PC1.0 0x009A6B40 XB1.0 ?.
// DEST PC1.2.1 0x00A1D5A0 XB1.2.1 0x82A1A1F0 PC1.2 0x00A1D2C0 PC1.1 0x009F2BF0 PC1.0 0x009E1570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36740 XB1.2.1 ? PC1.2 0x00B36740 PC1.1 0x00AF5FD0 PC1.0 0x00ADD158 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakSoundsMult("fSneakSoundsMult", 1.6f);
// INIT PC1.2.1 0x009E6580 XB1.2.1 0x829E7B98 PC1.2 0x009E62A0 PC1.1 0x009B4C00 PC1.0 0x009A6B60 XB1.0 ?.
// DEST PC1.2.1 0x00A1D5B0 XB1.2.1 0x82A1A200 PC1.2 0x00A1D2D0 PC1.1 0x009F2C00 PC1.0 0x009E1580 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36748 XB1.2.1 ? PC1.2 0x00B36748 PC1.1 0x00AF5EC4 PC1.0 0x00ADD060 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSneakExteriorDistanceMult("fSneakExteriorDistanceMult", 2.0f);
// INIT PC1.2.1 0x009E65B0 XB1.2.1 0x829E7BD8 PC1.2 0x009E62D0 PC1.1 0x009B4C20 PC1.0 0x009A6B80 XB1.0 ?.
// DEST PC1.2.1 0x00A1D5C0 XB1.2.1 0x82A1A210 PC1.2 0x00A1D2E0 PC1.1 0x009F2C10 PC1.0 0x009E1590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36750 XB1.2.1 0x82A7171C PC1.2 0x00B36750 PC1.1 0x00AF5990 PC1.0 0x00ADCFE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickUpWeaponDelay("fPickUpWeaponDelay", 0.8f);
// INIT PC1.2.1 0x009E65E0 XB1.2.1 0x829E7C18 PC1.2 0x009E6300 PC1.1 0x009B4C40 PC1.0 0x009A6BA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D5D0 XB1.2.1 0x82A1A220 PC1.2 0x00A1D2F0 PC1.1 0x009F2C20 PC1.0 0x009E15A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36758 XB1.2.1 ? PC1.2 0x00B36758 PC1.1 0x00AF5E88 PC1.0 0x00ADD078 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCrimeSoundBase("fCrimeSoundBase", 1.0f);
// INIT PC1.2.1 0x009E6610 XB1.2.1 0x829E7C58 PC1.2 0x009E6330 PC1.1 0x009B4C60 PC1.0 0x009A6BC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D5E0 XB1.2.1 0x82A1A230 PC1.2 0x00A1D300 PC1.1 0x009F2C30 PC1.0 0x009E15B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36760 XB1.2.1 ? PC1.2 0x00B36760 PC1.1 0x00AF5D58 PC1.0 0x00ADCF00 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCrimeSoundMult("fCrimeSoundMult", 1.0f);
// INIT PC1.2.1 0x009E6640 XB1.2.1 0x829E7C98 PC1.2 0x009E6360 PC1.1 0x009B4C80 PC1.0 0x009A6BE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D5F0 XB1.2.1 0x82A1A240 PC1.2 0x00A1D310 PC1.1 0x009F2C40 PC1.0 0x009E15C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36768 XB1.2.1 ? PC1.2 0x00B36768 PC1.1 0x00AF5C64 PC1.0 0x00ADCF30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCrimeGoldJailBreak("iCrimeGoldJailBreak", 100);
// INIT PC1.2.1 0x009E6660 XB1.2.1 0x829E7CD8 PC1.2 0x009E6380 PC1.1 0x009B4CA0 PC1.0 0x009A6C00 XB1.0 ?.
// DEST PC1.2.1 0x00A1D600 XB1.2.1 0x82A1A250 PC1.2 0x00A1D320 PC1.1 0x009F2C50 PC1.0 0x009E15D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36770 XB1.2.1 ? PC1.2 0x00B36770 PC1.1 0x00AF5EE0 PC1.0 0x00ADCD78 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fSneakNoticedMin("fSneakNoticedMin", -2e+01f);
// INIT PC1.2.1 0x009E6690 XB1.2.1 0x829E7D18 PC1.2 0x009E63B0 PC1.1 0x009B4CC0 PC1.0 0x009A6C20 XB1.0 ?.
// DEST PC1.2.1 0x00A1D610 XB1.2.1 0x82A1A260 PC1.2 0x00A1D330 PC1.1 0x009F2C60 PC1.0 0x009E15E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36778 XB1.2.1 ? PC1.2 0x00B36778 PC1.1 0x00AF5FA4 PC1.0 0x00ADD118 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fSneakSeenMin("fSneakSeenMin", 0.0f);
// INIT PC1.2.1 0x009E66C0 XB1.2.1 0x829E7D58 PC1.2 0x009E63E0 PC1.1 0x009B4CE0 PC1.0 0x009A6C40 XB1.0 ?.
// DEST PC1.2.1 0x00A1D620 XB1.2.1 0x82A1A270 PC1.2 0x00A1D340 PC1.1 0x009F2C70 PC1.0 0x009E15F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36780 XB1.2.1 ? PC1.2 0x00B36780 PC1.1 0x00AF5F64 PC1.0 0x00ADD0F0 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fSneakUnseenMin("fSneakUnseenMin", 0.0f);
// INIT PC1.2.1 0x009E66F0 XB1.2.1 0x829E7D98 PC1.2 0x009E6410 PC1.1 0x009B4D00 PC1.0 0x009A6C60 XB1.0 ?.
// DEST PC1.2.1 0x00A1D630 XB1.2.1 0x82A1A280 PC1.2 0x00A1D350 PC1.1 0x009F2C80 PC1.0 0x009E1600 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36788 XB1.2.1 ? PC1.2 0x00B36788 PC1.1 0x00AF5DE8 PC1.0 0x00ADCFA0 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fSneakLostMin("fSneakLostMin", -2e+01f);
// INIT PC1.2.1 0x009E6720 XB1.2.1 0x829E7DD8 PC1.2 0x009E6440 PC1.1 0x009B4D20 PC1.0 0x009A6C80 XB1.0 ?.
// DEST PC1.2.1 0x00A1D640 XB1.2.1 0x82A1A290 PC1.2 0x00A1D360 PC1.1 0x009F2C90 PC1.0 0x009E1610 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36790 XB1.2.1 0x82A7175C PC1.2 0x00B36790 PC1.1 0x00AF5A3C PC1.0 0x00ADCE18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iSneakSkillUseDistance("iSneakSkillUseDistance", 1000);
// INIT PC1.2.1 0x009E6740 XB1.2.1 0x829E7E18 PC1.2 0x009E6460 PC1.1 0x009B4D40 PC1.0 0x009A6CA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D650 XB1.2.1 0x82A1A2A0 PC1.2 0x00A1D370 PC1.1 0x009F2CA0 PC1.0 0x009E1620 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36798 XB1.2.1 ? PC1.2 0x00B36798 PC1.1 0x00AF59B0 PC1.0 0x00ADCBC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iSpeakSoundLipDistance("iSpeakSoundLipDistance", 750);
// INIT PC1.2.1 0x009E6760 XB1.2.1 0x829E7E58 PC1.2 0x009E6480 PC1.1 0x009B4D60 PC1.0 0x009A6CC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D660 XB1.2.1 0x82A1A2B0 PC1.2 0x00A1D380 PC1.1 0x009F2CB0 PC1.0 0x009E1630 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367A0 XB1.2.1 ? PC1.2 0x00B367A0 PC1.1 0x00AF5B4C PC1.0 0x00ADCD28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iBoneLODDistMult("iBoneLODDistMult", 1000);
// INIT PC1.2.1 0x009E6780 XB1.2.1 0x829E7E98 PC1.2 0x009E64A0 PC1.1 0x009B4D80 PC1.0 0x009A6CE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D670 XB1.2.1 0x82A1A2C0 PC1.2 0x00A1D390 PC1.1 0x009F2CC0 PC1.0 0x009E1640 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367A8 XB1.2.1 ? PC1.2 0x00B367A8 PC1.1 0x00AF5A34 PC1.0 0x00ADCEA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorTeleportFadeSeconds("fActorTeleportFadeSeconds", 0.5f);
// INIT PC1.2.1 0x009E67B0 XB1.2.1 0x829E7ED8 PC1.2 0x009E64D0 PC1.1 0x009B4DA0 PC1.0 0x009A6D00 XB1.0 ?.
// DEST PC1.2.1 0x00A1D680 XB1.2.1 0x82A1A2D0 PC1.2 0x00A1D3A0 PC1.1 0x009F2CD0 PC1.0 0x009E1650 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367B0 XB1.2.1 ? PC1.2 0x00B367B0 PC1.1 0x00AF5CE8 PC1.0 0x00ADCDB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds("fPlayerTeleportFadeSeconds", 0.001f);
// INIT PC1.2.1 0x009E67E0 XB1.2.1 0x829E7F18 PC1.2 0x009E6500 PC1.1 0x009B4DC0 PC1.0 0x009A6D20 XB1.0 ?.
// DEST PC1.2.1 0x00A1D690 XB1.2.1 0x82A1A2E0 PC1.2 0x00A1D3B0 PC1.1 0x009F2CE0 PC1.0 0x009E1660 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367B8 XB1.2.1 ? PC1.2 0x00B367B8 PC1.1 0x00AF5AF8 PC1.0 0x00ADCBE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispActorPerBase("fDispActorPerBase", 0.0f);
// INIT PC1.2.1 0x009E6810 XB1.2.1 0x829E7F58 PC1.2 0x009E6530 PC1.1 0x009B4DE0 PC1.0 0x009A6D40 XB1.0 ?.
// DEST PC1.2.1 0x00A1D6A0 XB1.2.1 0x82A1A2F0 PC1.2 0x00A1D3C0 PC1.1 0x009F2CF0 PC1.0 0x009E1670 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367C0 XB1.2.1 ? PC1.2 0x00B367C0 PC1.1 0x00AF5F24 PC1.0 0x00ADCE58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispActorPerMult("fDispActorPerMult", 1.0f);
// INIT PC1.2.1 0x009E6840 XB1.2.1 0x829E7F98 PC1.2 0x009E6560 PC1.1 0x009B4E00 PC1.0 0x009A6D60 XB1.0 ?.
// DEST PC1.2.1 0x00A1D6B0 XB1.2.1 0x82A1A300 PC1.2 0x00A1D3D0 PC1.1 0x009F2D00 PC1.0 0x009E1680 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367C8 XB1.2.1 ? PC1.2 0x00B367C8 PC1.1 0x00AF5B8C PC1.0 0x00ADCB90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispTargetPerBase("fDispTargetPerBase", 0.0f);
// INIT PC1.2.1 0x009E6870 XB1.2.1 0x829E7FD8 PC1.2 0x009E6590 PC1.1 0x009B4E20 PC1.0 0x009A6D80 XB1.0 ?.
// DEST PC1.2.1 0x00A1D6C0 XB1.2.1 0x82A1A310 PC1.2 0x00A1D3E0 PC1.1 0x009F2D10 PC1.0 0x009E1690 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367D0 XB1.2.1 ? PC1.2 0x00B367D0 PC1.1 0x00AF5B18 PC1.0 0x00ADCE50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispTargetPerMult("fDispTargetPerMult", 1.0f);
// INIT PC1.2.1 0x009E68A0 XB1.2.1 0x829E8018 PC1.2 0x009E65C0 PC1.1 0x009B4E40 PC1.0 0x009A6DA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D6D0 XB1.2.1 0x82A1A320 PC1.2 0x00A1D3F0 PC1.1 0x009F2D20 PC1.0 0x009E16A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367D8 XB1.2.1 ? PC1.2 0x00B367D8 PC1.1 0x00AF5988 PC1.0 0x00ADCB78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispTargetFameMult("fDispTargetFameMult", 0.3f);
// INIT PC1.2.1 0x009E68D0 XB1.2.1 0x829E8058 PC1.2 0x009E65F0 PC1.1 0x009B4E60 PC1.0 0x009A6DC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D6E0 XB1.2.1 0x82A1A330 PC1.2 0x00A1D400 PC1.1 0x009F2D30 PC1.0 0x009E16B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367E0 XB1.2.1 ? PC1.2 0x00B367E0 PC1.1 0x00AF5E20 PC1.0 0x00ADCFD8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispTargetInfamyMult("fDispTargetInfamyMult", -0.3f);
// INIT PC1.2.1 0x009E6900 XB1.2.1 0x829E8098 PC1.2 0x009E6620 PC1.1 0x009B4E80 PC1.0 0x009A6DE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D6F0 XB1.2.1 0x82A1A340 PC1.2 0x00A1D410 PC1.1 0x009F2D40 PC1.0 0x009E16C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367E8 XB1.2.1 ? PC1.2 0x00B367E8 PC1.1 0x00AF5DF8 PC1.0 0x00ADCE98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispActorInfamyBase("fDispActorInfamyBase", -1.0f);
// INIT PC1.2.1 0x009E6930 XB1.2.1 0x829E80D8 PC1.2 0x009E6650 PC1.1 0x009B4EA0 PC1.0 0x009A6E00 XB1.0 ?.
// DEST PC1.2.1 0x00A1D700 XB1.2.1 0x82A1A350 PC1.2 0x00A1D420 PC1.1 0x009F2D50 PC1.0 0x009E16D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367F0 XB1.2.1 ? PC1.2 0x00B367F0 PC1.1 0x00AF5C30 PC1.0 0x00ADCE20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispActorInfamyMult("fDispActorInfamyMult", 0.02f);
// INIT PC1.2.1 0x009E6960 XB1.2.1 0x829E8118 PC1.2 0x009E6680 PC1.1 0x009B4EC0 PC1.0 0x009A6E20 XB1.0 ?.
// DEST PC1.2.1 0x00A1D710 XB1.2.1 0x82A1A360 PC1.2 0x00A1D430 PC1.1 0x009F2D60 PC1.0 0x009E16E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B367F8 XB1.2.1 ? PC1.2 0x00B367F8 PC1.1 0x00AF5BB4 PC1.0 0x00ADCD38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispTargetBountyMult("fDispTargetBountyMult", -0.003f);
// INIT PC1.2.1 0x009E6990 XB1.2.1 0x829E8158 PC1.2 0x009E66B0 PC1.1 0x009B4EE0 PC1.0 0x009A6E40 XB1.0 ?.
// DEST PC1.2.1 0x00A1D720 XB1.2.1 0x82A1A370 PC1.2 0x00A1D440 PC1.1 0x009F2D70 PC1.0 0x009E16F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36800 XB1.2.1 ? PC1.2 0x00B36800 PC1.1 0x00AF5D78 PC1.0 0x00ADCE30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispActorBountyBase("fDispActorBountyBase", -1.0f);
// INIT PC1.2.1 0x009E69C0 XB1.2.1 0x829E8198 PC1.2 0x009E66E0 PC1.1 0x009B4F00 PC1.0 0x009A6E60 XB1.0 ?.
// DEST PC1.2.1 0x00A1D730 XB1.2.1 0x82A1A380 PC1.2 0x00A1D450 PC1.1 0x009F2D80 PC1.0 0x009E1700 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36808 XB1.2.1 ? PC1.2 0x00B36808 PC1.1 0x00AF5A08 PC1.0 0x00ADCBF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispActorBountyMult("fDispActorBountyMult", 0.02f);
// INIT PC1.2.1 0x009E69F0 XB1.2.1 0x829E81D8 PC1.2 0x009E6710 PC1.1 0x009B4F20 PC1.0 0x009A6E80 XB1.0 ?.
// DEST PC1.2.1 0x00A1D740 XB1.2.1 0x82A1A390 PC1.2 0x00A1D460 PC1.1 0x009F2D90 PC1.0 0x009E1710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36810 XB1.2.1 ? PC1.2 0x00B36810 PC1.1 0x00AF5F34 PC1.0 0x00ADD0D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispTargetRaceMult("fDispTargetRaceMult", 1.0f);
// INIT PC1.2.1 0x009E6A20 XB1.2.1 0x829E8218 PC1.2 0x009E6740 PC1.1 0x009B4F40 PC1.0 0x009A6EA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D750 XB1.2.1 0x82A1A3A0 PC1.2 0x00A1D470 PC1.1 0x009F2DA0 PC1.0 0x009E1720 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36818 XB1.2.1 ? PC1.2 0x00B36818 PC1.1 0x00AF5F2C PC1.0 0x00ADD0C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispTargetFactionMult("fDispTargetFactionMult", 1.0f);
// INIT PC1.2.1 0x009E6A50 XB1.2.1 0x829E8258 PC1.2 0x009E6770 PC1.1 0x009B4F60 PC1.0 0x009A6EC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D760 XB1.2.1 0x82A1A3B0 PC1.2 0x00A1D480 PC1.1 0x009F2DB0 PC1.0 0x009E1730 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36820 XB1.2.1 ? PC1.2 0x00B36820 PC1.1 0x00AF5AF0 PC1.0 0x00ADCBC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispTargetFactionRankBase("fDispTargetFactionRankBase", 1.0f);
// INIT PC1.2.1 0x009E6A80 XB1.2.1 0x829E8298 PC1.2 0x009E67A0 PC1.1 0x009B4F80 PC1.0 0x009A6EE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D770 XB1.2.1 0x82A1A3C0 PC1.2 0x00A1D490 PC1.1 0x009F2DC0 PC1.0 0x009E1740 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36828 XB1.2.1 ? PC1.2 0x00B36828 PC1.1 0x00AF5C00 PC1.0 0x00ADCC60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispTargetFactionRankMult("fDispTargetFactionRankMult", 0.5f);
// INIT PC1.2.1 0x009E6AB0 XB1.2.1 0x829E82D8 PC1.2 0x009E67D0 PC1.1 0x009B4FA0 PC1.0 0x009A6F00 XB1.0 ?.
// DEST PC1.2.1 0x00A1D780 XB1.2.1 0x82A1A3D0 PC1.2 0x00A1D4A0 PC1.1 0x009F2DD0 PC1.0 0x009E1750 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36830 XB1.2.1 ? PC1.2 0x00B36830 PC1.1 0x00AF5F84 PC1.0 0x00ADD0F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispTargetWeaponBase("fDispTargetWeaponBase", -1e+01f);
// INIT PC1.2.1 0x009E6AE0 XB1.2.1 0x829E8318 PC1.2 0x009E6800 PC1.1 0x009B4FC0 PC1.0 0x009A6F20 XB1.0 ?.
// DEST PC1.2.1 0x00A1D790 XB1.2.1 0x82A1A3E0 PC1.2 0x00A1D4B0 PC1.1 0x009F2DE0 PC1.0 0x009E1760 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36838 XB1.2.1 ? PC1.2 0x00B36838 PC1.1 0x00AF5C78 PC1.0 0x00ADCEF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispTargetDiseaseBase("fDispTargetDiseaseBase", -1e+01f);
// INIT PC1.2.1 0x009E6B10 XB1.2.1 0x829E8358 PC1.2 0x009E6830 PC1.1 0x009B4FE0 PC1.0 0x009A6F40 XB1.0 ?.
// DEST PC1.2.1 0x00A1D7A0 XB1.2.1 0x82A1A3F0 PC1.2 0x00A1D4C0 PC1.1 0x009F2DF0 PC1.0 0x009E1770 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36840 XB1.2.1 ? PC1.2 0x00B36840 PC1.1 0x00AF5A18 PC1.0 0x00ADCC48 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFightDispBase("fFightDispBase", 5e+01f);
// INIT PC1.2.1 0x009E6B40 XB1.2.1 0x829E8398 PC1.2 0x009E6860 PC1.1 0x009B5000 PC1.0 0x009A6F60 XB1.0 ?.
// DEST PC1.2.1 0x00A1D7B0 XB1.2.1 0x82A1A400 PC1.2 0x00A1D4D0 PC1.1 0x009F2E00 PC1.0 0x009E1780 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36848 XB1.2.1 ? PC1.2 0x00B36848 PC1.1 0x00AF5E00 PC1.0 0x00ADCDE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFightDispMult("fFightDispMult", -1.0f);
// INIT PC1.2.1 0x009E6B70 XB1.2.1 0x829E83D8 PC1.2 0x009E6890 PC1.1 0x009B5020 PC1.0 0x009A6F80 XB1.0 ?.
// DEST PC1.2.1 0x00A1D7C0 XB1.2.1 0x82A1A410 PC1.2 0x00A1D4E0 PC1.1 0x009F2E10 PC1.0 0x009E1790 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36850 XB1.2.1 ? PC1.2 0x00B36850 PC1.1 0x00AF5D40 PC1.0 0x00ADCEE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFightAggrBase("fFightAggrBase", -8e+01f);
// INIT PC1.2.1 0x009E6BA0 XB1.2.1 0x829E8418 PC1.2 0x009E68C0 PC1.1 0x009B5040 PC1.0 0x009A6FA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D7D0 XB1.2.1 0x82A1A420 PC1.2 0x00A1D4F0 PC1.1 0x009F2E20 PC1.0 0x009E17A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36858 XB1.2.1 ? PC1.2 0x00B36858 PC1.1 0x00AF5980 PC1.0 0x00ADD050 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFightAggrMult("fFightAggrMult", 1.0f);
// INIT PC1.2.1 0x009E6BD0 XB1.2.1 0x829E8458 PC1.2 0x009E68F0 PC1.1 0x009B5060 PC1.0 0x009A6FC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D7E0 XB1.2.1 0x82A1A430 PC1.2 0x00A1D500 PC1.1 0x009F2E30 PC1.0 0x009E17B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36860 XB1.2.1 ? PC1.2 0x00B36860 PC1.1 0x00AF5E50 PC1.0 0x00ADCD50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFightDistanceBase("fFightDistanceBase", 1.0f);
// INIT PC1.2.1 0x009E6C00 XB1.2.1 0x829E8498 PC1.2 0x009E6920 PC1.1 0x009B5080 PC1.0 0x009A6FE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D7F0 XB1.2.1 0x82A1A440 PC1.2 0x00A1D510 PC1.1 0x009F2E40 PC1.0 0x009E17C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36868 XB1.2.1 ? PC1.2 0x00B36868 PC1.1 0x00AF5ABC PC1.0 0x00ADCCE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFightDistanceMult("fFightDistanceMult", -0.005f);
// INIT PC1.2.1 0x009E6C30 XB1.2.1 0x829E84D8 PC1.2 0x009E6950 PC1.1 0x009B50A0 PC1.0 0x009A7000 XB1.0 ?.
// DEST PC1.2.1 0x00A1D800 XB1.2.1 0x82A1A450 PC1.2 0x00A1D520 PC1.1 0x009F2E50 PC1.0 0x009E17D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36870 XB1.2.1 ? PC1.2 0x00B36870 PC1.1 0x00AF5D38 PC1.0 0x00ADCC10 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFightFriendDispBase("fFightFriendDispBase", -5e+01f);
// INIT PC1.2.1 0x009E6C60 XB1.2.1 0x829E8518 PC1.2 0x009E6980 PC1.1 0x009B50C0 PC1.0 0x009A7020 XB1.0 ?.
// DEST PC1.2.1 0x00A1D810 XB1.2.1 0x82A1A460 PC1.2 0x00A1D530 PC1.1 0x009F2E60 PC1.0 0x009E17E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36878 XB1.2.1 ? PC1.2 0x00B36878 PC1.1 0x00AF5DA8 PC1.0 0x00ADCF50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFightFriendDispMult("fFightFriendDispMult", 1.0f);
// INIT PC1.2.1 0x009E6C90 XB1.2.1 0x829E8558 PC1.2 0x009E69B0 PC1.1 0x009B50E0 PC1.0 0x009A7040 XB1.0 ?.
// DEST PC1.2.1 0x00A1D820 XB1.2.1 0x82A1A470 PC1.2 0x00A1D540 PC1.1 0x009F2E70 PC1.0 0x009E17F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36880 XB1.2.1 ? PC1.2 0x00B36880 PC1.1 0x00AF5EF0 PC1.0 0x00ADD080 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFightAbleToDetectTimer("fFightAbleToDetectTimer", 3.0f);
// INIT PC1.2.1 0x009E6CC0 XB1.2.1 0x829E8598 PC1.2 0x009E69E0 PC1.1 0x009B5100 PC1.0 0x009A7060 XB1.0 ?.
// DEST PC1.2.1 0x00A1D830 XB1.2.1 0x82A1A480 PC1.2 0x00A1D550 PC1.1 0x009F2E80 PC1.0 0x009E1800 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36888 XB1.2.1 ? PC1.2 0x00B36888 PC1.1 0x00AF5F6C PC1.0 0x00ADCDF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIFriendlyHitMinDisposition("iAIFriendlyHitMinDisposition", 15);
// INIT PC1.2.1 0x009E6CE0 XB1.2.1 0x829E85D8 PC1.2 0x009E6A00 PC1.1 0x009B5120 PC1.0 0x009A7080 XB1.0 ?.
// DEST PC1.2.1 0x00A1D840 XB1.2.1 0x82A1A490 PC1.2 0x00A1D560 PC1.1 0x009F2E90 PC1.0 0x009E1810 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36890 XB1.2.1 ? PC1.2 0x00B36890 PC1.1 0x00AF5B7C PC1.0 0x00ADCC68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSearchPackageTimer("fSearchPackageTimer", 1e+01f);
// INIT PC1.2.1 0x009E6D10 XB1.2.1 0x829E8618 PC1.2 0x009E6A30 PC1.1 0x009B5140 PC1.0 0x009A70A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D850 XB1.2.1 0x82A1A4A0 PC1.2 0x00A1D570 PC1.1 0x009F2EA0 PC1.0 0x009E1820 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36898 XB1.2.1 0x82A71864 PC1.2 0x00B36898 PC1.1 0x00AF5E98 PC1.0 0x00ADCEE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSearchPackageDistanceToTarget("fSearchPackageDistanceToTarget", 3.5e+02f);
// INIT PC1.2.1 0x009E6D40 XB1.2.1 0x829E8658 PC1.2 0x009E6A60 PC1.1 0x009B5160 PC1.0 0x009A70C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D860 XB1.2.1 0x82A1A4B0 PC1.2 0x00A1D580 PC1.1 0x009F2EB0 PC1.0 0x009E1830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368A0 XB1.2.1 ? PC1.2 0x00B368A0 PC1.1 0x00AF5A10 PC1.0 0x00ADCBB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFriendHitTimer("fFriendHitTimer", 1e+01f);
// INIT PC1.2.1 0x009E6D70 XB1.2.1 0x829E8698 PC1.2 0x009E6A90 PC1.1 0x009B5180 PC1.0 0x009A70E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D870 XB1.2.1 0x82A1A4C0 PC1.2 0x00A1D590 PC1.1 0x009F2EC0 PC1.0 0x009E1840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368A8 XB1.2.1 ? PC1.2 0x00B368A8 PC1.1 0x00AF59B8 PC1.0 0x00ADCBF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iFriendHitAllowed("iFriendHitAllowed", 3);
// INIT PC1.2.1 0x009E6D90 XB1.2.1 0x829E86D8 PC1.2 0x009E6AB0 PC1.1 0x009B51A0 PC1.0 0x009A7100 XB1.0 ?.
// DEST PC1.2.1 0x00A1D880 XB1.2.1 0x82A1A4D0 PC1.2 0x00A1D5A0 PC1.1 0x009F2ED0 PC1.0 0x009E1850 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368B0 XB1.2.1 ? PC1.2 0x00B368B0 PC1.1 0x00AF5F9C PC1.0 0x00ADD108 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAiAquireStealBase("fAiAquireStealBase", 0.0f);
// INIT PC1.2.1 0x009E6DC0 XB1.2.1 0x829E8718 PC1.2 0x009E6AE0 PC1.1 0x009B51C0 PC1.0 0x009A7120 XB1.0 ?.
// DEST PC1.2.1 0x00A1D890 XB1.2.1 0x82A1A4E0 PC1.2 0x00A1D5B0 PC1.1 0x009F2EE0 PC1.0 0x009E1860 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368B8 XB1.2.1 ? PC1.2 0x00B368B8 PC1.1 0x00AF5EE8 PC1.0 0x00ADCDE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAiAquireStealMult("fAiAquireStealMult", -1.0f);
// INIT PC1.2.1 0x009E6DF0 XB1.2.1 0x829E8758 PC1.2 0x009E6B10 PC1.1 0x009B51E0 PC1.0 0x009A7140 XB1.0 ?.
// DEST PC1.2.1 0x00A1D8A0 XB1.2.1 0x82A1A4F0 PC1.2 0x00A1D5C0 PC1.1 0x009F2EF0 PC1.0 0x009E1870 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368C0 XB1.2.1 ? PC1.2 0x00B368C0 PC1.1 0x00AF5978 PC1.0 0x00ADD020 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAiAquirePickBase("fAiAquirePickBase", 0.0f);
// INIT PC1.2.1 0x009E6E20 XB1.2.1 0x829E8798 PC1.2 0x009E6B40 PC1.1 0x009B5200 PC1.0 0x009A7160 XB1.0 ?.
// DEST PC1.2.1 0x00A1D8B0 XB1.2.1 0x82A1A500 PC1.2 0x00A1D5D0 PC1.1 0x009F2F00 PC1.0 0x009E1880 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368C8 XB1.2.1 ? PC1.2 0x00B368C8 PC1.1 0x00AF5CD0 PC1.0 0x00ADCD08 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAiAquirePickMult("fAiAquirePickMult", -1.0f);
// INIT PC1.2.1 0x009E6E50 XB1.2.1 0x829E87D8 PC1.2 0x009E6B70 PC1.1 0x009B5220 PC1.0 0x009A7180 XB1.0 ?.
// DEST PC1.2.1 0x00A1D8C0 XB1.2.1 0x82A1A510 PC1.2 0x00A1D5E0 PC1.1 0x009F2F10 PC1.0 0x009E1890 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368D0 XB1.2.1 ? PC1.2 0x00B368D0 PC1.1 0x00AF5F74 PC1.0 0x00ADCE88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAiAquireKillBase("fAiAquireKillBase", 5e+01f);
// INIT PC1.2.1 0x009E6E80 XB1.2.1 0x829E8818 PC1.2 0x009E6BA0 PC1.1 0x009B5240 PC1.0 0x009A71A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D8D0 XB1.2.1 0x82A1A520 PC1.2 0x00A1D5F0 PC1.1 0x009F2F20 PC1.0 0x009E18A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368D8 XB1.2.1 ? PC1.2 0x00B368D8 PC1.1 0x00AF59E8 PC1.0 0x00ADCD30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAiAquireKillMult("fAiAquireKillMult", -1.0f);
// INIT PC1.2.1 0x009E6EB0 XB1.2.1 0x829E8858 PC1.2 0x009E6BD0 PC1.1 0x009B5260 PC1.0 0x009A71C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D8E0 XB1.2.1 0x82A1A530 PC1.2 0x00A1D600 PC1.1 0x009F2F30 PC1.0 0x009E18B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368E0 XB1.2.1 ? PC1.2 0x00B368E0 PC1.1 0x00AF5B38 PC1.0 0x00ADCF78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAllyHitAllowed("iAllyHitAllowed", 5);
// INIT PC1.2.1 0x009E6ED0 XB1.2.1 0x829E8898 PC1.2 0x009E6BF0 PC1.1 0x009B5280 PC1.0 0x009A71E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D8F0 XB1.2.1 0x82A1A540 PC1.2 0x00A1D610 PC1.1 0x009F2F40 PC1.0 0x009E18C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368E8 XB1.2.1 0x82A718B4 PC1.2 0x00B368E8 PC1.1 0x00AF5E48 PC1.0 0x00ADCC18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIAcquireObjectDistance("fAIAcquireObjectDistance", 4e+03f);
// INIT PC1.2.1 0x009E6F00 XB1.2.1 0x829E88D8 PC1.2 0x009E6C20 PC1.1 0x009B52A0 PC1.0 0x009A7200 XB1.0 ?.
// DEST PC1.2.1 0x00A1D900 XB1.2.1 0x82A1A550 PC1.2 0x00A1D620 PC1.1 0x009F2F50 PC1.0 0x009E18D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368F0 XB1.2.1 ? PC1.2 0x00B368F0 PC1.1 0x00AF5D68 PC1.0 0x00ADCF10 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversation("fAISocialRadiusToTriggerConversation", 2e+03f);
// INIT PC1.2.1 0x009E6F30 XB1.2.1 0x829E8918 PC1.2 0x009E6C50 PC1.1 0x009B52C0 PC1.0 0x009A7220 XB1.0 ?.
// DEST PC1.2.1 0x00A1D910 XB1.2.1 0x82A1A560 PC1.2 0x00A1D630 PC1.1 0x009F2F60 PC1.0 0x009E18E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B368F8 XB1.2.1 ? PC1.2 0x00B368F8 PC1.1 0x00AF5C90 PC1.0 0x00ADCE78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversationInterior("fAISocialRadiusToTriggerConversationInterior", 5e+02f);
// INIT PC1.2.1 0x009E6F60 XB1.2.1 0x829E8958 PC1.2 0x009E6C80 PC1.1 0x009B52E0 PC1.0 0x009A7240 XB1.0 ?.
// DEST PC1.2.1 0x00A1D920 XB1.2.1 0x82A1A570 PC1.2 0x00A1D640 PC1.1 0x009F2F70 PC1.0 0x009E18F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36900 XB1.2.1 ? PC1.2 0x00B36900 PC1.1 0x00AF5B00 PC1.0 0x00ADCED8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAISocialchanceForConversation("fAISocialchanceForConversation", 6e+01f);
// INIT PC1.2.1 0x009E6F90 XB1.2.1 0x829E8998 PC1.2 0x009E6CB0 PC1.1 0x009B5300 PC1.0 0x009A7260 XB1.0 ?.
// DEST PC1.2.1 0x00A1D930 XB1.2.1 0x82A1A580 PC1.2 0x00A1D650 PC1.1 0x009F2F80 PC1.0 0x009E1900 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36908 XB1.2.1 ? PC1.2 0x00B36908 PC1.1 0x00AF5A74 PC1.0 0x00ADCCD0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAISocialchanceForConversationInterior("fAISocialchanceForConversationInterior", 25.0f);
// INIT PC1.2.1 0x009E6FC0 XB1.2.1 0x829E89D8 PC1.2 0x009E6CE0 PC1.1 0x009B5320 PC1.0 0x009A7280 XB1.0 ?.
// DEST PC1.2.1 0x00A1D940 XB1.2.1 0x82A1A590 PC1.2 0x00A1D660 PC1.1 0x009F2F90 PC1.0 0x009E1910 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36910 XB1.2.1 ? PC1.2 0x00B36910 PC1.1 0x00AF5CE0 PC1.0 0x00ADCE00 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIRadiusToRunDetectionExterior("fAIRadiusToRunDetectionExterior", 2e+03f);
// INIT PC1.2.1 0x009E6FF0 XB1.2.1 0x829E8A18 PC1.2 0x009E6D10 PC1.1 0x009B5340 PC1.0 0x009A72A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D950 XB1.2.1 0x82A1A5A0 PC1.2 0x00A1D670 PC1.1 0x009F2FA0 PC1.0 0x009E1920 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36918 XB1.2.1 ? PC1.2 0x00B36918 PC1.1 0x00AF5B94 PC1.0 0x00ADCBB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIRadiusToRunDetectionInterior("fAIRadiusToRunDetectionInterior", 8e+02f);
// INIT PC1.2.1 0x009E7020 XB1.2.1 0x829E8A58 PC1.2 0x009E6D40 PC1.1 0x009B5360 PC1.0 0x009A72C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D960 XB1.2.1 0x82A1A5B0 PC1.2 0x00A1D680 PC1.1 0x009F2FB0 PC1.0 0x009E1930 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36920 XB1.2.1 ? PC1.2 0x00B36920 PC1.1 0x00AF5EAC PC1.0 0x00ADCC20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAISpectatorCommentTimer("fAISpectatorCommentTimer", 2e+01f);
// INIT PC1.2.1 0x009E7050 XB1.2.1 0x829E8A98 PC1.2 0x009E6D70 PC1.1 0x009B5380 PC1.0 0x009A72E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D970 XB1.2.1 0x82A1A5C0 PC1.2 0x00A1D690 PC1.1 0x009F2FC0 PC1.0 0x009E1940 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36928 XB1.2.1 ? PC1.2 0x00B36928 PC1.1 0x00AF59C8 PC1.0 0x00ADCBE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDetectionCommentTimer("fDetectionCommentTimer", 2e+01f);
// INIT PC1.2.1 0x009E7080 XB1.2.1 0x829E8AD8 PC1.2 0x009E6DA0 PC1.1 0x009B53A0 PC1.0 0x009A7300 XB1.0 ?.
// DEST PC1.2.1 0x00A1D980 XB1.2.1 0x82A1A5D0 PC1.2 0x00A1D6A0 PC1.1 0x009F2FD0 PC1.0 0x009E1950 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36930 XB1.2.1 ? PC1.2 0x00B36930 PC1.1 0x00AF5BF0 PC1.0 0x00ADD0E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDistancetoPlayerforConversations("fDistancetoPlayerforConversations", 3e+03f);
// INIT PC1.2.1 0x009E70B0 XB1.2.1 0x829E8B18 PC1.2 0x009E6DD0 PC1.1 0x009B53C0 PC1.0 0x009A7320 XB1.0 ?.
// DEST PC1.2.1 0x00A1D990 XB1.2.1 0x82A1A5E0 PC1.2 0x00A1D6B0 PC1.1 0x009F2FE0 PC1.0 0x009E1960 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36938 XB1.2.1 ? PC1.2 0x00B36938 PC1.1 0x00AF5CC0 PC1.0 0x00ADCE68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iDistancetoAttackedTarget("iDistancetoAttackedTarget", 384);
// INIT PC1.2.1 0x009E70D0 XB1.2.1 0x829E8B58 PC1.2 0x009E6DF0 PC1.1 0x009B53E0 PC1.0 0x009A7340 XB1.0 ?.
// DEST PC1.2.1 0x00A1D9A0 XB1.2.1 0x82A1A5F0 PC1.2 0x00A1D6C0 PC1.1 0x009F2FF0 PC1.0 0x009E1970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36940 XB1.2.1 ? PC1.2 0x00B36940 PC1.1 0x00AF5998 PC1.0 0x00ADCBA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fIdleChatterCommentTimer("fIdleChatterCommentTimer", 5.0f);
// INIT PC1.2.1 0x009E7100 XB1.2.1 0x829E8B98 PC1.2 0x009E6E20 PC1.1 0x009B5400 PC1.0 0x009A7360 XB1.0 ?.
// DEST PC1.2.1 0x00A1D9B0 XB1.2.1 0x82A1A600 PC1.2 0x00A1D6D0 PC1.1 0x009F3000 PC1.0 0x009E1980 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36948 XB1.2.1 ? PC1.2 0x00B36948 PC1.1 0x00AF5CA0 PC1.0 0x00ADCE90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDistanceProjectileExplosionDetection("fDistanceProjectileExplosionDetection", 4e+02f);
// INIT PC1.2.1 0x009E7130 XB1.2.1 0x829E8BD8 PC1.2 0x009E6E50 PC1.1 0x009B5420 PC1.0 0x009A7380 XB1.0 ?.
// DEST PC1.2.1 0x00A1D9C0 XB1.2.1 0x82A1A610 PC1.2 0x00A1D6E0 PC1.1 0x009F3010 PC1.0 0x009E1990 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36950 XB1.2.1 ? PC1.2 0x00B36950 PC1.1 0x00AF5B64 PC1.0 0x00ADCDF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickPocketActorSkillBase("fPickPocketActorSkillBase", 0.0f);
// INIT PC1.2.1 0x009E7160 XB1.2.1 0x829E8C18 PC1.2 0x009E6E80 PC1.1 0x009B5440 PC1.0 0x009A73A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D9D0 XB1.2.1 0x82A1A620 PC1.2 0x00A1D6F0 PC1.1 0x009F3020 PC1.0 0x009E19A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36958 XB1.2.1 ? PC1.2 0x00B36958 PC1.1 0x00AF5D28 PC1.0 0x00ADCEC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickPocketActorSkillMult("fPickPocketActorSkillMult", 1.0f);
// INIT PC1.2.1 0x009E7190 XB1.2.1 0x829E8C58 PC1.2 0x009E6EB0 PC1.1 0x009B5460 PC1.0 0x009A73C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D9E0 XB1.2.1 0x82A1A630 PC1.2 0x00A1D700 PC1.1 0x009F3030 PC1.0 0x009E19B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36960 XB1.2.1 ? PC1.2 0x00B36960 PC1.1 0x00AF5F7C PC1.0 0x00ADD038 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickPocketTargetSkillBase("fPickPocketTargetSkillBase", 0.0f);
// INIT PC1.2.1 0x009E71C0 XB1.2.1 0x829E8C98 PC1.2 0x009E6EE0 PC1.1 0x009B5480 PC1.0 0x009A73E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D9F0 XB1.2.1 0x82A1A640 PC1.2 0x00A1D710 PC1.1 0x009F3040 PC1.0 0x009E19C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36968 XB1.2.1 ? PC1.2 0x00B36968 PC1.1 0x00AF5F8C PC1.0 0x00ADD100 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickPocketTargetSkillMult("fPickPocketTargetSkillMult", -1.0f);
// INIT PC1.2.1 0x009E71F0 XB1.2.1 0x829E8CD8 PC1.2 0x009E6F10 PC1.1 0x009B54A0 PC1.0 0x009A7400 XB1.0 ?.
// DEST PC1.2.1 0x00A1DA00 XB1.2.1 0x82A1A650 PC1.2 0x00A1D720 PC1.1 0x009F3050 PC1.0 0x009E19D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36970 XB1.2.1 ? PC1.2 0x00B36970 PC1.1 0x00AF5D48 PC1.0 0x00ADCD00 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickPocketAmountBase("fPickPocketAmountBase", 0.0f);
// INIT PC1.2.1 0x009E7220 XB1.2.1 0x829E8D18 PC1.2 0x009E6F40 PC1.1 0x009B54C0 PC1.0 0x009A7420 XB1.0 ?.
// DEST PC1.2.1 0x00A1DA10 XB1.2.1 0x82A1A660 PC1.2 0x00A1D730 PC1.1 0x009F3060 PC1.0 0x009E19E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36978 XB1.2.1 ? PC1.2 0x00B36978 PC1.1 0x00AF5CF8 PC1.0 0x00ADD148 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickPocketAmountMult("fPickPocketAmountMult", -3.0f);
// INIT PC1.2.1 0x009E7250 XB1.2.1 0x829E8D58 PC1.2 0x009E6F70 PC1.1 0x009B54E0 PC1.0 0x009A7440 XB1.0 ?.
// DEST PC1.2.1 0x00A1DA20 XB1.2.1 0x82A1A670 PC1.2 0x00A1D740 PC1.1 0x009F3070 PC1.0 0x009E19F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36980 XB1.2.1 ? PC1.2 0x00B36980 PC1.1 0x00AF59D8 PC1.0 0x00ADCC78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIEnergyLevelBase("fAIEnergyLevelBase", 0.0f);
// INIT PC1.2.1 0x009E7280 XB1.2.1 0x829E8D98 PC1.2 0x009E6FA0 PC1.1 0x009B5500 PC1.0 0x009A7460 XB1.0 ?.
// DEST PC1.2.1 0x00A1DA30 XB1.2.1 0x82A1A680 PC1.2 0x00A1D750 PC1.1 0x009F3080 PC1.0 0x009E1A00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36988 XB1.2.1 ? PC1.2 0x00B36988 PC1.1 0x00AF5E08 PC1.0 0x00ADCEF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIEnergyLevelMult("fAIEngergyLevelMult", 1.0f);
// INIT PC1.2.1 0x009E72B0 XB1.2.1 0x829E8DD8 PC1.2 0x009E6FD0 PC1.1 0x009B5520 PC1.0 0x009A7480 XB1.0 ?.
// DEST PC1.2.1 0x00A1DA40 XB1.2.1 0x82A1A690 PC1.2 0x00A1D760 PC1.1 0x009F3090 PC1.0 0x009E1A10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36990 XB1.2.1 ? PC1.2 0x00B36990 PC1.1 0x00AF5E38 PC1.0 0x00ADCFF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIMaxWanderTime("fAIMaxWanderTime", 1e+02f);
// INIT PC1.2.1 0x009E72E0 XB1.2.1 0x829E8E18 PC1.2 0x009E7000 PC1.1 0x009B5540 PC1.0 0x009A74A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DA50 XB1.2.1 0x82A1A6A0 PC1.2 0x00A1D770 PC1.1 0x009F30A0 PC1.0 0x009E1A20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36998 XB1.2.1 ? PC1.2 0x00B36998 PC1.1 0x00AF5E80 PC1.0 0x00ADD028 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIIdleWaitTime("fAIIdleWaitTime", 0.0f);
// INIT PC1.2.1 0x009E7310 XB1.2.1 0x829E8E58 PC1.2 0x009E7030 PC1.1 0x009B5560 PC1.0 0x009A74C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DA60 XB1.2.1 0x82A1A6B0 PC1.2 0x00A1D780 PC1.1 0x009F30B0 PC1.0 0x009E1A30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369A0 XB1.2.1 ? PC1.2 0x00B369A0 PC1.1 0x00AF59C0 PC1.0 0x00ADCD18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickPocketMinChance("fPickPocketMinChance", 5.0f);
// INIT PC1.2.1 0x009E7340 XB1.2.1 0x829E8E98 PC1.2 0x009E7060 PC1.1 0x009B5580 PC1.0 0x009A74E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DA70 XB1.2.1 0x82A1A6C0 PC1.2 0x00A1D790 PC1.1 0x009F30C0 PC1.0 0x009E1A40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369A8 XB1.2.1 ? PC1.2 0x00B369A8 PC1.1 0x00AF5F3C PC1.0 0x00ADCF90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickPocketMaxChance("fPickPocketMaxChance", 75.0f);
// INIT PC1.2.1 0x009E7370 XB1.2.1 0x829E8ED8 PC1.2 0x009E7090 PC1.1 0x009B55A0 PC1.0 0x009A7500 XB1.0 ?.
// DEST PC1.2.1 0x00A1DA80 XB1.2.1 0x82A1A6D0 PC1.2 0x00A1D7A0 PC1.1 0x009F30D0 PC1.0 0x009E1A50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369B0 XB1.2.1 ? PC1.2 0x00B369B0 PC1.1 0x00AF5E58 PC1.0 0x00ADD008 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickNumBase("fPickNumBase", 1.0f);
// INIT PC1.2.1 0x009E73A0 XB1.2.1 0x829E8F18 PC1.2 0x009E70C0 PC1.1 0x009B55C0 PC1.0 0x009A7520 XB1.0 ?.
// DEST PC1.2.1 0x00A1DA90 XB1.2.1 0x82A1A6E0 PC1.2 0x00A1D7B0 PC1.1 0x009F30E0 PC1.0 0x009E1A60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369B8 XB1.2.1 ? PC1.2 0x00B369B8 PC1.1 0x00AF5E18 PC1.0 0x00ADCFD0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickNumMult("fPickNumMult", 0.1f);
// INIT PC1.2.1 0x009E73D0 XB1.2.1 0x829E8F58 PC1.2 0x009E70F0 PC1.1 0x009B55E0 PC1.0 0x009A7540 XB1.0 ?.
// DEST PC1.2.1 0x00A1DAA0 XB1.2.1 0x82A1A6F0 PC1.2 0x00A1D7C0 PC1.1 0x009F30F0 PC1.0 0x009E1A70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369C0 XB1.2.1 ? PC1.2 0x00B369C0 PC1.1 0x00AF5B20 PC1.0 0x00ADD140 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickSpring1("fPickSpring1", 5.0f);
// INIT PC1.2.1 0x009E7400 XB1.2.1 0x829E8F98 PC1.2 0x009E7120 PC1.1 0x009B5600 PC1.0 0x009A7560 XB1.0 ?.
// DEST PC1.2.1 0x00A1DAB0 XB1.2.1 0x82A1A700 PC1.2 0x00A1D7D0 PC1.1 0x009F3100 PC1.0 0x009E1A80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369C8 XB1.2.1 ? PC1.2 0x00B369C8 PC1.1 0x00AF5D00 PC1.0 0x00ADD058 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickSpring2("fPickSpring2", 4.0f);
// INIT PC1.2.1 0x009E7430 XB1.2.1 0x829E8FD8 PC1.2 0x009E7150 PC1.1 0x009B5620 PC1.0 0x009A7580 XB1.0 ?.
// DEST PC1.2.1 0x00A1DAC0 XB1.2.1 0x82A1A710 PC1.2 0x00A1D7E0 PC1.1 0x009F3110 PC1.0 0x009E1A90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369D0 XB1.2.1 ? PC1.2 0x00B369D0 PC1.1 0x00AF5ADC PC1.0 0x00ADCCB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickSpring3("fPickSpring3", 3.0f);
// INIT PC1.2.1 0x009E7460 XB1.2.1 0x829E9018 PC1.2 0x009E7180 PC1.1 0x009B5640 PC1.0 0x009A75A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DAD0 XB1.2.1 0x82A1A720 PC1.2 0x00A1D7F0 PC1.1 0x009F3120 PC1.0 0x009E1AA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369D8 XB1.2.1 ? PC1.2 0x00B369D8 PC1.1 0x00AF5A6C PC1.0 0x00ADCB98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickSpring4("fPickSpring4", 2.0f);
// INIT PC1.2.1 0x009E7490 XB1.2.1 0x829E9058 PC1.2 0x009E71B0 PC1.1 0x009B5660 PC1.0 0x009A75C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DAE0 XB1.2.1 0x82A1A730 PC1.2 0x00A1D800 PC1.1 0x009F3130 PC1.0 0x009E1AB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369E0 XB1.2.1 ? PC1.2 0x00B369E0 PC1.1 0x00AF5CF0 PC1.0 0x00ADCEA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickSpring5("fPickSpring5", 1.0f);
// INIT PC1.2.1 0x009E74C0 XB1.2.1 0x829E9098 PC1.2 0x009E71E0 PC1.1 0x009B5680 PC1.0 0x009A75E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DAF0 XB1.2.1 0x82A1A740 PC1.2 0x00A1D810 PC1.1 0x009F3140 PC1.0 0x009E1AC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369E8 XB1.2.1 ? PC1.2 0x00B369E8 PC1.1 0x00AF5DB0 PC1.0 0x00ADCF60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickLevelBase("fPickLevelBase", 0.0f);
// INIT PC1.2.1 0x009E74F0 XB1.2.1 0x829E90D8 PC1.2 0x009E7210 PC1.1 0x009B56A0 PC1.0 0x009A7600 XB1.0 ?.
// DEST PC1.2.1 0x00A1DB00 XB1.2.1 0x82A1A750 PC1.2 0x00A1D820 PC1.1 0x009F3150 PC1.0 0x009E1AD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369F0 XB1.2.1 ? PC1.2 0x00B369F0 PC1.1 0x00AF5AA0 PC1.0 0x00ADCE40 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPickLevelMult("fPickLevelMult", 0.0f);
// INIT PC1.2.1 0x009E7520 XB1.2.1 0x829E9118 PC1.2 0x009E7240 PC1.1 0x009B56C0 PC1.0 0x009A7620 XB1.0 ?.
// DEST PC1.2.1 0x00A1DB10 XB1.2.1 0x82A1A760 PC1.2 0x00A1D830 PC1.1 0x009F3160 PC1.0 0x009E1AE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B369F8 XB1.2.1 ? PC1.2 0x00B369F8 PC1.1 0x00AF5B30 PC1.0 0x00ADCCF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLockSkillBase("fLockSkillBase", 0.0f);
// INIT PC1.2.1 0x009E7550 XB1.2.1 0x829E9158 PC1.2 0x009E7270 PC1.1 0x009B56E0 PC1.0 0x009A7640 XB1.0 ?.
// DEST PC1.2.1 0x00A1DB20 XB1.2.1 0x82A1A770 PC1.2 0x00A1D840 PC1.1 0x009F3170 PC1.0 0x009E1AF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A00 XB1.2.1 ? PC1.2 0x00B36A00 PC1.1 0x00AF5D20 PC1.0 0x00ADCCA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLockSkillMult("fLockSkillMult", 1.0f);
// INIT PC1.2.1 0x009E7580 XB1.2.1 0x829E9198 PC1.2 0x009E72A0 PC1.1 0x009B5700 PC1.0 0x009A7660 XB1.0 ?.
// DEST PC1.2.1 0x00A1DB30 XB1.2.1 0x82A1A780 PC1.2 0x00A1D850 PC1.1 0x009F3180 PC1.0 0x009E1B00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A08 XB1.2.1 ? PC1.2 0x00B36A08 PC1.1 0x00AF5CD8 PC1.0 0x00ADD120 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLockLevelBase("fLockLevelBase", 0.0f);
// INIT PC1.2.1 0x009E75B0 XB1.2.1 0x829E91D8 PC1.2 0x009E72D0 PC1.1 0x009B5720 PC1.0 0x009A7680 XB1.0 ?.
// DEST PC1.2.1 0x00A1DB40 XB1.2.1 0x82A1A790 PC1.2 0x00A1D860 PC1.1 0x009F3190 PC1.0 0x009E1B10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A10 XB1.2.1 ? PC1.2 0x00B36A10 PC1.1 0x00AF5E60 PC1.0 0x00ADD110 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLockLevelMult("fLockLevelMult", -1.0f);
// INIT PC1.2.1 0x009E75E0 XB1.2.1 0x829E9218 PC1.2 0x009E7300 PC1.1 0x009B5740 PC1.0 0x009A76A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DB50 XB1.2.1 0x82A1A7A0 PC1.2 0x00A1D870 PC1.1 0x009F31A0 PC1.0 0x009E1B20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A18 XB1.2.1 ? PC1.2 0x00B36A18 PC1.1 0x00AF5DD8 PC1.0 0x00ADCC38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLockPickQualityBase("fLockPickQualityBase", 1.0f);
// INIT PC1.2.1 0x009E7610 XB1.2.1 0x829E9258 PC1.2 0x009E7330 PC1.1 0x009B5760 PC1.0 0x009A76C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DB60 XB1.2.1 0x82A1A7B0 PC1.2 0x00A1D880 PC1.1 0x009F31B0 PC1.0 0x009E1B30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A20 XB1.2.1 ? PC1.2 0x00B36A20 PC1.1 0x00AF5970 PC1.0 0x00ADCF70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLockPickQualityMult("fLockPickQualityMult", 0.02f);
// INIT PC1.2.1 0x009E7640 XB1.2.1 0x829E9298 PC1.2 0x009E7360 PC1.1 0x009B5780 PC1.0 0x009A76E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DB70 XB1.2.1 0x82A1A7C0 PC1.2 0x00A1D890 PC1.1 0x009F31C0 PC1.0 0x009E1B40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A28 XB1.2.1 ? PC1.2 0x00B36A28 PC1.1 0x00AF5A84 PC1.0 0x00ADCC58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLockPickBreakBase("fLockPickBreakBase", 0.05f);
// INIT PC1.2.1 0x009E7670 XB1.2.1 0x829E92D8 PC1.2 0x009E7390 PC1.1 0x009B57A0 PC1.0 0x009A7700 XB1.0 ?.
// DEST PC1.2.1 0x00A1DB80 XB1.2.1 0x82A1A7D0 PC1.2 0x00A1D8A0 PC1.1 0x009F31D0 PC1.0 0x009E1B50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A30 XB1.2.1 ? PC1.2 0x00B36A30 PC1.1 0x00AF5AE8 PC1.0 0x00ADCCC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLockPickBreakMult("fLockPickBreakMult", -0.001f);
// INIT PC1.2.1 0x009E76A0 XB1.2.1 0x829E9318 PC1.2 0x009E73C0 PC1.1 0x009B57C0 PC1.0 0x009A7720 XB1.0 ?.
// DEST PC1.2.1 0x00A1DB90 XB1.2.1 0x82A1A7E0 PC1.2 0x00A1D8B0 PC1.1 0x009F31E0 PC1.0 0x009E1B60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A38 XB1.2.1 ? PC1.2 0x00B36A38 PC1.1 0x00AF5DB8 PC1.0 0x00ADCDA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLockTrapGoOffBase("fLockTrapGoOffBase", 0.02f);
// INIT PC1.2.1 0x009E76D0 XB1.2.1 0x829E9358 PC1.2 0x009E73F0 PC1.1 0x009B57E0 PC1.0 0x009A7740 XB1.0 ?.
// DEST PC1.2.1 0x00A1DBA0 XB1.2.1 0x82A1A7F0 PC1.2 0x00A1D8C0 PC1.1 0x009F31F0 PC1.0 0x009E1B70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A40 XB1.2.1 ? PC1.2 0x00B36A40 PC1.1 0x00AF5D08 PC1.0 0x00ADCE70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLockTrapGoOffMult("fLockTrapGoOffMult", -0.002f);
// INIT PC1.2.1 0x009E7700 XB1.2.1 0x829E9398 PC1.2 0x009E7420 PC1.1 0x009B5800 PC1.0 0x009A7760 XB1.0 ?.
// DEST PC1.2.1 0x00A1DBB0 XB1.2.1 0x82A1A800 PC1.2 0x00A1D8D0 PC1.1 0x009F3200 PC1.0 0x009E1B80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A48 XB1.2.1 ? PC1.2 0x00B36A48 PC1.1 0x00AF59F0 PC1.0 0x00ADCF38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAlertAgressionMin("iAlertAgressionMin", 50);
// INIT PC1.2.1 0x009E7720 XB1.2.1 0x829E93D8 PC1.2 0x009E7440 PC1.1 0x009B5820 PC1.0 0x009A7780 XB1.0 ?.
// DEST PC1.2.1 0x00A1DBC0 XB1.2.1 0x82A1A810 PC1.2 0x00A1D8E0 PC1.1 0x009F3210 PC1.0 0x009E1B90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A50 XB1.2.1 0x82A71A1C PC1.2 0x00B36A50 PC1.1 0x00AF5F54 PC1.0 0x00ADCCB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCrimeAlarmRecDistance("iCrimeAlarmRecDistance", 10000);
// INIT PC1.2.1 0x009E7740 XB1.2.1 0x829E9418 PC1.2 0x009E7460 PC1.1 0x009B5840 PC1.0 0x009A77A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DBD0 XB1.2.1 0x82A1A820 PC1.2 0x00A1D8F0 PC1.1 0x009F3220 PC1.0 0x009E1BA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A58 XB1.2.1 ? PC1.2 0x00B36A58 PC1.1 0x00AF5EA0 PC1.0 0x00ADD048 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCrimeAlarmRespMult("fCrimeAlarmRespMult", 1.7f);
// INIT PC1.2.1 0x009E7770 XB1.2.1 0x829E9458 PC1.2 0x009E7490 PC1.1 0x009B5860 PC1.0 0x009A77C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DBE0 XB1.2.1 0x82A1A830 PC1.2 0x00A1D900 PC1.1 0x009F3230 PC1.0 0x009E1BB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A60 XB1.2.1 ? PC1.2 0x00B36A60 PC1.1 0x00AF5C38 PC1.0 0x00ADCE28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCrimeGoldAttackMin("iCrimeGoldAttackMin", 1000);
// INIT PC1.2.1 0x009E7790 XB1.2.1 0x829E9498 PC1.2 0x009E74B0 PC1.1 0x009B5880 PC1.0 0x009A77E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DBF0 XB1.2.1 0x82A1A840 PC1.2 0x00A1D910 PC1.1 0x009F3240 PC1.0 0x009E1BC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A68 XB1.2.1 ? PC1.2 0x00B36A68 PC1.1 0x00AF5ED4 PC1.0 0x00ADCFB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fInfamyBountyMod("fInfamyBountyMod", 2e+03f);
// INIT PC1.2.1 0x009E77C0 XB1.2.1 0x829E94D8 PC1.2 0x009E74E0 PC1.1 0x009B58A0 PC1.0 0x009A7800 XB1.0 ?.
// DEST PC1.2.1 0x00A1DC00 XB1.2.1 0x82A1A850 PC1.2 0x00A1D920 PC1.1 0x009F3250 PC1.0 0x009E1BD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A70 XB1.2.1 0x82A71A3C PC1.2 0x00B36A70 PC1.1 0x00AF5D50 PC1.0 0x00ADCC30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iNumberGuardsCrimeResponse("iNumberGuardsCrimeResponse", 4);
// INIT PC1.2.1 0x009E77E0 XB1.2.1 0x829E9518 PC1.2 0x009E7500 PC1.1 0x009B58C0 PC1.0 0x009A7820 XB1.0 ?.
// DEST PC1.2.1 0x00A1DC10 XB1.2.1 0x82A1A860 PC1.2 0x00A1D930 PC1.1 0x009F3260 PC1.0 0x009E1BE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A78 XB1.2.1 ? PC1.2 0x00B36A78 PC1.1 0x00AF5ACC PC1.0 0x00ADCFC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iNumberActorsInCombatPlayer("iNumberActorsInCombatPlayer", 20);
// INIT PC1.2.1 0x009E7800 XB1.2.1 0x829E9558 PC1.2 0x009E7520 PC1.1 0x009B58E0 PC1.0 0x009A7840 XB1.0 ?.
// DEST PC1.2.1 0x00A1DC20 XB1.2.1 0x82A1A870 PC1.2 0x00A1D940 PC1.1 0x009F3270 PC1.0 0x009E1BF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A80 XB1.2.1 0x82A71A4C PC1.2 0x00B36A80 PC1.1 0x00AF5E68 PC1.0 0x00ADCCD8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer("iNumberActorsAllowedToFollowPlayer", 6);
// INIT PC1.2.1 0x009E7820 XB1.2.1 0x829E9598 PC1.2 0x009E7540 PC1.1 0x009B5900 PC1.0 0x009A7860 XB1.0 ?.
// DEST PC1.2.1 0x00A1DC30 XB1.2.1 0x82A1A880 PC1.2 0x00A1D950 PC1.1 0x009F3280 PC1.0 0x009E1C00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A88 XB1.2.1 ? PC1.2 0x00B36A88 PC1.1 0x00AF5D80 PC1.0 0x00ADCF20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath("fAIMoveDistanceToRecalcFollowPath", 3e+02f);
// INIT PC1.2.1 0x009E7850 XB1.2.1 0x829E95D8 PC1.2 0x009E7570 PC1.1 0x009B5920 PC1.0 0x009A7880 XB1.0 ?.
// DEST PC1.2.1 0x00A1DC40 XB1.2.1 0x82A1A890 PC1.2 0x00A1D960 PC1.1 0x009F3290 PC1.0 0x009E1C10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A90 XB1.2.1 ? PC1.2 0x00B36A90 PC1.1 0x00AF5C44 PC1.0 0x00ADCE60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIPursueDistanceLineOfSight("fAIPursueDistanceLineOfSight", 2.5e+03f);
// INIT PC1.2.1 0x009E7880 XB1.2.1 0x829E9618 PC1.2 0x009E75A0 PC1.1 0x009B5940 PC1.0 0x009A78A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DC50 XB1.2.1 0x82A1A8A0 PC1.2 0x00A1D970 PC1.1 0x009F32A0 PC1.0 0x009E1C20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36A98 XB1.2.1 ? PC1.2 0x00B36A98 PC1.1 0x00AF5BE8 PC1.0 0x00ADCDD0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior("fAIEscortWaitDistanceExterior", 2.0f);
// INIT PC1.2.1 0x009E78B0 XB1.2.1 0x829E9658 PC1.2 0x009E75D0 PC1.1 0x009B5960 PC1.0 0x009A78C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DC60 XB1.2.1 0x82A1A8B0 PC1.2 0x00A1D980 PC1.1 0x009F32B0 PC1.0 0x009E1C30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AA0 XB1.2.1 ? PC1.2 0x00B36AA0 PC1.1 0x00AF5C98 PC1.0 0x00ADD098 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior("fAIEscortWaitDistanceInterior", 512.0f);
// INIT PC1.2.1 0x009E78E0 XB1.2.1 0x829E9698 PC1.2 0x009E7600 PC1.1 0x009B5980 PC1.0 0x009A78E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DC70 XB1.2.1 0x82A1A8C0 PC1.2 0x00A1D990 PC1.1 0x009F32C0 PC1.0 0x009E1C40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AA8 XB1.2.1 ? PC1.2 0x00B36AA8 PC1.1 0x00AF5FBC PC1.0 0x00ADD068 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAItalktosameNPCtimer("fAItalktosameNPCtimer", 1.2e+02f);
// INIT PC1.2.1 0x009E7910 XB1.2.1 0x829E96D8 PC1.2 0x009E7630 PC1.1 0x009B59A0 PC1.0 0x009A7900 XB1.0 ?.
// DEST PC1.2.1 0x00A1DC80 XB1.2.1 0x82A1A8D0 PC1.2 0x00A1D9A0 PC1.1 0x009F32D0 PC1.0 0x009E1C50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AB0 XB1.2.1 ? PC1.2 0x00B36AB0 PC1.1 0x00AF5E78 PC1.0 0x00ADD040 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAItalktoNPCtimer("fAItalktoNPCtimer", 6e+01f);
// INIT PC1.2.1 0x009E7940 XB1.2.1 0x829E9718 PC1.2 0x009E7660 PC1.1 0x009B59C0 PC1.0 0x009A7920 XB1.0 ?.
// DEST PC1.2.1 0x00A1DC90 XB1.2.1 0x82A1A8E0 PC1.2 0x00A1D9B0 PC1.1 0x009F32E0 PC1.0 0x009E1C60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AB8 XB1.2.1 ? PC1.2 0x00B36AB8 PC1.1 0x00AF5B10 PC1.0 0x00ADCE10 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC("fAIMaxHeadTrackDistanceFromPC", 2e+03f);
// INIT PC1.2.1 0x009E7970 XB1.2.1 0x829E9758 PC1.2 0x009E7690 PC1.1 0x009B59E0 PC1.0 0x009A7940 XB1.0 ?.
// DEST PC1.2.1 0x00A1DCA0 XB1.2.1 0x82A1A8F0 PC1.2 0x00A1D9C0 PC1.1 0x009F32F0 PC1.0 0x009E1C70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AC0 XB1.2.1 ? PC1.2 0x00B36AC0 PC1.1 0x00AF5D70 PC1.0 0x00ADCF18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIMaxHeadTrackDistance("fAIMaxHeadTrackDistance", 4e+02f);
// INIT PC1.2.1 0x009E79A0 XB1.2.1 0x829E9798 PC1.2 0x009E76C0 PC1.1 0x009B5A00 PC1.0 0x009A7960 XB1.0 ?.
// DEST PC1.2.1 0x00A1DCB0 XB1.2.1 0x82A1A900 PC1.2 0x00A1D9D0 PC1.1 0x009F3300 PC1.0 0x009E1C80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AC8 XB1.2.1 ? PC1.2 0x00B36AC8 PC1.1 0x00AF5A44 PC1.0 0x00ADCDB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIBestHeadTrackDistance("fAIBestHeadTrackDistance", 5e+02f);
// INIT PC1.2.1 0x009E79D0 XB1.2.1 0x829E97D8 PC1.2 0x009E76F0 PC1.1 0x009B5A20 PC1.0 0x009A7980 XB1.0 ?.
// DEST PC1.2.1 0x00A1DCC0 XB1.2.1 0x82A1A910 PC1.2 0x00A1D9E0 PC1.1 0x009F3310 PC1.0 0x009E1C90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AD0 XB1.2.1 ? PC1.2 0x00B36AD0 PC1.1 0x00AF5D60 PC1.0 0x00ADCF08 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIInteriorHeadTrackMult("fAIInteriorHeadTrackMult", 0.5f);
// INIT PC1.2.1 0x009E7A00 XB1.2.1 0x829E9818 PC1.2 0x009E7720 PC1.1 0x009B5A40 PC1.0 0x009A79A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DCD0 XB1.2.1 0x82A1A920 PC1.2 0x00A1D9F0 PC1.1 0x009F3320 PC1.0 0x009E1CA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AD8 XB1.2.1 ? PC1.2 0x00B36AD8 PC1.1 0x00AF5A60 PC1.0 0x00ADCC90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIMinGreetingDistance("fAIMinGreetingDistance", 1.5e+02f);
// INIT PC1.2.1 0x009E7A30 XB1.2.1 0x829E9858 PC1.2 0x009E7750 PC1.1 0x009B5A60 PC1.0 0x009A79C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DCE0 XB1.2.1 0x82A1A930 PC1.2 0x00A1DA00 PC1.1 0x009F3330 PC1.0 0x009E1CB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AE0 XB1.2.1 ? PC1.2 0x00B36AE0 PC1.1 0x00AF5D10 PC1.0 0x00ADD138 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIMaxSmileDistance("fAIMaxSmileDistance", 2e+02f);
// INIT PC1.2.1 0x009E7A60 XB1.2.1 0x829E9898 PC1.2 0x009E7780 PC1.1 0x009B5A80 PC1.0 0x009A79E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DCF0 XB1.2.1 0x82A1A940 PC1.2 0x00A1DA10 PC1.1 0x009F3340 PC1.0 0x009E1CC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AE8 XB1.2.1 ? PC1.2 0x00B36AE8 PC1.1 0x00AF5B9C PC1.0 0x00ADCD70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIGreetingTimer("fAIGreetingTimer", 2e+01f);
// INIT PC1.2.1 0x009E7A90 XB1.2.1 0x829E98D8 PC1.2 0x009E77B0 PC1.1 0x009B5AA0 PC1.0 0x009A7A00 XB1.0 ?.
// DEST PC1.2.1 0x00A1DD00 XB1.2.1 0x82A1A950 PC1.2 0x00A1DA20 PC1.1 0x009F3350 PC1.0 0x009E1CD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AF0 XB1.2.1 ? PC1.2 0x00B36AF0 PC1.1 0x00AF5B44 PC1.0 0x00ADCD10 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDefaultSpeechMult("fAIDefaultSpeechMult", 0.05f);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: 1.0/1.1 listen timer is a flat 10s
// INIT PC1.2.1 0x009E7AC0 XB1.2.1 0x829E9918 PC1.2 0x009E77E0 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A1DD10 XB1.2.1 0x82A1A960 PC1.2 0x00A1DA30 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36AF8 XB1.2.1 ? PC1.2 0x00B36AF8 PC1.1 0x00AF5CB8 PC1.0 0x00ADCFE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAINPCSpeechMult("fAINPCSpeechMult", 0.05f);
#endif
// INIT PC1.2.1 0x009E7AF0 XB1.2.1 0x829E9958 PC1.2 0x009E7810 PC1.1 0x009CB130 PC1.0 0x009BB4E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DD20 XB1.2.1 0x82A1A970 PC1.2 0x00A1DA40 PC1.1 0x009F98A0 PC1.0 0x009E8220 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B00 XB1.2.1 ? PC1.2 0x00B36B00 PC1.1 0x00AFBE14 PC1.0 0x00AE286C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDialogSpeachDelay("fDialogSpeachDelay", 0.15f);
// INIT PC1.2.1 0x009E7B20 XB1.2.1 0x829E9998 PC1.2 0x009E7840 PC1.1 F0x009B5AC0 PC1.0 F0x009A7A20 XB1.0 ?.
// DEST PC1.2.1 0x00A1DD30 XB1.2.1 0x82A1A980 PC1.2 0x00A1DA50 PC1.1 F0x009F3360 PC1.0 F0x009E1CE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B08 XB1.2.1 ? PC1.2 0x00B36B08 PC1.1 0x00AF5CB8 PC1.0 0x00ADCFE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIExteriorSpectatorDetection("fAIExteriorSpectatorDetection", 1e+03f);
// INIT PC1.2.1 0x009E7B50 XB1.2.1 0x829E99D8 PC1.2 0x009E7870 PC1.1 0x009B5AE0 PC1.0 0x009A7A40 XB1.0 ?.
// DEST PC1.2.1 0x00A1DD40 XB1.2.1 0x82A1A990 PC1.2 0x00A1DA60 PC1.1 0x009F3370 PC1.0 0x009E1CF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B10 XB1.2.1 ? PC1.2 0x00B36B10 PC1.1 0x00AF5DA0 PC1.0 0x00ADCF48 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIExteriorSpectatorDistance("fAIExteriorSpectatorDistance", 4.5e+02f);
// INIT PC1.2.1 0x009E7B80 XB1.2.1 0x829E9A18 PC1.2 0x009E78A0 PC1.1 0x009B5B00 PC1.0 0x009A7A60 XB1.0 ?.
// DEST PC1.2.1 0x00A1DD50 XB1.2.1 0x82A1A9A0 PC1.2 0x00A1DA70 PC1.1 0x009F3380 PC1.0 0x009E1D00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B18 XB1.2.1 ? PC1.2 0x00B36B18 PC1.1 0x00AF5C54 PC1.0 0x00ADD088 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIInteriorSpectatorDetection("fAIInteriorSpectatorDetection", 6e+02f);
// INIT PC1.2.1 0x009E7BB0 XB1.2.1 0x829E9A58 PC1.2 0x009E78D0 PC1.1 0x009B5B20 PC1.0 0x009A7A80 XB1.0 ?.
// DEST PC1.2.1 0x00A1DD60 XB1.2.1 0x82A1A9B0 PC1.2 0x00A1DA80 PC1.1 0x009F3390 PC1.0 0x009E1D10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B20 XB1.2.1 ? PC1.2 0x00B36B20 PC1.1 0x00AF5F5C PC1.0 0x00ADCDA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIInteriorSpectatorDistance("fAIInteriorSpectatorDistance", 2e+02f);
// INIT PC1.2.1 0x009E7BE0 XB1.2.1 0x829E9A98 PC1.2 0x009E7900 PC1.1 0x009B5B40 PC1.0 0x009A7AA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DD70 XB1.2.1 0x82A1A9C0 PC1.2 0x00A1DA90 PC1.1 0x009F33A0 PC1.0 0x009E1D20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B28 XB1.2.1 0x82A71AF4 PC1.2 0x00B36B28 PC1.1 0x00AF5A7C PC1.0 0x00ADD0B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIDistanceRadiusMinLocation("iAIDistanceRadiusMinLocation", 100);
// INIT PC1.2.1 0x009E7C00 XB1.2.1 0x829E9AD8 PC1.2 0x009E7920 PC1.1 0x009B5B60 PC1.0 0x009A7AC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DD80 XB1.2.1 0x82A1A9D0 PC1.2 0x00A1DAA0 PC1.1 0x009F33B0 PC1.0 0x009E1D30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B30 XB1.2.1 ? PC1.2 0x00B36B30 PC1.1 0x00AF5B08 PC1.0 0x00ADCFC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAITrespassWarningTimer("fAITrespassWarningTimer", 1e+01f);
// INIT PC1.2.1 0x009E7C30 XB1.2.1 0x829E9B18 PC1.2 0x009E7950 PC1.1 0x009B5B80 PC1.0 0x009A7AE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DD90 XB1.2.1 0x82A1A9E0 PC1.2 0x00A1DAB0 PC1.1 0x009F33C0 PC1.0 0x009E1D40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B38 XB1.2.1 0x82A71B04 PC1.2 0x00B36B38 PC1.1 0x00AF5AD4 PC1.0 0x00ADCFA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIAwareofPlayerTimer("fAIAwareofPlayerTimer", 1e+01f);
// INIT PC1.2.1 0x009E7C60 XB1.2.1 0x829E9B58 PC1.2 0x009E7980 PC1.1 0x009B5BA0 PC1.0 0x009A7B00 XB1.0 ?.
// DEST PC1.2.1 0x00A1DDA0 XB1.2.1 0x82A1A9F0 PC1.2 0x00A1DAC0 PC1.1 0x009F33D0 PC1.0 0x009E1D50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B40 XB1.2.1 ? PC1.2 0x00B36B40 PC1.1 0x00AF5D88 PC1.0 0x00ADCF28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIConversationExploreTime("fAIConversationExploreTime", 0.25f);
// INIT PC1.2.1 0x009E7C90 XB1.2.1 0x829E9B98 PC1.2 0x009E79B0 PC1.1 0x009B5BC0 PC1.0 0x009A7B20 XB1.0 ?.
// DEST PC1.2.1 0x00A1DDB0 XB1.2.1 0x82A1AA00 PC1.2 0x00A1DAD0 PC1.1 0x009F33E0 PC1.0 0x009E1D60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B48 XB1.2.1 ? PC1.2 0x00B36B48 PC1.1 0x00AF59F8 PC1.0 0x00ADCB88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPowerAttackDelay("fPowerAttackDelay", 0.3f);
// INIT PC1.2.1 0x009E7CC0 XB1.2.1 0x829E9BD8 PC1.2 0x009E79E0 PC1.1 0x009B5BE0 PC1.0 0x009A7B40 XB1.0 ?.
// DEST PC1.2.1 0x00A1DDC0 XB1.2.1 0x82A1AA10 PC1.2 0x00A1DAE0 PC1.1 0x009F33F0 PC1.0 0x009E1D70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B50 XB1.2.1 ? PC1.2 0x00B36B50 PC1.1 0x00AF5E40 PC1.0 0x00ADD000 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeDelay("fVanityModeDelay", 0.5f);
// INIT PC1.2.1 0x009E7CF0 XB1.2.1 0x829E9C18 PC1.2 0x009E7A10 PC1.1 0x009B5C00 PC1.0 0x009A7B60 XB1.0 ?.
// DEST PC1.2.1 0x00A1DDD0 XB1.2.1 0x82A1AA20 PC1.2 0x00A1DAF0 PC1.1 0x009F3400 PC1.0 0x009E1D80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B58 XB1.2.1 ? PC1.2 0x00B36B58 PC1.1 0x00AF5CA8 PC1.0 0x00ADCC28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeWheelMult("fVanityModeWheelMult", 0.1f);
// INIT PC1.2.1 0x009E7D20 XB1.2.1 0x829E9C58 PC1.2 0x009E7A40 PC1.1 0x009B5C20 PC1.0 0x009A7B80 XB1.0 ?.
// DEST PC1.2.1 0x00A1DDE0 XB1.2.1 0x82A1AA30 PC1.2 0x00A1DB00 PC1.1 0x009F3410 PC1.0 0x009E1D90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B60 XB1.2.1 ? PC1.2 0x00B36B60 PC1.1 0x00AF5A94 PC1.0 0x00ADCC70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeWheelMin("fVanityModeWheelMin", 3e+01f);
// INIT PC1.2.1 0x009E7D50 XB1.2.1 0x829E9C98 PC1.2 0x009E7A70 PC1.1 0x009B5C40 PC1.0 0x009A7BA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DDF0 XB1.2.1 0x82A1AA40 PC1.2 0x00A1DB10 PC1.1 0x009F3420 PC1.0 0x009E1DA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B68 XB1.2.1 ? PC1.2 0x00B36B68 PC1.1 0x00AF5F44 PC1.0 0x00ADD0C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeWheelMax("fVanityModeWheelMax", 6e+02f);
// INIT PC1.2.1 0x009E7D80 XB1.2.1 0x829E9CD8 PC1.2 0x009E7AA0 PC1.1 0x009B5C60 PC1.0 0x009A7BC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DE00 XB1.2.1 0x82A1AA50 PC1.2 0x00A1DB20 PC1.1 0x009F3430 PC1.0 0x009E1DB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B70 XB1.2.1 ? PC1.2 0x00B36B70 PC1.1 0x00AF5DF0 PC1.0 0x00ADCD80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeWheelDefault("fVanityModeWheelDefault", 1.5e+02f);
// INIT PC1.2.1 0x009E7DB0 XB1.2.1 0x829E9D18 PC1.2 0x009E7AD0 PC1.1 0x009B5C80 PC1.0 0x009A7BE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DE10 XB1.2.1 0x82A1AA60 PC1.2 0x00A1DB30 PC1.1 0x009F3440 PC1.0 0x009E1DC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B78 XB1.2.1 ? PC1.2 0x00B36B78 PC1.1 0x00AF5E30 PC1.0 0x00ADCD90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeForceDefault("fVanityModeForceDefault", 3e+02f);
// INIT PC1.2.1 0x009E7DE0 XB1.2.1 0x829E9D58 PC1.2 0x009E7B00 PC1.1 0x009B5CA0 PC1.0 0x009A7C00 XB1.0 ?.
// DEST PC1.2.1 0x00A1DE20 XB1.2.1 0x82A1AA70 PC1.2 0x00A1DB40 PC1.1 0x009F3450 PC1.0 0x009E1DD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B80 XB1.2.1 ? PC1.2 0x00B36B80 PC1.1 0x00AF5C10 PC1.0 0x00ADCE08 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeWheelDeadMin("fVanityModeWheelDeadMin", 75.0f);
// INIT PC1.2.1 0x009E7E10 XB1.2.1 0x829E9D98 PC1.2 0x009E7B30 PC1.1 0x009B5CC0 PC1.0 0x009A7C20 XB1.0 ?.
// DEST PC1.2.1 0x00A1DE30 XB1.2.1 0x82A1AA80 PC1.2 0x00A1DB50 PC1.1 0x009F3460 PC1.0 0x009E1DE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B88 XB1.2.1 ? PC1.2 0x00B36B88 PC1.1 0x00AF5FB4 PC1.0 0x00ADD0A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeXMult("fVanityModeXMult", 3e+01f);
// INIT PC1.2.1 0x009E7E40 XB1.2.1 0x829E9DD8 PC1.2 0x009E7B60 PC1.1 0x009B5CE0 PC1.0 0x009A7C40 XB1.0 ?.
// DEST PC1.2.1 0x00A1DE40 XB1.2.1 0x82A1AA90 PC1.2 0x00A1DB60 PC1.1 0x009F3470 PC1.0 0x009E1DF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B90 XB1.2.1 ? PC1.2 0x00B36B90 PC1.1 0x00AF59E0 PC1.0 0x00ADCB80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeYMult("fVanityModeYMult", 1e+01f);
// INIT PC1.2.1 0x009E7E70 XB1.2.1 0x829E9E18 PC1.2 0x009E7B90 PC1.1 0x009B5D00 PC1.0 0x009A7C60 XB1.0 ?.
// DEST PC1.2.1 0x00A1DE50 XB1.2.1 0x82A1AAA0 PC1.2 0x00A1DB70 PC1.1 0x009F3480 PC1.0 0x009E1E00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36B98 XB1.2.1 ? PC1.2 0x00B36B98 PC1.1 0x00AF5C08 PC1.0 0x00ADCB68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeAutoDelay("fVanityModeAutoDelay", 3e+01f);
// INIT PC1.2.1 0x009E7EA0 XB1.2.1 0x829E9E58 PC1.2 0x009E7BC0 PC1.1 0x009B5D20 PC1.0 0x009A7C80 XB1.0 ?.
// DEST PC1.2.1 0x00A1DE60 XB1.2.1 0x82A1AAB0 PC1.2 0x00A1DB80 PC1.1 0x009F3490 PC1.0 0x009E1E10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BA0 XB1.2.1 ? PC1.2 0x00B36BA0 PC1.1 0x00AF5BD0 PC1.0 0x00ADCDC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeAutoXSpeed("fVanityModeAutoXSpeed", 7.0f);
// INIT PC1.2.1 0x009E7ED0 XB1.2.1 0x829E9E98 PC1.2 0x009E7BF0 PC1.1 0x009B5D40 PC1.0 0x009A7CA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DE70 XB1.2.1 0x82A1AAC0 PC1.2 0x00A1DB90 PC1.1 0x009F34A0 PC1.0 0x009E1E20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BA8 XB1.2.1 ? PC1.2 0x00B36BA8 PC1.1 0x00AF5ECC PC1.0 0x00ADD0E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeAutoYSpeed("fVanityModeAutoYSpeed", 2.0f);
// INIT PC1.2.1 0x009E7F00 XB1.2.1 0x829E9ED8 PC1.2 0x009E7C20 PC1.1 0x009B5D60 PC1.0 0x009A7CC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DE80 XB1.2.1 0x82A1AAD0 PC1.2 0x00A1DBA0 PC1.1 0x009F34B0 PC1.0 0x009E1E30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BB0 XB1.2.1 ? PC1.2 0x00B36BB0 PC1.1 0x00AF5D98 PC1.0 0x00ADCF40 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fVanityModeAutoYDegrees("fVanityModeAutoYDegrees", 22.0f);
// INIT PC1.2.1 0x009E7F30 XB1.2.1 0x829E9F18 PC1.2 0x009E7C50 PC1.1 0x009B5D80 PC1.0 0x009A7CE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DE90 XB1.2.1 0x82A1AAE0 PC1.2 0x00A1DBB0 PC1.1 0x009F34C0 PC1.0 0x009E1E40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BB8 XB1.2.1 ? PC1.2 0x00B36BB8 PC1.1 0x00AF5AA8 PC1.0 0x00ADCCA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sFirstPersonSkeleton("sFirstPersonSkeleton", "Characters\\_1stPerson\\Skeleton.NIF");
// INIT PC1.2.1 0x009E7F50 XB1.2.1 0x829E9F58 PC1.2 0x009E7C70 PC1.1 0x009B5DA0 PC1.0 0x009A7D00 XB1.0 ?.
// DEST PC1.2.1 0x00A1DEA0 XB1.2.1 0x82A1AAF0 PC1.2 0x00A1DBC0 PC1.1 0x009F34D0 PC1.0 0x009E1E50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BC0 XB1.2.1 ? PC1.2 0x00B36BC0 PC1.1 0x00AF5C5C PC1.0 0x00ADCE48 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFirstPersonHandFollowMult("fFirstPersonHandFollowMult", 0.75f);
// INIT PC1.2.1 0x009E7F80 XB1.2.1 0x829E9F98 PC1.2 0x009E7CA0 PC1.1 0x009B5DC0 PC1.0 0x009A7D20 XB1.0 ?.
// DEST PC1.2.1 0x00A1DEB0 XB1.2.1 0x82A1AB00 PC1.2 0x00A1DBD0 PC1.1 0x009F34E0 PC1.0 0x009E1E60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BC8 XB1.2.1 ? PC1.2 0x00B36BC8 PC1.1 0x00AF5F1C PC1.0 0x00ADD0B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFirstPersonScaleSeconds("fFirstPersonScaleSeconds", 2.0f);
// INIT PC1.2.1 0x009E7FB0 XB1.2.1 0x829E9FD8 PC1.2 0x009E7CD0 PC1.1 0x009B5DE0 PC1.0 0x009A7D40 XB1.0 ?.
// DEST PC1.2.1 0x00A1DEC0 XB1.2.1 0x82A1AB10 PC1.2 0x00A1DBE0 PC1.1 0x009F34F0 PC1.0 0x009E1E70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BD0 XB1.2.1 ? PC1.2 0x00B36BD0 PC1.1 0x00AF5E10 PC1.0 0x00ADCF88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFirstPersonCameraMult("fFirstPersonCameraMult", 1.0f);
// INIT PC1.2.1 0x009E7FE0 XB1.2.1 0x829EA018 PC1.2 0x009E7D00 PC1.1 0x009B5E00 PC1.0 0x009A7D60 XB1.0 ?.
// DEST PC1.2.1 0x00A1DED0 XB1.2.1 0x82A1AB20 PC1.2 0x00A1DBF0 PC1.1 0x009F3500 PC1.0 0x009E1E80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BD8 XB1.2.1 ? PC1.2 0x00B36BD8 PC1.1 0x00AF5B6C PC1.0 0x00ADCD48 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fChase3rdPersonVanityXYMult("fChase3rdPersonVanityXYMult", 0.5f);
// INIT PC1.2.1 0x009E8010 XB1.2.1 0x829EA058 PC1.2 0x009E7D30 PC1.1 0x009B5E20 PC1.0 0x009A7D80 XB1.0 ?.
// DEST PC1.2.1 0x00A1DEE0 XB1.2.1 0x82A1AB30 PC1.2 0x00A1DC00 PC1.1 0x009F3510 PC1.0 0x009E1E90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BE0 XB1.2.1 ? PC1.2 0x00B36BE0 PC1.1 0x00AF5A8C PC1.0 0x00ADCC98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fChase3rdPersonXYMult("fChase3rdPersonXYMult", 4.0f);
// INIT PC1.2.1 0x009E8040 XB1.2.1 0x829EA098 PC1.2 0x009E7D60 PC1.1 0x009B5E40 PC1.0 0x009A7DA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DEF0 XB1.2.1 0x82A1AB40 PC1.2 0x00A1DC10 PC1.1 0x009F3520 PC1.0 0x009E1EA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BE8 XB1.2.1 ? PC1.2 0x00B36BE8 PC1.1 0x00AF5EBC PC1.0 0x00ADD0A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fChase3rdPersonZUnitsPerSecond("fChase3rdPersonZUnitsPerSecond", 3e+02f);
// INIT PC1.2.1 0x009E8070 XB1.2.1 0x829EA0D8 PC1.2 0x009E7D90 PC1.1 0x009B5E60 PC1.0 0x009A7DC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DF00 XB1.2.1 0x82A1AB50 PC1.2 0x00A1DC20 PC1.1 0x009F3530 PC1.0 0x009E1EB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BF0 XB1.2.1 ? PC1.2 0x00B36BF0 PC1.1 0x00AF5E28 PC1.0 0x00ADCF58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iInventoryMenuIdleDelay("iInventoryMenuIdleDelay", 10);
// INIT PC1.2.1 0x009E8090 XB1.2.1 0x829EA118 PC1.2 0x009E7DB0 PC1.1 0x009B5E80 PC1.0 0x009A7DE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DF10 XB1.2.1 0x82A1AB60 PC1.2 0x00A1DC30 PC1.1 0x009F3540 PC1.0 0x009E1EC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36BF8 XB1.2.1 ? PC1.2 0x00B36BF8 PC1.1 0x00AF5B84 PC1.0 0x00ADCD60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPCTurnAnimDeltaThreshold("fPCTurnAnimDeltaThreshold", 0.15f);
// INIT PC1.2.1 0x009E80C0 XB1.2.1 0x829EA158 PC1.2 0x009E7DE0 PC1.1 0x009B5EA0 PC1.0 0x009A7E00 XB1.0 ?.
// DEST PC1.2.1 0x00A1DF20 XB1.2.1 0x82A1AB70 PC1.2 0x00A1DC40 PC1.1 0x009F3550 PC1.0 0x009E1ED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C00 XB1.2.1 ? PC1.2 0x00B36C00 PC1.1 0x00AF59A8 PC1.0 0x00ADCEB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPCTurnAnimMinTime("fPCTurnAnimMinTime", 0.1f);
// INIT PC1.2.1 0x009E80F0 XB1.2.1 0x829EA198 PC1.2 0x009E7E10 PC1.1 0x009B5EC0 PC1.0 0x009A7E20 XB1.0 ?.
// DEST PC1.2.1 0x00A1DF30 XB1.2.1 0x82A1AB80 PC1.2 0x00A1DC50 PC1.1 0x009F3560 PC1.0 0x009E1EE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C08 XB1.2.1 ? PC1.2 0x00B36C08 PC1.1 0x00AF5EF8 PC1.0 0x00ADCCC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorTurnAnimMinTime("fActorTurnAnimMinTime", 0.3f);
// INIT PC1.2.1 0x009E8120 XB1.2.1 0x829EA1D8 PC1.2 0x009E7E40 PC1.1 0x009B5EE0 PC1.0 0x009A7E40 XB1.0 ?.
// DEST PC1.2.1 0x00A1DF40 XB1.2.1 0x82A1AB90 PC1.2 0x00A1DC60 PC1.1 0x009F3570 PC1.0 0x009E1EF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C10 XB1.2.1 ? PC1.2 0x00B36C10 PC1.1 0x00AF5BA4 PC1.0 0x00ADCD88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iActorTurnDegree("iActorTurnDegree", 90);
// INIT PC1.2.1 0x009E8140 XB1.2.1 0x829EA218 PC1.2 0x009E7E60 PC1.1 0x009B5F00 PC1.0 0x009A7E60 XB1.0 ?.
// DEST PC1.2.1 0x00A1DF50 XB1.2.1 0x82A1ABA0 PC1.2 0x00A1DC70 PC1.1 0x009F3580 PC1.0 0x009E1F00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C18 XB1.2.1 ? PC1.2 0x00B36C18 PC1.1 0x00AF5DE0 PC1.0 0x00ADCF80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iActorKeepTurnDegree("iActorKeepTurnDegree", 10);
// INIT PC1.2.1 0x009E8160 XB1.2.1 0x829EA258 PC1.2 0x009E7E80 PC1.1 0x009B5F20 PC1.0 0x009A7E80 XB1.0 ?.
// DEST PC1.2.1 0x00A1DF60 XB1.2.1 0x82A1ABB0 PC1.2 0x00A1DC80 PC1.1 0x009F3590 PC1.0 0x009E1F10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C20 XB1.2.1 ? PC1.2 0x00B36C20 PC1.1 0x00AF5EB4 PC1.0 0x00ADCD58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMountedMaxLookingDown("fMountedMaxLookingDown", 4e+01f);
// INIT PC1.2.1 0x009E8190 XB1.2.1 0x829EA298 PC1.2 0x009E7EB0 PC1.1 0x009B5F40 PC1.0 0x009A7EA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DF70 XB1.2.1 0x82A1ABC0 PC1.2 0x00A1DC90 PC1.1 0x009F35A0 PC1.0 0x009E1F20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C28 XB1.2.1 ? PC1.2 0x00B36C28 PC1.1 0x00AF5D18 PC1.0 0x00ADCEC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSittingMaxLookingDown("fSittingMaxLookingDown", 4e+01f);
// INIT PC1.2.1 0x009E81C0 XB1.2.1 0x829EA2D8 PC1.2 0x009E7EE0 PC1.1 0x009B5F60 PC1.0 0x009A7EC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DF80 XB1.2.1 0x82A1ABD0 PC1.2 0x00A1DCA0 PC1.1 0x009F35B0 PC1.0 0x009E1F30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C30 XB1.2.1 0x82A71BFC PC1.2 0x00B36C30 PC1.1 0x00AF5FC4 PC1.0 0x00ADD150 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLowResponsibility("iLowResponsiblityLevel", 36);
// INIT PC1.2.1 0x009E81E0 XB1.2.1 0x829EA318 PC1.2 0x009E7F00 PC1.1 0x009B5F80 PC1.0 0x009A7EE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DF90 XB1.2.1 0x82A1ABE0 PC1.2 0x00A1DCB0 PC1.1 0x009F35C0 PC1.0 0x009E1F40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C38 XB1.2.1 ? PC1.2 0x00B36C38 PC1.1 0x00AF5BD8 PC1.0 0x00ADCDC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMediumResponsibility("iMediumResponsiblityLevel", 50);
// INIT PC1.2.1 0x009E8200 XB1.2.1 0x829EA358 PC1.2 0x009E7F20 PC1.1 0x009B5FA0 PC1.0 0x009A7F00 XB1.0 ?.
// DEST PC1.2.1 0x00A1DFA0 XB1.2.1 0x82A1ABF0 PC1.2 0x00A1DCC0 PC1.1 0x009F35D0 PC1.0 0x009E1F50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C40 XB1.2.1 ? PC1.2 0x00B36C40 PC1.1 0x00AF5C88 PC1.0 0x00ADD070 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iHighResponsibility("iHighResponsibility", 90);
// INIT PC1.2.1 0x009E8220 XB1.2.1 0x829EA398 PC1.2 0x009E7F40 PC1.1 0x009B5FC0 PC1.0 0x009A7F20 XB1.0 ?.
// DEST PC1.2.1 0x00A1DFB0 XB1.2.1 0x82A1AC00 PC1.2 0x00A1DCD0 PC1.1 0x009F35E0 PC1.0 0x009E1F60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C48 XB1.2.1 ? PC1.2 0x00B36C48 PC1.1 0x00AF5AC4 PC1.0 0x00ADCC80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDistanceExteriorReactCombat("fDistanceExteriorReactCombat", 6e+02f);
// INIT PC1.2.1 0x009E8250 XB1.2.1 0x829EA3D8 PC1.2 0x009E7F70 PC1.1 0x009B5FE0 PC1.0 0x009A7F40 XB1.0 ?.
// DEST PC1.2.1 0x00A1DFC0 XB1.2.1 0x82A1AC10 PC1.2 0x00A1DCE0 PC1.1 0x009F35F0 PC1.0 0x009E1F70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C50 XB1.2.1 ? PC1.2 0x00B36C50 PC1.1 0x00AF5F10 PC1.0 0x00ADCC00 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDistanceInteriorReactCombat("fDistanceInteriorReactCombat", 3e+02f);
// INIT PC1.2.1 0x009E8280 XB1.2.1 0x829EA418 PC1.2 0x009E7FA0 PC1.1 0x009B6000 PC1.0 0x009A7F60 XB1.0 ?.
// DEST PC1.2.1 0x00A1DFD0 XB1.2.1 0x82A1AC20 PC1.2 0x00A1DCF0 PC1.1 0x009F3600 PC1.0 0x009E1F80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C58 XB1.2.1 ? PC1.2 0x00B36C58 PC1.1 0x00AF59D0 PC1.0 0x00ADD130 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFleeIsSafeTimer("fFleeIsSafeTimer", 3e+01f);
// INIT PC1.2.1 0x009E82B0 XB1.2.1 0x829EA458 PC1.2 0x009E7FD0 PC1.1 0x009B6020 PC1.0 0x009A7F80 XB1.0 ?.
// DEST PC1.2.1 0x00A1DFE0 XB1.2.1 0x82A1AC30 PC1.2 0x00A1DD00 PC1.1 0x009F3610 PC1.0 0x009E1F90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C60 XB1.2.1 ? PC1.2 0x00B36C60 PC1.1 0x00AF5C18 PC1.0 0x00ADCC50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBowHoldTimer("fBowHoldTimer", 0.8f);
// INIT PC1.2.1 0x009E82E0 XB1.2.1 0x829EA498 PC1.2 0x009E8000 PC1.1 0x009B6040 PC1.0 0x009A7FA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1DFF0 XB1.2.1 0x82A1AC40 PC1.2 0x00A1DD10 PC1.1 0x009F3620 PC1.0 0x009E1FA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C68 XB1.2.1 ? PC1.2 0x00B36C68 PC1.1 0x00AF5A58 PC1.0 0x00ADCBD8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatRoundAmount("fCombatRoundAmount", 3.0f);
// INIT PC1.2.1 0x009E8310 XB1.2.1 0x829EA4D8 PC1.2 0x009E8030 PC1.1 0x009B6060 PC1.0 0x009A7FC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E000 XB1.2.1 0x82A1AC50 PC1.2 0x00A1DD20 PC1.1 0x009F3630 PC1.0 0x009E1FB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C70 XB1.2.1 0x82A71C3C PC1.2 0x00B36C70 PC1.1 0x00AF5B54 PC1.0 0x00ADCB58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCombatCurrentTargetBonus("iCurrentTargetBonus", 50);
// INIT PC1.2.1 0x009E8330 XB1.2.1 0x829EA518 PC1.2 0x009E8050 PC1.1 0x009B6080 PC1.0 0x009A7FE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E010 XB1.2.1 0x82A1AC60 PC1.2 0x00A1DD30 PC1.1 0x009F3640 PC1.0 0x009E1FC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C78 XB1.2.1 ? PC1.2 0x00B36C78 PC1.1 0x00AF5F94 PC1.0 0x00ADD010 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRemoteCombatMissedAttack("fRemoteCombatMissedAttack", 4.0f);
// INIT PC1.2.1 0x009E8360 XB1.2.1 0x829EA558 PC1.2 0x009E8080 PC1.1 0x009B60A0 PC1.0 0x009A8000 XB1.0 ?.
// DEST PC1.2.1 0x00A1E020 XB1.2.1 0x82A1AC70 PC1.2 0x00A1DD40 PC1.1 0x009F3650 PC1.0 0x009E1FD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C80 XB1.2.1 ? PC1.2 0x00B36C80 PC1.1 0x00AF5C20 PC1.0 0x00ADCC08 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDyingTimer("fDyingTimer", 0.5f);
// INIT PC1.2.1 0x009E8390 XB1.2.1 0x829EA598 PC1.2 0x009E80B0 PC1.1 0x009B60C0 PC1.0 0x009A8020 XB1.0 ?.
// DEST PC1.2.1 0x00A1E030 XB1.2.1 0x82A1AC80 PC1.2 0x00A1DD50 PC1.1 0x009F3660 PC1.0 0x009E1FE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C88 XB1.2.1 ? PC1.2 0x00B36C88 PC1.1 0x00AF5B5C PC1.0 0x00ADCD40 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fReEquipArmorTime("fReEquipArmorTime", 1.0f);
// INIT PC1.2.1 0x009E83C0 XB1.2.1 0x829EA5D8 PC1.2 0x009E80E0 PC1.1 0x009B60E0 PC1.0 0x009A8040 XB1.0 ?.
// DEST PC1.2.1 0x00A1E040 XB1.2.1 0x82A1AC90 PC1.2 0x00A1DD60 PC1.1 0x009F3670 PC1.0 0x009E1FF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C90 XB1.2.1 ? PC1.2 0x00B36C90 PC1.1 0x00AF5C28 PC1.0 0x00ADD128 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPlayerDeathReloadTime("fPlayerDeathReloadTime", 2.0f);
// INIT PC1.2.1 0x009E83F0 XB1.2.1 0x829EA618 PC1.2 0x009E8110 PC1.1 0x009B6100 PC1.0 0x009A8060 XB1.0 ?.
// DEST PC1.2.1 0x00A1E050 XB1.2.1 0x82A1ACA0 PC1.2 0x00A1DD70 PC1.1 0x009F3680 PC1.0 0x009E2000 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36C98 XB1.2.1 ? PC1.2 0x00B36C98 PC1.1 0x00AF5A20 PC1.0 0x00ADCB50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult("fObjectWeightPickupDetectionMult", 1.0f);
// INIT PC1.2.1 0x009E8420 XB1.2.1 0x829EA658 PC1.2 0x009E8140 PC1.1 0x009B6120 PC1.0 0x009A8080 XB1.0 ?.
// DEST PC1.2.1 0x00A1E060 XB1.2.1 0x82A1ACB0 PC1.2 0x00A1DD80 PC1.1 0x009F3690 PC1.0 0x009E2010 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CA0 XB1.2.1 ? PC1.2 0x00B36CA0 PC1.1 0x00AF5B28 PC1.0 0x00ADCCF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSpellCastingDetectionMod("fSpellCastingDetectionMod", 1e+01f);
// INIT PC1.2.1 0x009E8450 XB1.2.1 0x829EA698 PC1.2 0x009E8170 PC1.1 0x009B6140 PC1.0 0x009A80A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E070 XB1.2.1 0x82A1ACC0 PC1.2 0x00A1DD90 PC1.1 0x009F36A0 PC1.0 0x009E2020 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CA8 XB1.2.1 ? PC1.2 0x00B36CA8 PC1.1 0x00AF5F08 PC1.0 0x00ADCC88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSpellCastingDetectionHitActorMod("fSpellCastingDetectionHitActorMod", 4e+01f);
// INIT PC1.2.1 0x009E8480 XB1.2.1 0x829EA6D8 PC1.2 0x009E81A0 PC1.1 0x009B6160 PC1.0 0x009A80C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E080 XB1.2.1 0x82A1ACD0 PC1.2 0x00A1DDA0 PC1.1 0x009F36B0 PC1.0 0x009E2030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CB0 XB1.2.1 0x82A71C7C PC1.2 0x00B36CB0 PC1.1 0x00AF5BE0 PC1.0 0x00ADCDD8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDetectionActionTimer("fDetectionActionTimer", 1.2f);
// INIT PC1.2.1 0x009E84B0 XB1.2.1 0x829EA718 PC1.2 0x009E81D0 PC1.1 0x009B6180 PC1.0 0x009A80E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E090 XB1.2.1 0x82A1ACE0 PC1.2 0x00A1DDB0 PC1.1 0x009F36C0 PC1.0 0x009E2040 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CB8 XB1.2.1 ? PC1.2 0x00B36CB8 PC1.1 0x00AF5E70 PC1.0 0x00ADD018 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDetectionSneakLightMod("fDetectionSneakLightMod", 0.0f);
// INIT PC1.2.1 0x009E84E0 XB1.2.1 0x829EA758 PC1.2 0x009E8200 PC1.1 0x009B61A0 PC1.0 0x009A8100 XB1.0 ?.
// DEST PC1.2.1 0x00A1E0A0 XB1.2.1 0x82A1ACF0 PC1.2 0x00A1DDC0 PC1.1 0x009F36D0 PC1.0 0x009E2050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CC0 XB1.2.1 0x82A71C8C PC1.2 0x00B36CC0 PC1.1 0x00AF5DC0 PC1.0 0x00ADCFF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCheckDeadBodyTimer("fCheckDeadBodyTimer", 2e+01f);
// INIT PC1.2.1 0x009E8510 XB1.2.1 0x829EA798 PC1.2 0x009E8230 PC1.1 0x009B61C0 PC1.0 0x009A8120 XB1.0 ?.
// DEST PC1.2.1 0x00A1E0B0 XB1.2.1 0x82A1AD00 PC1.2 0x00A1DDD0 PC1.1 0x009F36E0 PC1.0 0x009E2060 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CC8 XB1.2.1 ? PC1.2 0x00B36CC8 PC1.1 0x00AF5C4C PC1.0 0x00ADCE38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIIdleAnimationDistance("fAIIdleAnimationDistance", 2e+03f);
// INIT PC1.2.1 0x009E8540 XB1.2.1 0x829EA7D8 PC1.2 0x009E8260 PC1.1 0x009B61E0 PC1.0 0x009A8140 XB1.0 ?.
// DEST PC1.2.1 0x00A1E0C0 XB1.2.1 0x82A1AD10 PC1.2 0x00A1DDE0 PC1.1 0x009F36F0 PC1.0 0x009E2070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CD0 XB1.2.1 ? PC1.2 0x00B36CD0 PC1.1 0x00AF5F4C PC1.0 0x00ADD0D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAINumberActorsComplexScene("iAINumberActorsComplexScene", 20);
// INIT PC1.2.1 0x009E8560 XB1.2.1 0x829EA818 PC1.2 0x009E8280 PC1.1 0x009B6200 PC1.0 0x009A8160 XB1.0 ?.
// DEST PC1.2.1 0x00A1E0D0 XB1.2.1 0x82A1AD20 PC1.2 0x00A1DDF0 PC1.1 0x009F3700 PC1.0 0x009E2080 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CD8 XB1.2.1 ? PC1.2 0x00B36CD8 PC1.1 0x00AF5A2C PC1.0 0x00ADCB60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fShaderShadowUpdateDistance("fShaderShadowUpdateDistance", 3e+03f);
// INIT PC1.2.1 0x009E8590 XB1.2.1 0x829EA858 PC1.2 0x009E82B0 PC1.1 0x009B6220 PC1.0 0x009A8180 XB1.0 ?.
// DEST PC1.2.1 0x00A1E0E0 XB1.2.1 0x82A1AD30 PC1.2 0x00A1DE00 PC1.1 0x009F3710 PC1.0 0x009E2090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CE0 XB1.2.1 ? PC1.2 0x00B36CE0 PC1.1 0x00AF5D30 PC1.0 0x00ADCED0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSortActorDistanceListTimer("fSortActorDistanceListTimer", 3.0f);
// INIT PC1.2.1 0x009E85C0 XB1.2.1 0x829EA898 PC1.2 0x009E82E0 PC1.1 0x009B6240 PC1.0 0x009A81A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E0F0 XB1.2.1 0x82A1AD40 PC1.2 0x00A1DE10 PC1.1 0x009F3720 PC1.0 0x009E20A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CE8 XB1.2.1 ? PC1.2 0x00B36CE8 PC1.1 0x00AF5BAC PC1.0 0x00ADCD98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iDispFameMax("iDispFameMax", 20);
// INIT PC1.2.1 0x009E85E0 XB1.2.1 0x829EA8D8 PC1.2 0x009E8300 PC1.1 0x009B6260 PC1.0 0x009A81C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E100 XB1.2.1 0x82A1AD50 PC1.2 0x00A1DE20 PC1.1 0x009F3730 PC1.0 0x009E20B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CF0 XB1.2.1 ? PC1.2 0x00B36CF0 PC1.1 0x00AF5F00 PC1.0 0x00ADD090 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iDispBountyMax("iDispBountyMax", 20);
// INIT PC1.2.1 0x009E8600 XB1.2.1 0x829EA918 PC1.2 0x009E8320 PC1.1 0x009B6280 PC1.0 0x009A81E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E110 XB1.2.1 0x82A1AD60 PC1.2 0x00A1DE30 PC1.1 0x009F3740 PC1.0 0x009E20C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36CF8 XB1.2.1 ? PC1.2 0x00B36CF8 PC1.1 0x00AF59A0 PC1.0 0x00ADCBA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDispInfamyMax("fDispInfamyMax", 2e+01f);

// Declarations of symbols defined elsewhere.
// GLOBAL PC1.2.1 0x00B36A58 XB1.2.1 ? PC1.2 0x00B36A58 PC1.1 0x00AF5EA0 PC1.0 0x00ADD048 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCrimeAlarmRespMult;
// GLOBAL PC1.2.1 0x00B36850 XB1.2.1 ? PC1.2 0x00B36850 PC1.1 0x00AF5D40 PC1.0 0x00ADCEE0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightAggrBase;
// GLOBAL PC1.2.1 0x00B36858 XB1.2.1 ? PC1.2 0x00B36858 PC1.1 0x00AF5980 PC1.0 0x00ADD050 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightAggrMult;
// GLOBAL PC1.2.1 0x00B36840 XB1.2.1 ? PC1.2 0x00B36840 PC1.1 0x00AF5A18 PC1.0 0x00ADCC48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightDispBase;
// GLOBAL PC1.2.1 0x00B36848 XB1.2.1 ? PC1.2 0x00B36848 PC1.1 0x00AF5E00 PC1.0 0x00ADCDE0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightDispMult;
// GLOBAL PC1.2.1 0x00B36860 XB1.2.1 ? PC1.2 0x00B36860 PC1.1 0x00AF5E50 PC1.0 0x00ADCD50 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightDistanceBase;
// GLOBAL PC1.2.1 0x00B36868 XB1.2.1 ? PC1.2 0x00B36868 PC1.1 0x00AF5ABC PC1.0 0x00ADCCE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightDistanceMult;
// GLOBAL PC1.2.1 0x00B36870 XB1.2.1 ? PC1.2 0x00B36870 PC1.1 0x00AF5D38 PC1.0 0x00ADCC10 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightFriendDispBase;
// GLOBAL PC1.2.1 0x00B36878 XB1.2.1 ? PC1.2 0x00B36878 PC1.1 0x00AF5DA8 PC1.0 0x00ADCF50 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightFriendDispMult;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00546190 XB1.2.1 0x8229AFD8 PC1.2 0x00546250 PC1.1 0x0053A5D0 PC1.0 0x0053AC50 XB1.0 ?.
SInt32 AiFormulas::WantsEngageCombat(SInt32 aiDispTowardTarget, SInt32 aiDispTowardTargetCombatant, SInt32 aiAggression, float afDistance,
                    bool abTargetinCombat, bool abcreature, bool abIsACrime, SInt32 aiResponsibility)
{
    if (aiAggression <= 0)
        return 0;
    float ffightdisp = aiDispTowardTarget * fFightDispMult.uValue.f + fFightDispBase.uValue.f;
    float ffightaggr = aiAggression * fFightAggrMult.uValue.f + fFightAggrBase.uValue.f;
    float ffightDist = fFightDistanceMult.uValue.f * afDistance + fFightDistanceBase.uValue.f;
    if (ffightDist > 0.0f)
        ffightDist = 0.0f;
    float ffightFriend = 0.0f;
    if ((!(UInt8)abIsACrime || (SInt32)aiDispTowardTargetCombatant > (SInt32)aiResponsibility * fCrimeAlarmRespMult.uValue.f)
        && (UInt8)abTargetinCombat && aiDispTowardTarget < (SInt32)aiDispTowardTargetCombatant)
        ffightFriend = (SInt32)aiDispTowardTargetCombatant * fFightFriendDispMult.uValue.f + fFightFriendDispBase.uValue.f;
    SInt32 result = ffightaggr + ffightdisp + ffightDist + ffightFriend;
    if (result > 100)
        result = 100;
    return result;
}

namespace AiFormulas { SInt32 WantstoStealFromGround(SInt32 aiSneakSkillModed, SInt32 aiResponsibility); }
namespace AiFormulas { SInt32 WantstoPickPocket(SInt32 aiSneakSkillModed, SInt32 aiResponsibility); }
namespace AiFormulas { SInt32 WantstoKillForItem(SInt32 aiCombatLevelTowardsTarget, SInt32 aiResponsibility); }
// GLOBAL PC1.2.1 0x00B368B0 XB1.2.1 ? PC1.2 0x00B368B0 PC1.1 0x00AF5F9C PC1.0 0x00ADD108 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAiAquireStealBase;
// GLOBAL PC1.2.1 0x00B368B8 XB1.2.1 ? PC1.2 0x00B368B8 PC1.1 0x00AF5EE8 PC1.0 0x00ADCDE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAiAquireStealMult;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546600 XB1.2.1 ? PC1.2 0x005466C0 PC1.1 0x0053AA30 PC1.0 0x0053B0B0 XB1.0 ?.
SInt32 AiFormulas::WantstoStealFromGround(SInt32 aiSneakSkillModed, SInt32 aiResponsibility)
{
    int result = (SInt32)(aiSneakSkillModed + ((float)aiResponsibility * fAiAquireStealMult.uValue.f + fAiAquireStealBase.uValue.f));
    return result;
}

// GLOBAL PC1.2.1 0x00B368C0 XB1.2.1 ? PC1.2 0x00B368C0 PC1.1 0x00AF5978 PC1.0 0x00ADD020 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAiAquirePickBase;
// GLOBAL PC1.2.1 0x00B368C8 XB1.2.1 ? PC1.2 0x00B368C8 PC1.1 0x00AF5CD0 PC1.0 0x00ADCD08 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAiAquirePickMult;
// GLOBAL PC1.2.1 0x00B368D0 XB1.2.1 ? PC1.2 0x00B368D0 PC1.1 0x00AF5F74 PC1.0 0x00ADCE88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAiAquireKillBase;
// GLOBAL PC1.2.1 0x00B368D8 XB1.2.1 ? PC1.2 0x00B368D8 PC1.1 0x00AF59E8 PC1.0 0x00ADCD30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAiAquireKillMult;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546620 XB1.2.1 ? PC1.2 0x005466E0 PC1.1 0x0053AA50 PC1.0 0x0053B0D0 XB1.0 ?.
SInt32 AiFormulas::WantstoPickPocket(SInt32 aiSneakSkillModed, SInt32 aiResponsibility)
{
    int result = (SInt32)(aiSneakSkillModed + ((float)aiResponsibility * fAiAquirePickMult.uValue.f + fAiAquirePickBase.uValue.f));
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546640 XB1.2.1 ? PC1.2 0x00546700 PC1.1 0x0053AA70 PC1.0 0x0053B0F0 XB1.0 ?.
SInt32 AiFormulas::WantstoKillForItem(SInt32 aiCombatLeveltowardsTarget, SInt32 aiResponsibility)
{
    int result = (SInt32)(aiCombatLeveltowardsTarget + ((float)aiResponsibility * fAiAquireKillMult.uValue.f + fAiAquireKillBase.uValue.f));
    return result;
}
namespace AiFormulas { SInt32 GetActorDispositiontoTarget(SInt32 aiPersonActor, SInt32 aiPersonTarget, SInt32 aiResponActor, SInt32 aiFameTarget, SInt32 aiInfamyTarget, SInt32 aiBountyTarget, SInt32 aiRaceReactionTarget, SInt32 aiFactionReactionTarget, SInt32 aiFactionRankTarget, SInt32 aiWeaponStatusTarget, SInt32 aiDiseaseStatusTarget, SInt32 aiTargetMod, bool abCreature); }
// GLOBAL PC1.2.1 0x00B367B8 XB1.2.1 ? PC1.2 0x00B367B8 PC1.1 0x00AF5AF8 PC1.0 0x00ADCBE0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispActorPerBase;
// GLOBAL PC1.2.1 0x00B367C0 XB1.2.1 ? PC1.2 0x00B367C0 PC1.1 0x00AF5F24 PC1.0 0x00ADCE58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispActorPerMult;
// GLOBAL PC1.2.1 0x00B367C8 XB1.2.1 ? PC1.2 0x00B367C8 PC1.1 0x00AF5B8C PC1.0 0x00ADCB90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispTargetPerBase;
// GLOBAL PC1.2.1 0x00B367D0 XB1.2.1 ? PC1.2 0x00B367D0 PC1.1 0x00AF5B18 PC1.0 0x00ADCE50 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispTargetPerMult;
// GLOBAL PC1.2.1 0x00B367D8 XB1.2.1 ? PC1.2 0x00B367D8 PC1.1 0x00AF5988 PC1.0 0x00ADCB78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispTargetFameMult;
// GLOBAL PC1.2.1 0x00B367E0 XB1.2.1 ? PC1.2 0x00B367E0 PC1.1 0x00AF5E20 PC1.0 0x00ADCFD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispTargetInfamyMult;
// GLOBAL PC1.2.1 0x00B367F0 XB1.2.1 ? PC1.2 0x00B367F0 PC1.1 0x00AF5C30 PC1.0 0x00ADCE20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispActorInfamyMult;
// GLOBAL PC1.2.1 0x00B367F8 XB1.2.1 ? PC1.2 0x00B367F8 PC1.1 0x00AF5BB4 PC1.0 0x00ADCD38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispTargetBountyMult;
// GLOBAL PC1.2.1 0x00B36800 XB1.2.1 ? PC1.2 0x00B36800 PC1.1 0x00AF5D78 PC1.0 0x00ADCE30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispActorBountyBase;
// GLOBAL PC1.2.1 0x00B36808 XB1.2.1 ? PC1.2 0x00B36808 PC1.1 0x00AF5A08 PC1.0 0x00ADCBF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispActorBountyMult;
// GLOBAL PC1.2.1 0x00B36810 XB1.2.1 ? PC1.2 0x00B36810 PC1.1 0x00AF5F34 PC1.0 0x00ADD0D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispTargetRaceMult;
// GLOBAL PC1.2.1 0x00B36818 XB1.2.1 ? PC1.2 0x00B36818 PC1.1 0x00AF5F2C PC1.0 0x00ADD0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispTargetFactionMult;
// GLOBAL PC1.2.1 0x00B36820 XB1.2.1 ? PC1.2 0x00B36820 PC1.1 0x00AF5AF0 PC1.0 0x00ADCBC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispTargetFactionRankBase;
// GLOBAL PC1.2.1 0x00B36830 XB1.2.1 ? PC1.2 0x00B36830 PC1.1 0x00AF5F84 PC1.0 0x00ADD0F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispTargetWeaponBase;
// GLOBAL PC1.2.1 0x00B36838 XB1.2.1 ? PC1.2 0x00B36838 PC1.1 0x00AF5C78 PC1.0 0x00ADCEF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispTargetDiseaseBase;
// GLOBAL PC1.2.1 0x00B36CE8 XB1.2.1 ? PC1.2 0x00B36CE8 PC1.1 0x00AF5BAC PC1.0 0x00ADCD98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iDispFameMax;
// GLOBAL PC1.2.1 0x00B36CF0 XB1.2.1 ? PC1.2 0x00B36CF0 PC1.1 0x00AF5F00 PC1.0 0x00ADD090 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iDispBountyMax;
// GLOBAL PC1.2.1 0x00B36CF8 XB1.2.1 ? PC1.2 0x00B36CF8 PC1.1 0x00AF59A0 PC1.0 0x00ADCBA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispInfamyMax;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546260 XB1.2.1 0x8229B100 PC1.2 0x00546320 PC1.1 0x0053A690 PC1.0 0x0053AD10 XB1.0 ?.
SInt32 AiFormulas::GetActorDispositiontoTarget(SInt32 aiPersonActor, SInt32 aiPersonTarget, SInt32 aiResponActor, SInt32 aiFameTarget, SInt32 aiInfamyTarget,
                                               SInt32 aiBountyTarget, SInt32 aiRaceReactionTarget, SInt32 aiFactionReactionTarget, SInt32 aiFactionRankTarget, SInt32 aiWeaponStatusTarget,
                                               SInt32 aiDiseaseStatusTarget, SInt32 aiTargetMod, bool abcreature)
{
    SInt32 ipersonality = (SInt32)(((aiPersonActor * fDispActorPerMult.uValue.f + fDispActorPerBase.uValue.f) + (aiPersonTarget * fDispTargetPerMult.uValue.f + fDispTargetPerBase.uValue.f)) * 0.5f);
    SInt32 ifame = 0;
    if (!abcreature)
        ifame = (SInt32)(aiFameTarget * fDispTargetFameMult.uValue.f);
    float finfamy = 0.0f;
    if (!abcreature)
        finfamy = (aiResponActor * fDispActorInfamyMult.uValue.f + fDispTargetInfamyMult.uValue.f) * (aiInfamyTarget * fDispTargetInfamyMult.uValue.f);
    SInt32 ibounty = 0;
    if (!abcreature)
        ibounty = (SInt32)((aiResponActor * fDispActorBountyMult.uValue.f + fDispActorBountyBase.uValue.f) * (aiBountyTarget * fDispTargetBountyMult.uValue.f));
    SInt32 irace = (SInt32)(aiRaceReactionTarget * fDispTargetRaceMult.uValue.f);
    SInt32 ifaction = (SInt32)((aiFactionRankTarget * fDispTargetFactionMult.uValue.f + fDispTargetFactionRankBase.uValue.f) * (aiFactionReactionTarget * fDispTargetFactionMult.uValue.f));
    SInt32 iweapon = (SInt32)(aiWeaponStatusTarget * fDispTargetWeaponBase.uValue.f);
    SInt32 idisease = (SInt32)(aiDiseaseStatusTarget * fDispTargetDiseaseBase.uValue.f);
    if (finfamy > fDispInfamyMax.uValue.f)
        finfamy = fDispInfamyMax.uValue.f;
    else if (finfamy < fDispInfamyMax.uValue.f * -1.0f)
        finfamy = fDispInfamyMax.uValue.f * -1.0f;
    SInt32 iLimitA = (SInt32)iDispFameMax.uValue.i;
    if (ifame > iLimitA)
        ifame = iLimitA;
    else if (ifame < -iLimitA)
        ifame = -iLimitA;
    SInt32 iLimitC = (SInt32)iDispBountyMax.uValue.i;
    if (ibounty > iLimitC)
        ibounty = iLimitC;
    else if (ibounty < -iLimitC)
        ibounty = -iLimitC;
    return (SInt32)((float)(ifame + ipersonality) + finfamy + ibounty + irace + ifaction + iweapon + idisease + aiTargetMod);
}

// GLOBAL PC1.2.1 0x00B36950 XB1.2.1 ? PC1.2 0x00B36950 PC1.1 0x00AF5B64 PC1.0 0x00ADCDF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPickPocketActorSkillBase;
// GLOBAL PC1.2.1 0x00B36958 XB1.2.1 ? PC1.2 0x00B36958 PC1.1 0x00AF5D28 PC1.0 0x00ADCEC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPickPocketActorSkillMult;
// GLOBAL PC1.2.1 0x00B36960 XB1.2.1 ? PC1.2 0x00B36960 PC1.1 0x00AF5F7C PC1.0 0x00ADD038 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPickPocketTargetSkillBase;
// GLOBAL PC1.2.1 0x00B36968 XB1.2.1 ? PC1.2 0x00B36968 PC1.1 0x00AF5F8C PC1.0 0x00ADD100 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPickPocketTargetSkillMult;
// GLOBAL PC1.2.1 0x00B36970 XB1.2.1 ? PC1.2 0x00B36970 PC1.1 0x00AF5D48 PC1.0 0x00ADCD00 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPickPocketAmountBase;
// GLOBAL PC1.2.1 0x00B36978 XB1.2.1 ? PC1.2 0x00B36978 PC1.1 0x00AF5CF8 PC1.0 0x00ADD148 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPickPocketAmountMult;
// GLOBAL PC1.2.1 0x00B369A0 XB1.2.1 ? PC1.2 0x00B369A0 PC1.1 0x00AF59C0 PC1.0 0x00ADCD18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPickPocketMinChance;
// GLOBAL PC1.2.1 0x00B369A8 XB1.2.1 ? PC1.2 0x00B369A8 PC1.1 0x00AF5F3C PC1.0 0x00ADCF90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPickPocketMaxChance;

// Steal chance from the thief and victim skills and the item value.
namespace AiFormulas { SInt32 ComputePickpocketSuccess(SInt32 aiThief, SInt32 aiVictim, float afValue); }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546660 XB1.2.1 ? PC1.2 0x00546720 PC1.1 0x0053AA90 PC1.0 0x0053B110 XB1.0 ?.
SInt32 AiFormulas::ComputePickpocketSuccess(SInt32 aiSneakSkillModed, SInt32 aiTargetSneakModed, float fAmountofItem)
{
    float factorsneak = aiSneakSkillModed * fPickPocketActorSkillMult.uValue.f + fPickPocketActorSkillBase.uValue.f;
    float ftargetsneak = aiTargetSneakModed * fPickPocketTargetSkillMult.uValue.f + fPickPocketTargetSkillBase.uValue.f;
    float famount = fPickPocketAmountMult.uValue.f * fAmountofItem + fPickPocketAmountBase.uValue.f;
    SInt32 result = (SInt32)(factorsneak + ftargetsneak + famount);
    float fChance = result;
    if (fChance < fPickPocketMinChance.uValue.f)
        return (SInt32)fPickPocketMinChance.uValue.f;
    if (fChance > fPickPocketMaxChance.uValue.f)
        return (SInt32)fPickPocketMaxChance.uValue.f;
    return result;
}

// GLOBAL PC1.2.1 0x00B37530 XB1.2.1 ? PC1.2 0x00B37530 PC1.1 0x00AF706C PC1.0 0x00ADDC60 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFatigueBase;
// GLOBAL PC1.2.1 0x00B37538 XB1.2.1 ? PC1.2 0x00B37538 PC1.1 0x00AF6D48 PC1.0 0x00ADDEB0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFatigueMult;

// GLOBAL PC1.2.1 0x00B380D0 XB1.2.1 ? PC1.2 0x00B380D0 PC1.1 0x00AF7170 PC1.0 0x00ADE290 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicLevelMagnitudeMult;
// GLOBAL PC1.2.1 0x00B38288 XB1.2.1 ? PC1.2 0x00B38288 PC1.1 0x00AF72B8 PC1.0 0x00ADE370 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iMagnitudeLevelAffectsAll;

extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bFileSkipIconChecks;
extern SettingT<INISettingCollection> bFileShowIcons;
extern SettingT<INISettingCollection> bFileShowTextures;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<INISettingCollection> iHavokUpdateType;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<INISettingCollection> iMaxPicks;
extern SettingT<INISettingCollection> fChaseDeltaMult;
extern SettingT<INISettingCollection> iEntityBatchRemoveRate;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> sSurfaceTexture;
extern SettingT<GameSettingCollection> sPlural;
extern SettingT<GameSettingCollection> sRemoveItemfromInventory;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> fPotionT1MagMult;
extern SettingT<GameSettingCollection> fPotionT1RetMagMult;
extern SettingT<GameSettingCollection> fPotionT1RetDurMult;
extern SettingT<GameSettingCollection> fPotionT1CalMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleDurMult;
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fMagicDurMagBaseCostMult;
extern SettingT<GameSettingCollection> fWeatherTransMax;
extern SettingT<GameSettingCollection> fWeatherTransMin;
extern SettingT<GameSettingCollection> fWeatherTransAccel;

class GameSettingCollection;
extern SettingT<GameSettingCollection> fImpactShaderMaxDistance;
extern SettingT<GameSettingCollection> fImpactShaderMinMagnitude;
extern SettingT<GameSettingCollection> fImpactShaderMaxMagnitude;

// Name src: inferred.
// FUNCTION PC1.2.1 0x005463F0 XB1.2.1 0x8229B490 PC1.2 0x005464B0 PC1.1 0x0053A830 PC1.0 0x0053AEB0 XB1.0 ?.
SInt32 CalcDetectionLevel(SInt32 aiObserverSkill, SInt32 aiTargetSkill, SInt32 aiLineOfSight, float afDistance,
    SInt32 aiObserverBlindness, SInt32 aiLight, SInt32 aiTargetChameleon, SInt32 aiBootWeight, bool abMakingNoise,
    bool abUseTargetSkill, bool abAttacking, bool abInCombat, bool abRunning, bool abSwimming, bool abSleeping,
    bool abExterior)
{
    float fMaxDistance = fSneakMaxDistance.uValue.f;
    if (abExterior)
        fMaxDistance = fSneakExteriorDistanceMult.uValue.f * fMaxDistance;
#if OBLIVION_VERSION < OBLIVION_1_1_425
    if (fMaxDistance < afDistance)
#else
    if (fMaxDistance < afDistance && !abAttacking)
#endif
        return 0;
    float fDistance = (fMaxDistance - afDistance) / fMaxDistance;
    float fBoots = 0.0f;
    if (abMakingNoise)
        fBoots = (float)aiBootWeight * fSneakBootWeightMult.uValue.f + fSneakBootWeightBase.uValue.f;
    float fCombat = 0.0f;
    if (abInCombat)
        fCombat = fSneakTargetInCombatBonus.uValue.f;
    float fRunning = 1.0f;
    if (abRunning)
        fRunning = fSneakRunningMult.uValue.f;
    float fSoundLos;
    if (aiLineOfSight)
        fSoundLos = 1.0f;
    else
        fSoundLos = fSneakSoundLosMult.uValue.f;
    float fLightLos = 0.0f;
    if (aiLineOfSight)
        fLightLos = 1.0f;
    float fSound = (fRunning * fBoots + fCombat) * fDistance * fSoundLos * fSneakSoundsMult.uValue.f;
    if (fSound < 0.0f)
        fSound = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fLight = ((float)aiLight + fDetectionSneakLightMod.uValue.f) * ((100.0f - (float)aiTargetChameleon) / 100.0f)
        * (100.0f - (float)aiObserverBlindness) / 100.0f * fLightLos * fDistance * fSneakLightMult.uValue.f;
#else
    float fLight = ((float)aiLight + fDetectionSneakLightMod.uValue.f) * (fLightLos * fDistance)
        * (100.0f - (float)aiObserverBlindness) / 100.0f * ((100.0f - (float)aiTargetChameleon) / 100.0f)
        * fSneakLightMult.uValue.f;
#endif
    if (fLight < 0.0f)
        fLight = 0.0f;
    float fUseTarget = 0.0f;
    if (abUseTargetSkill)
        fUseTarget = 1.0f;
    if (aiObserverSkill > 100)
        aiObserverSkill = 100;
    if (aiTargetSkill > 100)
        aiTargetSkill = 100;
    float fSkill = (fDistance * (float)aiObserverSkill - (float)aiTargetSkill * fUseTarget) * fSneakSkillMult.uValue.f;
    float fAttack = 0.0f;
    if (abAttacking)
        fAttack = fSneakTargetAttackBonus.uValue.f;
    if (abSwimming)
    {
        fSound = 0.0f;
        fLight = fSneakSwimmingLightMult.uValue.f * fLight;
    }
    if (abSleeping)
        fLight = fSneakSleepBonus.uValue.f;
    float fTotal = fSneakBaseValue.uValue.f + fSound + fLight + fAttack + fSkill;
    if (fTotal < 1.0f && fTotal > 0.0f)
        return 1;
    return (SInt32)fTotal;
}

extern SettingT<GameSettingCollection> fActorStrengthEncumbranceMult;

extern SettingT<GameSettingCollection> fMagickaReturnMult;

// Defined in TESShared/GamePlayFormulas.cpp.
extern SettingT<GameSettingCollection> fFatigueReturnBase;
// Defined in TESShared/GamePlayFormulas.cpp.
extern SettingT<GameSettingCollection> fFatigueReturnMult;
// Defined in TESShared/GamePlayFormulas.cpp.
extern SettingT<GameSettingCollection> fFatigueRunBase;
// Defined in TESShared/GamePlayFormulas.cpp.
extern SettingT<GameSettingCollection> fFatigueRunMult;

extern SettingT<GameSettingCollection> iMagicMaxPotionsMaster;

extern SettingT<GameSettingCollection> fBarterHaggleBase;

extern SettingT<GameSettingCollection> iBarterDispositionPenalty;

extern SettingT<GameSettingCollection> fMagicDiseaseTransferMult;
extern SettingT<GameSettingCollection> fAIEnergyLevelMult;
extern SettingT<GameSettingCollection> fAIEnergyLevelBase;
extern SettingT<GameSettingCollection> fAIMaxWanderTime;

namespace AiFormulas { bool ComputeShouldSendAlarm(SInt32 aiThreshold, SInt32 aiValue); float ComputeTimeTillNextIdle(SInt32 aiEngergyLevel); float ComputeTimeTillNextWander(SInt32 aiEnergy, float afFatigue); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546700 XB1.2.1 ? PC1.2 0x005467C0 PC1.1 0x0053AB10 PC1.0 0x0053B190 XB1.0 ?.
bool AiFormulas::ComputeShouldSendAlarm(SInt32 aiDispostiontotarget, SInt32 aiResponsiblity)
{
    if (aiDispostiontotarget < aiResponsiblity * fCrimeAlarmRespMult.uValue.f)
        return true;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00546720 XB1.2.1 ? PC1.2 0x005467E0 PC1.1 0x0053AB30 PC1.0 0x0053B1B0 XB1.0 ?.
float AiFormulas::ComputeTimeTillNextWander(SInt32 aiEngergyLevel, float afFatiguePercent)
{
    float fenergylevel = aiEngergyLevel * fAIEnergyLevelMult.uValue.f + fAIEnergyLevelBase.uValue.f;
    fenergylevel = GamePlayFormulas::CalcFatigueMult(afFatiguePercent) * fenergylevel;
    return (fAIMaxWanderTime.uValue.f - fenergylevel) * 0.5f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546770 XB1.2.1 ? PC1.2 0x00546830 PC1.1 0x0053AB70 PC1.0 0x0053B1F0 XB1.0 ?.
float AiFormulas::ComputeTimeTillNextIdle(SInt32 aiEngergyLevel)
{
    float fvalue = aiEngergyLevel * fAIEnergyLevelMult.uValue.f + fAIEnergyLevelBase.uValue.f;
    fvalue = fvalue + fAIIdleWaitTime.uValue.f;
    float fenergylevel = (100.0f - fvalue) / 100.0f;
    fenergylevel = (float)fabs(fenergylevel);
    if (fenergylevel <= 0.0f)
        return 0.0f;
    float result = 60.0f - fenergylevel * 40.0f;
    if (result < 0.0f)
        result = 0.0f;
    return result;
}

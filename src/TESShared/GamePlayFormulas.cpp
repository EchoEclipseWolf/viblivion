// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/GamePlayFormulas.cpp).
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
#include <d3dx9.h>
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
#include <hkdynamics/phantom/hkShapePhantom.h>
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
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include <ctype.h>
#include <d3dx9.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "SDK/BSMemory/CriticalSection.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include <stdio.h>
#include "TESShared/Magic/MagicFormulas.h"
#include "OblivionVersion.h"
#include "TESShared/Magic/MagicSystem.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/type/hkColor.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/TESDescription.h"
#include <time.h>
#include "TESShared/GlobalFunc.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"

extern SettingT<GameSettingCollection> fMagicFatigueDrainMult;
extern SettingT<GameSettingCollection> fMagicFatigueDrainBase;
extern SettingT<GameSettingCollection> fSkillUseSpecMult;
extern SettingT<GameSettingCollection> fSkillUseMajorMult;
extern SettingT<GameSettingCollection> fSkillUseMinorMult;
extern SettingT<GameSettingCollection> fSkillUseFactor;
extern SettingT<GameSettingCollection> fSkillUseExp;

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009EAA60 XB1.2.1 0x829EDD98 PC1.2 0x009EA780 PC1.1 0x009B7F80 PC1.0 0x009A9D80 XB1.0 ?.
// DEST PC1.2.1 0x00A1EE30 XB1.2.1 0x82A1BA80 PC1.2 0x00A1EB50 PC1.1 0x009F4460 PC1.0 0x009E2DE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37388 XB1.2.1 ? PC1.2 0x00B37388 PC1.1 0x00AF6FB0 PC1.0 0x00ADE0E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iActorLuckSkillBase("iActorLuckSkillBase", -20);
// INIT PC1.2.1 0x009EAA80 XB1.2.1 0x829EDDD8 PC1.2 0x009EA7A0 PC1.1 0x009B7FA0 PC1.0 0x009A9DA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EE40 XB1.2.1 0x82A1BA90 PC1.2 0x00A1EB60 PC1.1 0x009F4470 PC1.0 0x009E2DF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37390 XB1.2.1 ? PC1.2 0x00B37390 PC1.1 0x00AF6FA8 PC1.0 0x00ADE0D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorLuckSkillMult("fActorLuckSkillMult", 0.4f);
// INIT PC1.2.1 0x009EAAB0 XB1.2.1 0x829EDE18 PC1.2 0x009EA7D0 PC1.1 0x009B7FC0 PC1.0 0x009A9DC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EE50 XB1.2.1 0x82A1BAA0 PC1.2 0x00A1EB70 PC1.1 0x009F4480 PC1.0 0x009E2E00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37398 XB1.2.1 ? PC1.2 0x00B37398 PC1.1 0x00AF6A98 PC1.0 0x00ADDDA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArmorWeightLightMaxMod("fArmorWeightLightMaxMod", 0.6f);
// INIT PC1.2.1 0x009EAAE0 XB1.2.1 0x829EDE58 PC1.2 0x009EA800 PC1.1 0x009B7FE0 PC1.0 0x009A9DE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EE60 XB1.2.1 0x82A1BAB0 PC1.2 0x00A1EB80 PC1.1 0x009F4490 PC1.0 0x009E2E10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373A0 XB1.2.1 ? PC1.2 0x00B373A0 PC1.1 0x00AF6BE8 PC1.0 0x00ADDD60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorBaseSkill("iArmorBaseSkill", 50);
// INIT PC1.2.1 0x009EAB00 XB1.2.1 0x829EDE98 PC1.2 0x009EA820 PC1.1 0x009B8000 PC1.0 0x009A9E00 XB1.0 ?.
// DEST PC1.2.1 0x00A1EE70 XB1.2.1 0x82A1BAC0 PC1.2 0x00A1EB90 PC1.1 0x009F44A0 PC1.0 0x009E2E20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373A8 XB1.2.1 ? PC1.2 0x00B373A8 PC1.1 0x00AF6A64 PC1.0 0x00ADDE00 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorWeaponDesirabilityDamageMult("fActorWeaponDesirabilityDamageMult", 0.5f);
// INIT PC1.2.1 0x009EAB30 XB1.2.1 0x829EDED8 PC1.2 0x009EA850 PC1.1 0x009B8020 PC1.0 0x009A9E20 XB1.0 ?.
// DEST PC1.2.1 0x00A1EE80 XB1.2.1 0x82A1BAD0 PC1.2 0x00A1EBA0 PC1.1 0x009F44B0 PC1.0 0x009E2E30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373B0 XB1.2.1 ? PC1.2 0x00B373B0 PC1.1 0x00AF6AC0 PC1.0 0x00ADD9F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorWeaponDesirabilitySkillMult("fActorWeaponDesirabilitySkillMult", 1e+01f);
// INIT PC1.2.1 0x009EAB60 XB1.2.1 0x829EDF18 PC1.2 0x009EA880 PC1.1 0x009B8040 PC1.0 0x009A9E40 XB1.0 ?.
// DEST PC1.2.1 0x00A1EE90 XB1.2.1 0x82A1BAE0 PC1.2 0x00A1EBB0 PC1.1 0x009F44C0 PC1.0 0x009E2E40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373B8 XB1.2.1 ? PC1.2 0x00B373B8 PC1.1 0x00AF6A44 PC1.0 0x00ADDF10 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorArmorDesirabilityDamageMult("fActorArmorDesirabilityDamageMult", 0.5f);
// INIT PC1.2.1 0x009EAB90 XB1.2.1 0x829EDF58 PC1.2 0x009EA8B0 PC1.1 0x009B8060 PC1.0 0x009A9E60 XB1.0 ?.
// DEST PC1.2.1 0x00A1EEA0 XB1.2.1 0x82A1BAF0 PC1.2 0x00A1EBC0 PC1.1 0x009F44D0 PC1.0 0x009E2E50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373C0 XB1.2.1 ? PC1.2 0x00B373C0 PC1.1 0x00AF6BD0 PC1.0 0x00ADDC70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorArmorDesirabilitySkillMult("fActorArmorDesirabilitySkillMult", 1e+01f);
// INIT PC1.2.1 0x009EABC0 XB1.2.1 0x829EDF98 PC1.2 0x009EA8E0 PC1.1 0x009B8080 PC1.0 0x009A9E80 XB1.0 ?.
// DEST PC1.2.1 0x00A1EEB0 XB1.2.1 0x82A1BB00 PC1.2 0x00A1EBD0 PC1.1 0x009F44E0 PC1.0 0x009E2E60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373C8 XB1.2.1 ? PC1.2 0x00B373C8 PC1.1 0x00AF6E38 PC1.0 0x00ADDF80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fValueofItemForNoOwnership("fValueofItemForNoOwnership", 45.0f);
// INIT PC1.2.1 0x009EABF0 XB1.2.1 0x829EDFD8 PC1.2 0x009EA910 PC1.1 0x009B80A0 PC1.0 0x009A9EA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EEC0 XB1.2.1 0x82A1BB10 PC1.2 0x00A1EBE0 PC1.1 0x009F44F0 PC1.0 0x009E2E70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373D0 XB1.2.1 ? PC1.2 0x00B373D0 PC1.1 0x00AF6AA8 PC1.0 0x00ADDC38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveEncumEffect("fMoveEncumEffect", 0.4f);
// INIT PC1.2.1 0x009EAC20 XB1.2.1 0x829EE018 PC1.2 0x009EA940 PC1.1 0x009B80C0 PC1.0 0x009A9EC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EED0 XB1.2.1 0x82A1BB20 PC1.2 0x00A1EBF0 PC1.1 0x009F4500 PC1.0 0x009E2E80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373D8 XB1.2.1 ? PC1.2 0x00B373D8 PC1.1 0x00AF6A74 PC1.0 0x00ADDC18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveEncumEffectNoWea("fMoveEncumEffectNoWea", 0.3f);
// INIT PC1.2.1 0x009EAC50 XB1.2.1 0x829EE058 PC1.2 0x009EA970 PC1.1 0x009B80E0 PC1.0 0x009A9EE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EEE0 XB1.2.1 0x82A1BB30 PC1.2 0x00A1EC00 PC1.1 0x009F4510 PC1.0 0x009E2E90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373E0 XB1.2.1 ? PC1.2 0x00B373E0 PC1.1 0x00AF6D28 PC1.0 0x00ADE000 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveRunAthleticsMult("fMoveRunAthleticsMult", 1.0f);
// INIT PC1.2.1 0x009EAC80 XB1.2.1 0x829EE098 PC1.2 0x009EA9A0 PC1.1 0x009B8100 PC1.0 0x009A9F00 XB1.0 ?.
// DEST PC1.2.1 0x00A1EEF0 XB1.2.1 0x82A1BB40 PC1.2 0x00A1EC10 PC1.1 0x009F4520 PC1.0 0x009E2EA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373E8 XB1.2.1 ? PC1.2 0x00B373E8 PC1.1 0x00AF6B18 PC1.0 0x00ADDCA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveRunMult("fMoveRunMult", 3.0f);
// INIT PC1.2.1 0x009EACB0 XB1.2.1 0x829EE0D8 PC1.2 0x009EA9D0 PC1.1 0x009B8120 PC1.0 0x009A9F20 XB1.0 ?.
// DEST PC1.2.1 0x00A1EF00 XB1.2.1 0x82A1BB50 PC1.2 0x00A1EC20 PC1.1 0x009F4530 PC1.0 0x009E2EB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373F0 XB1.2.1 ? PC1.2 0x00B373F0 PC1.1 0x00AF6A90 PC1.0 0x00ADDF40 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveCharWalkMin("fMoveCharWalkMin", 9e+01f);
// INIT PC1.2.1 0x009EACE0 XB1.2.1 0x829EE118 PC1.2 0x009EAA00 PC1.1 0x009B8140 PC1.0 0x009A9F40 XB1.0 ?.
// DEST PC1.2.1 0x00A1EF10 XB1.2.1 0x82A1BB60 PC1.2 0x00A1EC30 PC1.1 0x009F4540 PC1.0 0x009E2EC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B373F8 XB1.2.1 ? PC1.2 0x00B373F8 PC1.1 0x00AF68E4 PC1.0 0x00ADDF28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveCharWalkMax("fMoveCharWalkMax", 1.3e+02f);
// INIT PC1.2.1 0x009EAD10 XB1.2.1 0x829EE158 PC1.2 0x009EAA30 PC1.1 0x009B8160 PC1.0 0x009A9F60 XB1.0 ?.
// DEST PC1.2.1 0x00A1EF20 XB1.2.1 0x82A1BB70 PC1.2 0x00A1EC40 PC1.1 0x009F4550 PC1.0 0x009E2ED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37400 XB1.2.1 ? PC1.2 0x00B37400 PC1.1 0x00AF6EA8 PC1.0 0x00ADE0C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveCreatureWalkMin("fMoveCreatureWalkMin", 5.0f);
// INIT PC1.2.1 0x009EAD40 XB1.2.1 0x829EE198 PC1.2 0x009EAA60 PC1.1 0x009B8180 PC1.0 0x009A9F80 XB1.0 ?.
// DEST PC1.2.1 0x00A1EF30 XB1.2.1 0x82A1BB80 PC1.2 0x00A1EC50 PC1.1 0x009F4560 PC1.0 0x009E2EE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37408 XB1.2.1 ? PC1.2 0x00B37408 PC1.1 0x00AF6E78 PC1.0 0x00ADDFC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveCreatureWalkMax("fMoveCreatureWalkMax", 3e+02f);
// INIT PC1.2.1 0x009EAD70 XB1.2.1 0x829EE1D8 PC1.2 0x009EAA90 PC1.1 0x009B81A0 PC1.0 0x009A9FA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EF40 XB1.2.1 0x82A1BB90 PC1.2 0x00A1EC60 PC1.1 0x009F4570 PC1.0 0x009E2EF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37410 XB1.2.1 ? PC1.2 0x00B37410 PC1.1 0x00AF6BBC PC1.0 0x00ADDE90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveWeightMin("fMoveWeightMin", 0.0f);
// INIT PC1.2.1 0x009EADA0 XB1.2.1 0x829EE218 PC1.2 0x009EAAC0 PC1.1 0x009B81C0 PC1.0 0x009A9FC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EF50 XB1.2.1 0x82A1BBA0 PC1.2 0x00A1EC70 PC1.1 0x009F4580 PC1.0 0x009E2F00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37418 XB1.2.1 ? PC1.2 0x00B37418 PC1.1 0x00AF6F98 PC1.0 0x00ADDB38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveWeightMax("fMoveWeightMax", 1e+02f);
// INIT PC1.2.1 0x009EADD0 XB1.2.1 0x829EE258 PC1.2 0x009EAAF0 PC1.1 0x009B81E0 PC1.0 0x009A9FE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EF60 XB1.2.1 0x82A1BBB0 PC1.2 0x00A1EC80 PC1.1 0x009F4590 PC1.0 0x009E2F10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37420 XB1.2.1 ? PC1.2 0x00B37420 PC1.1 0x00AF6B78 PC1.0 0x00ADDF88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveNoWeaponMult("fMoveNoWeaponMult", 1.2f);
// INIT PC1.2.1 0x009EAE00 XB1.2.1 0x829EE298 PC1.2 0x009EAB20 PC1.1 0x009B8200 PC1.0 0x009AA000 XB1.0 ?.
// DEST PC1.2.1 0x00A1EF70 XB1.2.1 0x82A1BBC0 PC1.2 0x00A1EC90 PC1.1 0x009F45A0 PC1.0 0x009E2F20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37428 XB1.2.1 ? PC1.2 0x00B37428 PC1.1 0x00AF66E0 PC1.0 0x00ADDBF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveSneakMult("fMoveSneakMult", 0.75f);
// INIT PC1.2.1 0x009EAE30 XB1.2.1 0x829EE2D8 PC1.2 0x009EAB50 PC1.1 0x009B8220 PC1.0 0x009AA020 XB1.0 ?.
// DEST PC1.2.1 0x00A1EF80 XB1.2.1 0x82A1BBD0 PC1.2 0x00A1ECA0 PC1.1 0x009F45B0 PC1.0 0x009E2F30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37430 XB1.2.1 ? PC1.2 0x00B37430 PC1.1 0x00AF6B80 PC1.0 0x00ADD940 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveSwimWalkBase("fMoveSwimWalkBase", 0.5f);
// INIT PC1.2.1 0x009EAE60 XB1.2.1 0x829EE318 PC1.2 0x009EAB80 PC1.1 0x009B8240 PC1.0 0x009AA040 XB1.0 ?.
// DEST PC1.2.1 0x00A1EF90 XB1.2.1 0x82A1BBE0 PC1.2 0x00A1ECB0 PC1.1 0x009F45C0 PC1.0 0x009E2F40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37438 XB1.2.1 ? PC1.2 0x00B37438 PC1.1 0x00AF6814 PC1.0 0x00ADDCC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveSwimWalkAthleticsMult("fMoveSwimWalkAthleticsMult", 0.02f);
// INIT PC1.2.1 0x009EAE90 XB1.2.1 0x829EE358 PC1.2 0x009EABB0 PC1.1 0x009B8260 PC1.0 0x009AA060 XB1.0 ?.
// DEST PC1.2.1 0x00A1EFA0 XB1.2.1 0x82A1BBF0 PC1.2 0x00A1ECC0 PC1.1 0x009F45D0 PC1.0 0x009E2F50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37440 XB1.2.1 ? PC1.2 0x00B37440 PC1.1 0x00AF6F2C PC1.0 0x00ADE088 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveSwimRunBase("fMoveSwimRunBase", 0.5f);
// INIT PC1.2.1 0x009EAEC0 XB1.2.1 0x829EE398 PC1.2 0x009EABE0 PC1.1 0x009B8280 PC1.0 0x009AA080 XB1.0 ?.
// DEST PC1.2.1 0x00A1EFB0 XB1.2.1 0x82A1BC00 PC1.2 0x00A1ECD0 PC1.1 0x009F45E0 PC1.0 0x009E2F60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37448 XB1.2.1 ? PC1.2 0x00B37448 PC1.1 0x00AF69EC PC1.0 0x00ADDB88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveSwimRunAthleticsMult("fMoveSwimRunAthleticsMult", 0.1f);
// INIT PC1.2.1 0x009EAEF0 XB1.2.1 0x829EE3D8 PC1.2 0x009EAC10 PC1.1 0x009B82A0 PC1.0 0x009AA0A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EFC0 XB1.2.1 0x82A1BC10 PC1.2 0x00A1ECE0 PC1.1 0x009F45F0 PC1.0 0x009E2F70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37450 XB1.2.1 ? PC1.2 0x00B37450 PC1.1 0x00AF6CE8 PC1.0 0x00ADDE48 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveMinFlySpeed("fMoveMinFlySpeed", 5.0f);
// INIT PC1.2.1 0x009EAF20 XB1.2.1 0x829EE418 PC1.2 0x009EAC40 PC1.1 0x009B82C0 PC1.0 0x009AA0C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EFD0 XB1.2.1 0x82A1BC20 PC1.2 0x00A1ECF0 PC1.1 0x009F4600 PC1.0 0x009E2F80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37458 XB1.2.1 ? PC1.2 0x00B37458 PC1.1 0x00AF6C78 PC1.0 0x00ADDC28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMoveMaxFlySpeed("fMoveMaxFlySpeed", 3e+02f);
// INIT PC1.2.1 0x009EAF50 XB1.2.1 0x829EE458 PC1.2 0x009EAC70 PC1.1 0x009B82E0 PC1.0 0x009AA0E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EFE0 XB1.2.1 0x82A1BC30 PC1.2 0x00A1ED00 PC1.1 0x009F4610 PC1.0 0x009E2F90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37460 XB1.2.1 ? PC1.2 0x00B37460 PC1.1 0x00AF6928 PC1.0 0x00ADD8B8 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fJumpFallTimeBase("fJumpFallTimeBase", 0.0f);
// INIT PC1.2.1 0x009EAF80 XB1.2.1 0x829EE498 PC1.2 0x009EACA0 PC1.1 0x009B8300 PC1.0 0x009AA100 XB1.0 ?.
// DEST PC1.2.1 0x00A1EFF0 XB1.2.1 0x82A1BC40 PC1.2 0x00A1ED10 PC1.1 0x009F4620 PC1.0 0x009E2FA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37468 XB1.2.1 ? PC1.2 0x00B37468 PC1.1 0x00AF6FF4 PC1.0 0x00ADE098 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fJumpFallTimeMult("fJumpFallTimeMult", 2e+01f);
// INIT PC1.2.1 0x009EAFB0 XB1.2.1 0x829EE4D8 PC1.2 0x009EACD0 PC1.1 0x009B8320 PC1.0 0x009AA120 XB1.0 ?.
// DEST PC1.2.1 0x00A1F000 XB1.2.1 0x82A1BC50 PC1.2 0x00A1ED20 PC1.1 0x009F4630 PC1.0 0x009E2FB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37470 XB1.2.1 ? PC1.2 0x00B37470 PC1.1 0x00AF6A4C PC1.0 0x00ADD8C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fJumpFallVelocityMin("fJumpFallVelocityMin", 6e+02f);
// INIT PC1.2.1 0x009EAFE0 XB1.2.1 0x829EE518 PC1.2 0x009EAD00 PC1.1 0x009B8340 PC1.0 0x009AA140 XB1.0 ?.
// DEST PC1.2.1 0x00A1F010 XB1.2.1 0x82A1BC60 PC1.2 0x00A1ED30 PC1.1 0x009F4640 PC1.0 0x009E2FC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37478 XB1.2.1 ? PC1.2 0x00B37478 PC1.1 0x00AF6A1C PC1.0 0x00ADDD40 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fJumpFallTimeMin("fJumpFallTimeMin", 0.2f);
// INIT PC1.2.1 0x009EB010 XB1.2.1 0x829EE558 PC1.2 0x009EAD30 PC1.1 0x009B8360 PC1.0 0x009AA160 XB1.0 ?.
// DEST PC1.2.1 0x00A1F020 XB1.2.1 0x82A1BC70 PC1.2 0x00A1ED40 PC1.1 0x009F4650 PC1.0 0x009E2FD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37480 XB1.2.1 ? PC1.2 0x00B37480 PC1.1 0x00AF6708 PC1.0 0x00ADD8B0 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fJumpFallSkillBase("fJumpFallSkillBase", 1.25f);
// INIT PC1.2.1 0x009EB040 XB1.2.1 0x829EE598 PC1.2 0x009EAD60 PC1.1 0x009B8380 PC1.0 0x009AA180 XB1.0 ?.
// DEST PC1.2.1 0x00A1F030 XB1.2.1 0x82A1BC80 PC1.2 0x00A1ED50 PC1.1 0x009F4660 PC1.0 0x009E2FE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37488 XB1.2.1 ? PC1.2 0x00B37488 PC1.1 0x00AF6C50 PC1.0 0x00ADDDD0 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fJumpFallSkillMult("fJumpFallSkillMult", -0.01f);
// INIT PC1.2.1 0x009EB070 XB1.2.1 0x829EE5D8 PC1.2 0x009EAD90 PC1.1 0x009B83A0 PC1.0 0x009AA1A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F040 XB1.2.1 0x82A1BC90 PC1.2 0x00A1ED60 PC1.1 0x009F4670 PC1.0 0x009E2FF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37490 XB1.2.1 ? PC1.2 0x00B37490 PC1.1 0x00AF6D80 PC1.0 0x00ADDED8 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fJumpFallRiderMult("fJumpFallRiderMult", 0.0f);
// INIT PC1.2.1 0x009EB0A0 XB1.2.1 0x829EE618 PC1.2 0x009EADC0 PC1.1 0x009B83C0 PC1.0 0x009AA1C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F050 XB1.2.1 0x82A1BCA0 PC1.2 0x00A1ED70 PC1.1 0x009F4680 PC1.0 0x009E3000 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37498 XB1.2.1 ? PC1.2 0x00B37498 PC1.1 0x00AF685C PC1.0 0x00ADD9F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fJumpHeightMin("fJumpHeightMin", 64.0f);
// INIT PC1.2.1 0x009EB0D0 XB1.2.1 0x829EE658 PC1.2 0x009EADF0 PC1.1 0x009B83E0 PC1.0 0x009AA1E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F060 XB1.2.1 0x82A1BCB0 PC1.2 0x00A1ED80 PC1.1 0x009F4690 PC1.0 0x009E3010 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374A0 XB1.2.1 ? PC1.2 0x00B374A0 PC1.1 0x00AF6F5C PC1.0 0x00ADE0B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fJumpHeightMax("fJumpHeightMax", 6e+02f);
// INIT PC1.2.1 0x009EB100 XB1.2.1 0x829EE698 PC1.2 0x009EAE20 PC1.1 0x009B8400 PC1.0 0x009AA200 XB1.0 ?.
// DEST PC1.2.1 0x00A1F070 XB1.2.1 0x82A1BCC0 PC1.2 0x00A1ED90 PC1.1 0x009F46A0 PC1.0 0x009E3020 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374A8 XB1.2.1 ? PC1.2 0x00B374A8 PC1.1 0x00AF6FB8 PC1.0 0x00ADE0E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fJumpDoubleMult("fJumpDoubleMult", 0.5f);
// INIT PC1.2.1 0x009EB130 XB1.2.1 0x829EE6D8 PC1.2 0x009EAE50 PC1.1 0x009B8420 PC1.0 0x009AA220 XB1.0 ?.
// DEST PC1.2.1 0x00A1F080 XB1.2.1 0x82A1BCD0 PC1.2 0x00A1EDA0 PC1.1 0x009F46B0 PC1.0 0x009E3030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374B0 XB1.2.1 ? PC1.2 0x00B374B0 PC1.1 0x00AF6834 PC1.0 0x00ADD9D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fJumpMoveBase("fJumpMoveBase", 0.0f);
// INIT PC1.2.1 0x009EB160 XB1.2.1 0x829EE718 PC1.2 0x009EAE80 PC1.1 0x009B8440 PC1.0 0x009AA240 XB1.0 ?.
// DEST PC1.2.1 0x00A1F090 XB1.2.1 0x82A1BCE0 PC1.2 0x00A1EDB0 PC1.1 0x009F46C0 PC1.0 0x009E3040 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374B8 XB1.2.1 ? PC1.2 0x00B374B8 PC1.1 0x00AF701C PC1.0 0x00ADE170 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fJumpMoveMult("fJumpMoveMult", 0.3f);
// INIT PC1.2.1 0x009EB190 XB1.2.1 0x829EE758 PC1.2 0x009EAEB0 PC1.1 0x009B8460 PC1.0 0x009AA260 XB1.0 ?.
// DEST PC1.2.1 0x00A1F0A0 XB1.2.1 0x82A1BCF0 PC1.2 0x00A1EDC0 PC1.1 0x009F46D0 PC1.0 0x009E3050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374C0 XB1.2.1 ? PC1.2 0x00B374C0 PC1.1 0x00AF6F34 PC1.0 0x00ADDD08 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPerkHeavyArmorJumpSum("iPerkHeavyArmorJumpSum", 35);
// INIT PC1.2.1 0x009EB1B0 XB1.2.1 0x829EE798 PC1.2 0x009EAED0 PC1.1 0x009B8480 PC1.0 0x009AA280 XB1.0 ?.
// DEST PC1.2.1 0x00A1F0B0 XB1.2.1 0x82A1BD00 PC1.2 0x00A1EDD0 PC1.1 0x009F46E0 PC1.0 0x009E3060 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374C8 XB1.2.1 ? PC1.2 0x00B374C8 PC1.1 0x00AF68F8 PC1.0 0x00ADD8D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPerkHeavyArmorSinkSum("iPerkHeavyArmorSinkSum", 35);
// INIT PC1.2.1 0x009EB1D0 XB1.2.1 0x829EE7D8 PC1.2 0x009EAEF0 PC1.1 0x009B84A0 PC1.0 0x009AA2A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F0C0 XB1.2.1 0x82A1BD10 PC1.2 0x00A1EDE0 PC1.1 0x009F46F0 PC1.0 0x009E3070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374D0 XB1.2.1 ? PC1.2 0x00B374D0 PC1.1 0x00AF6AD0 PC1.0 0x00ADDA28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkHeavyArmorSinkGravityMult("fPerkHeavyArmorSinkGravityMult", 15.0f);
// INIT PC1.2.1 0x009EB200 XB1.2.1 0x829EE818 PC1.2 0x009EAF20 PC1.1 0x009B84C0 PC1.0 0x009AA2C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F0D0 XB1.2.1 0x82A1BD20 PC1.2 0x00A1EDF0 PC1.1 0x009F4700 PC1.0 0x009E3080 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374D8 XB1.2.1 ? PC1.2 0x00B374D8 PC1.1 0x00AF70A4 PC1.0 0x00ADE1D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkHeavyArmorExpertSpeedMult("fPerkHeavyArmorExpertSpeedMult", 0.5f);
// INIT PC1.2.1 0x009EB230 XB1.2.1 0x829EE858 PC1.2 0x009EAF50 PC1.1 0x009B84E0 PC1.0 0x009AA2E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F0E0 XB1.2.1 0x82A1BD30 PC1.2 0x00A1EE00 PC1.1 0x009F4710 PC1.0 0x009E3090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374E0 XB1.2.1 ? PC1.2 0x00B374E0 PC1.1 0x00AF7054 PC1.0 0x00ADE180 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkHeavyArmorMasterSpeedMult("fPerkHeavyArmorMasterSpeedMult", 0.0f);
// INIT PC1.2.1 0x009EB260 XB1.2.1 0x829EE898 PC1.2 0x009EAF80 PC1.1 0x009B8500 PC1.0 0x009AA300 XB1.0 ?.
// DEST PC1.2.1 0x00A1F0F0 XB1.2.1 0x82A1BD40 PC1.2 0x00A1EE10 PC1.1 0x009F4720 PC1.0 0x009E30A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374E8 XB1.2.1 ? PC1.2 0x00B374E8 PC1.1 0x00AF67B0 PC1.0 0x00ADD9B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkLightArmorExpertSpeedMult("fPerkLightArmorExpertSpeedMult", 0.0f);
// INIT PC1.2.1 0x009EB290 XB1.2.1 0x829EE8D8 PC1.2 0x009EAFB0 PC1.1 0x009B8520 PC1.0 0x009AA320 XB1.0 ?.
// DEST PC1.2.1 0x00A1F100 XB1.2.1 0x82A1BD50 PC1.2 0x00A1EE20 PC1.1 0x009F4730 PC1.0 0x009E30B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374F0 XB1.2.1 ? PC1.2 0x00B374F0 PC1.1 0x00AF6D98 PC1.0 0x00ADDD38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkLightArmorNoviceDamageMult("fPerkLightArmorNoviceDamageMult", 1.5f);
// INIT PC1.2.1 0x009EB2C0 XB1.2.1 0x829EE918 PC1.2 0x009EAFE0 PC1.1 0x009B8540 PC1.0 0x009AA340 XB1.0 ?.
// DEST PC1.2.1 0x00A1F110 XB1.2.1 0x82A1BD60 PC1.2 0x00A1EE30 PC1.1 0x009F4740 PC1.0 0x009E30C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B374F8 XB1.2.1 ? PC1.2 0x00B374F8 PC1.1 0x00AF6C30 PC1.0 0x00ADDDC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkHeavyArmorNoviceDamageMult("fPerkHeavyArmorNoviceDamageMult", 1.5f);
// INIT PC1.2.1 0x009EB2F0 XB1.2.1 0x829EE958 PC1.2 0x009EB010 PC1.1 0x009B8560 PC1.0 0x009AA360 XB1.0 ?.
// DEST PC1.2.1 0x00A1F120 XB1.2.1 0x82A1BD70 PC1.2 0x00A1EE40 PC1.1 0x009F4750 PC1.0 0x009E30D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37500 XB1.2.1 ? PC1.2 0x00B37500 PC1.1 0x00AF681C PC1.0 0x00ADE058 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkHeavyArmorJourneymanDamageMult("fPerkHeavyArmorJourneymanDamageMult", 0.5f);
// INIT PC1.2.1 0x009EB320 XB1.2.1 0x829EE998 PC1.2 0x009EB040 PC1.1 0x009B8580 PC1.0 0x009AA380 XB1.0 ?.
// DEST PC1.2.1 0x00A1F130 XB1.2.1 0x82A1BD80 PC1.2 0x00A1EE50 PC1.1 0x009F4760 PC1.0 0x009E30E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37508 XB1.2.1 ? PC1.2 0x00B37508 PC1.1 0x00AF6E40 PC1.0 0x00ADDC98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkLightArmorJourneymanDamageMult("fPerkLightArmorJourneymanDamageMult", 0.5f);
// INIT PC1.2.1 0x009EB350 XB1.2.1 0x829EE9D8 PC1.2 0x009EB070 PC1.1 0x009B85A0 PC1.0 0x009AA3A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F140 XB1.2.1 0x82A1BD90 PC1.2 0x00A1EE60 PC1.1 0x009F4770 PC1.0 0x009E30F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37510 XB1.2.1 ? PC1.2 0x00B37510 PC1.1 0x00AF66C8 PC1.0 0x00ADDAF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkJumpFatigueExpertMult("fPerkJumpFatigueExpertMult", 0.5f);
// INIT PC1.2.1 0x009EB380 XB1.2.1 0x829EEA18 PC1.2 0x009EB0A0 PC1.1 0x009B85C0 PC1.0 0x009AA3C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F150 XB1.2.1 0x82A1BDA0 PC1.2 0x00A1EE70 PC1.1 0x009F4780 PC1.0 0x009E3100 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37518 XB1.2.1 ? PC1.2 0x00B37518 PC1.1 0x00AF6CD0 PC1.0 0x00ADD9C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iHorseTurnDegreesPerSecond("iHorseTurnDegreesPerSecond", 45);
// INIT PC1.2.1 0x009EB3A0 XB1.2.1 0x829EEA58 PC1.2 0x009EB0C0 PC1.1 0x009B85E0 PC1.0 0x009AA3E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F160 XB1.2.1 0x82A1BDB0 PC1.2 0x00A1EE80 PC1.1 0x009F4790 PC1.0 0x009E3110 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37520 XB1.2.1 ? PC1.2 0x00B37520 PC1.1 0x00AF6B94 PC1.0 0x00ADDC30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iHorseTurnDegreesRampUpPerSecond("iHorseTurnDegreesRampUpPerSecond", 80);
// INIT PC1.2.1 0x009EB3C0 XB1.2.1 0x829EEA98 PC1.2 0x009EB0E0 PC1.1 0x009B8600 PC1.0 0x009AA400 XB1.0 ?.
// DEST PC1.2.1 0x00A1F170 XB1.2.1 0x82A1BDC0 PC1.2 0x00A1EE90 PC1.1 0x009F47A0 PC1.0 0x009E3120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37528 XB1.2.1 0x82A724F4 PC1.2 0x00B37528 PC1.1 0x00AF6C10 PC1.0 0x00ADDBE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMinDistanceUseHorse("fMinDistanceUseHorse", 1e+04f);
// INIT PC1.2.1 0x009EB3F0 XB1.2.1 0x829EEAD8 PC1.2 0x009EB110 PC1.1 0x009B8620 PC1.0 0x009AA420 XB1.0 ?.
// DEST PC1.2.1 0x00A1F180 XB1.2.1 0x82A1BDD0 PC1.2 0x00A1EEA0 PC1.1 0x009F47B0 PC1.0 0x009E3130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37530 XB1.2.1 ? PC1.2 0x00B37530 PC1.1 0x00AF706C PC1.0 0x00ADDC60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueBase("fFatigueBase", 1.25f);
// INIT PC1.2.1 0x009EB420 XB1.2.1 0x829EEB18 PC1.2 0x009EB140 PC1.1 0x009B8640 PC1.0 0x009AA440 XB1.0 ?.
// DEST PC1.2.1 0x00A1F190 XB1.2.1 0x82A1BDE0 PC1.2 0x00A1EEB0 PC1.1 0x009F47C0 PC1.0 0x009E3140 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37538 XB1.2.1 ? PC1.2 0x00B37538 PC1.1 0x00AF6D48 PC1.0 0x00ADDEB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueMult("fFatigueMult", 0.5f);
// INIT PC1.2.1 0x009EB450 XB1.2.1 0x829EEB58 PC1.2 0x009EB170 PC1.1 0x009B8660 PC1.0 0x009AA460 XB1.0 ?.
// DEST PC1.2.1 0x00A1F1A0 XB1.2.1 0x82A1BDF0 PC1.2 0x00A1EEC0 PC1.1 0x009F47D0 PC1.0 0x009E3150 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37540 XB1.2.1 ? PC1.2 0x00B37540 PC1.1 0x00AF6ED8 PC1.0 0x00ADDE40 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueReturnBase("fFatigueReturnBase", 1e+01f);
// INIT PC1.2.1 0x009EB480 XB1.2.1 0x829EEB98 PC1.2 0x009EB1A0 PC1.1 0x009B8680 PC1.0 0x009AA480 XB1.0 ?.
// DEST PC1.2.1 0x00A1F1B0 XB1.2.1 0x82A1BE00 PC1.2 0x00A1EED0 PC1.1 0x009F47E0 PC1.0 0x009E3160 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37548 XB1.2.1 ? PC1.2 0x00B37548 PC1.1 0x00AF6E68 PC1.0 0x00ADDFB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueReturnMult("fFatigueReturnMult", 0.0f);
// INIT PC1.2.1 0x009EB4B0 XB1.2.1 0x829EEBD8 PC1.2 0x009EB1D0 PC1.1 0x009B86A0 PC1.0 0x009AA4A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F1C0 XB1.2.1 0x82A1BE10 PC1.2 0x00A1EEE0 PC1.1 0x009F47F0 PC1.0 0x009E3170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37550 XB1.2.1 ? PC1.2 0x00B37550 PC1.1 0x00AF67A0 PC1.0 0x00ADD930 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueRunBase("fFatigueRunBase", 8.0f);
// INIT PC1.2.1 0x009EB4E0 XB1.2.1 0x829EEC18 PC1.2 0x009EB200 PC1.1 0x009B86C0 PC1.0 0x009AA4C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F1D0 XB1.2.1 0x82A1BE20 PC1.2 0x00A1EEF0 PC1.1 0x009F4800 PC1.0 0x009E3180 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37558 XB1.2.1 ? PC1.2 0x00B37558 PC1.1 0x00AF6F64 PC1.0 0x00ADE0B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueRunMult("fFatigueRunMult", 0.0f);
// INIT PC1.2.1 0x009EB510 XB1.2.1 0x829EEC58 PC1.2 0x009EB230 PC1.1 0x009B86E0 PC1.0 0x009AA4E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F1E0 XB1.2.1 0x82A1BE30 PC1.2 0x00A1EF00 PC1.1 0x009F4810 PC1.0 0x009E3190 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37560 XB1.2.1 ? PC1.2 0x00B37560 PC1.1 0x00AF6FA0 PC1.0 0x00ADD9C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueJumpBase("fFatigueJumpBase", 4.0f);
// INIT PC1.2.1 0x009EB540 XB1.2.1 0x829EEC98 PC1.2 0x009EB260 PC1.1 0x009B8700 PC1.0 0x009AA500 XB1.0 ?.
// DEST PC1.2.1 0x00A1F1F0 XB1.2.1 0x82A1BE40 PC1.2 0x00A1EF10 PC1.1 0x009F4820 PC1.0 0x009E31A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37568 XB1.2.1 ? PC1.2 0x00B37568 PC1.1 0x00AF6A88 PC1.0 0x00ADDFC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueJumpMult("fFatigueJumpMult", 4.0f);
// INIT PC1.2.1 0x009EB570 XB1.2.1 0x829EECD8 PC1.2 0x009EB290 PC1.1 0x009B8720 PC1.0 0x009AA520 XB1.0 ?.
// DEST PC1.2.1 0x00A1F200 XB1.2.1 0x82A1BE50 PC1.2 0x00A1EF20 PC1.1 0x009F4830 PC1.0 0x009E31B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37570 XB1.2.1 ? PC1.2 0x00B37570 PC1.1 0x00AF6C60 PC1.0 0x00ADDB30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorStrengthEncumbranceMult("fActorStrengthEncumbranceMult", 5.0f);
// INIT PC1.2.1 0x009EB5A0 XB1.2.1 0x829EED18 PC1.2 0x009EB2C0 PC1.1 0x009B8740 PC1.0 0x009AA540 XB1.0 ?.
// DEST PC1.2.1 0x00A1F210 XB1.2.1 0x82A1BE60 PC1.2 0x00A1EF30 PC1.1 0x009F4840 PC1.0 0x009E31C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37578 XB1.2.1 ? PC1.2 0x00B37578 PC1.1 0x00AF7074 PC1.0 0x00ADDCA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorSwimBreathBase("fActorSwimBreathBase", 1e+01f);
// INIT PC1.2.1 0x009EB5D0 XB1.2.1 0x829EED58 PC1.2 0x009EB2F0 PC1.1 0x009B8760 PC1.0 0x009AA560 XB1.0 ?.
// DEST PC1.2.1 0x00A1F220 XB1.2.1 0x82A1BE70 PC1.2 0x00A1EF40 PC1.1 0x009F4850 PC1.0 0x009E31D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37580 XB1.2.1 ? PC1.2 0x00B37580 PC1.1 0x00AF6D88 PC1.0 0x00ADDEF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorSwimBreathMult("fActorSwimBreathMult", 0.5f);
// INIT PC1.2.1 0x009EB600 XB1.2.1 0x829EED98 PC1.2 0x009EB320 PC1.1 0x009B8780 PC1.0 0x009AA580 XB1.0 ?.
// DEST PC1.2.1 0x00A1F230 XB1.2.1 0x82A1BE80 PC1.2 0x00A1EF50 PC1.1 0x009F4860 PC1.0 0x009E31E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37588 XB1.2.1 ? PC1.2 0x00B37588 PC1.1 0x00AF6894 PC1.0 0x00ADDEC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorSwimBreathDamage("fActorSwimBreathDamage", 0.2f);
// INIT PC1.2.1 0x009EB630 XB1.2.1 0x829EEDD8 PC1.2 0x009EB350 PC1.1 0x009B87A0 PC1.0 0x009AA5A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F240 XB1.2.1 0x82A1BE90 PC1.2 0x00A1EF60 PC1.1 0x009F4870 PC1.0 0x009E31F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37590 XB1.2.1 ? PC1.2 0x00B37590 PC1.1 0x00AF6E20 PC1.0 0x00ADDA38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBarterDispBase("fBarterDispBase", 1.5f);
// INIT PC1.2.1 0x009EB660 XB1.2.1 0x829EEE18 PC1.2 0x009EB380 PC1.1 0x009B87C0 PC1.0 0x009AA5C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F250 XB1.2.1 0x82A1BEA0 PC1.2 0x00A1EF70 PC1.1 0x009F4880 PC1.0 0x009E3200 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37598 XB1.2.1 ? PC1.2 0x00B37598 PC1.1 0x00AF702C PC1.0 0x00ADE160 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBarterHaggleDispMult("fBarterHaggleDispMult", 0.5f);
// INIT PC1.2.1 0x009EB690 XB1.2.1 0x829EEE58 PC1.2 0x009EB3B0 PC1.1 0x009B87E0 PC1.0 0x009AA5E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F260 XB1.2.1 0x82A1BEB0 PC1.2 0x00A1EF80 PC1.1 0x009F4890 PC1.0 0x009E3210 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375A0 XB1.2.1 ? PC1.2 0x00B375A0 PC1.1 0x00AF6700 PC1.0 0x00ADD990 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBarterBuyBase("fBarterBuyBase", 3e+02f);
// INIT PC1.2.1 0x009EB6C0 XB1.2.1 0x829EEE98 PC1.2 0x009EB3E0 PC1.1 0x009B8800 PC1.0 0x009AA600 XB1.0 ?.
// DEST PC1.2.1 0x00A1F270 XB1.2.1 0x82A1BEC0 PC1.2 0x00A1EF90 PC1.1 0x009F48A0 PC1.0 0x009E3220 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375A8 XB1.2.1 ? PC1.2 0x00B375A8 PC1.1 0x00AF6948 PC1.0 0x00ADDE20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBarterSellBase("fBarterSellBase", -1e+01f);
// INIT PC1.2.1 0x009EB6F0 XB1.2.1 0x829EEED8 PC1.2 0x009EB410 PC1.1 0x009B8820 PC1.0 0x009AA620 XB1.0 ?.
// DEST PC1.2.1 0x00A1F280 XB1.2.1 0x82A1BED0 PC1.2 0x00A1EFA0 PC1.1 0x009F48B0 PC1.0 0x009E3230 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375B0 XB1.2.1 ? PC1.2 0x00B375B0 PC1.1 0x00AF6900 PC1.0 0x00ADDAB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBarterBuyMult("fBarterBuyMult", 9.9f);
// INIT PC1.2.1 0x009EB720 XB1.2.1 0x829EEF18 PC1.2 0x009EB440 PC1.1 0x009B8840 PC1.0 0x009AA640 XB1.0 ?.
// DEST PC1.2.1 0x00A1F290 XB1.2.1 0x82A1BEE0 PC1.2 0x00A1EFB0 PC1.1 0x009F48C0 PC1.0 0x009E3240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375B8 XB1.2.1 ? PC1.2 0x00B375B8 PC1.1 0x00AF6C68 PC1.0 0x00ADDCB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBarterSellMult("fBarterSellMult", 5.0f);
// INIT PC1.2.1 0x009EB750 XB1.2.1 0x829EEF58 PC1.2 0x009EB470 PC1.1 0x009B8860 PC1.0 0x009AA660 XB1.0 ?.
// DEST PC1.2.1 0x00A1F2A0 XB1.2.1 0x82A1BEF0 PC1.2 0x00A1EFC0 PC1.1 0x009F48D0 PC1.0 0x009E3250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375C0 XB1.2.1 ? PC1.2 0x00B375C0 PC1.1 0x00AF6B08 PC1.0 0x00ADDC80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBarterHaggleBase("fBarterHaggleBase", 0.55f);
// INIT PC1.2.1 0x009EB780 XB1.2.1 0x829EEF98 PC1.2 0x009EB4A0 PC1.1 0x009B8880 PC1.0 0x009AA680 XB1.0 ?.
// DEST PC1.2.1 0x00A1F2B0 XB1.2.1 0x82A1BF00 PC1.2 0x00A1EFD0 PC1.1 0x009F48E0 PC1.0 0x009E3260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375C8 XB1.2.1 ? PC1.2 0x00B375C8 PC1.1 0x00AF6F04 PC1.0 0x00ADDF68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBarterHaggleMax("fBarterHaggleMax", 4e+01f);
// INIT PC1.2.1 0x009EB7B0 XB1.2.1 0x829EEFD8 PC1.2 0x009EB4D0 PC1.1 0x009B88A0 PC1.0 0x009AA6A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F2C0 XB1.2.1 0x82A1BF10 PC1.2 0x00A1EFE0 PC1.1 0x009F48F0 PC1.0 0x009E3270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375D0 XB1.2.1 ? PC1.2 0x00B375D0 PC1.1 0x00AF6738 PC1.0 0x00ADD910 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBarterHaggleCurve("fBarterHaggleCurve", 1.0f);
// INIT PC1.2.1 0x009EB7E0 XB1.2.1 0x829EF018 PC1.2 0x009EB500 PC1.1 0x009B88C0 PC1.0 0x009AA6C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F2D0 XB1.2.1 0x82A1BF20 PC1.2 0x00A1EFF0 PC1.1 0x009F4900 PC1.0 0x009E3280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375D8 XB1.2.1 ? PC1.2 0x00B375D8 PC1.1 0x00AF6DD8 PC1.0 0x00ADE178 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBarterDispositionMod("fBarterDispositionMod", 0.01f);
// INIT PC1.2.1 0x009EB810 XB1.2.1 0x829EF058 PC1.2 0x009EB530 PC1.1 0x009B88E0 PC1.0 0x009AA6E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F2E0 XB1.2.1 0x82A1BF30 PC1.2 0x00A1F000 PC1.1 0x009F4910 PC1.0 0x009E3290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375E0 XB1.2.1 ? PC1.2 0x00B375E0 PC1.1 0x00AF6C48 PC1.0 0x00ADDD98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iBarterDispositionPenalty("iBarterDispositionPenalty", -1);
// INIT PC1.2.1 0x009EB830 XB1.2.1 0x829EF098 PC1.2 0x009EB550 PC1.1 0x009B8900 PC1.0 0x009AA700 XB1.0 ?.
// DEST PC1.2.1 0x00A1F2F0 XB1.2.1 0x82A1BF40 PC1.2 0x00A1F010 PC1.1 0x009F4920 PC1.0 0x009E32A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375E8 XB1.2.1 0x82A725B4 PC1.2 0x00B375E8 PC1.1 0x00AF6750 PC1.0 0x00ADD8F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPerkExtraBarterGoldMaster("iPerkExtraBarterGoldMaster", 200);
// INIT PC1.2.1 0x009EB850 XB1.2.1 0x829EF0D8 PC1.2 0x009EB570 PC1.1 0x009B8920 PC1.0 0x009AA720 XB1.0 ?.
// DEST PC1.2.1 0x00A1F300 XB1.2.1 0x82A1BF50 PC1.2 0x00A1F020 PC1.1 0x009F4930 PC1.0 0x009E32B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375F0 XB1.2.1 ? PC1.2 0x00B375F0 PC1.1 0x00AF70E0 PC1.0 0x00ADE220 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fPerkAthleticsNoviceFatigueMult("fPerkAthleticsNoviceFatigueMult", 1.0f);
// INIT PC1.2.1 0x009EB880 XB1.2.1 0x829EF118 PC1.2 0x009EB5A0 PC1.1 0x009B8940 PC1.0 0x009AA740 XB1.0 ?.
// DEST PC1.2.1 0x00A1F310 XB1.2.1 0x82A1BF60 PC1.2 0x00A1F030 PC1.1 0x009F4940 PC1.0 0x009E32C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B375F8 XB1.2.1 ? PC1.2 0x00B375F8 PC1.1 0x00AF6920 PC1.0 0x00ADDC50 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fPerkAthleticsApprenticeFatigueMult("fPerkAthleticsApprenticeFatigueMult", 0.75f);
// INIT PC1.2.1 0x009EB8B0 XB1.2.1 0x829EF158 PC1.2 0x009EB5D0 PC1.1 0x009B8960 PC1.0 0x009AA760 XB1.0 ?.
// DEST PC1.2.1 0x00A1F320 XB1.2.1 0x82A1BF70 PC1.2 0x00A1F040 PC1.1 0x009F4950 PC1.0 0x009E32D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37600 XB1.2.1 ? PC1.2 0x00B37600 PC1.1 0x00AF6AB0 PC1.0 0x00ADDC40 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fPerkAthleticsJourneymanFatigueMult("fPerkAthleticsJourneymanFatigueMult", 0.5f);
// INIT PC1.2.1 0x009EB8E0 XB1.2.1 0x829EF198 PC1.2 0x009EB600 PC1.1 0x009B8980 PC1.0 0x009AA780 XB1.0 ?.
// DEST PC1.2.1 0x00A1F330 XB1.2.1 0x82A1BF80 PC1.2 0x00A1F050 PC1.1 0x009F4960 PC1.0 0x009E32E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37608 XB1.2.1 ? PC1.2 0x00B37608 PC1.1 0x00AF7094 PC1.0 0x00ADE010 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fPerkAthleticsExpertFatigueMult("fPerkAthleticsExpertFatigueMult", 0.25f);
// INIT PC1.2.1 0x009EB910 XB1.2.1 0x829EF1D8 PC1.2 0x009EB630 PC1.1 0x009B89A0 PC1.0 0x009AA7A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F340 XB1.2.1 0x82A1BF90 PC1.2 0x00A1F060 PC1.1 0x009F4970 PC1.0 0x009E32F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37610 XB1.2.1 ? PC1.2 0x00B37610 PC1.1 0x00AF68BC PC1.0 0x00ADD848 XB1.0 ?. Name src: EXE
SettingT<GameSettingCollection> gs_fPerkAthleticsMasterFatigueMult("fPerkAthleticsMasterFatigueMult", 0.0f);
// INIT PC1.2.1 0x009EB940 XB1.2.1 0x829EF218 PC1.2 0x009EB660 PC1.1 0x009B89C0 PC1.0 0x009AA7C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F350 XB1.2.1 0x82A1BFA0 PC1.2 0x00A1F070 PC1.1 0x009F4980 PC1.0 0x009E3300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37618 XB1.2.1 ? PC1.2 0x00B37618 PC1.1 0x00AF6CF0 PC1.0 0x00ADDE38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLevelUpSkillCount("iLevelUpSkillCount", 10);
// INIT PC1.2.1 0x009EB960 XB1.2.1 0x829EF258 PC1.2 0x009EB680 PC1.1 0x009B89E0 PC1.0 0x009AA7E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F360 XB1.2.1 0x82A1BFB0 PC1.2 0x00A1F080 PC1.1 0x009F4990 PC1.0 0x009E3310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37620 XB1.2.1 ? PC1.2 0x00B37620 PC1.1 0x00AF6F54 PC1.0 0x00ADE240 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLevelUp01Mult("iLevelUp01Mult", 2);
// INIT PC1.2.1 0x009EB980 XB1.2.1 0x829EF298 PC1.2 0x009EB6A0 PC1.1 0x009B8A00 PC1.0 0x009AA800 XB1.0 ?.
// DEST PC1.2.1 0x00A1F370 XB1.2.1 0x82A1BFC0 PC1.2 0x00A1F090 PC1.1 0x009F49A0 PC1.0 0x009E3320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37628 XB1.2.1 ? PC1.2 0x00B37628 PC1.1 0x00AF6798 PC1.0 0x00ADDA48 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLevelUp02Mult("iLevelUp02Mult", 2);
// INIT PC1.2.1 0x009EB9A0 XB1.2.1 0x829EF2D8 PC1.2 0x009EB6C0 PC1.1 0x009B8A20 PC1.0 0x009AA820 XB1.0 ?.
// DEST PC1.2.1 0x00A1F380 XB1.2.1 0x82A1BFD0 PC1.2 0x00A1F0A0 PC1.1 0x009F49B0 PC1.0 0x009E3330 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37630 XB1.2.1 ? PC1.2 0x00B37630 PC1.1 0x00AF6EC0 PC1.0 0x00ADE008 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLevelUp03Mult("iLevelUp03Mult", 2);
// INIT PC1.2.1 0x009EB9C0 XB1.2.1 0x829EF318 PC1.2 0x009EB6E0 PC1.1 0x009B8A40 PC1.0 0x009AA840 XB1.0 ?.
// DEST PC1.2.1 0x00A1F390 XB1.2.1 0x82A1BFE0 PC1.2 0x00A1F0B0 PC1.1 0x009F49C0 PC1.0 0x009E3340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37638 XB1.2.1 ? PC1.2 0x00B37638 PC1.1 0x00AF6EC8 PC1.0 0x00ADE018 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLevelUp04Mult("iLevelUp04Mult", 2);
// INIT PC1.2.1 0x009EB9E0 XB1.2.1 0x829EF358 PC1.2 0x009EB700 PC1.1 0x009B8A60 PC1.0 0x009AA860 XB1.0 ?.
// DEST PC1.2.1 0x00A1F3A0 XB1.2.1 0x82A1BFF0 PC1.2 0x00A1F0C0 PC1.1 0x009F49D0 PC1.0 0x009E3350 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37640 XB1.2.1 ? PC1.2 0x00B37640 PC1.1 0x00AF6B48 PC1.0 0x00ADDCD0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLevelUp05Mult("iLevelUp05Mult", 3);
// INIT PC1.2.1 0x009EBA00 XB1.2.1 0x829EF398 PC1.2 0x009EB720 PC1.1 0x009B8A80 PC1.0 0x009AA880 XB1.0 ?.
// DEST PC1.2.1 0x00A1F3B0 XB1.2.1 0x82A1C000 PC1.2 0x00A1F0D0 PC1.1 0x009F49E0 PC1.0 0x009E3360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37648 XB1.2.1 ? PC1.2 0x00B37648 PC1.1 0x00AF6F44 PC1.0 0x00ADE0A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLevelUp06Mult("iLevelUp06Mult", 3);
// INIT PC1.2.1 0x009EBA20 XB1.2.1 0x829EF3D8 PC1.2 0x009EB740 PC1.1 0x009B8AA0 PC1.0 0x009AA8A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F3C0 XB1.2.1 0x82A1C010 PC1.2 0x00A1F0E0 PC1.1 0x009F49F0 PC1.0 0x009E3370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37650 XB1.2.1 ? PC1.2 0x00B37650 PC1.1 0x00AF7034 PC1.0 0x00ADDD68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLevelUp07Mult("iLevelUp07Mult", 3);
// INIT PC1.2.1 0x009EBA40 XB1.2.1 0x829EF418 PC1.2 0x009EB760 PC1.1 0x009B8AC0 PC1.0 0x009AA8C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F3D0 XB1.2.1 0x82A1C020 PC1.2 0x00A1F0F0 PC1.1 0x009F4A00 PC1.0 0x009E3380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37658 XB1.2.1 ? PC1.2 0x00B37658 PC1.1 0x00AF6BC4 PC1.0 0x00ADDD28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLevelUp08Mult("iLevelUp08Mult", 4);
// INIT PC1.2.1 0x009EBA60 XB1.2.1 0x829EF458 PC1.2 0x009EB780 PC1.1 0x009B8AE0 PC1.0 0x009AA8E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F3E0 XB1.2.1 0x82A1C030 PC1.2 0x00A1F100 PC1.1 0x009F4A10 PC1.0 0x009E3390 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37660 XB1.2.1 ? PC1.2 0x00B37660 PC1.1 0x00AF6DB8 PC1.0 0x00ADDF18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLevelUp09Mult("iLevelUp09Mult", 4);
// INIT PC1.2.1 0x009EBA80 XB1.2.1 0x829EF498 PC1.2 0x009EB7A0 PC1.1 0x009B8B00 PC1.0 0x009AA900 XB1.0 ?.
// DEST PC1.2.1 0x00A1F3F0 XB1.2.1 0x82A1C040 PC1.2 0x00A1F110 PC1.1 0x009F4A20 PC1.0 0x009E33A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37668 XB1.2.1 ? PC1.2 0x00B37668 PC1.1 0x00AF6988 PC1.0 0x00ADE238 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLevelUp10Mult("iLevelUp10Mult", 5);
// INIT PC1.2.1 0x009EBAA0 XB1.2.1 0x829EF4D8 PC1.2 0x009EB7C0 PC1.1 0x009B8B20 PC1.0 0x009AA920 XB1.0 ?.
// DEST PC1.2.1 0x00A1F400 XB1.2.1 0x82A1C050 PC1.2 0x00A1F120 PC1.1 0x009F4A30 PC1.0 0x009E33B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37670 XB1.2.1 ? PC1.2 0x00B37670 PC1.1 0x00AF6E08 PC1.0 0x00ADE070 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSkillUseSpecMult("fSkillUseSpecMult", 0.75f);
// INIT PC1.2.1 0x009EBAD0 XB1.2.1 0x829EF518 PC1.2 0x009EB7F0 PC1.1 0x009B8B40 PC1.0 0x009AA940 XB1.0 ?.
// DEST PC1.2.1 0x00A1F410 XB1.2.1 0x82A1C060 PC1.2 0x00A1F130 PC1.1 0x009F4A40 PC1.0 0x009E33C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37678 XB1.2.1 ? PC1.2 0x00B37678 PC1.1 0x00AF67C0 PC1.0 0x00ADD978 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSkillUseMajorMult("fSkillUseMajorMult", 0.75f);
// INIT PC1.2.1 0x009EBB00 XB1.2.1 0x829EF558 PC1.2 0x009EB820 PC1.1 0x009B8B60 PC1.0 0x009AA960 XB1.0 ?.
// DEST PC1.2.1 0x00A1F420 XB1.2.1 0x82A1C070 PC1.2 0x00A1F140 PC1.1 0x009F4A50 PC1.0 0x009E33D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37680 XB1.2.1 ? PC1.2 0x00B37680 PC1.1 0x00AF6864 PC1.0 0x00ADD890 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSkillUseMinorMult("fSkillUseMinorMult", 1.25f);
// INIT PC1.2.1 0x009EBB30 XB1.2.1 0x829EF598 PC1.2 0x009EB850 PC1.1 0x009B8B80 PC1.0 0x009AA980 XB1.0 ?.
// DEST PC1.2.1 0x00A1F430 XB1.2.1 0x82A1C080 PC1.2 0x00A1F150 PC1.1 0x009F4A60 PC1.0 0x009E33E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37688 XB1.2.1 ? PC1.2 0x00B37688 PC1.1 0x00AF66E8 PC1.0 0x00ADDA58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCrimeGoldAttack("iCrimeGoldAttack", 40);
// INIT PC1.2.1 0x009EBB50 XB1.2.1 0x829EF5D8 PC1.2 0x009EB870 PC1.1 0x009B8BA0 PC1.0 0x009AA9A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F440 XB1.2.1 0x82A1C090 PC1.2 0x00A1F160 PC1.1 0x009F4A70 PC1.0 0x009E33F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37690 XB1.2.1 ? PC1.2 0x00B37690 PC1.1 0x00AF68B0 PC1.0 0x00ADDAA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCrimeGoldMurder("iCrimeGoldMurder", 1000);
// INIT PC1.2.1 0x009EBB70 XB1.2.1 0x829EF618 PC1.2 0x009EB890 PC1.1 0x009B8BC0 PC1.0 0x009AA9C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F450 XB1.2.1 0x82A1C0A0 PC1.2 0x00A1F170 PC1.1 0x009F4A80 PC1.0 0x009E3400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37698 XB1.2.1 ? PC1.2 0x00B37698 PC1.1 0x00AF6874 PC1.0 0x00ADDD20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCrimeGoldSteal("fCrimeGoldSteal", 0.5f);
// INIT PC1.2.1 0x009EBBA0 XB1.2.1 0x829EF658 PC1.2 0x009EB8C0 PC1.1 0x009B8BE0 PC1.0 0x009AA9E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F460 XB1.2.1 0x82A1C0B0 PC1.2 0x00A1F180 PC1.1 0x009F4A90 PC1.0 0x009E3410 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376A0 XB1.2.1 ? PC1.2 0x00B376A0 PC1.1 0x00AF66D8 PC1.0 0x00ADD8A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCrimeGoldPickpocket("iCrimeGoldPickpocket", 25);
// INIT PC1.2.1 0x009EBBC0 XB1.2.1 0x829EF698 PC1.2 0x009EB8E0 PC1.1 0x009B8C00 PC1.0 0x009AAA00 XB1.0 ?.
// DEST PC1.2.1 0x00A1F470 XB1.2.1 0x82A1C0C0 PC1.2 0x00A1F190 PC1.1 0x009F4AA0 PC1.0 0x009E3420 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376A8 XB1.2.1 ? PC1.2 0x00B376A8 PC1.1 0x00AF6CB8 PC1.0 0x00ADD8A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCrimeGoldTresspass("iCrimeGoldTresspass", 5);
// INIT PC1.2.1 0x009EBBE0 XB1.2.1 0x829EF6D8 PC1.2 0x009EB900 PC1.1 0x009B8C20 PC1.0 0x009AAA20 XB1.0 ?.
// DEST PC1.2.1 0x00A1F480 XB1.2.1 0x82A1C0D0 PC1.2 0x00A1F1A0 PC1.1 0x009F4AB0 PC1.0 0x009E3430 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376B0 XB1.2.1 ? PC1.2 0x00B376B0 PC1.1 0x00AF6A2C PC1.0 0x00ADE1F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCrimeGoldStealHorse("iCrimeGoldStealHorse", 25);
// INIT PC1.2.1 0x009EBC00 XB1.2.1 0x829EF718 PC1.2 0x009EB920 PC1.1 0x009B8C40 PC1.0 0x009AAA40 XB1.0 ?.
// DEST PC1.2.1 0x00A1F490 XB1.2.1 0x82A1C0E0 PC1.2 0x00A1F1B0 PC1.1 0x009F4AC0 PC1.0 0x009E3440 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376B8 XB1.2.1 ? PC1.2 0x00B376B8 PC1.1 0x00AF69D4 PC1.0 0x00ADE1E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCrimeGoldMinValue("iCrimeGoldMinValue", 10);
// INIT PC1.2.1 0x009EBC20 XB1.2.1 0x829EF758 PC1.2 0x009EB940 PC1.1 0x009B8C60 PC1.0 0x009AAA60 XB1.0 ?.
// DEST PC1.2.1 0x00A1F4A0 XB1.2.1 0x82A1C0F0 PC1.2 0x00A1F1C0 PC1.1 0x009F4AD0 PC1.0 0x009E3450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376C0 XB1.2.1 ? PC1.2 0x00B376C0 PC1.1 0x00AF6D60 PC1.0 0x00ADDD88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCrimeDispAttack("fCrimeDispAttack", -1e+01f);
// INIT PC1.2.1 0x009EBC50 XB1.2.1 0x829EF798 PC1.2 0x009EB970 PC1.1 0x009B8C80 PC1.0 0x009AAA80 XB1.0 ?.
// DEST PC1.2.1 0x00A1F4B0 XB1.2.1 0x82A1C100 PC1.2 0x00A1F1D0 PC1.1 0x009F4AE0 PC1.0 0x009E3460 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376C8 XB1.2.1 ? PC1.2 0x00B376C8 PC1.1 0x00AF6C98 PC1.0 0x00ADDEC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCrimeDispMurder("fCrimeDispMurder", -5e+01f);
// INIT PC1.2.1 0x009EBC80 XB1.2.1 0x829EF7D8 PC1.2 0x009EB9A0 PC1.1 0x009B8CA0 PC1.0 0x009AAAA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F4C0 XB1.2.1 0x82A1C110 PC1.2 0x00A1F1E0 PC1.1 0x009F4AF0 PC1.0 0x009E3470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376D0 XB1.2.1 ? PC1.2 0x00B376D0 PC1.1 0x00AF6840 PC1.0 0x00ADD9D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCrimeDispSteal("fCrimeDispSteal", -0.5f);
// INIT PC1.2.1 0x009EBCB0 XB1.2.1 0x829EF818 PC1.2 0x009EB9D0 PC1.1 0x009B8CC0 PC1.0 0x009AAAC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F4D0 XB1.2.1 0x82A1C120 PC1.2 0x00A1F1F0 PC1.1 0x009F4B00 PC1.0 0x009E3480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376D8 XB1.2.1 ? PC1.2 0x00B376D8 PC1.1 0x00AF70C4 PC1.0 0x00ADE208 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCrimeDispPickpocket("fCrimeDispPickpocket", -25.0f);
// INIT PC1.2.1 0x009EBCE0 XB1.2.1 0x829EF858 PC1.2 0x009EBA00 PC1.1 0x009B8CE0 PC1.0 0x009AAAE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F4E0 XB1.2.1 0x82A1C130 PC1.2 0x00A1F200 PC1.1 0x009F4B10 PC1.0 0x009E3490 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376E0 XB1.2.1 ? PC1.2 0x00B376E0 PC1.1 0x00AF6D38 PC1.0 0x00ADDBC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCrimeDispTresspass("fCrimeDispTresspass", -2e+01f);
// INIT PC1.2.1 0x009EBD10 XB1.2.1 0x829EF898 PC1.2 0x009EBA30 PC1.1 0x009B8D00 PC1.0 0x009AAB00 XB1.0 ?.
// DEST PC1.2.1 0x00A1F4F0 XB1.2.1 0x82A1C140 PC1.2 0x00A1F210 PC1.1 0x009F4B20 PC1.0 0x009E34A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376E8 XB1.2.1 ? PC1.2 0x00B376E8 PC1.1 0x00AF6C90 PC1.0 0x00ADDDA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCrimeDispPersonal("fCrimeDispPersonal", 2.0f);
// INIT PC1.2.1 0x009EBD40 XB1.2.1 0x829EF8D8 PC1.2 0x009EBA60 PC1.1 0x009B8D20 PC1.0 0x009AAB20 XB1.0 ?.
// DEST PC1.2.1 0x00A1F500 XB1.2.1 0x82A1C150 PC1.2 0x00A1F220 PC1.1 0x009F4B30 PC1.0 0x009E34B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376F0 XB1.2.1 ? PC1.2 0x00B376F0 PC1.1 0x00AF6790 PC1.0 0x00ADDE98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCrimeDaysInPrisonMod("iCrimeDaysInPrisonMod", 100);
// INIT PC1.2.1 0x009EBD60 XB1.2.1 0x829EF918 PC1.2 0x009EBA80 PC1.1 0x009B8D40 PC1.0 0x009AAB40 XB1.0 ?.
// DEST PC1.2.1 0x00A1F510 XB1.2.1 0x82A1C160 PC1.2 0x00A1F230 PC1.1 0x009F4B40 PC1.0 0x009E34C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B376F8 XB1.2.1 ? PC1.2 0x00B376F8 PC1.1 0x00AF7044 PC1.0 0x00ADE0A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMaximumWind("fMaximumWind", 256.0f);
// INIT PC1.2.1 0x009EBD90 XB1.2.1 0x829EF958 PC1.2 0x009EBAB0 PC1.1 0x009B8D60 PC1.0 0x009AAB60 XB1.0 ?.
// DEST PC1.2.1 0x00A1F520 XB1.2.1 0x82A1C170 PC1.2 0x00A1F240 PC1.1 0x009F4B50 PC1.0 0x009E34D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37700 XB1.2.1 ? PC1.2 0x00B37700 PC1.1 0x00AF6768 PC1.0 0x00ADDE10 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fStatsHealthStartMult("fStatsHealthStartMult", 0.5f);
// INIT PC1.2.1 0x009EBDC0 XB1.2.1 0x829EF998 PC1.2 0x009EBAE0 PC1.1 0x009B8D80 PC1.0 0x009AAB80 XB1.0 ?.
// DEST PC1.2.1 0x00A1F530 XB1.2.1 0x82A1C180 PC1.2 0x00A1F250 PC1.1 0x009F4B60 PC1.0 0x009E34E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37708 XB1.2.1 ? PC1.2 0x00B37708 PC1.1 0x00AF66D0 PC1.0 0x00ADDB58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fStatsHealthLevelMult("fStatsHealthLevelMult", 0.1f);
// INIT PC1.2.1 0x009EBDF0 XB1.2.1 0x829EF9D8 PC1.2 0x009EBB10 PC1.1 0x009B8DA0 PC1.0 0x009AABA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F540 XB1.2.1 0x82A1C190 PC1.2 0x00A1F260 PC1.1 0x009F4B70 PC1.0 0x009E34F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37710 XB1.2.1 ? PC1.2 0x00B37710 PC1.1 0x00AF6F7C PC1.0 0x00ADD858 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPCBaseMagickaMult("fPCBaseMagickaMult", 0.5f);
// INIT PC1.2.1 0x009EBE20 XB1.2.1 0x829EFA18 PC1.2 0x009EBB40 PC1.1 0x009B8DC0 PC1.0 0x009AABC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F550 XB1.2.1 0x82A1C1A0 PC1.2 0x00A1F270 PC1.1 0x009F4B80 PC1.0 0x009E3500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37718 XB1.2.1 ? PC1.2 0x00B37718 PC1.1 0x00AF6D00 PC1.0 0x00ADDC58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fNPCBaseMagickaMult("fNPCBaseMagickaMult", 0.2f);
// INIT PC1.2.1 0x009EBE50 XB1.2.1 0x829EFA58 PC1.2 0x009EBB70 PC1.1 0x009B8DE0 PC1.0 0x009AABE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F560 XB1.2.1 0x82A1C1B0 PC1.2 0x00A1F280 PC1.1 0x009F4B90 PC1.0 0x009E3510 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37720 XB1.2.1 ? PC1.2 0x00B37720 PC1.1 0x00AF6ED0 PC1.0 0x00ADE020 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPCBaseHealthMult("fPCBaseHealthMult", 2.0f);
// INIT PC1.2.1 0x009EBE80 XB1.2.1 0x829EFA98 PC1.2 0x009EBBA0 PC1.1 0x009B8E00 PC1.0 0x009AAC00 XB1.0 ?.
// DEST PC1.2.1 0x00A1F570 XB1.2.1 0x82A1C1C0 PC1.2 0x00A1F290 PC1.1 0x009F4BA0 PC1.0 0x009E3520 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37728 XB1.2.1 ? PC1.2 0x00B37728 PC1.1 0x00AF6E60 PC1.0 0x00ADD908 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iTrainingSkills("iTrainingSkills", 5);
// INIT PC1.2.1 0x009EBEA0 XB1.2.1 0x829EFAD8 PC1.2 0x009EBBC0 PC1.1 0x009B8E20 PC1.0 0x009AAC20 XB1.0 ?.
// DEST PC1.2.1 0x00A1F580 XB1.2.1 0x82A1C1D0 PC1.2 0x00A1F2A0 PC1.1 0x009F4BB0 PC1.0 0x009E3530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37730 XB1.2.1 ? PC1.2 0x00B37730 PC1.1 0x00AF67D8 PC1.0 0x00ADDB60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fTorchLightLevelMorning("fTorchLightLevelMorning", 0.6f);
// INIT PC1.2.1 0x009EBED0 XB1.2.1 0x829EFB18 PC1.2 0x009EBBF0 PC1.1 0x009B8E40 PC1.0 0x009AAC40 XB1.0 ?.
// DEST PC1.2.1 0x00A1F590 XB1.2.1 0x82A1C1E0 PC1.2 0x00A1F2B0 PC1.1 0x009F4BC0 PC1.0 0x009E3540 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37738 XB1.2.1 ? PC1.2 0x00B37738 PC1.1 0x00AF709C PC1.0 0x00ADE1C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fTorchLightLevelNight("fTorchLightLevelNight", 1.2f);
// INIT PC1.2.1 0x009EBF00 XB1.2.1 0x829EFB58 PC1.2 0x009EBC20 PC1.1 0x009B8E60 PC1.0 0x009AAC60 XB1.0 ?.
// DEST PC1.2.1 0x00A1F5A0 XB1.2.1 0x82A1C1F0 PC1.2 0x00A1F2C0 PC1.1 0x009F4BD0 PC1.0 0x009E3550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37740 XB1.2.1 ? PC1.2 0x00B37740 PC1.1 0x00AF6D10 PC1.0 0x00ADDE70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fTorchLightLevelInterior("fTorchLightLevelInterior", 4e+01f);
// INIT PC1.2.1 0x009EBF30 XB1.2.1 0x829EFB98 PC1.2 0x009EBC50 PC1.1 0x009B8E80 PC1.0 0x009AAC80 XB1.0 ?.
// DEST PC1.2.1 0x00A1F5B0 XB1.2.1 0x82A1C200 PC1.2 0x00A1F2D0 PC1.1 0x009F4BE0 PC1.0 0x009E3560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37748 XB1.2.1 ? PC1.2 0x00B37748 PC1.1 0x00AF69B0 PC1.0 0x00ADE118 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fTrainingCostMult("fTrainingCostMult", 1.0f);
// INIT PC1.2.1 0x009EBF60 XB1.2.1 0x829EFBD8 PC1.2 0x009EBC80 PC1.1 0x009B8EA0 PC1.0 0x009AACA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F5C0 XB1.2.1 0x82A1C210 PC1.2 0x00A1F2E0 PC1.1 0x009F4BF0 PC1.0 0x009E3570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37750 XB1.2.1 ? PC1.2 0x00B37750 PC1.1 0x00AF711C PC1.0 0x00ADDC48 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersAdmireAggr("fPersAdmireAggr", -5.0f);
// INIT PC1.2.1 0x009EBF90 XB1.2.1 0x829EFC18 PC1.2 0x009EBCB0 PC1.1 0x009B8EC0 PC1.0 0x009AACC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F5D0 XB1.2.1 0x82A1C220 PC1.2 0x00A1F2F0 PC1.1 0x009F4C00 PC1.0 0x009E3580 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37758 XB1.2.1 ? PC1.2 0x00B37758 PC1.1 0x00AF6E70 PC1.0 0x00ADE030 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersAdmireConf("fPersAdmireConf", 1.0f);
// INIT PC1.2.1 0x009EBFC0 XB1.2.1 0x829EFC58 PC1.2 0x009EBCE0 PC1.1 0x009B8EE0 PC1.0 0x009AACE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F5E0 XB1.2.1 0x82A1C230 PC1.2 0x00A1F300 PC1.1 0x009F4C10 PC1.0 0x009E3590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37760 XB1.2.1 ? PC1.2 0x00B37760 PC1.1 0x00AF6C70 PC1.0 0x00ADDDE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersAdmireEner("fPersAdmireEner", -2.0f);
// INIT PC1.2.1 0x009EBFF0 XB1.2.1 0x829EFC98 PC1.2 0x009EBD10 PC1.1 0x009B8F00 PC1.0 0x009AAD00 XB1.0 ?.
// DEST PC1.2.1 0x00A1F5F0 XB1.2.1 0x82A1C240 PC1.2 0x00A1F310 PC1.1 0x009F4C20 PC1.0 0x009E35A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37768 XB1.2.1 ? PC1.2 0x00B37768 PC1.1 0x00AF6FC0 PC1.0 0x00ADE108 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersAdmireResp("fPersAdmireResp", 2.0f);
// INIT PC1.2.1 0x009EC020 XB1.2.1 0x829EFCD8 PC1.2 0x009EBD40 PC1.1 0x009B8F20 PC1.0 0x009AAD20 XB1.0 ?.
// DEST PC1.2.1 0x00A1F600 XB1.2.1 0x82A1C250 PC1.2 0x00A1F320 PC1.1 0x009F4C30 PC1.0 0x009E35B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37770 XB1.2.1 ? PC1.2 0x00B37770 PC1.1 0x00AF6E58 PC1.0 0x00ADDFA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersAdmireStre("fPersAdmireStre", 1.0f);
// INIT PC1.2.1 0x009EC050 XB1.2.1 0x829EFD18 PC1.2 0x009EBD70 PC1.1 0x009B8F40 PC1.0 0x009AAD40 XB1.0 ?.
// DEST PC1.2.1 0x00A1F610 XB1.2.1 0x82A1C260 PC1.2 0x00A1F330 PC1.1 0x009F4C40 PC1.0 0x009E35C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37778 XB1.2.1 ? PC1.2 0x00B37778 PC1.1 0x00AF6CC0 PC1.0 0x00ADDDB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersAdmireIntel("fPersAdmireIntel", -1.0f);
// INIT PC1.2.1 0x009EC080 XB1.2.1 0x829EFD58 PC1.2 0x009EBDA0 PC1.1 0x009B8F60 PC1.0 0x009AAD60 XB1.0 ?.
// DEST PC1.2.1 0x00A1F620 XB1.2.1 0x82A1C270 PC1.2 0x00A1F340 PC1.1 0x009F4C50 PC1.0 0x009E35D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37780 XB1.2.1 ? PC1.2 0x00B37780 PC1.1 0x00AF6980 PC1.0 0x00ADDB00 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersAdmireWillp("fPersAdmireWillp", -2.0f);
// INIT PC1.2.1 0x009EC0B0 XB1.2.1 0x829EFD98 PC1.2 0x009EBDD0 PC1.1 0x009B8F80 PC1.0 0x009AAD80 XB1.0 ?.
// DEST PC1.2.1 0x00A1F630 XB1.2.1 0x82A1C280 PC1.2 0x00A1F350 PC1.1 0x009F4C60 PC1.0 0x009E35E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37788 XB1.2.1 ? PC1.2 0x00B37788 PC1.1 0x00AF6CA0 PC1.0 0x00ADE230 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersAdmirePers("fPersAdmirePers", -1.0f);
// INIT PC1.2.1 0x009EC0E0 XB1.2.1 0x829EFDD8 PC1.2 0x009EBE00 PC1.1 0x009B8FA0 PC1.0 0x009AADA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F640 XB1.2.1 0x82A1C290 PC1.2 0x00A1F360 PC1.1 0x009F4C70 PC1.0 0x009E35F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37790 XB1.2.1 ? PC1.2 0x00B37790 PC1.1 0x00AF6A14 PC1.0 0x00ADDBA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersJokeAggr("fPersJokeAggr", 5.0f);
// INIT PC1.2.1 0x009EC110 XB1.2.1 0x829EFE18 PC1.2 0x009EBE30 PC1.1 0x009B8FC0 PC1.0 0x009AADC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F650 XB1.2.1 0x82A1C2A0 PC1.2 0x00A1F370 PC1.1 0x009F4C80 PC1.0 0x009E3600 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37798 XB1.2.1 ? PC1.2 0x00B37798 PC1.1 0x00AF69CC PC1.0 0x00ADDB40 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersJokeConf("fPersJokeConf", -1.0f);
// INIT PC1.2.1 0x009EC140 XB1.2.1 0x829EFE58 PC1.2 0x009EBE60 PC1.1 0x009B8FE0 PC1.0 0x009AADE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F660 XB1.2.1 0x82A1C2B0 PC1.2 0x00A1F380 PC1.1 0x009F4C90 PC1.0 0x009E3610 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377A0 XB1.2.1 ? PC1.2 0x00B377A0 PC1.1 0x00AF6C40 PC1.0 0x00ADDF30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersJokeEner("fPersJokeEner", 2.0f);
// INIT PC1.2.1 0x009EC170 XB1.2.1 0x829EFE98 PC1.2 0x009EBE90 PC1.1 0x009B9000 PC1.0 0x009AAE00 XB1.0 ?.
// DEST PC1.2.1 0x00A1F670 XB1.2.1 0x82A1C2C0 PC1.2 0x00A1F390 PC1.1 0x009F4CA0 PC1.0 0x009E3620 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377A8 XB1.2.1 ? PC1.2 0x00B377A8 PC1.1 0x00AF70D8 PC1.0 0x00ADE218 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersJokeResp("fPersJokeResp", -2.0f);
// INIT PC1.2.1 0x009EC1A0 XB1.2.1 0x829EFED8 PC1.2 0x009EBEC0 PC1.1 0x009B9020 PC1.0 0x009AAE20 XB1.0 ?.
// DEST PC1.2.1 0x00A1F680 XB1.2.1 0x82A1C2D0 PC1.2 0x00A1F3A0 PC1.1 0x009F4CB0 PC1.0 0x009E3630 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377B0 XB1.2.1 ? PC1.2 0x00B377B0 PC1.1 0x00AF6BB4 PC1.0 0x00ADE0F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersJokeStre("fPersJokeStre", 1.0f);
// INIT PC1.2.1 0x009EC1D0 XB1.2.1 0x829EFF18 PC1.2 0x009EBEF0 PC1.1 0x009B9040 PC1.0 0x009AAE40 XB1.0 ?.
// DEST PC1.2.1 0x00A1F690 XB1.2.1 0x82A1C2E0 PC1.2 0x00A1F3B0 PC1.1 0x009F4CC0 PC1.0 0x009E3640 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377B8 XB1.2.1 ? PC1.2 0x00B377B8 PC1.1 0x00AF704C PC1.0 0x00ADDC10 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersJokeIntel("fPersJokeIntel", -2.0f);
// INIT PC1.2.1 0x009EC200 XB1.2.1 0x829EFF58 PC1.2 0x009EBF20 PC1.1 0x009B9060 PC1.0 0x009AAE60 XB1.0 ?.
// DEST PC1.2.1 0x00A1F6A0 XB1.2.1 0x82A1C2F0 PC1.2 0x00A1F3C0 PC1.1 0x009F4CD0 PC1.0 0x009E3650 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377C0 XB1.2.1 ? PC1.2 0x00B377C0 PC1.1 0x00AF67B8 PC1.0 0x00ADE128 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersJokeWillp("fPersJokeWillp", 2.0f);
// INIT PC1.2.1 0x009EC230 XB1.2.1 0x829EFF98 PC1.2 0x009EBF50 PC1.1 0x009B9080 PC1.0 0x009AAE80 XB1.0 ?.
// DEST PC1.2.1 0x00A1F6B0 XB1.2.1 0x82A1C300 PC1.2 0x00A1F3D0 PC1.1 0x009F4CE0 PC1.0 0x009E3660 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377C8 XB1.2.1 ? PC1.2 0x00B377C8 PC1.1 0x00AF6B40 PC1.0 0x00ADDF20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersJokePers("fPersJokePers", 1.0f);
// INIT PC1.2.1 0x009EC260 XB1.2.1 0x829EFFD8 PC1.2 0x009EBF80 PC1.1 0x009B90A0 PC1.0 0x009AAEA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F6C0 XB1.2.1 0x82A1C310 PC1.2 0x00A1F3E0 PC1.1 0x009F4CF0 PC1.0 0x009E3670 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377D0 XB1.2.1 ? PC1.2 0x00B377D0 PC1.1 0x00AF6730 PC1.0 0x00ADDF00 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBullyAggr("fPersBullyAggr", -1e+01f);
// INIT PC1.2.1 0x009EC290 XB1.2.1 0x829F0018 PC1.2 0x009EBFB0 PC1.1 0x009B90C0 PC1.0 0x009AAEC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F6D0 XB1.2.1 0x82A1C320 PC1.2 0x00A1F3F0 PC1.1 0x009F4D00 PC1.0 0x009E3680 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377D8 XB1.2.1 ? PC1.2 0x00B377D8 PC1.1 0x00AF6C20 PC1.0 0x00ADDDC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBullyConf("fPersBullyConf", 2.0f);
// INIT PC1.2.1 0x009EC2C0 XB1.2.1 0x829F0058 PC1.2 0x009EBFE0 PC1.1 0x009B90E0 PC1.0 0x009AAEE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F6E0 XB1.2.1 0x82A1C330 PC1.2 0x00A1F400 PC1.1 0x009F4D10 PC1.0 0x009E3690 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377E0 XB1.2.1 ? PC1.2 0x00B377E0 PC1.1 0x00AF6B70 PC1.0 0x00ADDCF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBullyEner("fPersBullyEner", 1.0f);
// INIT PC1.2.1 0x009EC2F0 XB1.2.1 0x829F0098 PC1.2 0x009EC010 PC1.1 0x009B9100 PC1.0 0x009AAF00 XB1.0 ?.
// DEST PC1.2.1 0x00A1F6F0 XB1.2.1 0x82A1C340 PC1.2 0x00A1F410 PC1.1 0x009F4D20 PC1.0 0x009E36A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377E8 XB1.2.1 ? PC1.2 0x00B377E8 PC1.1 0x00AF6938 PC1.0 0x00ADDAD8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBullyResp("fPersBullyResp", -1.0f);
// INIT PC1.2.1 0x009EC320 XB1.2.1 0x829F00D8 PC1.2 0x009EC040 PC1.1 0x009B9120 PC1.0 0x009AAF20 XB1.0 ?.
// DEST PC1.2.1 0x00A1F700 XB1.2.1 0x82A1C350 PC1.2 0x00A1F420 PC1.1 0x009F4D30 PC1.0 0x009E36B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377F0 XB1.2.1 ? PC1.2 0x00B377F0 PC1.1 0x00AF6C18 PC1.0 0x00ADD8C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBullyStre("fPersBullyStre", 2.0f);
// INIT PC1.2.1 0x009EC350 XB1.2.1 0x829F0118 PC1.2 0x009EC070 PC1.1 0x009B9140 PC1.0 0x009AAF40 XB1.0 ?.
// DEST PC1.2.1 0x00A1F710 XB1.2.1 0x82A1C360 PC1.2 0x00A1F430 PC1.1 0x009F4D40 PC1.0 0x009E36C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B377F8 XB1.2.1 ? PC1.2 0x00B377F8 PC1.1 0x00AF6960 PC1.0 0x00ADDAD0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBullyIntel("fPersBullyIntel", -1.0f);
// INIT PC1.2.1 0x009EC380 XB1.2.1 0x829F0158 PC1.2 0x009EC0A0 PC1.1 0x009B9160 PC1.0 0x009AAF60 XB1.0 ?.
// DEST PC1.2.1 0x00A1F720 XB1.2.1 0x82A1C370 PC1.2 0x00A1F440 PC1.1 0x009F4D50 PC1.0 0x009E36D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37800 XB1.2.1 ? PC1.2 0x00B37800 PC1.1 0x00AF686C PC1.0 0x00ADDD90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBullyWillp("fPersBullyWillp", 1.0f);
// INIT PC1.2.1 0x009EC3B0 XB1.2.1 0x829F0198 PC1.2 0x009EC0D0 PC1.1 0x009B9180 PC1.0 0x009AAF80 XB1.0 ?.
// DEST PC1.2.1 0x00A1F730 XB1.2.1 0x82A1C380 PC1.2 0x00A1F450 PC1.1 0x009F4D60 PC1.0 0x009E36E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37808 XB1.2.1 ? PC1.2 0x00B37808 PC1.1 0x00AF6D78 PC1.0 0x00ADDBF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBullyPers("fPersBullyPers", -2.0f);
// INIT PC1.2.1 0x009EC3E0 XB1.2.1 0x829F01D8 PC1.2 0x009EC100 PC1.1 0x009B91A0 PC1.0 0x009AAFA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F740 XB1.2.1 0x82A1C390 PC1.2 0x00A1F460 PC1.1 0x009F4D70 PC1.0 0x009E36F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37810 XB1.2.1 ? PC1.2 0x00B37810 PC1.1 0x00AF6E00 PC1.0 0x00ADDAE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBoastAggr("fPersBoastAggr", 1e+01f);
// INIT PC1.2.1 0x009EC410 XB1.2.1 0x829F0218 PC1.2 0x009EC130 PC1.1 0x009B91C0 PC1.0 0x009AAFC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F750 XB1.2.1 0x82A1C3A0 PC1.2 0x00A1F470 PC1.1 0x009F4D80 PC1.0 0x009E3700 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37818 XB1.2.1 ? PC1.2 0x00B37818 PC1.1 0x00AF69B8 PC1.0 0x00ADD860 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBoastConf("fPersBoastConf", -2.0f);
// INIT PC1.2.1 0x009EC440 XB1.2.1 0x829F0258 PC1.2 0x009EC160 PC1.1 0x009B91E0 PC1.0 0x009AAFE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F760 XB1.2.1 0x82A1C3B0 PC1.2 0x00A1F480 PC1.1 0x009F4D90 PC1.0 0x009E3710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37820 XB1.2.1 ? PC1.2 0x00B37820 PC1.1 0x00AF7104 PC1.0 0x00ADDA88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBoastEner("fPersBoastEner", -1.0f);
// INIT PC1.2.1 0x009EC470 XB1.2.1 0x829F0298 PC1.2 0x009EC190 PC1.1 0x009B9200 PC1.0 0x009AB000 XB1.0 ?.
// DEST PC1.2.1 0x00A1F770 XB1.2.1 0x82A1C3C0 PC1.2 0x00A1F490 PC1.1 0x009F4DA0 PC1.0 0x009E3720 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37828 XB1.2.1 ? PC1.2 0x00B37828 PC1.1 0x00AF6758 PC1.0 0x00ADD8D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBoastResp("fPersBoastResp", 1.0f);
// INIT PC1.2.1 0x009EC4A0 XB1.2.1 0x829F02D8 PC1.2 0x009EC1C0 PC1.1 0x009B9220 PC1.0 0x009AB020 XB1.0 ?.
// DEST PC1.2.1 0x00A1F780 XB1.2.1 0x82A1C3D0 PC1.2 0x00A1F4A0 PC1.1 0x009F4DB0 PC1.0 0x009E3730 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37830 XB1.2.1 ? PC1.2 0x00B37830 PC1.1 0x00AF6AE0 PC1.0 0x00ADD898 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBoastStre("fPersBoastStre", 1.0f);
// INIT PC1.2.1 0x009EC4D0 XB1.2.1 0x829F0318 PC1.2 0x009EC1F0 PC1.1 0x009B9240 PC1.0 0x009AB040 XB1.0 ?.
// DEST PC1.2.1 0x00A1F790 XB1.2.1 0x82A1C3E0 PC1.2 0x00A1F4B0 PC1.1 0x009F4DC0 PC1.0 0x009E3740 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37838 XB1.2.1 ? PC1.2 0x00B37838 PC1.1 0x00AF69C4 PC1.0 0x00ADDB48 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBoastIntel("fPersBoastIntel", 2.0f);
// INIT PC1.2.1 0x009EC500 XB1.2.1 0x829F0358 PC1.2 0x009EC220 PC1.1 0x009B9260 PC1.0 0x009AB060 XB1.0 ?.
// DEST PC1.2.1 0x00A1F7A0 XB1.2.1 0x82A1C3F0 PC1.2 0x00A1F4C0 PC1.1 0x009F4DD0 PC1.0 0x009E3750 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37840 XB1.2.1 ? PC1.2 0x00B37840 PC1.1 0x00AF6F6C PC1.0 0x00ADE198 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBoastWillp("fPersBoastWillp", -1.0f);
// INIT PC1.2.1 0x009EC530 XB1.2.1 0x829F0398 PC1.2 0x009EC250 PC1.1 0x009B9280 PC1.0 0x009AB080 XB1.0 ?.
// DEST PC1.2.1 0x00A1F7B0 XB1.2.1 0x82A1C400 PC1.2 0x00A1F4D0 PC1.1 0x009F4DE0 PC1.0 0x009E3760 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37848 XB1.2.1 ? PC1.2 0x00B37848 PC1.1 0x00AF6F24 PC1.0 0x00ADE080 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersBoastPers("fPersBoastPers", -2.0f);
// INIT PC1.2.1 0x009EC560 XB1.2.1 0x829F03D8 PC1.2 0x009EC280 PC1.1 0x009B92A0 PC1.0 0x009AB0A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F7C0 XB1.2.1 0x82A1C410 PC1.2 0x00A1F4E0 PC1.1 0x009F4DF0 PC1.0 0x009E3770 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37850 XB1.2.1 ? PC1.2 0x00B37850 PC1.1 0x00AF68A8 PC1.0 0x00ADDA70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionPower1("iPersuasionPower1", 5);
// INIT PC1.2.1 0x009EC580 XB1.2.1 0x829F0418 PC1.2 0x009EC2A0 PC1.1 0x009B92C0 PC1.0 0x009AB0C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F7D0 XB1.2.1 0x82A1C420 PC1.2 0x00A1F4F0 PC1.1 0x009F4E00 PC1.0 0x009E3780 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37858 XB1.2.1 ? PC1.2 0x00B37858 PC1.1 0x00AF6B00 PC1.0 0x00ADDC78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionPower2("iPersuasionPower2", 20);
// INIT PC1.2.1 0x009EC5A0 XB1.2.1 0x829F0458 PC1.2 0x009EC2C0 PC1.1 0x009B92E0 PC1.0 0x009AB0E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F7E0 XB1.2.1 0x82A1C430 PC1.2 0x00A1F500 PC1.1 0x009F4E10 PC1.0 0x009E3790 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37860 XB1.2.1 ? PC1.2 0x00B37860 PC1.1 0x00AF712C PC1.0 0x00ADE260 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionPower3("iPersuasionPower3", 40);
// INIT PC1.2.1 0x009EC5C0 XB1.2.1 0x829F0498 PC1.2 0x009EC2E0 PC1.1 0x009B9300 PC1.0 0x009AB100 XB1.0 ?.
// DEST PC1.2.1 0x00A1F7F0 XB1.2.1 0x82A1C440 PC1.2 0x00A1F510 PC1.1 0x009F4E20 PC1.0 0x009E37A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37868 XB1.2.1 ? PC1.2 0x00B37868 PC1.1 0x00AF6DA8 PC1.0 0x00ADD9B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionAngleMin("iPersuasionAngleMin", 10);
// INIT PC1.2.1 0x009EC5E0 XB1.2.1 0x829F04D8 PC1.2 0x009EC300 PC1.1 0x009B9320 PC1.0 0x009AB120 XB1.0 ?.
// DEST PC1.2.1 0x00A1F800 XB1.2.1 0x82A1C450 PC1.2 0x00A1F520 PC1.1 0x009F4E30 PC1.0 0x009E37B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37870 XB1.2.1 ? PC1.2 0x00B37870 PC1.1 0x00AF6930 PC1.0 0x00ADDAA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionAngleMax("iPersuasionAngleMax", 90);
// INIT PC1.2.1 0x009EC600 XB1.2.1 0x829F0518 PC1.2 0x009EC320 PC1.1 0x009B9340 PC1.0 0x009AB140 XB1.0 ?.
// DEST PC1.2.1 0x00A1F810 XB1.2.1 0x82A1C460 PC1.2 0x00A1F530 PC1.1 0x009F4E40 PC1.0 0x009E37C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37878 XB1.2.1 ? PC1.2 0x00B37878 PC1.1 0x00AF6B58 PC1.0 0x00ADDCE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionBribeGold("iPersuasionBribeGold", 10);
// INIT PC1.2.1 0x009EC620 XB1.2.1 0x829F0558 PC1.2 0x009EC340 PC1.1 0x009B9360 PC1.0 0x009AB160 XB1.0 ?.
// DEST PC1.2.1 0x00A1F820 XB1.2.1 0x82A1C470 PC1.2 0x00A1F540 PC1.1 0x009F4E50 PC1.0 0x009E37D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37880 XB1.2.1 ? PC1.2 0x00B37880 PC1.1 0x00AF6F14 PC1.0 0x00ADE120 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionDemandGold("iPersuasionDemandGold", 10);
// INIT PC1.2.1 0x009EC640 XB1.2.1 0x829F0598 PC1.2 0x009EC360 PC1.1 0x009B9380 PC1.0 0x009AB180 XB1.0 ?.
// DEST PC1.2.1 0x00A1F830 XB1.2.1 0x82A1C480 PC1.2 0x00A1F550 PC1.1 0x009F4E60 PC1.0 0x009E37E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37888 XB1.2.1 ? PC1.2 0x00B37888 PC1.1 0x00AF6DE8 PC1.0 0x00ADDEF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionOuter("iPersuasionOuter", 50);
// INIT PC1.2.1 0x009EC660 XB1.2.1 0x829F05D8 PC1.2 0x009EC380 PC1.1 0x009B93A0 PC1.0 0x009AB1A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F840 XB1.2.1 0x82A1C490 PC1.2 0x00A1F560 PC1.1 0x009F4E70 PC1.0 0x009E37F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37890 XB1.2.1 ? PC1.2 0x00B37890 PC1.1 0x00AF67EC PC1.0 0x00ADD968 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionMiddle("iPersuasionMiddle", 25);
// INIT PC1.2.1 0x009EC680 XB1.2.1 0x829F0618 PC1.2 0x009EC3A0 PC1.1 0x009B93C0 PC1.0 0x009AB1C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F850 XB1.2.1 0x82A1C4A0 PC1.2 0x00A1F570 PC1.1 0x009F4E80 PC1.0 0x009E3800 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37898 XB1.2.1 ? PC1.2 0x00B37898 PC1.1 0x00AF66B8 PC1.0 0x00ADDE08 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionInner("iPersuasionInner", 15);
// INIT PC1.2.1 0x009EC6A0 XB1.2.1 0x829F0658 PC1.2 0x009EC3C0 PC1.1 0x009B93E0 PC1.0 0x009AB1E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F860 XB1.2.1 0x82A1C4B0 PC1.2 0x00A1F580 PC1.1 0x009F4E90 PC1.0 0x009E3810 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378A0 XB1.2.1 ? PC1.2 0x00B378A0 PC1.1 0x00AF70D0 PC1.0 0x00ADE210 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionDemandDisposition("iPersuasionDemandDisposition", -2);
// INIT PC1.2.1 0x009EC6C0 XB1.2.1 0x829F0698 PC1.2 0x009EC3E0 PC1.1 0x009B9400 PC1.0 0x009AB200 XB1.0 ?.
// DEST PC1.2.1 0x00A1F870 XB1.2.1 0x82A1C4C0 PC1.2 0x00A1F590 PC1.1 0x009F4EA0 PC1.0 0x009E3820 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378A8 XB1.2.1 ? PC1.2 0x00B378A8 PC1.1 0x00AF6908 PC1.0 0x00ADDA80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDetectionTimerSetting("fDetectionTimerSetting", 0.3f);
// INIT PC1.2.1 0x009EC6F0 XB1.2.1 0x829F06D8 PC1.2 0x009EC410 PC1.1 0x009B9420 PC1.0 0x009AB220 XB1.0 ?.
// DEST PC1.2.1 0x00A1F880 XB1.2.1 0x82A1C4D0 PC1.2 0x00A1F5A0 PC1.1 0x009F4EB0 PC1.0 0x009E3830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378B0 XB1.2.1 ? PC1.2 0x00B378B0 PC1.1 0x00AF6940 PC1.0 0x00ADDC00 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iDeathDropWeaponChance("iDeathDropWeaponChance", 30);
// INIT PC1.2.1 0x009EC710 XB1.2.1 0x829F0718 PC1.2 0x009EC430 PC1.1 0x009B9440 PC1.0 0x009AB240 XB1.0 ?.
// DEST PC1.2.1 0x00A1F890 XB1.2.1 0x82A1C4E0 PC1.2 0x00A1F5B0 PC1.1 0x009F4EC0 PC1.0 0x009E3840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378B8 XB1.2.1 ? PC1.2 0x00B378B8 PC1.1 0x00AF6F0C PC1.0 0x00ADDB18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSpeechCraftBase("fSpeechCraftBase", 1e+02f);
// INIT PC1.2.1 0x009EC740 XB1.2.1 0x829F0758 PC1.2 0x009EC460 PC1.1 0x009B9460 PC1.0 0x009AB260 XB1.0 ?.
// DEST PC1.2.1 0x00A1F8A0 XB1.2.1 0x82A1C4F0 PC1.2 0x00A1F5C0 PC1.1 0x009F4ED0 PC1.0 0x009E3850 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378C0 XB1.2.1 ? PC1.2 0x00B378C0 PC1.1 0x00AF6E30 PC1.0 0x00ADDF78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSpeechCraftMult("fSpeechCraftMult", 1.0f);
// INIT PC1.2.1 0x009EC770 XB1.2.1 0x829F0798 PC1.2 0x009EC490 PC1.1 0x009B9480 PC1.0 0x009AB280 XB1.0 ?.
// DEST PC1.2.1 0x00A1F8B0 XB1.2.1 0x82A1C500 PC1.2 0x00A1F5D0 PC1.1 0x009F4EE0 PC1.0 0x009E3860 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378C8 XB1.2.1 ? PC1.2 0x00B378C8 PC1.1 0x00AF6C38 PC1.0 0x00ADD9A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBribeBase("fBribeBase", 1e+01f);
// INIT PC1.2.1 0x009EC7A0 XB1.2.1 0x829F07D8 PC1.2 0x009EC4C0 PC1.1 0x009B94A0 PC1.0 0x009AB2A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F8C0 XB1.2.1 0x82A1C510 PC1.2 0x00A1F5E0 PC1.1 0x009F4EF0 PC1.0 0x009E3870 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378D0 XB1.2.1 ? PC1.2 0x00B378D0 PC1.1 0x00AF682C PC1.0 0x00ADD920 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBribeMult("fBribeMult", 0.3f);
// INIT PC1.2.1 0x009EC7D0 XB1.2.1 0x829F0818 PC1.2 0x009EC4F0 PC1.1 0x009B94C0 PC1.0 0x009AB2C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F8D0 XB1.2.1 0x82A1C520 PC1.2 0x00A1F5F0 PC1.1 0x009F4F00 PC1.0 0x009E3880 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378D8 XB1.2.1 ? PC1.2 0x00B378D8 PC1.1 0x00AF7134 PC1.0 0x00ADE268 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDemandBase("fDemandBase", 1e+01f);
// INIT PC1.2.1 0x009EC800 XB1.2.1 0x829F0858 PC1.2 0x009EC520 PC1.1 0x009B94E0 PC1.0 0x009AB2E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F8E0 XB1.2.1 0x82A1C530 PC1.2 0x00A1F600 PC1.1 0x009F4F10 PC1.0 0x009E3890 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378E0 XB1.2.1 ? PC1.2 0x00B378E0 PC1.1 0x00AF7084 PC1.0 0x00ADE1B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDemandMult("fDemandMult", 0.3f);
// INIT PC1.2.1 0x009EC830 XB1.2.1 0x829F0898 PC1.2 0x009EC550 PC1.1 0x009B9500 PC1.0 0x009AB300 XB1.0 ?.
// DEST PC1.2.1 0x00A1F8F0 XB1.2.1 0x82A1C540 PC1.2 0x00A1F610 PC1.1 0x009F4F20 PC1.0 0x009E38A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378E8 XB1.2.1 ? PC1.2 0x00B378E8 PC1.1 0x00AF6FE0 PC1.0 0x00ADDF50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionShape("fPersuasionShape", 1e+01f);
// INIT PC1.2.1 0x009EC860 XB1.2.1 0x829F08D8 PC1.2 0x009EC580 PC1.1 0x009B9520 PC1.0 0x009AB320 XB1.0 ?.
// DEST PC1.2.1 0x00A1F900 XB1.2.1 0x82A1C550 PC1.2 0x00A1F620 PC1.1 0x009F4F30 PC1.0 0x009E38B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378F0 XB1.2.1 ? PC1.2 0x00B378F0 PC1.1 0x00AF6718 PC1.0 0x00ADE228 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionMinDisposition("fPersuasionMinDispostion", 5.0f);
// INIT PC1.2.1 0x009EC890 XB1.2.1 0x829F0918 PC1.2 0x009EC5B0 PC1.1 0x009B9540 PC1.0 0x009AB340 XB1.0 ?.
// DEST PC1.2.1 0x00A1F910 XB1.2.1 0x82A1C560 PC1.2 0x00A1F630 PC1.1 0x009F4F40 PC1.0 0x009E38C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B378F8 XB1.2.1 ? PC1.2 0x00B378F8 PC1.1 0x00AF6B28 PC1.0 0x00ADDB20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionMaxDisposition("fPersuasionMaxDisposition", 5e+01f);
// INIT PC1.2.1 0x009EC8C0 XB1.2.1 0x829F0958 PC1.2 0x009EC5E0 PC1.1 0x009B9560 PC1.0 0x009AB360 XB1.0 ?.
// DEST PC1.2.1 0x00A1F920 XB1.2.1 0x82A1C570 PC1.2 0x00A1F640 PC1.1 0x009F4F50 PC1.0 0x009E38D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37900 XB1.2.1 ? PC1.2 0x00B37900 PC1.1 0x00AF6D68 PC1.0 0x00ADDEE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionBaseValueShape("fPersuasionBaseValueShape", 14.5f);
// INIT PC1.2.1 0x009EC8F0 XB1.2.1 0x829F0998 PC1.2 0x009EC610 PC1.1 0x009B9580 PC1.0 0x009AB380 XB1.0 ?.
// DEST PC1.2.1 0x00A1F930 XB1.2.1 0x82A1C580 PC1.2 0x00A1F650 PC1.1 0x009F4F60 PC1.0 0x009E38E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37908 XB1.2.1 ? PC1.2 0x00B37908 PC1.1 0x00AF6A04 PC1.0 0x00ADD870 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionBaseValueMinDisposition("fPersuasionBaseValueMinDispostion", 0.4f);
// INIT PC1.2.1 0x009EC920 XB1.2.1 0x829F09D8 PC1.2 0x009EC640 PC1.1 0x009B95A0 PC1.0 0x009AB3A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F940 XB1.2.1 0x82A1C590 PC1.2 0x00A1F660 PC1.1 0x009F4F70 PC1.0 0x009E38F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37910 XB1.2.1 ? PC1.2 0x00B37910 PC1.1 0x00AF70B4 PC1.0 0x00ADD840 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionBaseValueMaxDisposition("fPersuasionBaseValueMaxDisposition", 5.0f);
// INIT PC1.2.1 0x009EC950 XB1.2.1 0x829F0A18 PC1.2 0x009EC670 PC1.1 0x009B95C0 PC1.0 0x009AB3C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F950 XB1.2.1 0x82A1C5A0 PC1.2 0x00A1F670 PC1.1 0x009F4F80 PC1.0 0x009E3900 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37918 XB1.2.1 ? PC1.2 0x00B37918 PC1.1 0x00AF6B30 PC1.0 0x00ADD9E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionAccuracyMinDisposition("fPersuasionAccuracyMinDispostion", 0.05f);
// INIT PC1.2.1 0x009EC980 XB1.2.1 0x829F0A58 PC1.2 0x009EC6A0 PC1.1 0x009B95E0 PC1.0 0x009AB3E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F960 XB1.2.1 0x82A1C5B0 PC1.2 0x00A1F680 PC1.1 0x009F4F90 PC1.0 0x009E3910 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37920 XB1.2.1 ? PC1.2 0x00B37920 PC1.1 0x00AF6F1C PC1.0 0x00ADE068 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionAccuracyMaxDisposition("fPersuasionAccuracyMaxDisposition", 1.0f);
// INIT PC1.2.1 0x009EC9B0 XB1.2.1 0x829F0A98 PC1.2 0x009EC6D0 PC1.1 0x009B9600 PC1.0 0x009AB400 XB1.0 ?.
// DEST PC1.2.1 0x00A1F970 XB1.2.1 0x82A1C5C0 PC1.2 0x00A1F690 PC1.1 0x009F4FA0 PC1.0 0x009E3920 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37928 XB1.2.1 ? PC1.2 0x00B37928 PC1.1 0x00AF6958 PC1.0 0x00ADE200 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionAccuracyMinSelect("fPersuasionAccuracyMinSelect", 0.0f);
// INIT PC1.2.1 0x009EC9E0 XB1.2.1 0x829F0AD8 PC1.2 0x009EC700 PC1.1 0x009B9620 PC1.0 0x009AB420 XB1.0 ?.
// DEST PC1.2.1 0x00A1F980 XB1.2.1 0x82A1C5D0 PC1.2 0x00A1F6A0 PC1.1 0x009F4FB0 PC1.0 0x009E3930 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37930 XB1.2.1 ? PC1.2 0x00B37930 PC1.1 0x00AF67E0 PC1.0 0x00ADD850 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionAccuracyMaxSelect("fPersuasionAccuracyMaxSelect", 1e+02f);
// INIT PC1.2.1 0x009ECA10 XB1.2.1 0x829F0B18 PC1.2 0x009EC730 PC1.1 0x009B9640 PC1.0 0x009AB440 XB1.0 ?.
// DEST PC1.2.1 0x00A1F990 XB1.2.1 0x82A1C5E0 PC1.2 0x00A1F6B0 PC1.1 0x009F4FC0 PC1.0 0x009E3940 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37938 XB1.2.1 ? PC1.2 0x00B37938 PC1.1 0x00AF6720 PC1.0 0x00ADDA00 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionBaseValueMinSelect("fPersuasionBaseValueMinSelect", 0.0f);
// INIT PC1.2.1 0x009ECA40 XB1.2.1 0x829F0B58 PC1.2 0x009EC760 PC1.1 0x009B9660 PC1.0 0x009AB460 XB1.0 ?.
// DEST PC1.2.1 0x00A1F9A0 XB1.2.1 0x82A1C5F0 PC1.2 0x00A1F6C0 PC1.1 0x009F4FD0 PC1.0 0x009E3950 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37940 XB1.2.1 ? PC1.2 0x00B37940 PC1.1 0x00AF6FC8 PC1.0 0x00ADDB50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionBaseValueMaxSelect("fPersuasionBaseValueMaxSelect", 1e+02f);
// INIT PC1.2.1 0x009ECA70 XB1.2.1 0x829F0B98 PC1.2 0x009EC790 PC1.1 0x009B9680 PC1.0 0x009AB480 XB1.0 ?.
// DEST PC1.2.1 0x00A1F9B0 XB1.2.1 0x82A1C600 PC1.2 0x00A1F6D0 PC1.1 0x009F4FE0 PC1.0 0x009E3960 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37948 XB1.2.1 ? PC1.2 0x00B37948 PC1.1 0x00AF707C PC1.0 0x00ADE1A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionMinSelect("fPersuasionMinSelect", 0.0f);
// INIT PC1.2.1 0x009ECAA0 XB1.2.1 0x829F0BD8 PC1.2 0x009EC7C0 PC1.1 0x009B96A0 PC1.0 0x009AB4A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F9C0 XB1.2.1 0x82A1C610 PC1.2 0x00A1F6E0 PC1.1 0x009F4FF0 PC1.0 0x009E3970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37950 XB1.2.1 ? PC1.2 0x00B37950 PC1.1 0x00AF6884 PC1.0 0x00ADDA20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionMaxSelect("fPersuasionMaxSelect", 1e+02f);
// INIT PC1.2.1 0x009ECAD0 XB1.2.1 0x829F0C18 PC1.2 0x009EC7F0 PC1.1 0x009B96C0 PC1.0 0x009AB4C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F9D0 XB1.2.1 0x82A1C620 PC1.2 0x00A1F6F0 PC1.1 0x009F5000 PC1.0 0x009E3980 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37958 XB1.2.1 ? PC1.2 0x00B37958 PC1.1 0x00AF67D0 PC1.0 0x00ADDF58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionBribeScale("iPersuasionBribeScale", 5);
// INIT PC1.2.1 0x009ECAF0 XB1.2.1 0x829F0C58 PC1.2 0x009EC810 PC1.1 0x009B96E0 PC1.0 0x009AB4E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1F9E0 XB1.2.1 0x82A1C630 PC1.2 0x00A1F700 PC1.1 0x009F5010 PC1.0 0x009E3990 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37960 XB1.2.1 ? PC1.2 0x00B37960 PC1.1 0x00AF67C8 PC1.0 0x00ADD880 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionBribeRefuse("iPersuasionBribeRefuse", 60);
// INIT PC1.2.1 0x009ECB10 XB1.2.1 0x829F0C98 PC1.2 0x009EC830 PC1.1 0x009B9700 PC1.0 0x009AB500 XB1.0 ?.
// DEST PC1.2.1 0x00A1F9F0 XB1.2.1 0x82A1C640 PC1.2 0x00A1F710 PC1.1 0x009F5020 PC1.0 0x009E39A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37968 XB1.2.1 ? PC1.2 0x00B37968 PC1.1 0x00AF6E18 PC1.0 0x00ADDB98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionBribeCrime("iPersuasionBribeCrime", 90);
// INIT PC1.2.1 0x009ECB30 XB1.2.1 0x829F0CD8 PC1.2 0x009EC850 PC1.1 0x009B9720 PC1.0 0x009AB520 XB1.0 ?.
// DEST PC1.2.1 0x00A1FA00 XB1.2.1 0x82A1C650 PC1.2 0x00A1F720 PC1.1 0x009F5030 PC1.0 0x009E39B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37970 XB1.2.1 ? PC1.2 0x00B37970 PC1.1 0x00AF6A0C PC1.0 0x00ADDBA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionDemandScale("iPersuasionDemandScale", 5);
// INIT PC1.2.1 0x009ECB50 XB1.2.1 0x829F0D18 PC1.2 0x009EC870 PC1.1 0x009B9740 PC1.0 0x009AB540 XB1.0 ?.
// DEST PC1.2.1 0x00A1FA10 XB1.2.1 0x82A1C660 PC1.2 0x00A1F730 PC1.1 0x009F5040 PC1.0 0x009E39C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37978 XB1.2.1 ? PC1.2 0x00B37978 PC1.1 0x00AF688C PC1.0 0x00ADDD00 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPersuasionDemandRefuse("iPersuasionDemandRefuse", 75);
// INIT PC1.2.1 0x009ECB70 XB1.2.1 0x829F0D58 PC1.2 0x009EC890 PC1.1 0x009B9760 PC1.0 0x009AB560 XB1.0 ?.
// DEST PC1.2.1 0x00A1FA20 XB1.2.1 0x82A1C670 PC1.2 0x00A1F740 PC1.1 0x009F5050 PC1.0 0x009E39D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37980 XB1.2.1 ? PC1.2 0x00B37980 PC1.1 0x00AF68D4 PC1.0 0x00ADD998 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionMaxInput("fPersuasionMaxInput", 1e+02f);
// INIT PC1.2.1 0x009ECBA0 XB1.2.1 0x829F0D98 PC1.2 0x009EC8C0 PC1.1 0x009B9780 PC1.0 0x009AB580 XB1.0 ?.
// DEST PC1.2.1 0x00A1FA30 XB1.2.1 0x82A1C680 PC1.2 0x00A1F750 PC1.1 0x009F5060 PC1.0 0x009E39E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37988 XB1.2.1 ? PC1.2 0x00B37988 PC1.1 0x00AF6AC8 PC1.0 0x00ADDB08 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionMinInput("fPersuasionMinInput", 0.0f);
// INIT PC1.2.1 0x009ECBD0 XB1.2.1 0x829F0DD8 PC1.2 0x009EC8F0 PC1.1 0x009B97A0 PC1.0 0x009AB5A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FA40 XB1.2.1 0x82A1C690 PC1.2 0x00A1F760 PC1.1 0x009F5070 PC1.0 0x009E39F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37990 XB1.2.1 ? PC1.2 0x00B37990 PC1.1 0x00AF6748 PC1.0 0x00ADD8E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPersuasionMinPercentCircle("fPersuasionMinPercentCircle", 25.0f);
// INIT PC1.2.1 0x009ECC00 XB1.2.1 0x829F0E18 PC1.2 0x009EC920 PC1.1 0x009B97C0 PC1.0 0x009AB5C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FA50 XB1.2.1 0x82A1C6A0 PC1.2 0x00A1F770 PC1.1 0x009F5080 PC1.0 0x009E3A00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37998 XB1.2.1 ? PC1.2 0x00B37998 PC1.1 0x00AF6D58 PC1.0 0x00ADE250 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRepairArmorerBase("fRepairArmorerBase", 0.0f);
// INIT PC1.2.1 0x009ECC30 XB1.2.1 0x829F0E58 PC1.2 0x009EC950 PC1.1 0x009B97E0 PC1.0 0x009AB5E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FA60 XB1.2.1 0x82A1C6B0 PC1.2 0x00A1F780 PC1.1 0x009F5090 PC1.0 0x009E3A10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379A0 XB1.2.1 ? PC1.2 0x00B379A0 PC1.1 0x00AF6710 PC1.0 0x00ADD8E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRepairArmorerMult("fRepairArmorerMult", 3.0f);
// INIT PC1.2.1 0x009ECC60 XB1.2.1 0x829F0E98 PC1.2 0x009EC980 PC1.1 0x009B9800 PC1.0 0x009AB600 XB1.0 ?.
// DEST PC1.2.1 0x00A1FA70 XB1.2.1 0x82A1C6C0 PC1.2 0x00A1F790 PC1.1 0x009F50A0 PC1.0 0x009E3A20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379A8 XB1.2.1 ? PC1.2 0x00B379A8 PC1.1 0x00AF7064 PC1.0 0x00ADE1A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRepairStrengthMult("fRepairStrengthMult", 0.1f);
// INIT PC1.2.1 0x009ECC90 XB1.2.1 0x829F0ED8 PC1.2 0x009EC9B0 PC1.1 0x009B9820 PC1.0 0x009AB620 XB1.0 ?.
// DEST PC1.2.1 0x00A1FA80 XB1.2.1 0x82A1C6D0 PC1.2 0x00A1F7A0 PC1.1 0x009F50B0 PC1.0 0x009E3A30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379B0 XB1.2.1 ? PC1.2 0x00B379B0 PC1.1 0x00AF6A5C PC1.0 0x00ADDC08 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRepairCostMult("fRepairCostMult", 0.9f);
// INIT PC1.2.1 0x009ECCC0 XB1.2.1 0x829F0F18 PC1.2 0x009EC9E0 PC1.1 0x009B9840 PC1.0 0x009AB640 XB1.0 ?.
// DEST PC1.2.1 0x00A1FA90 XB1.2.1 0x82A1C6E0 PC1.2 0x00A1F7B0 PC1.1 0x009F50C0 PC1.0 0x009E3A40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379B8 XB1.2.1 ? PC1.2 0x00B379B8 PC1.1 0x00AF6D50 PC1.0 0x00ADDEB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRepairSkillBreakBase("fRepairSkillBreakBase", 3e+01f);
// INIT PC1.2.1 0x009ECCF0 XB1.2.1 0x829F0F58 PC1.2 0x009ECA10 PC1.1 0x009B9860 PC1.0 0x009AB660 XB1.0 ?.
// DEST PC1.2.1 0x00A1FAA0 XB1.2.1 0x82A1C6F0 PC1.2 0x00A1F7C0 PC1.1 0x009F50D0 PC1.0 0x009E3A50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379C0 XB1.2.1 ? PC1.2 0x00B379C0 PC1.1 0x00AF6B9C PC1.0 0x00ADDBD0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRepairSkillBreakMult("fRepairSkillBreakMult", -0.2f);
// INIT PC1.2.1 0x009ECD20 XB1.2.1 0x829F0F98 PC1.2 0x009ECA40 PC1.1 0x009B9880 PC1.0 0x009AB680 XB1.0 ?.
// DEST PC1.2.1 0x00A1FAB0 XB1.2.1 0x82A1C700 PC1.2 0x00A1F7D0 PC1.1 0x009F50E0 PC1.0 0x009E3A60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379C8 XB1.2.1 ? PC1.2 0x00B379C8 PC1.1 0x00AF6AA0 PC1.0 0x00ADDC20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRepairBreakApprenticeMult("fRepairBreakApprenticeMult", 0.5f);
// INIT PC1.2.1 0x009ECD50 XB1.2.1 0x829F0FD8 PC1.2 0x009ECA70 PC1.1 0x009B98A0 PC1.0 0x009AB6A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FAC0 XB1.2.1 0x82A1C710 PC1.2 0x00A1F7E0 PC1.1 0x009F50F0 PC1.0 0x009E3A70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379D0 XB1.2.1 ? PC1.2 0x00B379D0 PC1.1 0x00AF7114 PC1.0 0x00ADE248 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRechargeGoldMult("fRechargeGoldMult", 2.0f);
// INIT PC1.2.1 0x009ECD80 XB1.2.1 0x829F1018 PC1.2 0x009ECAA0 PC1.1 0x009B98C0 PC1.0 0x009AB6C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FAD0 XB1.2.1 0x82A1C720 PC1.2 0x00A1F7F0 PC1.1 0x009F5100 PC1.0 0x009E3A80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379D8 XB1.2.1 ? PC1.2 0x00B379D8 PC1.1 0x00AF6968 PC1.0 0x00ADDA08 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionMortPestleMult("fPotionMortPestleMult", 0.25f);
// INIT PC1.2.1 0x009ECDB0 XB1.2.1 0x829F1058 PC1.2 0x009ECAD0 PC1.1 0x009B98E0 PC1.0 0x009AB6E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FAE0 XB1.2.1 0x82A1C730 PC1.2 0x00A1F800 PC1.1 0x009F5110 PC1.0 0x009E3A90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379E0 XB1.2.1 ? PC1.2 0x00B379E0 PC1.1 0x00AF6F74 PC1.0 0x00ADDF38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT1MagMult("fPotionT1MagMult", 2.5f);
// INIT PC1.2.1 0x009ECDE0 XB1.2.1 0x829F1098 PC1.2 0x009ECB00 PC1.1 0x009B9900 PC1.0 0x009AB700 XB1.0 ?.
// DEST PC1.2.1 0x00A1FAF0 XB1.2.1 0x82A1C740 PC1.2 0x00A1F810 PC1.1 0x009F5120 PC1.0 0x009E3AA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379E8 XB1.2.1 ? PC1.2 0x00B379E8 PC1.1 0x00AF6A34 PC1.0 0x00ADDC90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT1RetMagMult("fPotionT1RetMagMult", 0.005f);
// INIT PC1.2.1 0x009ECE10 XB1.2.1 0x829F10D8 PC1.2 0x009ECB30 PC1.1 0x009B9920 PC1.0 0x009AB720 XB1.0 ?.
// DEST PC1.2.1 0x00A1FB00 XB1.2.1 0x82A1C750 PC1.2 0x00A1F820 PC1.1 0x009F5130 PC1.0 0x009E3AB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379F0 XB1.2.1 ? PC1.2 0x00B379F0 PC1.1 0x00AF69A0 PC1.0 0x00ADE150 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT1RetDurMult("fPotionT1RetDurMult", 0.003f);
// INIT PC1.2.1 0x009ECE40 XB1.2.1 0x829F1118 PC1.2 0x009ECB60 PC1.1 0x009B9940 PC1.0 0x009AB740 XB1.0 ?.
// DEST PC1.2.1 0x00A1FB10 XB1.2.1 0x82A1C760 PC1.2 0x00A1F830 PC1.1 0x009F5140 PC1.0 0x009E3AC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B379F8 XB1.2.1 ? PC1.2 0x00B379F8 PC1.1 0x00AF6850 PC1.0 0x00ADD9E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT1CalMagMult("fPotionT1CalMagMult", 0.0035f);
// INIT PC1.2.1 0x009ECE70 XB1.2.1 0x829F1158 PC1.2 0x009ECB90 PC1.1 0x009B9960 PC1.0 0x009AB760 XB1.0 ?.
// DEST PC1.2.1 0x00A1FB20 XB1.2.1 0x82A1C770 PC1.2 0x00A1F840 PC1.1 0x009F5150 PC1.0 0x009E3AD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A00 XB1.2.1 ? PC1.2 0x00B37A00 PC1.1 0x00AF6FFC PC1.0 0x00ADE130 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT1CalDurMult("fPotionT1CalDurMult", 0.0025f);
// INIT PC1.2.1 0x009ECEA0 XB1.2.1 0x829F1198 PC1.2 0x009ECBC0 PC1.1 0x009B9980 PC1.0 0x009AB780 XB1.0 ?.
// DEST PC1.2.1 0x00A1FB30 XB1.2.1 0x82A1C780 PC1.2 0x00A1F850 PC1.1 0x009F5160 PC1.0 0x009E3AE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A08 XB1.2.1 ? PC1.2 0x00B37A08 PC1.1 0x00AF6978 PC1.0 0x00ADDAE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT1AleMagMult("fPotionT1AleMagMult", -0.01f);
// INIT PC1.2.1 0x009ECED0 XB1.2.1 0x829F11D8 PC1.2 0x009ECBF0 PC1.1 0x009B99A0 PC1.0 0x009AB7A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FB40 XB1.2.1 0x82A1C790 PC1.2 0x00A1F860 PC1.1 0x009F5170 PC1.0 0x009E3AF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A10 XB1.2.1 ? PC1.2 0x00B37A10 PC1.1 0x00AF6A54 PC1.0 0x00ADDA78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT1AleDurMult("fPotionT1AleDurMult", -0.01f);
// INIT PC1.2.1 0x009ECF00 XB1.2.1 0x829F1218 PC1.2 0x009ECC20 PC1.1 0x009B99C0 PC1.0 0x009AB7C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FB50 XB1.2.1 0x82A1C7A0 PC1.2 0x00A1F870 PC1.1 0x009F5180 PC1.0 0x009E3B00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A18 XB1.2.1 ? PC1.2 0x00B37A18 PC1.1 0x00AF6778 PC1.0 0x00ADDB10 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT2RetDurMult("fPotionT2RetDurMult", 0.0035f);
// INIT PC1.2.1 0x009ECF30 XB1.2.1 0x829F1258 PC1.2 0x009ECC50 PC1.1 0x009B99E0 PC1.0 0x009AB7E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FB60 XB1.2.1 0x82A1C7B0 PC1.2 0x00A1F880 PC1.1 0x009F5190 PC1.0 0x009E3B10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A20 XB1.2.1 ? PC1.2 0x00B37A20 PC1.1 0x00AF6E48 PC1.0 0x00ADDBE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT2CalDurMult("fPotionT2CalDurMult", 0.0025f);
// INIT PC1.2.1 0x009ECF60 XB1.2.1 0x829F1298 PC1.2 0x009ECC80 PC1.1 0x009B9A00 PC1.0 0x009AB800 XB1.0 ?.
// DEST PC1.2.1 0x00A1FB70 XB1.2.1 0x82A1C7C0 PC1.2 0x00A1F890 PC1.1 0x009F51A0 PC1.0 0x009E3B20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A28 XB1.2.1 ? PC1.2 0x00B37A28 PC1.1 0x00AF69DC PC1.0 0x00ADDB68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT2AleDurMult("fPotionT2AleDurMult", -0.02f);
// INIT PC1.2.1 0x009ECF90 XB1.2.1 0x829F12D8 PC1.2 0x009ECCB0 PC1.1 0x009B9A20 PC1.0 0x009AB820 XB1.0 ?.
// DEST PC1.2.1 0x00A1FB80 XB1.2.1 0x82A1C7D0 PC1.2 0x00A1F8A0 PC1.1 0x009F51B0 PC1.0 0x009E3B30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A30 XB1.2.1 ? PC1.2 0x00B37A30 PC1.1 0x00AF6E10 PC1.0 0x00ADDF60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT3RetMagMult("fPotionT3RetMagMult", 0.005f);
// INIT PC1.2.1 0x009ECFC0 XB1.2.1 0x829F1318 PC1.2 0x009ECCE0 PC1.1 0x009B9A40 PC1.0 0x009AB840 XB1.0 ?.
// DEST PC1.2.1 0x00A1FB90 XB1.2.1 0x82A1C7E0 PC1.2 0x00A1F8B0 PC1.1 0x009F51C0 PC1.0 0x009E3B40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A38 XB1.2.1 ? PC1.2 0x00B37A38 PC1.1 0x00AF6990 PC1.0 0x00ADDFE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT3CalMagMult("fPotionT3CalMagMult", 0.003f);
// INIT PC1.2.1 0x009ECFF0 XB1.2.1 0x829F1358 PC1.2 0x009ECD10 PC1.1 0x009B9A60 PC1.0 0x009AB860 XB1.0 ?.
// DEST PC1.2.1 0x00A1FBA0 XB1.2.1 0x82A1C7F0 PC1.2 0x00A1F8C0 PC1.1 0x009F51D0 PC1.0 0x009E3B50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A40 XB1.2.1 ? PC1.2 0x00B37A40 PC1.1 0x00AF6CF8 PC1.0 0x00ADD918 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionT3AleMagMult("fPotionT3AleMagMult", -0.01f);
// INIT PC1.2.1 0x009ED020 XB1.2.1 0x829F1398 PC1.2 0x009ECD40 PC1.1 0x009B9A80 PC1.0 0x009AB880 XB1.0 ?.
// DEST PC1.2.1 0x00A1FBB0 XB1.2.1 0x82A1C800 PC1.2 0x00A1F8D0 PC1.1 0x009F51E0 PC1.0 0x009E3B60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A48 XB1.2.1 ? PC1.2 0x00B37A48 PC1.1 0x00AF6E28 PC1.0 0x00ADDF70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPotionGoldValueMult("fPotionGoldValueMult", 1.0f);
// INIT PC1.2.1 0x009ED050 XB1.2.1 0x829F13D8 PC1.2 0x009ECD70 PC1.1 0x009B9AA0 PC1.0 0x009AB8A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FBC0 XB1.2.1 0x82A1C810 PC1.2 0x00A1F8E0 PC1.1 0x009F51F0 PC1.0 0x009E3B70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A50 XB1.2.1 ? PC1.2 0x00B37A50 PC1.1 0x00AF6EE8 PC1.0 0x00ADD878 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDetectionNightEyeBonus("fDetectionNightEyeBonus", 3.0f);
// INIT PC1.2.1 0x009ED080 XB1.2.1 0x829F1418 PC1.2 0x009ECDA0 PC1.1 0x009B9AC0 PC1.0 0x009AB8C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FBD0 XB1.2.1 0x82A1C820 PC1.2 0x00A1F8F0 PC1.1 0x009F5200 PC1.0 0x009E3B80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A58 XB1.2.1 ? PC1.2 0x00B37A58 PC1.1 0x00AF6D20 PC1.0 0x00ADE168 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fTorchEvaluationTimer("fTorchEvaluationTimer", 5.0f);
// INIT PC1.2.1 0x009ED0B0 XB1.2.1 0x829F1458 PC1.2 0x009ECDD0 PC1.1 0x009B9AE0 PC1.0 0x009AB8E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FBE0 XB1.2.1 0x82A1C830 PC1.2 0x00A1F900 PC1.1 0x009F5210 PC1.0 0x009E3B90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A60 XB1.2.1 ? PC1.2 0x00B37A60 PC1.1 0x00AF6CC8 PC1.0 0x00ADDA50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fEnchantmentPointsMult("fEnchantmentPointsMult", 0.4f);
// INIT PC1.2.1 0x009ED0E0 XB1.2.1 0x829F1498 PC1.2 0x009ECE00 PC1.1 0x009B9B00 PC1.0 0x009AB900 XB1.0 ?.
// DEST PC1.2.1 0x00A1FBF0 XB1.2.1 0x82A1C840 PC1.2 0x00A1F910 PC1.1 0x009F5220 PC1.0 0x009E3BA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A68 XB1.2.1 ? PC1.2 0x00B37A68 PC1.1 0x00AF6998 PC1.0 0x00ADDC88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fEnchantmentEffectPointsMult("fEnchantmentEffectPointsMult", 0.4f);
// INIT PC1.2.1 0x009ED110 XB1.2.1 0x829F14D8 PC1.2 0x009ECE30 PC1.1 0x009B9B20 PC1.0 0x009AB920 XB1.0 ?.
// DEST PC1.2.1 0x00A1FC00 XB1.2.1 0x82A1C850 PC1.2 0x00A1F920 PC1.1 0x009F5230 PC1.0 0x009E3BB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A70 XB1.2.1 0x82A72A3C PC1.2 0x00B37A70 PC1.1 0x00AF66F0 PC1.0 0x00ADD9A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPCStartSpellSkillLevel("iPCStartSpellSkillLevel", 30);
// INIT PC1.2.1 0x009ED130 XB1.2.1 0x829F1518 PC1.2 0x009ECE50 PC1.1 0x009B9B40 PC1.0 0x009AB940 XB1.0 ?.
// DEST PC1.2.1 0x00A1FC10 XB1.2.1 0x82A1C860 PC1.2 0x00A1F930 PC1.1 0x009F5240 PC1.0 0x009E3BC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A78 XB1.2.1 ? PC1.2 0x00B37A78 PC1.1 0x00AF6B8C PC1.0 0x00ADDD48 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancyStone("fBuoyancyStone", -0.75f);
// INIT PC1.2.1 0x009ED160 XB1.2.1 0x829F1558 PC1.2 0x009ECE80 PC1.1 0x009B9B60 PC1.0 0x009AB960 XB1.0 ?.
// DEST PC1.2.1 0x00A1FC20 XB1.2.1 0x82A1C870 PC1.2 0x00A1F940 PC1.1 0x009F5250 PC1.0 0x009E3BD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A80 XB1.2.1 ? PC1.2 0x00B37A80 PC1.1 0x00AF6DA0 PC1.0 0x00ADDF08 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancyCloth("fBuoyancyCloth", 0.75f);
// INIT PC1.2.1 0x009ED190 XB1.2.1 0x829F1598 PC1.2 0x009ECEB0 PC1.1 0x009B9B80 PC1.0 0x009AB980 XB1.0 ?.
// DEST PC1.2.1 0x00A1FC30 XB1.2.1 0x82A1C880 PC1.2 0x00A1F950 PC1.1 0x009F5260 PC1.0 0x009E3BE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A88 XB1.2.1 ? PC1.2 0x00B37A88 PC1.1 0x00AF70E8 PC1.0 0x00ADE060 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancyDirt("fBuoyancyDirt", 0.25f);
// INIT PC1.2.1 0x009ED1C0 XB1.2.1 0x829F15D8 PC1.2 0x009ECEE0 PC1.1 0x009B9BA0 PC1.0 0x009AB9A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FC40 XB1.2.1 0x82A1C890 PC1.2 0x00A1F960 PC1.1 0x009F5270 PC1.0 0x009E3BF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A90 XB1.2.1 ? PC1.2 0x00B37A90 PC1.1 0x00AF6DD0 PC1.0 0x00ADD970 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancyGlass("fBuoyancyGlass", -0.2f);
// INIT PC1.2.1 0x009ED1F0 XB1.2.1 0x829F1618 PC1.2 0x009ECF10 PC1.1 0x009B9BC0 PC1.0 0x009AB9C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FC50 XB1.2.1 0x82A1C8A0 PC1.2 0x00A1F970 PC1.1 0x009F5280 PC1.0 0x009E3C00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37A98 XB1.2.1 ? PC1.2 0x00B37A98 PC1.1 0x00AF6B60 PC1.0 0x00ADDCE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancyGrass("fBuoyancyGrass", 0.25f);
// INIT PC1.2.1 0x009ED220 XB1.2.1 0x829F1658 PC1.2 0x009ECF40 PC1.1 0x009B9BE0 PC1.0 0x009AB9E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FC60 XB1.2.1 0x82A1C8B0 PC1.2 0x00A1F980 PC1.1 0x009F5290 PC1.0 0x009E3C10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AA0 XB1.2.1 ? PC1.2 0x00B37AA0 PC1.1 0x00AF6AF8 PC1.0 0x00ADDD18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancyMetal("fBuoyancyMetal", -1.0f);
// INIT PC1.2.1 0x009ED250 XB1.2.1 0x829F1698 PC1.2 0x009ECF70 PC1.1 0x009B9C00 PC1.0 0x009ABA00 XB1.0 ?.
// DEST PC1.2.1 0x00A1FC70 XB1.2.1 0x82A1C8C0 PC1.2 0x00A1F990 PC1.1 0x009F52A0 PC1.0 0x009E3C20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AA8 XB1.2.1 ? PC1.2 0x00B37AA8 PC1.1 0x00AF689C PC1.0 0x00ADDA30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancyOrganic("fBuoyancyOrganic", 0.75f);
// INIT PC1.2.1 0x009ED280 XB1.2.1 0x829F16D8 PC1.2 0x009ECFA0 PC1.1 0x009B9C20 PC1.0 0x009ABA20 XB1.0 ?.
// DEST PC1.2.1 0x00A1FC80 XB1.2.1 0x82A1C8D0 PC1.2 0x00A1F9A0 PC1.1 0x009F52B0 PC1.0 0x009E3C30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AB0 XB1.2.1 ? PC1.2 0x00B37AB0 PC1.1 0x00AF67A8 PC1.0 0x00ADD938 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancySkin("fBuoyancySkin", 0.75f);
// INIT PC1.2.1 0x009ED2B0 XB1.2.1 0x829F1718 PC1.2 0x009ECFD0 PC1.1 0x009B9C40 PC1.0 0x009ABA40 XB1.0 ?.
// DEST PC1.2.1 0x00A1FC90 XB1.2.1 0x82A1C8E0 PC1.2 0x00A1F9B0 PC1.1 0x009F52C0 PC1.0 0x009E3C40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AB8 XB1.2.1 ? PC1.2 0x00B37AB8 PC1.1 0x00AF708C PC1.0 0x00ADE1B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancyWater("fBuoyancyWater", 0.0f);
// INIT PC1.2.1 0x009ED2E0 XB1.2.1 0x829F1758 PC1.2 0x009ED000 PC1.1 0x009B9C60 PC1.0 0x009ABA60 XB1.0 ?.
// DEST PC1.2.1 0x00A1FCA0 XB1.2.1 0x82A1C8F0 PC1.2 0x00A1F9C0 PC1.1 0x009F52D0 PC1.0 0x009E3C50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AC0 XB1.2.1 ? PC1.2 0x00B37AC0 PC1.1 0x00AF6F84 PC1.0 0x00ADE0D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancyWood("fBuoyancyWood", 1.0f);
// INIT PC1.2.1 0x009ED310 XB1.2.1 0x829F1798 PC1.2 0x009ED030 PC1.1 0x009B9C80 PC1.0 0x009ABA80 XB1.0 ?.
// DEST PC1.2.1 0x00A1FCB0 XB1.2.1 0x82A1C900 PC1.2 0x00A1F9D0 PC1.1 0x009F52E0 PC1.0 0x009E3C60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AC8 XB1.2.1 ? PC1.2 0x00B37AC8 PC1.1 0x00AF6E50 PC1.0 0x00ADE1C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancyMultBody("fBuoyancyMultBody", 1.0f);
// INIT PC1.2.1 0x009ED340 XB1.2.1 0x829F17D8 PC1.2 0x009ED060 PC1.1 0x009B9CA0 PC1.0 0x009ABAA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FCC0 XB1.2.1 0x82A1C910 PC1.2 0x00A1F9E0 PC1.1 0x009F52F0 PC1.0 0x009E3C70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AD0 XB1.2.1 ? PC1.2 0x00B37AD0 PC1.1 0x00AF6BDC PC1.0 0x00ADD948 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBuoyancyMultExtremity("fBuoyancyMultExtremity", -0.3f);
// INIT PC1.2.1 0x009ED370 XB1.2.1 0x829F1818 PC1.2 0x009ED090 PC1.1 0x009B9CC0 PC1.0 0x009ABAC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FCD0 XB1.2.1 0x82A1C920 PC1.2 0x00A1F9F0 PC1.1 0x009F5300 PC1.0 0x009E3C80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AD8 XB1.2.1 ? PC1.2 0x00B37AD8 PC1.1 0x00AF6D08 PC1.0 0x00ADDE68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSubmergedMaxSpeed("fSubmergedMaxSpeed", 2.0f);
// INIT PC1.2.1 0x009ED3A0 XB1.2.1 0x829F1858 PC1.2 0x009ED0C0 PC1.1 0x009B9CE0 PC1.0 0x009ABAE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FCE0 XB1.2.1 0x82A1C930 PC1.2 0x00A1FA00 PC1.1 0x009F5310 PC1.0 0x009E3C90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AE0 XB1.2.1 ? PC1.2 0x00B37AE0 PC1.1 0x00AF6B38 PC1.0 0x00ADDB28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSubmergedLODDistance("fSubmergedLODDistance", 384.0f);
// INIT PC1.2.1 0x009ED3D0 XB1.2.1 0x829F1898 PC1.2 0x009ED0F0 PC1.1 0x009B9D00 PC1.0 0x009ABB00 XB1.0 ?.
// DEST PC1.2.1 0x00A1FCF0 XB1.2.1 0x82A1C940 PC1.2 0x00A1FA10 PC1.1 0x009F5320 PC1.0 0x009E3CA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AE8 XB1.2.1 ? PC1.2 0x00B37AE8 PC1.1 0x00AF6AF0 PC1.0 0x00ADDC68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSubmergedMaxWaterDistance("fSubmergedMaxWaterDistance", 48.0f);
// INIT PC1.2.1 0x009ED400 XB1.2.1 0x829F18D8 PC1.2 0x009ED120 PC1.1 0x009B9D20 PC1.0 0x009ABB20 XB1.0 ?.
// DEST PC1.2.1 0x00A1FD00 XB1.2.1 0x82A1C950 PC1.2 0x00A1FA20 PC1.1 0x009F5330 PC1.0 0x009E3CB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AF0 XB1.2.1 ? PC1.2 0x00B37AF0 PC1.1 0x00AF6DF0 PC1.0 0x00ADDF48 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSubmergedLinearDampingH("fSubmergedLinearDampingH", 2.0f);
// INIT PC1.2.1 0x009ED430 XB1.2.1 0x829F1918 PC1.2 0x009ED150 PC1.1 0x009B9D40 PC1.0 0x009ABB40 XB1.0 ?.
// DEST PC1.2.1 0x00A1FD10 XB1.2.1 0x82A1C960 PC1.2 0x00A1FA30 PC1.1 0x009F5340 PC1.0 0x009E3CC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37AF8 XB1.2.1 ? PC1.2 0x00B37AF8 PC1.1 0x00AF6FEC PC1.0 0x00ADDAB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSubmergedLinearDampingV("fSubmergedLinearDampingV", 4.0f);
// INIT PC1.2.1 0x009ED460 XB1.2.1 0x829F1958 PC1.2 0x009ED180 PC1.1 0x009B9D60 PC1.0 0x009ABB60 XB1.0 ?.
// DEST PC1.2.1 0x00A1FD20 XB1.2.1 0x82A1C970 PC1.2 0x00A1FA40 PC1.1 0x009F5350 PC1.0 0x009E3CD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B00 XB1.2.1 ? PC1.2 0x00B37B00 PC1.1 0x00AF6AB8 PC1.0 0x00ADDF90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSubmergedAngularDamping("fSubmergedAngularDamping", 0.75f);
// INIT PC1.2.1 0x009ED490 XB1.2.1 0x829F1998 PC1.2 0x009ED1B0 PC1.1 0x009B9D80 PC1.0 0x009ABB80 XB1.0 ?.
// DEST PC1.2.1 0x00A1FD30 XB1.2.1 0x82A1C980 PC1.2 0x00A1FA50 PC1.1 0x009F5360 PC1.0 0x009E3CE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B08 XB1.2.1 ? PC1.2 0x00B37B08 PC1.1 0x00AF6CE0 PC1.0 0x00ADDE28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSplashSoundHeavy("fSplashSoundHeavy", 5e+01f);
// INIT PC1.2.1 0x009ED4C0 XB1.2.1 0x829F19D8 PC1.2 0x009ED1E0 PC1.1 0x009B9DA0 PC1.0 0x009ABBA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FD40 XB1.2.1 0x82A1C990 PC1.2 0x00A1FA60 PC1.1 0x009F5370 PC1.0 0x009E3CF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B10 XB1.2.1 ? PC1.2 0x00B37B10 PC1.1 0x00AF705C PC1.0 0x00ADDA10 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSplashSoundMedium("fSplashSoundMedium", 25.0f);
// INIT PC1.2.1 0x009ED4F0 XB1.2.1 0x829F1A18 PC1.2 0x009ED210 PC1.1 0x009B9DC0 PC1.0 0x009ABBC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FD50 XB1.2.1 0x82A1C9A0 PC1.2 0x00A1FA70 PC1.1 0x009F5380 PC1.0 0x009E3D00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B18 XB1.2.1 ? PC1.2 0x00B37B18 PC1.1 0x00AF68DC PC1.0 0x00ADDFB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSplashSoundLight("fSplashSoundLight", 5.0f);
// INIT PC1.2.1 0x009ED520 XB1.2.1 0x829F1A58 PC1.2 0x009ED240 PC1.1 0x009B9DE0 PC1.0 0x009ABBE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FD60 XB1.2.1 0x82A1C9B0 PC1.2 0x00A1FA80 PC1.1 0x009F5390 PC1.0 0x009E3D10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B20 XB1.2.1 ? PC1.2 0x00B37B20 PC1.1 0x00AF700C PC1.0 0x00ADE140 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSplashSoundTimer("fSplashSoundTimer", 0.25f);
// INIT PC1.2.1 0x009ED550 XB1.2.1 0x829F1A98 PC1.2 0x009ED270 PC1.1 0x009B9E00 PC1.0 0x009ABC00 XB1.0 ?.
// DEST PC1.2.1 0x00A1FD70 XB1.2.1 0x82A1C9C0 PC1.2 0x00A1FA90 PC1.1 0x009F53A0 PC1.0 0x009E3D20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B28 XB1.2.1 ? PC1.2 0x00B37B28 PC1.1 0x00AF6A7C PC1.0 0x00ADD8F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSplashSoundVelocityMult("fSplashSoundVelocityMult", 0.05f);
// INIT PC1.2.1 0x009ED580 XB1.2.1 0x829F1AD8 PC1.2 0x009ED2A0 PC1.1 0x009B9E20 PC1.0 0x009ABC20 XB1.0 ?.
// DEST PC1.2.1 0x00A1FD80 XB1.2.1 0x82A1C9D0 PC1.2 0x00A1FAA0 PC1.1 0x009F53B0 PC1.0 0x009E3D30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B30 XB1.2.1 ? PC1.2 0x00B37B30 PC1.1 0x00AF6BF8 PC1.0 0x00ADE1E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSplashSoundOutMult("fSplashSoundOutMult", 0.5f);
// INIT PC1.2.1 0x009ED5B0 XB1.2.1 0x829F1B18 PC1.2 0x009ED2D0 PC1.1 0x009B9E40 PC1.0 0x009ABC40 XB1.0 ?.
// DEST PC1.2.1 0x00A1FD90 XB1.2.1 0x82A1C9E0 PC1.2 0x00A1FAB0 PC1.1 0x009F53C0 PC1.0 0x009E3D40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B38 XB1.2.1 ? PC1.2 0x00B37B38 PC1.1 0x00AF6BA4 PC1.0 0x00ADDA60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sSplashParticles("sSplashParticles", "Effects\\waterSplash.NIF");
// INIT PC1.2.1 0x009ED5D0 XB1.2.1 0x829F1B58 PC1.2 0x009ED2F0 PC1.1 0x009B9E60 PC1.0 0x009ABC60 XB1.0 ?.
// DEST PC1.2.1 0x00A1FDA0 XB1.2.1 0x82A1C9F0 PC1.2 0x00A1FAC0 PC1.1 0x009F53D0 PC1.0 0x009E3D50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B40 XB1.2.1 ? PC1.2 0x00B37B40 PC1.1 0x00AF70AC PC1.0 0x00ADE1D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSplashScale1("fSplashScale1", 1.0f);
// INIT PC1.2.1 0x009ED600 XB1.2.1 0x829F1B98 PC1.2 0x009ED320 PC1.1 0x009B9E80 PC1.0 0x009ABC80 XB1.0 ?.
// DEST PC1.2.1 0x00A1FDB0 XB1.2.1 0x82A1CA00 PC1.2 0x00A1FAD0 PC1.1 0x009F53E0 PC1.0 0x009E3D60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B48 XB1.2.1 ? PC1.2 0x00B37B48 PC1.1 0x00AF6788 PC1.0 0x00ADD958 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSplashScale2("fSplashScale2", 0.75f);
// INIT PC1.2.1 0x009ED630 XB1.2.1 0x829F1BD8 PC1.2 0x009ED350 PC1.1 0x009B9EA0 PC1.0 0x009ABCA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FDC0 XB1.2.1 0x82A1CA10 PC1.2 0x00A1FAE0 PC1.1 0x009F53F0 PC1.0 0x009E3D70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B50 XB1.2.1 ? PC1.2 0x00B37B50 PC1.1 0x00AF6B68 PC1.0 0x00ADDCF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSplashScale3("fSplashScale3", 0.4f);
// INIT PC1.2.1 0x009ED660 XB1.2.1 0x829F1C18 PC1.2 0x009ED380 PC1.1 0x009B9EC0 PC1.0 0x009ABCC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FDD0 XB1.2.1 0x82A1CA20 PC1.2 0x00A1FAF0 PC1.1 0x009F5400 PC1.0 0x009E3D80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B58 XB1.2.1 ? PC1.2 0x00B37B58 PC1.1 0x00AF6770 PC1.0 0x00ADDEA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fGrabPower("fGrabPower", 2.0f);
// INIT PC1.2.1 0x009ED690 XB1.2.1 0x829F1C58 PC1.2 0x009ED3B0 PC1.1 0x009B9EE0 PC1.0 0x009ABCE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FDE0 XB1.2.1 0x82A1CA30 PC1.2 0x00A1FB00 PC1.1 0x009F5410 PC1.0 0x009E3D90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B60 XB1.2.1 ? PC1.2 0x00B37B60 PC1.1 0x00AF6950 PC1.0 0x00ADDAC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fHostileActorInteriorDistance("fHostileActorInteriorDistance", 2e+03f);
// INIT PC1.2.1 0x009ED6C0 XB1.2.1 0x829F1C98 PC1.2 0x009ED3E0 PC1.1 0x009B9F00 PC1.0 0x009ABD00 XB1.0 ?.
// DEST PC1.2.1 0x00A1FDF0 XB1.2.1 0x82A1CA40 PC1.2 0x00A1FB10 PC1.1 0x009F5420 PC1.0 0x009E3DA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B68 XB1.2.1 ? PC1.2 0x00B37B68 PC1.1 0x00AF6C88 PC1.0 0x00ADDDF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fHostileActorExteriorDistance("fHostileActorExteriorDistance", 3e+03f);
// INIT PC1.2.1 0x009ED6F0 XB1.2.1 0x829F1CD8 PC1.2 0x009ED410 PC1.1 0x009B9F20 PC1.0 0x009ABD20 XB1.0 ?.
// DEST PC1.2.1 0x00A1FE00 XB1.2.1 0x82A1CA50 PC1.2 0x00A1FB20 PC1.1 0x009F5430 PC1.0 0x009E3DB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B70 XB1.2.1 ? PC1.2 0x00B37B70 PC1.1 0x00AF6D90 PC1.0 0x00ADDD78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDifficultyMinValue("fDifficultyMinValue", -1.0f);
// INIT PC1.2.1 0x009ED720 XB1.2.1 0x829F1D18 PC1.2 0x009ED440 PC1.1 0x009B9F40 PC1.0 0x009ABD40 XB1.0 ?.
// DEST PC1.2.1 0x00A1FE10 XB1.2.1 0x82A1CA60 PC1.2 0x00A1FB30 PC1.1 0x009F5440 PC1.0 0x009E3DC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B78 XB1.2.1 ? PC1.2 0x00B37B78 PC1.1 0x00AF703C PC1.0 0x00ADDB78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDifficultyMaxValue("fDifficultyMaxValue", 1.0f);
// INIT PC1.2.1 0x009ED750 XB1.2.1 0x829F1D58 PC1.2 0x009ED470 PC1.1 0x009B9F60 PC1.0 0x009ABD60 XB1.0 ?.
// DEST PC1.2.1 0x00A1FE20 XB1.2.1 0x82A1CA70 PC1.2 0x00A1FB40 PC1.1 0x009F5450 PC1.0 0x009E3DD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B80 XB1.2.1 ? PC1.2 0x00B37B80 PC1.1 0x00AF69FC PC1.0 0x00ADD868 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDifficultyDefaultValue("fDifficultyDefaultValue", 0.0f);
// INIT PC1.2.1 0x009ED780 XB1.2.1 0x829F1D98 PC1.2 0x009ED4A0 PC1.1 0x009B9F80 PC1.0 0x009ABD80 XB1.0 ?.
// DEST PC1.2.1 0x00A1FE30 XB1.2.1 0x82A1CA80 PC1.2 0x00A1FB50 PC1.1 0x009F5460 PC1.0 0x009E3DE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B88 XB1.2.1 ? PC1.2 0x00B37B88 PC1.1 0x00AF70FC PC1.0 0x00ADDE88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDifficultyDamageMultiplier("fDifficultyDamageMultiplier", 1e+01f);
// INIT PC1.2.1 0x009ED7B0 XB1.2.1 0x829F1DD8 PC1.2 0x009ED4D0 PC1.1 0x009B9FA0 PC1.0 0x009ABDA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FE40 XB1.2.1 0x82A1CA90 PC1.2 0x00A1FB60 PC1.1 0x009F5470 PC1.0 0x009E3DF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B90 XB1.2.1 ? PC1.2 0x00B37B90 PC1.1 0x00AF6E90 PC1.0 0x00ADDFE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fClothingJewelryBase("fClothingJewelryBase", 5.0f);
// INIT PC1.2.1 0x009ED7E0 XB1.2.1 0x829F1E18 PC1.2 0x009ED500 PC1.1 0x009B9FC0 PC1.0 0x009ABDC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FE50 XB1.2.1 0x82A1CAA0 PC1.2 0x00A1FB70 PC1.1 0x009F5480 PC1.0 0x009E3E00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37B98 XB1.2.1 ? PC1.2 0x00B37B98 PC1.1 0x00AF6824 PC1.0 0x00ADDE50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fClothingJewelryScale("fClothingJewelryScale", 0.05f);
// INIT PC1.2.1 0x009ED810 XB1.2.1 0x829F1E58 PC1.2 0x009ED530 PC1.1 0x009B9FE0 PC1.0 0x009ABDE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FE60 XB1.2.1 0x82A1CAB0 PC1.2 0x00A1FB80 PC1.1 0x009F5490 PC1.0 0x009E3E10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BA0 XB1.2.1 ? PC1.2 0x00B37BA0 PC1.1 0x00AF6804 PC1.0 0x00ADD888 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fClothingBase("fClothingBase", 0.0f);
// INIT PC1.2.1 0x009ED840 XB1.2.1 0x829F1E98 PC1.2 0x009ED560 PC1.1 0x009BA000 PC1.0 0x009ABE00 XB1.0 ?.
// DEST PC1.2.1 0x00A1FE70 XB1.2.1 0x82A1CAC0 PC1.2 0x00A1FB90 PC1.1 0x009F54A0 PC1.0 0x009E3E20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BA8 XB1.2.1 ? PC1.2 0x00B37BA8 PC1.1 0x00AF6910 PC1.0 0x00ADDFA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fClothingClassScale("fClothingClassScale", 2.0f);
// INIT PC1.2.1 0x009ED870 XB1.2.1 0x829F1ED8 PC1.2 0x009ED590 PC1.1 0x009BA020 PC1.0 0x009ABE20 XB1.0 ?.
// DEST PC1.2.1 0x00A1FE80 XB1.2.1 0x82A1CAD0 PC1.2 0x00A1FBA0 PC1.1 0x009F54B0 PC1.0 0x009E3E30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BB0 XB1.2.1 ? PC1.2 0x00B37BB0 PC1.1 0x00AF7014 PC1.0 0x00ADE100 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fClothingArmorScale("fClothingArmorScale", 0.25f);
// INIT PC1.2.1 0x009ED8A0 XB1.2.1 0x829F1F18 PC1.2 0x009ED5C0 PC1.1 0x009BA040 PC1.0 0x009ABE40 XB1.0 ?.
// DEST PC1.2.1 0x00A1FE90 XB1.2.1 0x82A1CAE0 PC1.2 0x00A1FBB0 PC1.1 0x009F54C0 PC1.0 0x009E3E40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BB8 XB1.2.1 ? PC1.2 0x00B37BB8 PC1.1 0x00AF6EF4 PC1.0 0x00ADE040 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fClothingArmorBase("fClothingArmorBase", 0.0f);
// INIT PC1.2.1 0x009ED8D0 XB1.2.1 0x829F1F58 PC1.2 0x009ED5F0 PC1.1 0x009BA060 PC1.0 0x009ABE60 XB1.0 ?.
// DEST PC1.2.1 0x00A1FEA0 XB1.2.1 0x82A1CAF0 PC1.2 0x00A1FBC0 PC1.1 0x009F54D0 PC1.0 0x009E3E50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BC0 XB1.2.1 ? PC1.2 0x00B37BC0 PC1.1 0x00AF6740 PC1.0 0x00ADE028 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMapMarkerRevealDistance("iMapMarkerRevealDistance", 1000);
// INIT PC1.2.1 0x009ED8F0 XB1.2.1 0x829F1F98 PC1.2 0x009ED610 PC1.1 0x009BA080 PC1.0 0x009ABE80 XB1.0 ?.
// DEST PC1.2.1 0x00A1FEB0 XB1.2.1 0x82A1CB00 PC1.2 0x00A1FBD0 PC1.1 0x009F54E0 PC1.0 0x009E3E60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BC8 XB1.2.1 ? PC1.2 0x00B37BC8 PC1.1 0x00AF6FD0 PC1.0 0x00ADE110 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMapMarkerVisibleDistance("iMapMarkerVisibleDistance", 20000);
// INIT PC1.2.1 0x009ED910 XB1.2.1 0x829F1FD8 PC1.2 0x009ED630 PC1.1 0x009BA0A0 PC1.0 0x009ABEA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FEC0 XB1.2.1 0x82A1CB10 PC1.2 0x00A1FBE0 PC1.1 0x009F54F0 PC1.0 0x009E3E70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BD0 XB1.2.1 ? PC1.2 0x00B37BD0 PC1.1 0x00AF67FC PC1.0 0x00ADDE58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLowLevelNPCBaseHealthMult("fLowLevelNPCBaseHealthMult", 0.25f);
// INIT PC1.2.1 0x009ED940 XB1.2.1 0x829F2018 PC1.2 0x009ED660 PC1.1 0x009BA0C0 PC1.0 0x009ABEC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FED0 XB1.2.1 0x82A1CB20 PC1.2 0x00A1FBF0 PC1.1 0x009F5500 PC1.0 0x009E3E80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BD8 XB1.2.1 ? PC1.2 0x00B37BD8 PC1.1 0x00AF6AE8 PC1.0 0x00ADDD30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLowLevelNPCMaxLevel("iLowLevelNPCMaxLevel", 3);
// INIT PC1.2.1 0x009ED960 XB1.2.1 0x829F2058 PC1.2 0x009ED680 PC1.1 0x009BA0E0 PC1.0 0x009ABEE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FEE0 XB1.2.1 0x82A1CB30 PC1.2 0x00A1FC00 PC1.1 0x009F5510 PC1.0 0x009E3E90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BE0 XB1.2.1 ? PC1.2 0x00B37BE0 PC1.1 0x00AF6CA8 PC1.0 0x00ADDED0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iNPCBasePerLevelHealthMult("iNPCBasePerLevelHealthMult", 4);
// INIT PC1.2.1 0x009ED980 XB1.2.1 0x829F2098 PC1.2 0x009ED6A0 PC1.1 0x009BA100 PC1.0 0x009ABF00 XB1.0 ?.
// DEST PC1.2.1 0x00A1FEF0 XB1.2.1 0x82A1CB40 PC1.2 0x00A1FC10 PC1.1 0x009F5520 PC1.0 0x009E3EA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BE8 XB1.2.1 ? PC1.2 0x00B37BE8 PC1.1 0x00AF70BC PC1.0 0x00ADE0C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fNPCAttributeHealthMult("fNPCAttributeHealthMult", 0.5f);
// INIT PC1.2.1 0x009ED9B0 XB1.2.1 0x829F20D8 PC1.2 0x009ED6D0 PC1.1 0x009BA120 PC1.0 0x009ABF20 XB1.0 ?.
// DEST PC1.2.1 0x00A1FF00 XB1.2.1 0x82A1CB50 PC1.2 0x00A1FC20 PC1.1 0x009F5530 PC1.0 0x009E3EB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BF0 XB1.2.1 ? PC1.2 0x00B37BF0 PC1.1 0x00AF6A24 PC1.0 0x00ADDBB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPainDelay("fPainDelay", 1.5f);
// INIT PC1.2.1 0x009ED9E0 XB1.2.1 0x829F2118 PC1.2 0x009ED700 PC1.1 0x009BA140 PC1.0 0x009ABF40 XB1.0 ?.
// DEST PC1.2.1 0x00A1FF10 XB1.2.1 0x82A1CB60 PC1.2 0x00A1FC30 PC1.1 0x009F5540 PC1.0 0x009E3EC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37BF8 XB1.2.1 ? PC1.2 0x00B37BF8 PC1.1 0x00AF6970 PC1.0 0x00ADDAF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRumblePainTime("fRumblePainTime", 0.5f);
// INIT PC1.2.1 0x009EDA10 XB1.2.1 0x829F2158 PC1.2 0x009ED730 PC1.1 0x009BA160 PC1.0 0x009ABF60 XB1.0 ?.
// DEST PC1.2.1 0x00A1FF20 XB1.2.1 0x82A1CB70 PC1.2 0x00A1FC40 PC1.1 0x009F5550 PC1.0 0x009E3ED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C00 XB1.2.1 ? PC1.2 0x00B37C00 PC1.1 0x00AF6B10 PC1.0 0x00ADDD50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRumblePainStrength("fRumblePainStrength", 0.75f);
// INIT PC1.2.1 0x009EDA40 XB1.2.1 0x829F2198 PC1.2 0x009ED760 PC1.1 0x009BA180 PC1.0 0x009ABF80 XB1.0 ?.
// DEST PC1.2.1 0x00A1FF30 XB1.2.1 0x82A1CB80 PC1.2 0x00A1FC50 PC1.1 0x009F5560 PC1.0 0x009E3EE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C08 XB1.2.1 ? PC1.2 0x00B37C08 PC1.1 0x00AF6C08 PC1.0 0x00ADDDB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRumbleStruckTime("fRumbleStruckTime", 0.3f);
// INIT PC1.2.1 0x009EDA70 XB1.2.1 0x829F21D8 PC1.2 0x009ED790 PC1.1 0x009BA1A0 PC1.0 0x009ABFA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FF40 XB1.2.1 0x82A1CB90 PC1.2 0x00A1FC60 PC1.1 0x009F5570 PC1.0 0x009E3EF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C10 XB1.2.1 ? PC1.2 0x00B37C10 PC1.1 0x00AF7024 PC1.0 0x00ADE158 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRumbleStruckStrength("fRumbleStruckStrength", 0.75f);
// INIT PC1.2.1 0x009EDAA0 XB1.2.1 0x829F2218 PC1.2 0x009ED7C0 PC1.1 0x009BA1C0 PC1.0 0x009ABFC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FF50 XB1.2.1 0x82A1CBA0 PC1.2 0x00A1FC70 PC1.1 0x009F5580 PC1.0 0x009E3F00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C18 XB1.2.1 ? PC1.2 0x00B37C18 PC1.1 0x00AF687C PC1.0 0x00ADD928 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRumbleBlockTime("fRumbleBlockTime", 0.3f);
// INIT PC1.2.1 0x009EDAD0 XB1.2.1 0x829F2258 PC1.2 0x009ED7F0 PC1.1 0x009BA1E0 PC1.0 0x009ABFE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FF60 XB1.2.1 0x82A1CBB0 PC1.2 0x00A1FC80 PC1.1 0x009F5590 PC1.0 0x009E3F10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C20 XB1.2.1 ? PC1.2 0x00B37C20 PC1.1 0x00AF6AD8 PC1.0 0x00ADDA98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRumbleBlockStrength("fRumbleBlockStrength", 0.5f);
// INIT PC1.2.1 0x009EDB00 XB1.2.1 0x829F2298 PC1.2 0x009ED820 PC1.1 0x009BA200 PC1.0 0x009AC000 XB1.0 ?.
// DEST PC1.2.1 0x00A1FF70 XB1.2.1 0x82A1CBC0 PC1.2 0x00A1FC90 PC1.1 0x009F55A0 PC1.0 0x009E3F20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C28 XB1.2.1 ? PC1.2 0x00B37C28 PC1.1 0x00AF66F8 PC1.0 0x00ADE078 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRumbleHitBlockedTime("fRumbleHitBlockedTime", 0.3f);
// INIT PC1.2.1 0x009EDB30 XB1.2.1 0x829F22D8 PC1.2 0x009ED850 PC1.1 0x009BA220 PC1.0 0x009AC020 XB1.0 ?.
// DEST PC1.2.1 0x00A1FF80 XB1.2.1 0x82A1CBD0 PC1.2 0x00A1FCA0 PC1.1 0x009F55B0 PC1.0 0x009E3F30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C30 XB1.2.1 ? PC1.2 0x00B37C30 PC1.1 0x00AF6E80 PC1.0 0x00ADDFD0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRumbleHitBlockedStrength("fRumbleHitBlockedStrength", 1.0f);
// INIT PC1.2.1 0x009EDB60 XB1.2.1 0x829F2318 PC1.2 0x009ED880 PC1.1 0x009BA240 PC1.0 0x009AC040 XB1.0 ?.
// DEST PC1.2.1 0x00A1FF90 XB1.2.1 0x82A1CBE0 PC1.2 0x00A1FCB0 PC1.1 0x009F55C0 PC1.0 0x009E3F40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C38 XB1.2.1 ? PC1.2 0x00B37C38 PC1.1 0x00AF680C PC1.0 0x00ADDBB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRumbleHitTime("fRumbleHitTime", 0.3f);
// INIT PC1.2.1 0x009EDB90 XB1.2.1 0x829F2358 PC1.2 0x009ED8B0 PC1.1 0x009BA260 PC1.0 0x009AC060 XB1.0 ?.
// DEST PC1.2.1 0x00A1FFA0 XB1.2.1 0x82A1CBF0 PC1.2 0x00A1FCC0 PC1.1 0x009F55D0 PC1.0 0x009E3F50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C40 XB1.2.1 ? PC1.2 0x00B37C40 PC1.1 0x00AF710C PC1.0 0x00ADDDD8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRumbleHitStrength("fRumbleHitStrength", 0.5f);
// INIT PC1.2.1 0x009EDBC0 XB1.2.1 0x829F2398 PC1.2 0x009ED8E0 PC1.1 0x009BA280 PC1.0 0x009AC080 XB1.0 ?.
// DEST PC1.2.1 0x00A1FFB0 XB1.2.1 0x82A1CC00 PC1.2 0x00A1FCD0 PC1.1 0x009F55E0 PC1.0 0x009E3F60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C48 XB1.2.1 ? PC1.2 0x00B37C48 PC1.1 0x00AF6D30 PC1.0 0x00ADDEA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassAcrobat("iClassAcrobat", 145320);
// INIT PC1.2.1 0x009EDBE0 XB1.2.1 0x829F23D8 PC1.2 0x009ED900 PC1.1 0x009BA2A0 PC1.0 0x009AC0A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FFC0 XB1.2.1 0x82A1CC10 PC1.2 0x00A1FCE0 PC1.1 0x009F55F0 PC1.0 0x009E3F70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C50 XB1.2.1 ? PC1.2 0x00B37C50 PC1.1 0x00AF6BAC PC1.0 0x00ADE1F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassAgent("iClassAgent", 145298);
// INIT PC1.2.1 0x009EDC00 XB1.2.1 0x829F2418 PC1.2 0x009ED920 PC1.1 0x009BA2C0 PC1.0 0x009AC0C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FFD0 XB1.2.1 0x82A1CC20 PC1.2 0x00A1FCF0 PC1.1 0x009F5600 PC1.0 0x009E3F80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C58 XB1.2.1 ? PC1.2 0x00B37C58 PC1.1 0x00AF6DC8 PC1.0 0x00ADDE78 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassAssassin("iClassAssassin", 145299);
// INIT PC1.2.1 0x009EDC20 XB1.2.1 0x829F2458 PC1.2 0x009ED940 PC1.1 0x009BA2E0 PC1.0 0x009AC0E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1FFE0 XB1.2.1 0x82A1CC30 PC1.2 0x00A1FD00 PC1.1 0x009F5610 PC1.0 0x009E3F90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C60 XB1.2.1 ? PC1.2 0x00B37C60 PC1.1 0x00AF6A6C PC1.0 0x00ADD960 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassPilgrim("iClassPilgrim", 2098);
// INIT PC1.2.1 0x009EDC40 XB1.2.1 0x829F2498 PC1.2 0x009ED960 PC1.1 0x009BA300 PC1.0 0x009AC100 XB1.0 ?.
// DEST PC1.2.1 0x00A1FFF0 XB1.2.1 0x82A1CC40 PC1.2 0x00A1FD10 PC1.1 0x009F5620 PC1.0 0x009E3FA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C68 XB1.2.1 ? PC1.2 0x00B37C68 PC1.1 0x00AF6A3C PC1.0 0x00ADDBC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassKnight("iClassKnight", 2102);
// INIT PC1.2.1 0x009EDC60 XB1.2.1 0x829F24D8 PC1.2 0x009ED980 PC1.1 0x009BA320 PC1.0 0x009AC120 XB1.0 ?.
// DEST PC1.2.1 0x00A20000 XB1.2.1 0x82A1CC50 PC1.2 0x00A1FD20 PC1.1 0x009F5630 PC1.0 0x009E3FB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C70 XB1.2.1 ? PC1.2 0x00B37C70 PC1.1 0x00AF6EB0 PC1.0 0x00ADDFF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassHealer("iClassHealer", 2320);
// INIT PC1.2.1 0x009EDC80 XB1.2.1 0x829F2518 PC1.2 0x009ED9A0 PC1.1 0x009BA340 PC1.0 0x009AC140 XB1.0 ?.
// DEST PC1.2.1 0x00A20010 XB1.2.1 0x82A1CC60 PC1.2 0x00A1FD30 PC1.1 0x009F5640 PC1.0 0x009E3FC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C78 XB1.2.1 ? PC1.2 0x00B37C78 PC1.1 0x00AF6F4C PC1.0 0x00ADDCC8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassMage("iClassMage", 67030);
// INIT PC1.2.1 0x009EDCA0 XB1.2.1 0x829F2558 PC1.2 0x009ED9C0 PC1.1 0x009BA360 PC1.0 0x009AC160 XB1.0 ?.
// DEST PC1.2.1 0x00A20020 XB1.2.1 0x82A1CC70 PC1.2 0x00A1FD40 PC1.1 0x009F5650 PC1.0 0x009E3FD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C80 XB1.2.1 ? PC1.2 0x00B37C80 PC1.1 0x00AF6728 PC1.0 0x00ADD988 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassBard("iClassBard", 116772);
// INIT PC1.2.1 0x009EDCC0 XB1.2.1 0x829F2598 PC1.2 0x009ED9E0 PC1.1 0x009BA380 PC1.0 0x009AC180 XB1.0 ?.
// DEST PC1.2.1 0x00A20030 XB1.2.1 0x82A1CC80 PC1.2 0x00A1FD50 PC1.1 0x009F5660 PC1.0 0x009E3FE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C88 XB1.2.1 ? PC1.2 0x00B37C88 PC1.1 0x00AF6BF0 PC1.0 0x00ADDD80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPlayerCustomClass("iPlayerCustomClass", 141379);
// INIT PC1.2.1 0x009EDCE0 XB1.2.1 0x829F25D8 PC1.2 0x009EDA00 PC1.1 0x009BA3A0 PC1.0 0x009AC1A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20040 XB1.2.1 0x82A1CC90 PC1.2 0x00A1FD60 PC1.1 0x009F5670 PC1.0 0x009E3FF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C90 XB1.2.1 ? PC1.2 0x00B37C90 PC1.1 0x00AF6848 PC1.0 0x00ADDA68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassPriest("iClassPriest", 145285);
// INIT PC1.2.1 0x009EDD00 XB1.2.1 0x829F2618 PC1.2 0x009EDA20 PC1.1 0x009BA3C0 PC1.0 0x009AC1C0 XB1.0 ?.
// DEST PC1.2.1 0x00A20050 XB1.2.1 0x82A1CCA0 PC1.2 0x00A1FD70 PC1.1 0x009F5680 PC1.0 0x009E4000 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37C98 XB1.2.1 ? PC1.2 0x00B37C98 PC1.1 0x00AF6DC0 PC1.0 0x00ADD950 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassWarrior("iClassWarrior", 145287);
// INIT PC1.2.1 0x009EDD20 XB1.2.1 0x829F2658 PC1.2 0x009EDA40 PC1.1 0x009BA3E0 PC1.0 0x009AC1E0 XB1.0 ?.
// DEST PC1.2.1 0x00A20060 XB1.2.1 0x82A1CCB0 PC1.2 0x00A1FD80 PC1.1 0x009F5690 PC1.0 0x009E4010 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CA0 XB1.2.1 ? PC1.2 0x00B37CA0 PC1.1 0x00AF6C80 PC1.0 0x00ADDDE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassBarbarian("iClassBarbarian", 145288);
// INIT PC1.2.1 0x009EDD40 XB1.2.1 0x829F2698 PC1.2 0x009EDA60 PC1.1 0x009BA400 PC1.0 0x009AC200 XB1.0 ?.
// DEST PC1.2.1 0x00A20070 XB1.2.1 0x82A1CCC0 PC1.2 0x00A1FD90 PC1.1 0x009F56A0 PC1.0 0x009E4020 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CA8 XB1.2.1 ? PC1.2 0x00B37CA8 PC1.1 0x00AF6780 PC1.0 0x00ADDAC0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassCrusader("iClassCrusader", 145289);
// INIT PC1.2.1 0x009EDD60 XB1.2.1 0x829F26D8 PC1.2 0x009EDA80 PC1.1 0x009BA420 PC1.0 0x009AC220 XB1.0 ?.
// DEST PC1.2.1 0x00A20080 XB1.2.1 0x82A1CCD0 PC1.2 0x00A1FDA0 PC1.1 0x009F56B0 PC1.0 0x009E4030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CB0 XB1.2.1 ? PC1.2 0x00B37CB0 PC1.1 0x00AF66C0 PC1.0 0x00ADD980 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassScout("iClassScout", 145290);
// INIT PC1.2.1 0x009EDD80 XB1.2.1 0x829F2718 PC1.2 0x009EDAA0 PC1.1 0x009BA440 PC1.0 0x009AC240 XB1.0 ?.
// DEST PC1.2.1 0x00A20090 XB1.2.1 0x82A1CCE0 PC1.2 0x00A1FDB0 PC1.1 0x009F56C0 PC1.0 0x009E4040 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CB8 XB1.2.1 ? PC1.2 0x00B37CB8 PC1.1 0x00AF68CC PC1.0 0x00ADE0F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassArcher("iClassArcher", 145291);
// INIT PC1.2.1 0x009EDDA0 XB1.2.1 0x829F2758 PC1.2 0x009EDAC0 PC1.1 0x009BA460 PC1.0 0x009AC260 XB1.0 ?.
// DEST PC1.2.1 0x00A200A0 XB1.2.1 0x82A1CCF0 PC1.2 0x00A1FDC0 PC1.1 0x009F56D0 PC1.0 0x009E4050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CC0 XB1.2.1 ? PC1.2 0x00B37CC0 PC1.1 0x00AF69F4 PC1.0 0x00ADDB90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassRogue("iClassRogue", 145292);
// INIT PC1.2.1 0x009EDDC0 XB1.2.1 0x829F2798 PC1.2 0x009EDAE0 PC1.1 0x009BA480 PC1.0 0x009AC280 XB1.0 ?.
// DEST PC1.2.1 0x00A200B0 XB1.2.1 0x82A1CD00 PC1.2 0x00A1FDD0 PC1.1 0x009F56E0 PC1.0 0x009E4060 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CC8 XB1.2.1 ? PC1.2 0x00B37CC8 PC1.1 0x00AF6D18 PC1.0 0x00ADDA18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassThief("iClassThief", 145295);
// INIT PC1.2.1 0x009EDDE0 XB1.2.1 0x829F27D8 PC1.2 0x009EDB00 PC1.1 0x009BA4A0 PC1.0 0x009AC2A0 XB1.0 ?.
// DEST PC1.2.1 0x00A200C0 XB1.2.1 0x82A1CD10 PC1.2 0x00A1FDE0 PC1.1 0x009F56F0 PC1.0 0x009E4070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CD0 XB1.2.1 ? PC1.2 0x00B37CD0 PC1.1 0x00AF6DF8 PC1.0 0x00ADDDF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassMonk("iClassMonk", 145321);
// INIT PC1.2.1 0x009EDE00 XB1.2.1 0x829F2818 PC1.2 0x009EDB20 PC1.1 0x009BA4C0 PC1.0 0x009AC2C0 XB1.0 ?.
// DEST PC1.2.1 0x00A200D0 XB1.2.1 0x82A1CD20 PC1.2 0x00A1FDF0 PC1.1 0x009F5700 PC1.0 0x009E4080 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CD8 XB1.2.1 ? PC1.2 0x00B37CD8 PC1.1 0x00AF6F3C PC1.0 0x00ADE090 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassSorcerer("iClassSorcerer", 145324);
// INIT PC1.2.1 0x009EDE20 XB1.2.1 0x829F2858 PC1.2 0x009EDB40 PC1.1 0x009BA4E0 PC1.0 0x009AC2E0 XB1.0 ?.
// DEST PC1.2.1 0x00A200E0 XB1.2.1 0x82A1CD30 PC1.2 0x00A1FE00 PC1.1 0x009F5710 PC1.0 0x009E4090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CE0 XB1.2.1 ? PC1.2 0x00B37CE0 PC1.1 0x00AF67F4 PC1.0 0x00ADDE80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassBattlemage("iClassBattlemage", 145815);
// INIT PC1.2.1 0x009EDE40 XB1.2.1 0x829F2898 PC1.2 0x009EDB60 PC1.1 0x009BA500 PC1.0 0x009AC300 XB1.0 ?.
// DEST PC1.2.1 0x00A200F0 XB1.2.1 0x82A1CD40 PC1.2 0x00A1FE10 PC1.1 0x009F5720 PC1.0 0x009E40A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CE8 XB1.2.1 ? PC1.2 0x00B37CE8 PC1.1 0x00AF6DE0 PC1.0 0x00ADDF98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassWitchhunter("iClassWitchhunter", 145816);
// INIT PC1.2.1 0x009EDE60 XB1.2.1 0x829F28D8 PC1.2 0x009EDB80 PC1.1 0x009BA520 PC1.0 0x009AC320 XB1.0 ?.
// DEST PC1.2.1 0x00A20100 XB1.2.1 0x82A1CD50 PC1.2 0x00A1FE20 PC1.1 0x009F5730 PC1.0 0x009E40B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CF0 XB1.2.1 ? PC1.2 0x00B37CF0 PC1.1 0x00AF7004 PC1.0 0x00ADE138 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassSpellsword("iClassSpellsword", 146439);
// INIT PC1.2.1 0x009EDE80 XB1.2.1 0x829F2918 PC1.2 0x009EDBA0 PC1.1 0x009BA540 PC1.0 0x009AC340 XB1.0 ?.
// DEST PC1.2.1 0x00A20110 XB1.2.1 0x82A1CD60 PC1.2 0x00A1FE30 PC1.1 0x009F5740 PC1.0 0x009E40C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37CF8 XB1.2.1 ? PC1.2 0x00B37CF8 PC1.1 0x00AF6760 PC1.0 0x00ADDE30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassNightblade("iClassNightblade", 146440);
// INIT PC1.2.1 0x009EDEA0 XB1.2.1 0x829F2958 PC1.2 0x009EDBC0 PC1.1 0x009BA560 PC1.0 0x009AC360 XB1.0 ?.
// DEST PC1.2.1 0x00A20120 XB1.2.1 0x82A1CD70 PC1.2 0x00A1FE40 PC1.1 0x009F5750 PC1.0 0x009E40D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D00 XB1.2.1 0x82A72CCC PC1.2 0x00B37D00 PC1.1 0x00AF6DB0 PC1.0 0x00ADE188 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iClassCharactergenClass("iClassCharactergenClass", 143590);
// INIT PC1.2.1 0x009EDEC0 XB1.2.1 0x829F2998 PC1.2 0x009EDBE0 PC1.1 0x009BA580 PC1.0 0x009AC380 XB1.0 ?.
// DEST PC1.2.1 0x00A20130 XB1.2.1 0x82A1CD80 PC1.2 0x00A1FE50 PC1.1 0x009F5760 PC1.0 0x009E40E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D08 XB1.2.1 ? PC1.2 0x00B37D08 PC1.1 0x00AF6D40 PC1.0 0x00ADDBD8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fEssentialDeathTime("fEssentialDeathTime", 1e+01f);
// INIT PC1.2.1 0x009EDEF0 XB1.2.1 0x829F29D8 PC1.2 0x009EDC10 PC1.1 0x009BA5A0 PC1.0 0x009AC3A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20140 XB1.2.1 0x82A1CD90 PC1.2 0x00A1FE60 PC1.1 0x009F5770 PC1.0 0x009E40F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D10 XB1.2.1 ? PC1.2 0x00B37D10 PC1.1 0x00AF6C28 PC1.0 0x00ADDA40 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fEssentialHealthPercentReGain("fEssentialHealthPercentReGain", 0.3f);
// INIT PC1.2.1 0x009EDF20 XB1.2.1 0x829F2A18 PC1.2 0x009EDC40 PC1.1 0x009BA5C0 PC1.0 0x009AC3C0 XB1.0 ?.
// DEST PC1.2.1 0x00A20150 XB1.2.1 0x82A1CDA0 PC1.2 0x00A1FE70 PC1.1 0x009F5780 PC1.0 0x009E4100 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D18 XB1.2.1 ? PC1.2 0x00B37D18 PC1.1 0x00AF6D70 PC1.0 0x00ADDEE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iNumberActorsGoThroughLoadDoorInCombat("iNumberActorsGoThroughLoadDoorInCombat", 2);
// INIT PC1.2.1 0x009EDF40 XB1.2.1 0x829F2A58 PC1.2 0x009EDC60 PC1.1 0x009BA5E0 PC1.0 0x009AC3E0 XB1.0 ?.
// DEST PC1.2.1 0x00A20160 XB1.2.1 0x82A1CDB0 PC1.2 0x00A1FE80 PC1.1 0x009F5790 PC1.0 0x009E4110 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D20 XB1.2.1 ? PC1.2 0x00B37D20 PC1.1 0x00AF6E88 PC1.0 0x00ADDFD8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMaxArmorRating("fMaxArmorRating", 9e+01f);
// INIT PC1.2.1 0x009EDF70 XB1.2.1 0x829F2A98 PC1.2 0x009EDC90 PC1.1 0x009BA600 PC1.0 0x009AC400 XB1.0 ?.
// DEST PC1.2.1 0x00A20170 XB1.2.1 0x82A1CDC0 PC1.2 0x00A1FE90 PC1.1 0x009F57A0 PC1.0 0x009E4120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D28 XB1.2.1 0x82A72CF4 PC1.2 0x00B37D28 PC1.1 0x00AF6FD8 PC1.0 0x00ADDB80 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPlayerDropDistance("fPlayerDropDistance", 1e+02f);
// INIT PC1.2.1 0x009EDFA0 XB1.2.1 0x829F2AD8 PC1.2 0x009EDCC0 PC1.1 0x009BA620 PC1.0 0x009AC420 XB1.0 ?.
// DEST PC1.2.1 0x00A20180 XB1.2.1 0x82A1CDD0 PC1.2 0x00A1FEA0 PC1.1 0x009F57B0 PC1.0 0x009E4130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D30 XB1.2.1 ? PC1.2 0x00B37D30 PC1.1 0x00AF6EE0 PC1.0 0x00ADE038 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iActivatePickLength("iActivatePickLength", 150);
// INIT PC1.2.1 0x009EDFC0 XB1.2.1 0x829F2B18 PC1.2 0x009EDCE0 PC1.1 0x009BA640 PC1.0 0x009AC440 XB1.0 ?.
// DEST PC1.2.1 0x00A20190 XB1.2.1 0x82A1CDE0 PC1.2 0x00A1FEB0 PC1.1 0x009F57C0 PC1.0 0x009E4140 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D38 XB1.2.1 ? PC1.2 0x00B37D38 PC1.1 0x00AF6EA0 PC1.0 0x00ADE148 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fObjectHitWeaponReach("fObjectHitWeaponReach", 1.5e+02f);
// INIT PC1.2.1 0x009EDFF0 XB1.2.1 0x829F2B58 PC1.2 0x009EDD10 PC1.1 0x009BA660 PC1.0 0x009AC460 XB1.0 ?.
// DEST PC1.2.1 0x00A201A0 XB1.2.1 0x82A1CDF0 PC1.2 0x00A1FEC0 PC1.1 0x009F57D0 PC1.0 0x009E4150 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D40 XB1.2.1 ? PC1.2 0x00B37D40 PC1.1 0x00AF70F4 PC1.0 0x00ADDD70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRemoveExcessDeadTime("fRemoveExcessDeadTime", 1e+01f);
// INIT PC1.2.1 0x009EE020 XB1.2.1 0x829F2B98 PC1.2 0x009EDD40 PC1.1 0x009BA680 PC1.0 0x009AC480 XB1.0 ?.
// DEST PC1.2.1 0x00A201B0 XB1.2.1 0x82A1CE00 PC1.2 0x00A1FED0 PC1.1 0x009F57E0 PC1.0 0x009E4160 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D48 XB1.2.1 ? PC1.2 0x00B37D48 PC1.1 0x00AF6F90 PC1.0 0x00ADDE60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iRemoveExcessDeadCount("iRemoveExcessDeadCount", 15);
// INIT PC1.2.1 0x009EE040 XB1.2.1 0x829F2BD8 PC1.2 0x009EDD60 PC1.1 0x009BA6A0 PC1.0 0x009AC4A0 XB1.0 ?.
// DEST PC1.2.1 0x00A201C0 XB1.2.1 0x82A1CE10 PC1.2 0x00A1FEE0 PC1.1 0x009F57F0 PC1.0 0x009E4170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D50 XB1.2.1 ? PC1.2 0x00B37D50 PC1.1 0x00AF6C58 PC1.0 0x00ADDD58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iRemoveExcessDeadTotalActorCount("iRemoveExcessDeadTotalActorCount", 20);
// INIT PC1.2.1 0x009EE060 XB1.2.1 0x829F2C18 PC1.2 0x009EDD80 PC1.1 0x009BA6C0 PC1.0 0x009AC4C0 XB1.0 ?.
// DEST PC1.2.1 0x00A201D0 XB1.2.1 0x82A1CE20 PC1.2 0x00A1FEF0 PC1.1 0x009F5800 PC1.0 0x009E4180 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D58 XB1.2.1 ? PC1.2 0x00B37D58 PC1.1 0x00AF7124 PC1.0 0x00ADE258 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRemoveExcessDeadComplexTime("fRemoveExcessComplexDeadTime", 2.5f);
// INIT PC1.2.1 0x009EE090 XB1.2.1 0x829F2C58 PC1.2 0x009EDDB0 PC1.1 0x009BA6E0 PC1.0 0x009AC4E0 XB1.0 ?.
// DEST PC1.2.1 0x00A201E0 XB1.2.1 0x82A1CE30 PC1.2 0x00A1FF00 PC1.1 0x009F5810 PC1.0 0x009E4190 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D60 XB1.2.1 ? PC1.2 0x00B37D60 PC1.1 0x00AF6CD8 PC1.0 0x00ADDD10 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iRemoveExcessDeadComplexCount("iRemoveExcessDeadComplexCount", 3);
// INIT PC1.2.1 0x009EE0B0 XB1.2.1 0x829F2C98 PC1.2 0x009EDDD0 PC1.1 0x009BA700 PC1.0 0x009AC500 XB1.0 ?.
// DEST PC1.2.1 0x00A201F0 XB1.2.1 0x82A1CE40 PC1.2 0x00A1FF10 PC1.1 0x009F5820 PC1.0 0x009E41A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D68 XB1.2.1 ? PC1.2 0x00B37D68 PC1.1 0x00AF6B50 PC1.0 0x00ADDCD8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iRemoveExcessDeadComplexTotalActorCount("iRemoveExcessDeadComplexTotalActorCount", 20);
// INIT PC1.2.1 0x009EE0D0 XB1.2.1 0x829F2CD8 PC1.2 0x009EDDF0 PC1.1 0x009BA720 PC1.0 0x009AC520 XB1.0 ?.
// DEST PC1.2.1 0x00A20200 XB1.2.1 0x82A1CE50 PC1.2 0x00A1FF20 PC1.1 0x009F5830 PC1.0 0x009E41B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D70 XB1.2.1 ? PC1.2 0x00B37D70 PC1.1 0x00AF6918 PC1.0 0x00ADDA90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fActorAnimZAdjust("fActorAnimZAdjust", 1.8f);
// INIT PC1.2.1 0x009EE100 XB1.2.1 0x829F2D18 PC1.2 0x009EDE20 PC1.1 0x009BA740 PC1.0 0x009AC540 XB1.0 ?.
// DEST PC1.2.1 0x00A20210 XB1.2.1 0x82A1CE60 PC1.2 0x00A1FF30 PC1.1 0x009F5840 PC1.0 0x009E41C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D78 XB1.2.1 ? PC1.2 0x00B37D78 PC1.1 0x00AF6C00 PC1.0 0x00ADE190 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDeathSoundMaxDistance("fDeathSoundMaxDistance", 1e+03f);
// INIT PC1.2.1 0x009EE130 XB1.2.1 0x829F2D58 PC1.2 0x009EDE50 PC1.1 0x009BA760 PC1.0 0x009AC560 XB1.0 ?.
// DEST PC1.2.1 0x00A20220 XB1.2.1 0x82A1CE70 PC1.2 0x00A1FF40 PC1.1 0x009F5850 PC1.0 0x009E41D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D80 XB1.2.1 ? PC1.2 0x00B37D80 PC1.1 0x00AF69A8 PC1.0 0x00ADE050 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMerchantRespawnDay1("iMerchantRespawnDay1", 0);
// INIT PC1.2.1 0x009EE150 XB1.2.1 0x829F2D98 PC1.2 0x009EDE70 PC1.1 0x009BA780 PC1.0 0x009AC580 XB1.0 ?.
// DEST PC1.2.1 0x00A20230 XB1.2.1 0x82A1CE80 PC1.2 0x00A1FF50 PC1.1 0x009F5860 PC1.0 0x009E41E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D88 XB1.2.1 ? PC1.2 0x00B37D88 PC1.1 0x00AF6CB0 PC1.0 0x00ADDE18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMerchantRespawnDay2("iMerchantRespawnDay2", 3);
// INIT PC1.2.1 0x009EE170 XB1.2.1 0x829F2DD8 PC1.2 0x009EDE90 PC1.1 0x009BA7A0 PC1.0 0x009AC5A0 XB1.0 ?.
// DEST PC1.2.1 0x00A20240 XB1.2.1 0x82A1CE90 PC1.2 0x00A1FF60 PC1.1 0x009F5870 PC1.0 0x009E41F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D90 XB1.2.1 ? PC1.2 0x00B37D90 PC1.1 0x00AF6E98 PC1.0 0x00ADDFF0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSkillUseExp("fSkillUseExp", 1.0f);
// INIT PC1.2.1 0x009EE1A0 XB1.2.1 0x829F2E18 PC1.2 0x009EDEC0 PC1.1 0x009BA7C0 PC1.0 0x009AC5C0 XB1.0 ?.
// DEST PC1.2.1 0x00A20250 XB1.2.1 0x82A1CEA0 PC1.2 0x00A1FF70 PC1.1 0x009F5880 PC1.0 0x009E4200 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37D98 XB1.2.1 ? PC1.2 0x00B37D98 PC1.1 0x00AF68EC PC1.0 0x00ADD900 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSkillUseFactor("fSkillUseFactor", 1.0f);
// INIT PC1.2.1 0x009EE1D0 XB1.2.1 0x829F2E58 PC1.2 0x009EDEF0 PC1.1 0x009BA7E0 PC1.0 0x009AC5E0 XB1.0 ?.
// DEST PC1.2.1 0x00A20260 XB1.2.1 0x82A1CEB0 PC1.2 0x00A1FF80 PC1.1 0x009F5890 PC1.0 0x009E4210 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DA0 XB1.2.1 ? PC1.2 0x00B37DA0 PC1.1 0x00AF6EFC PC1.0 0x00ADE048 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fImpactShaderMaxDistance("fImpactShaderMaxDistance", 5e+03f);
// INIT PC1.2.1 0x009EE200 XB1.2.1 0x829F2E98 PC1.2 0x009EDF20 PC1.1 0x009BA800 PC1.0 0x009AC600 XB1.0 ?.
// DEST PC1.2.1 0x00A20270 XB1.2.1 0x82A1CEC0 PC1.2 0x00A1FF90 PC1.1 0x009F58A0 PC1.0 0x009E4220 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DA8 XB1.2.1 ? PC1.2 0x00B37DA8 PC1.1 0x00AF69E4 PC1.0 0x00ADDB70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fImpactShaderMinMagnitude("fImpactShaderMinMagnitude", 0.1f);
// INIT PC1.2.1 0x009EE230 XB1.2.1 0x829F2ED8 PC1.2 0x009EDF50 PC1.1 0x009BA820 PC1.0 0x009AC620 XB1.0 ?.
// DEST PC1.2.1 0x00A20280 XB1.2.1 0x82A1CED0 PC1.2 0x00A1FFA0 PC1.1 0x009F58B0 PC1.0 0x009E4230 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37DB0 XB1.2.1 ? PC1.2 0x00B37DB0 PC1.1 0x00AF6B20 PC1.0 0x00ADDCB8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fImpactShaderMaxMagnitude("fImpactShaderMaxMagnitude", 5.0f);

// Globals the code reaches by their executable address.

// Declarations of symbols defined elsewhere.
// GLOBAL PC1.2.1 0x00B37590 XB1.2.1 ? PC1.2 0x00B37590 PC1.1 0x00AF6E20 PC1.0 0x00ADDA38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBarterDispBase;
// GLOBAL PC1.2.1 0x00B375A8 XB1.2.1 ? PC1.2 0x00B375A8 PC1.1 0x00AF6948 PC1.0 0x00ADDE20 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBarterSellBase;
// GLOBAL PC1.2.1 0x00B375B8 XB1.2.1 ? PC1.2 0x00B375B8 PC1.1 0x00AF6C68 PC1.0 0x00ADDCB0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBarterSellMult;

// GLOBAL PC1.2.1 0x00B37720 XB1.2.1 ? PC1.2 0x00B37720 PC1.1 0x00AF6ED0 PC1.0 0x00ADE020 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPCBaseHealthMult;

// Score of ammunition by damage.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005479A0 XB1.2.1 ? PC1.2 0x00547A60 PC1.1 0x0053BAD0 PC1.0 0x0053C150 XB1.0 ?.
float GamePlayFormulas::GetActorAmmoDesirability(UInt16 asAmmoDamage)
{
    return (float)asAmmoDamage;
}

// Score of clothing by value.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005479B0 XB1.2.1 ? PC1.2 0x00547A70 PC1.1 0x0053BAE0 PC1.0 0x0053C160 XB1.0 ?.
float GamePlayFormulas::GetActorClothingDesirability(UInt32 aiClothingValue)
{
    return (float)aiClothingValue;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x005479D0 XB1.2.1 ? PC1.2 0x00547A90 PC1.1 0x0053C0F0 PC1.0 0x0053C770 XB1.0 ?.
SInt32 Calc_ActorBaseFatigue(SInt32 aiStrength, SInt32 aiWillpower, SInt32 aiAgility, SInt32 aiEndurance)
{
    return aiStrength + aiWillpower + aiAgility + aiEndurance;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548020 XB1.2.1 ? PC1.2 0x005480E0 PC1.1 0x0053BE90 PC1.0 0x0053C510 XB1.0 ?.
SInt32 GamePlayFormulas::CalcPCBaseHealth(SInt32 aiStrength, SInt32 aiEndurance)
{
    int itempvalue = (SInt32)(aiEndurance * fPCBaseHealthMult.uValue.f);
    return itempvalue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548130 XB1.2.1 0x8229CDB0 PC1.2 0x005481F0 PC1.1 0x0053BF90 PC1.0 0x0053C610 XB1.0 ?.
bool GamePlayFormulas::GetBarterOfferChance(SInt32 aiActorMercantileSkill, SInt32 aiTargetMercantileSkill, SInt32 aiTargetDispostion, float afPriceChange)
{
    if (afPriceChange == 0.0f)
        return true;
    else
    {
        double imerc = (aiTargetMercantileSkill - aiActorMercantileSkill + 100) / 10.0;
        double imod = ((aiTargetDispostion - 10) / 10) * fBarterHaggleDispMult.uValue.f;
        float fofferchance = pow(imerc, (double)fBarterHaggleCurve.uValue.f)
            - fBarterHaggleBase.uValue.f * afPriceChange
            + imod;
        if (fofferchance >= 0.0f)
            return true;
        else
            return false;
    }
}

// GLOBAL PC1.2.1 0x00B375A0 XB1.2.1 ? PC1.2 0x00B375A0 PC1.1 0x00AF6700 PC1.0 0x00ADD990 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBarterBuyBase;
// GLOBAL PC1.2.1 0x00B375B0 XB1.2.1 ? PC1.2 0x00B375B0 PC1.1 0x00AF6900 PC1.0 0x00ADDAB0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBarterBuyMult;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005481C0 XB1.2.1 ? PC1.2 0x00548280 PC1.1 0x0053C020 PC1.0 0x0053C6A0 XB1.0 ?.
float GamePlayFormulas::GetBuyValuePercentage(SInt32 aiTargetMercantileSkill, SInt32 aiTargetDispostion)
{
    double afdouble = aiTargetMercantileSkill;
    float fpercent = fBarterBuyBase.uValue.f - sqrt(200.0 - (afdouble > 100.0 ? 100.0 : afdouble)) * fBarterBuyMult.uValue.f
        - ((aiTargetDispostion - 50) / 10) * fBarterDispBase.uValue.f;
    return fpercent * 0.01;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00548240 XB1.2.1 ? PC1.2 0x00548300 PC1.1 0x0053C090 PC1.0 0x0053C710 XB1.0 ?.
float GamePlayFormulas::GetSellValuePercentage(SInt32 aiTargetMercantileSkill, SInt32 aiTargetDispostion)
{
    double afdouble = aiTargetMercantileSkill;
    float fpercent = sqrt(200.0 - (afdouble > 100.0 ? 100.0 : afdouble)) * fBarterSellMult.uValue.f + fBarterSellBase.uValue.f
        + ((aiTargetDispostion - 50) / 10) * fBarterDispBase.uValue.f;
    return fpercent * 0.01;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005482B0 XB1.2.1 ? PC1.2 0x00548370 PC1.1 0x0053C110 PC1.0 0x0053C790 XB1.0 ?.
SInt32 GamePlayFormulas::CalculateMagicka(SInt32 aiIntelligence, bool abisPC)
{
    float fMult;
    if (abisPC)
        fMult = fPCBaseMagickaMult.uValue.f;
    else
        fMult = fNPCBaseMagickaMult.uValue.f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    int itemvalue = (SInt32)((fMult + 1.0f) * aiIntelligence);
#else
    int itemvalue = (SInt32)(aiIntelligence * fMult + (double)aiIntelligence);
#endif
return itemvalue;
}

// Walk speed from speed skill and encumbrance. Settings names unknown.
// GLOBAL PC1.2.1 0x00B37400 XB1.2.1 ? PC1.2 0x00B37400 PC1.1 0x00AF6EA8 PC1.0 0x00ADE0C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveCreatureWalkMin;
// GLOBAL PC1.2.1 0x00B37408 XB1.2.1 ? PC1.2 0x00B37408 PC1.1 0x00AF6E78 PC1.0 0x00ADDFC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveCreatureWalkMax;
// GLOBAL PC1.2.1 0x00B37410 XB1.2.1 ? PC1.2 0x00B37410 PC1.1 0x00AF6BBC PC1.0 0x00ADDE90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveWeightMin;
// GLOBAL PC1.2.1 0x00B37418 XB1.2.1 ? PC1.2 0x00B37418 PC1.1 0x00AF6F98 PC1.0 0x00ADDB38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveWeightMax;
// GLOBAL PC1.2.1 0x00B37420 XB1.2.1 ? PC1.2 0x00B37420 PC1.1 0x00AF6B78 PC1.0 0x00ADDF88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveNoWeaponMult;
// GLOBAL PC1.2.1 0x00B37428 XB1.2.1 ? PC1.2 0x00B37428 PC1.1 0x00AF66E0 PC1.0 0x00ADDBF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveSneakMult;
// GLOBAL PC1.2.1 0x00B373D0 XB1.2.1 ? PC1.2 0x00B373D0 PC1.1 0x00AF6AA8 PC1.0 0x00ADDC38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveEncumEffect;
// GLOBAL PC1.2.1 0x00B373D8 XB1.2.1 ? PC1.2 0x00B373D8 PC1.1 0x00AF6A74 PC1.0 0x00ADDC18 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveEncumEffectNoWea;
// GLOBAL PC1.2.1 0x00B373F0 XB1.2.1 ? PC1.2 0x00B373F0 PC1.1 0x00AF6A90 PC1.0 0x00ADDF40 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveCharWalkMin;
// GLOBAL PC1.2.1 0x00B373F8 XB1.2.1 ? PC1.2 0x00B373F8 PC1.1 0x00AF68E4 PC1.0 0x00ADDF28 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveCharWalkMax;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547C00 XB1.2.1 0x8229CAB8 PC1.2 0x00547CC0 PC1.1 0x0053BB00 PC1.0 0x0053C180 XB1.0 ?.
float GamePlayFormulas::GetActorWalkSpeed(float afSpeed, float afEncumbrance, bool abSneaking, bool abNoWeapon, bool abIsNPC)
{
    float walkSpeed;
    if (abIsNPC)
    {
        if (afEncumbrance > fMoveWeightMax.uValue.f)
            afEncumbrance = fMoveWeightMax.uValue.f;
        if (abNoWeapon)
        {
            walkSpeed = (1.0f - ((afEncumbrance + fMoveWeightMin.uValue.f)
                / (fMoveWeightMax.uValue.f - fMoveWeightMin.uValue.f)) * fMoveEncumEffectNoWea.uValue.f)
                * (fMoveCharWalkMin.uValue.f + (fMoveCharWalkMax.uValue.f - fMoveCharWalkMin.uValue.f) * (afSpeed * 0.01));
            walkSpeed *= fMoveNoWeaponMult.uValue.f;
        }
        else
            walkSpeed = (1.0f - ((afEncumbrance + fMoveWeightMin.uValue.f)
                / (fMoveWeightMax.uValue.f - fMoveWeightMin.uValue.f)) * fMoveEncumEffect.uValue.f)
                * (fMoveCharWalkMin.uValue.f + (fMoveCharWalkMax.uValue.f - fMoveCharWalkMin.uValue.f) * (afSpeed * 0.01));
    }
    else
    {
        walkSpeed = (1.0f - ((fMoveWeightMin.uValue.f + afEncumbrance)
            / (fMoveWeightMax.uValue.f - fMoveWeightMin.uValue.f)) * fMoveEncumEffect.uValue.f)
            * (fMoveCreatureWalkMin.uValue.f + (fMoveCreatureWalkMax.uValue.f - fMoveCreatureWalkMin.uValue.f) * (afSpeed * 0.01));
    }
    if (abSneaking)
        walkSpeed *= fMoveSneakMult.uValue.f;
    if (walkSpeed < 0.0f)
        return 0.0f;
    return walkSpeed;
}

// Run speed multiplier settings.
// GLOBAL PC1.2.1 0x00B373E0 XB1.2.1 ? PC1.2 0x00B373E0 PC1.1 0x00AF6D28 PC1.0 0x00ADE000 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveRunAthleticsMult;
// GLOBAL PC1.2.1 0x00B373E8 XB1.2.1 ? PC1.2 0x00B373E8 PC1.1 0x00AF6B18 PC1.0 0x00ADDCA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveRunMult;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547D00 XB1.2.1 ? PC1.2 0x00547DC0 PC1.1 0x0053BC10 PC1.0 0x0053C290 XB1.0 ?.
float GamePlayFormulas::GetActorRunSpeed(float afSpeed, float afEncumbrance, bool abNoWeapon, float afAthletics, bool abIsNPC, bool abIsSneaking)
{
    float runSpeed = GamePlayFormulas::GetActorWalkSpeed(afSpeed, afEncumbrance, abIsSneaking, abNoWeapon, abIsNPC) + 0.0;
    return runSpeed * (fMoveRunAthleticsMult.uValue.f * afAthletics * 0.01f + fMoveRunMult.uValue.f);
}

// Fly speed settings.
// GLOBAL PC1.2.1 0x00B37450 XB1.2.1 ? PC1.2 0x00B37450 PC1.1 0x00AF6CE8 PC1.0 0x00ADDE48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveMinFlySpeed;
// GLOBAL PC1.2.1 0x00B37458 XB1.2.1 ? PC1.2 0x00B37458 PC1.1 0x00AF6C78 PC1.0 0x00ADDC28 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveMaxFlySpeed;

// Fly speed from speed skill and encumbrance.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547E70 XB1.2.1 ? PC1.2 0x00547F30 PC1.1 0x0053BD10 PC1.0 0x0053C390 XB1.0 ?.
float GamePlayFormulas::GetActorFlySpeed(float afSpeed, float afEncumbrance)
{
    afSpeed = afSpeed * 0.01f;
    float flySpeed = (fMoveMaxFlySpeed.uValue.f - fMoveMinFlySpeed.uValue.f) * afSpeed + fMoveMinFlySpeed.uValue.f;
    flySpeed = flySpeed * (1.0f - fMoveEncumEffect.uValue.f * afEncumbrance);
    float flyMagnitude = 0.0f;
    if (flySpeed < flyMagnitude)
        return flyMagnitude;
    return flySpeed;
}

// Persuasion formulas.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547B00 XB1.2.1 0x8229CFB8 PC1.2 0x00547BC0 PC1.1 0x0053C250 PC1.0 0x0053C8D0 XB1.0 ?.
SInt32 GamePlayFormulas::CalculateBribeAmount(float afBribeScale, SInt32 aiPCLevel, SInt32 aiNPCLevel, float afBribeNPCLevelMult, SInt32 aiBribeAmountMax, float afBribeCostCurve,
                                         SInt32 aiPCSpeech, SInt32 aiNPCSpeech, float afBribeSpeechcraftMult)
{
    SInt32 iBribeAmount = (SInt32)(pow(aiNPCLevel * afBribeNPCLevelMult + aiPCLevel - ((double)aiPCSpeech - aiNPCSpeech - 100.0) * afBribeSpeechcraftMult, (double)afBribeCostCurve) * afBribeScale);
    if (iBribeAmount > aiBribeAmountMax)
        iBribeAmount = aiBribeAmountMax;
    return iBribeAmount;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547B40 XB1.2.1 0x8229D070 PC1.2 0x00547C00 PC1.1 0x0053C290 PC1.0 0x0053C910 XB1.0 ?.
SInt32 GamePlayFormulas::CalculateBribeDisposition(SInt32 aiNPCDisposition, float afBribeCurve, SInt32 aiResponsibility, SInt32 aiPCSpeech, SInt32 aiNPCSpeech)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
    SInt32 idisp = (SInt32)(pow((double)(100 - aiNPCDisposition), (double)afBribeCurve) - aiResponsibility / 10.0 + ((double)aiPCSpeech - aiNPCSpeech) / 10.0);
#else
    SInt32 idisp = (SInt32)(pow((double)(100 - aiNPCDisposition), (double)afBribeCurve) - aiResponsibility * 0.1f + ((float)aiPCSpeech - aiNPCSpeech) * 0.1f);
#endif
    return idisp > 0 ? idisp : 0;
}

// Swim speed settings.
// GLOBAL PC1.2.1 0x00B37430 XB1.2.1 ? PC1.2 0x00B37430 PC1.1 0x00AF6B80 PC1.0 0x00ADD940 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveSwimWalkBase;
// GLOBAL PC1.2.1 0x00B37438 XB1.2.1 ? PC1.2 0x00B37438 PC1.1 0x00AF6814 PC1.0 0x00ADDCC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveSwimWalkAthleticsMult;
// GLOBAL PC1.2.1 0x00B37440 XB1.2.1 ? PC1.2 0x00B37440 PC1.1 0x00AF6F2C PC1.0 0x00ADE088 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveSwimRunBase;
// GLOBAL PC1.2.1 0x00B37448 XB1.2.1 ? PC1.2 0x00B37448 PC1.1 0x00AF69EC PC1.0 0x00ADDB88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMoveSwimRunAthleticsMult;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547D60 XB1.2.1 ? PC1.2 0x00547E20 PC1.1 0x0053BC50 PC1.0 0x0053C2D0 XB1.0 ?.
float GamePlayFormulas::GetActorSwimWalkSpeed(float afSpeed, float afEncumbrance, bool abNoWeapon, bool abIsNPC, float afAthletics, float afActorIntSwimSpeedMult)
{
    float swimSpeed = GamePlayFormulas::GetActorWalkSpeed(afSpeed, afEncumbrance, false, abNoWeapon, abIsNPC) * (afActorIntSwimSpeedMult / 100.0f + 1.0f);
    return swimSpeed * (fMoveSwimWalkAthleticsMult.uValue.f * afAthletics * 0.01f + fMoveSwimWalkBase.uValue.f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547DD0 XB1.2.1 ? PC1.2 0x00547E90 PC1.1 0x0053BCA0 PC1.0 0x0053C320 XB1.0 ?.
float GamePlayFormulas::GetActorSwimRunSpeed(float afSpeed, float afEncumbrance, bool abNoWeapon, bool abIsNPC, float afAthletics, float afActorIntSwimSpeedMult)
{
    float fRun = GetActorRunSpeed(afSpeed, afEncumbrance, abNoWeapon, afAthletics, abIsNPC, false);
    float swimSpeed = fRun * (afActorIntSwimSpeedMult / 100.0f + 1.0f);
    return (afAthletics * fMoveSwimRunAthleticsMult.uValue.f * 0.01f + fMoveSwimRunBase.uValue.f) * swimSpeed;
}

// NPC health settings.
// GLOBAL PC1.2.1 0x00B37BD0 XB1.2.1 ? PC1.2 0x00B37BD0 PC1.1 0x00AF67FC PC1.0 0x00ADDE58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fLowLevelNPCBaseHealthMult;
// GLOBAL PC1.2.1 0x00B37BD8 XB1.2.1 ? PC1.2 0x00B37BD8 PC1.1 0x00AF6AE8 PC1.0 0x00ADDD30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iLowLevelNPCMaxLevel;
// GLOBAL PC1.2.1 0x00B37BE0 XB1.2.1 ? PC1.2 0x00B37BE0 PC1.1 0x00AF6CA8 PC1.0 0x00ADDED0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iNPCBasePerLevelHealthMult;
// GLOBAL PC1.2.1 0x00B37BE8 XB1.2.1 ? PC1.2 0x00B37BE8 PC1.1 0x00AF70BC PC1.0 0x00ADE0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fNPCAttributeHealthMult;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float GamePlayFormulas::CalcLowLevelNPCHealthMult(SInt32 aiCalcLevel)
{
    float fMult = 1.0f;
    if (aiCalcLevel < iLowLevelNPCMaxLevel.uValue.i)
    {
        float fMax = (float)iLowLevelNPCMaxLevel.uValue.i;
        float fRatio = (float)aiCalcLevel / fMax;
        float fProd = fRatio * (1.0f - fLowLevelNPCBaseHealthMult.uValue.f);
        fMult = fLowLevelNPCBaseHealthMult.uValue.f + fProd;
    }
    return fMult;
}

// Base health of an NPC from its attributes and level.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547F80 XB1.2.1 ? PC1.2 0x00548040 PC1.1 0x0053BE00 PC1.0 0x0053C480 XB1.0 ?.
SInt32 GamePlayFormulas::CalcNPCBaseHealth(SInt32 aiSTR, SInt32 aiEND, SInt32 aiCalcLevel, bool abENDClass, SPECIALIZATION aeClassSpec)
{
    SInt32 ihealth = (SInt32)((aiSTR + aiEND) * fNPCAttributeHealthMult.uValue.f);
    SInt32 ilevelmult = iNPCBasePerLevelHealthMult.uValue.i;
    if (abENDClass)
        ilevelmult++;
    switch (aeClassSpec)
    {
    case SPECIALIZATION_COMBAT:
        ilevelmult++;
        break;
    case SPECIALIZATION_MAGIC:
        ilevelmult--;
        break;
    }
    ihealth += ilevelmult * aiCalcLevel;
    return (SInt32)(ihealth * CalcLowLevelNPCHealthMult(aiCalcLevel));
}

// Shuffles the four persuasion wheel slots for a seed.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005479F0 XB1.2.1 ? PC1.2 0x00547AB0 PC1.1 0x0053C150 PC1.0 0x0053C7D0 XB1.0 ?.
void GamePlayFormulas::CalculateReactions(UInt32 speakerID, SInt32& love, SInt32& like, SInt32& dislike, SInt32& hate)
{
    SInt32 iAJCB[4];
    iAJCB[0] = -1;
    iAJCB[1] = -1;
    iAJCB[2] = -1;
    iAJCB[3] = -1;
    int iSeedValue = Random();
    for (SInt32 i = 4; i > 0; i--)
    {
        SInt32 iSlot = Random(speakerID << i) % i;
        while (iAJCB[iSlot] != -1)
        {
            if (iSlot < 3)
                iSlot++;
        }
        iAJCB[iSlot] = i;
    }
    Random(iSeedValue);
    love = iAJCB[0];
    like = iAJCB[1];
    dislike = iAJCB[2];
    hate = iAJCB[3];
}

// Level-up attribute bonus multipliers.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548030 XB1.2.1 ? PC1.2 0x005480F0 PC1.1 0x0053BEA0 PC1.0 0x0053C520 XB1.0 ?.
float GamePlayFormulas::GetSkillAdvancementUses(SInt32 aiSkillLevel, bool abIsSpecialization, bool abIsMajorSkill)
{
    float specMult = abIsSpecialization ? fSkillUseSpecMult.uValue.f : 1.0f;
    float majorMult = abIsMajorSkill ? fSkillUseMajorMult.uValue.f : fSkillUseMinorMult.uValue.f;
    float base = aiSkillLevel * fSkillUseFactor.uValue.f;
    float factor = (float)pow(base, fSkillUseExp.uValue.f);
    float result = factor * specMult * majorMult;
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005480A0 XB1.2.1 0x8229CCE0 PC1.2 0x00548160 PC1.1 0x0053BF00 PC1.0 0x0053C580 XB1.0 ?.
SInt32 GamePlayFormulas::GetLevelUpBonusMult(SInt32 aiNumSkillsIncreased)
{
    SInt32 ibonusMult = 1;
    SettingT<GameSettingCollection>*ilevelUpBonusMults[10] = { &iLevelUp01Mult, &iLevelUp02Mult, &iLevelUp03Mult, &iLevelUp04Mult, &iLevelUp05Mult,
                           &iLevelUp06Mult, &iLevelUp07Mult, &iLevelUp08Mult, &iLevelUp09Mult, &iLevelUp10Mult };
    if (aiNumSkillsIncreased >= 10)
        aiNumSkillsIncreased = 10;
    if (aiNumSkillsIncreased > 0)
    {
        SInt32* value = (SInt32*)ilevelUpBonusMults[aiNumSkillsIncreased - 1];
        if (!value)
        {
            Setting::stdef.i = 0;
            value = &Setting::stdef.i;
        }
        ibonusMult = *value;
    }
    return ibonusMult;
}

// Health a hammer restores.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005482F0 XB1.2.1 ? PC1.2 0x005483B0 PC1.1 0x0053C2E0 PC1.0 0x0053C960 XB1.0 ?.
SInt32 GamePlayFormulas::RepairItem(SInt32 aiArmorSkill, SInt32 aiStrength, float afFatigueMult)
{
    float farmorskill = aiArmorSkill * fRepairArmorerMult.uValue.f + fRepairArmorerBase.uValue.f;
    float fstrength = aiStrength * fRepairStrengthMult.uValue.f;
    return (SInt32)((farmorskill + fstrength) * afFatigueMult);
}
extern SettingT<GameSettingCollection> fActorLuckSkillMult;
// Whether a hammer breaks.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547B90 XB1.2.1 ? PC1.2 0x00547C50 PC1.1 0x0053BA80 PC1.0 0x0053C100 XB1.0 ?.
float GamePlayFormulas::GetLuckModifiedSkill(SInt32 aiSkillValue, SInt32 aiLuckValue)
{
    float fLuckMod = aiLuckValue * fActorLuckSkillMult.uValue.f;
    fLuckMod = fLuckMod + iActorLuckSkillBase.uValue.i;
    return max(min(aiSkillValue + fLuckMod, 100.0f), 0.0f);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00548330 XB1.2.1 0x8229D120 PC1.2 0x005483F0 PC1.1 0x0053C310 PC1.0 0x0053C990 XB1.0 ?.
bool GamePlayFormulas::BreakHammer(SInt32 aiArmorerSkill, SInt32 aiLuckValue)
{
    SInt32 eskill = SkillLevel::GetSkillLevel(aiArmorerSkill);
    if (eskill >= 4)
        return false;
    float fchance = GamePlayFormulas::GetLuckModifiedSkill(aiArmorerSkill, aiLuckValue) * fRepairSkillBreakMult.uValue.f + fRepairSkillBreakBase.uValue.f;
    if (eskill >= 1)
        fchance = fRepairBreakApprenticeMult.uValue.f * fchance;
    return Random() % 100 < fchance;
}
// Gold cost of a repair.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005483C0 XB1.2.1 ? PC1.2 0x00548480 PC1.1 0x0053C3A0 PC1.0 0x0053CA20 XB1.0 ?.
SInt32 GamePlayFormulas::BuyRepair(float afMaxHealth, float afCurrentHealth, float afItemValue)
{
    return (SInt32)((afMaxHealth - afCurrentHealth) / (afMaxHealth / afItemValue) * fRepairCostMult.uValue.f);
}

// GLOBAL PC1.2.1 0x00B37570 XB1.2.1 ? PC1.2 0x00B37570 PC1.1 0x00AF6C60 PC1.0 0x00ADDB30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fActorStrengthEncumbranceMult;

extern SettingT<GameSettingCollection> fBarterDispositionMod;
extern SettingT<GameSettingCollection> iBarterDispositionPenalty;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547ED0 XB1.2.1 ? PC1.2 0x00547F90 PC1.1 0x0053BD60 PC1.0 0x0053C3E0 XB1.0 ?.
float GamePlayFormulas::GetActorMaxEncumbrance(float afStrength)
{
    float fMaxEncumbrance = fActorStrengthEncumbranceMult.uValue.f * afStrength;
    if (fMaxEncumbrance < 0.0f)
        fMaxEncumbrance = 0.0f;
    return fMaxEncumbrance;
}

// Barter price modifier from the disposition.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005489E0 XB1.2.1 ? PC1.2 0x00548AA0 PC1.1 0x0053C880 PC1.0 0x0053CF00 XB1.0 ?.
float GamePlayFormulas::GetBarterDispostionMod(SInt32 iValue)
{
    float fdisp = iValue * fBarterDispositionMod.uValue.f;
    return fdisp > 0.0f ? fdisp : iBarterDispositionPenalty.uValue.i;
}

__declspec(noreturn) void ThrowVectorLengthError();
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakBootWeightMult;
extern SettingT<GameSettingCollection> fSneakBootWeightBase;
extern SettingT<GameSettingCollection> fSneakTargetInCombatBonus;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakTargetAttackBonus;
extern SettingT<GameSettingCollection> fSneakSwimmingLightMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakBaseValue;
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


// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Potion effect magnitude from the cost and the apparatus: the base magnitude is
// pow(afCost / afDivisor / fMagicDurMagBaseCostMult, 1 / fMagicCostScale), then the retort, alembic and calcinator
// bonuses of the apparatus combination aiMode apply (abHarmful picks the alembic; abNoBonus skips the mixed ones).
// Name src: EXE.
// FUNCTION PC1.2.1 0x005487F0 XB1.2.1 0x8229D5C8 PC1.2 0x005488B0 PC1.1 0x0053C6E0 PC1.0 0x0053CD60 XB1.0 ?.
void CalculatePotionMagnitude(float* aiMagnitude, float afEffectCost, float afPotionStrength, int aiEquipment, bool bhostile, float afRetortQuality,
    float afAlembicQuality, float afCalcinatorQuality, bool abPoison)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fBase = (afPotionStrength * (1.0f / afEffectCost)) * (1.0f / fMagicDurMagBaseCostMult.uValue.f);
    float fMagnitude = (float)pow(fBase, 1.0f / fMagicCostScale.uValue.f);
    *aiMagnitude = fMagnitude;
    switch (aiEquipment)
    {
    case 1:
        if (!bhostile)
        {
            if (!abPoison)
                *aiMagnitude = *aiMagnitude * afRetortQuality * *fPotionT3RetMagMult.GetFloatPtr() + *aiMagnitude;
            return;
        }
        if (!abPoison)
            *aiMagnitude = fMagnitude + fMagnitude * afAlembicQuality * fPotionT3AleMagMult.uValue.f;
        return;
    case 2:
        if (bhostile && !abPoison)
            *aiMagnitude = fMagnitude + fMagnitude * afAlembicQuality * fPotionT3AleMagMult.uValue.f;
        return;
    case 3:
    {
        float fProduct = fMagnitude * fPotionT3CalMagMult.uValue.f * afCalcinatorQuality;
        *aiMagnitude = fProduct + fMagnitude;
        return;
    }
    case 5:
        if (bhostile && !abPoison)
        {
            float fProduct = ((fMagnitude * fPotionT3AleMagMult.uValue.f) * afAlembicQuality) * fPotionT3CalMagMult.uValue.f * afCalcinatorQuality;
            *aiMagnitude = fProduct + fMagnitude;
            return;
        }
        break;
    case 4:
        if (!bhostile && !abPoison)
        {
            float fProduct = fMagnitude * fPotionT3RetMagMult.uValue.f * afRetortQuality * fPotionT3CalMagMult.uValue.f * afCalcinatorQuality;
            *aiMagnitude = fProduct + fMagnitude;
            return;
        }
        break;
    default:
        return;
    }
    float fProduct = fMagnitude * fPotionT3CalMagMult.uValue.f * afCalcinatorQuality;
    *aiMagnitude = fProduct + fMagnitude;
#else
    float fBase = afPotionStrength / afEffectCost / fMagicDurMagBaseCostMult.uValue.f;
    float fMagnitude = (float)pow(fBase, 1.0f / fMagicCostScale.uValue.f);
    *aiMagnitude = fMagnitude;
    switch (aiEquipment)
    {
    case 1:
        if (!bhostile)
        {
            if (!abPoison)
                *aiMagnitude = *aiMagnitude * afRetortQuality * *fPotionT3RetMagMult.GetFloatPtr() + *aiMagnitude;
            return;
        }
        if (!abPoison)
            *aiMagnitude = fMagnitude + fMagnitude * afAlembicQuality * fPotionT3AleMagMult.uValue.f;
        return;
    case 2:
        if (bhostile && !abPoison)
            *aiMagnitude = fMagnitude + fMagnitude * afAlembicQuality * fPotionT3AleMagMult.uValue.f;
        return;
    case 3:
        *aiMagnitude = fMagnitude + fMagnitude * afCalcinatorQuality * fPotionT3CalMagMult.uValue.f;
        return;
    case 5:
        if (bhostile && !abPoison)
        {
            double dAlembic = *aiMagnitude * afAlembicQuality * *fPotionT3AleMagMult.GetFloatPtr() * afCalcinatorQuality;
            *aiMagnitude = *fPotionT3CalMagMult.GetFloatPtr() * dAlembic + *aiMagnitude;
            return;
        }
        break;
    case 4:
        if (!bhostile && !abPoison)
        {
            double dRetort = *aiMagnitude * afRetortQuality * *fPotionT3RetMagMult.GetFloatPtr() * afCalcinatorQuality;
            *aiMagnitude = *fPotionT3CalMagMult.GetFloatPtr() * dRetort + *aiMagnitude;
            return;
        }
        break;
    default:
        return;
    }
    *aiMagnitude = fMagnitude + fMagnitude * afCalcinatorQuality * fPotionT3CalMagMult.uValue.f;
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547F00 XB1.2.1 ? PC1.2 0x00547FC0 PC1.1 0x0053BD80 PC1.0 0x0053C400 XB1.0 ?.
float GamePlayFormulas::CalcFatigueMult(float afFatigue)
{
    afFatigue = fFatigueBase.uValue.f - (1.0f - afFatigue) * fFatigueMult.uValue.f;
    return afFatigue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547F20 XB1.2.1 ? PC1.2 0x00547FE0 PC1.1 0x0053BDA0 PC1.0 0x0053C420 XB1.0 ?.
float GamePlayFormulas::CalcFatigueReturn(SInt32 aiEndurance)
{
    return aiEndurance * fFatigueReturnMult.uValue.f + fFatigueReturnBase.uValue.f;
}

// Linear game setting formula.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547F60 XB1.2.1 ? PC1.2 0x00548020 PC1.1 0x0053BDE0 PC1.0 0x0053C460 XB1.0 ?.
float GamePlayFormulas::CalcFatigueJump(float afEncumbrance)
{
    return fFatigueJumpMult.uValue.f * afEncumbrance + fFatigueJumpBase.uValue.f;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00547F40 XB1.2.1 ? PC1.2 0x00548000 PC1.1 0x0053BDC0 PC1.0 0x0053C440 XB1.0 ?.
float CalcFatigueRun(float afRatio)
{
    return fFatigueRunMult.uValue.f * afRatio + fFatigueRunBase.uValue.f;
}

// Disposition change of a persuasion.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547A90 XB1.2.1 ? PC1.2 0x00547B50 PC1.1 0x0053C1F0 PC1.0 0x0053C870 XB1.0 ?.
SInt32 GamePlayFormulas::CalculateMaxAward(SInt32 aiNPCDisposition, SInt32 aiPCSpeechcraft, SInt32 aiNPCSpeechcraft, float afPersuasionMod, float afPersuasionCurve)
{
    if (!aiNPCDisposition)
        aiNPCDisposition = 1;
    float DispositionMod = (100.0f - aiNPCDisposition) / 100.0f;
    SInt32 iMaxAward = (SInt32)(pow((double)DispositionMod, (double)afPersuasionCurve) * (float)((aiPCSpeechcraft - aiNPCSpeechcraft + 100) * afPersuasionMod));
    SInt32 iMax = 100 - aiNPCDisposition;
    if (iMaxAward > iMax)
        iMaxAward = iMax;
    return iMaxAward;
}

// Computes a rate from a numerator and a denominator, raised by the scaled settings that apply to the mode and
// the two flags; modes 4 and 5 without their flags fall back to the mode 3 scale.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005486A0 XB1.2.1 0x8229D470 PC1.2 0x00548760 PC1.1 0x0053C5C0 PC1.0 0x0053CC40 XB1.0 ?.
void GamePlayFormulas::CalculatePotionDuration(float& aiDuration, float afEffectCost, float afPotionStrength, int aiEquipment, bool bhostile, float afRetortQuality, float afAlembicQuality, float afCalcinatorQuality, bool abPoison)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fValue = afPotionStrength / afEffectCost;
    fValue /= fMagicDurMagBaseCostMult.uValue.f;
#else
    float fValue = afPotionStrength / afEffectCost / fMagicDurMagBaseCostMult.uValue.f;
#endif
    aiDuration = fValue;
    switch (aiEquipment)
    {
    case 1:
        if (!bhostile)
        {
            if (!abPoison)
                aiDuration = aiDuration * afRetortQuality * *fPotionT2RetDurMult.GetFloatPtr() + aiDuration;
            break;
        }
    case 2:
        if (bhostile && !abPoison)
            aiDuration = fValue + fValue * afAlembicQuality * fPotionT2AleDurMult.uValue.f;
        break;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    case 3:
    {
        float fSecond = (fValue * *fPotionT2CalDurMult.GetFloatPtr()) * afCalcinatorQuality;
        aiDuration = fSecond + fValue;
        break;
    }
    case 5:
        if (bhostile && !abPoison)
        {
            float fFirst = (fValue * *fPotionT2AleDurMult.GetFloatPtr()) * afAlembicQuality;
            float fSecond = (fValue * *fPotionT2CalDurMult.GetFloatPtr()) * afCalcinatorQuality;
            aiDuration = fFirst + fSecond + fValue;
        }
        else
        {
            float fSecond = (fValue * *fPotionT2CalDurMult.GetFloatPtr()) * afCalcinatorQuality;
            aiDuration = fSecond + fValue;
        }
        break;
    case 4:
        if (!bhostile && !abPoison)
        {
            float fFirst = (fValue * *fPotionT2RetDurMult.GetFloatPtr()) * afRetortQuality;
            float fSecond = (fValue * *fPotionT2CalDurMult.GetFloatPtr()) * afCalcinatorQuality;
            aiDuration = fFirst + fSecond + fValue;
        }
        else
        {
            float fSecond = (fValue * *fPotionT2CalDurMult.GetFloatPtr()) * afCalcinatorQuality;
            aiDuration = fSecond + fValue;
        }
        break;
#else
    case 3:
        aiDuration = fValue + fValue * afCalcinatorQuality * fPotionT2CalDurMult.uValue.f;
        break;
    case 5:
        if (bhostile && !abPoison)
        {
            double fMult = *fPotionT2AleDurMult.GetFloatPtr();
            fMult *= aiDuration * afAlembicQuality;
            aiDuration = fMult
                + aiDuration * afCalcinatorQuality * *fPotionT2CalDurMult.GetFloatPtr() + aiDuration;
        }
        else
            aiDuration = fValue + fValue * afCalcinatorQuality * fPotionT2CalDurMult.uValue.f;
        break;
    case 4:
        if (!bhostile && !abPoison)
        {
            double fMult = *fPotionT2RetDurMult.GetFloatPtr();
            fMult *= aiDuration * afRetortQuality;
            aiDuration = fMult
                + aiDuration * afCalcinatorQuality * *fPotionT2CalDurMult.GetFloatPtr() + aiDuration;
        }
        else
            aiDuration = fValue + fValue * afCalcinatorQuality * fPotionT2CalDurMult.uValue.f;
        break;
#endif
    }
}

// Potion magnitude and duration of an effect from its base cost and the alchemy apparatus qualities
// (retort, calcinator, alembic).
// Name src: EXE.
// FUNCTION PC1.2.1 0x00548420 XB1.2.1 0x8229D1F0 PC1.2 0x005484E0 PC1.1 0x0053C3F0 PC1.0 0x0053CA70 XB1.0 ?.
void CalculatePotionDurationMagnitude(float* aiMagnitude, float* aiDuration, float afEffectCost, float afPotionStrength, int aiEquipment, bool bhostile,
    float afRetortQuality, float afAlembicQuality, float afCalcinatorQuality, bool abPoison)
{
    float fBase = fPotionT1MagMult.uValue.f * afPotionStrength / afEffectCost;
    float fExp = 1.0f / (fMagicCostScale.uValue.f + 1.0f);
    fBase = (float)pow(fBase, fExp);
    *aiMagnitude = fBase;
    *aiDuration = fBase / fPotionT1MagMult.uValue.f / fMagicDurMagBaseCostMult.uValue.f;
    switch (aiEquipment)
    {
    case 1:
        if (bhostile)
        {
            if (abPoison)
                return;
            *aiMagnitude += fPotionT1AleMagMult.uValue.f * afAlembicQuality * *aiMagnitude;
            *aiDuration += afAlembicQuality * fPotionT1AleDurMult.uValue.f * *aiDuration;
            return;
        }
        if (!abPoison)
        {
            float* pfMult = fPotionT1RetMagMult.GetFloatPtr();
            *aiMagnitude += *pfMult * afRetortQuality * *aiMagnitude;
            pfMult = fPotionT1RetDurMult.GetFloatPtr();
            *aiDuration += *pfMult * afRetortQuality * *aiDuration;
        }
        return;
    case 2:
        if (!bhostile)
            return;
        if (abPoison)
            return;
        *aiMagnitude += fPotionT1AleMagMult.uValue.f * afAlembicQuality * *aiMagnitude;
        *aiDuration += afAlembicQuality * fPotionT1AleDurMult.uValue.f * *aiDuration;
        return;
    case 5:
        if (bhostile && !abPoison)
        {
            float* pfMult = fPotionT1CalMagMult.GetFloatPtr();
            double fCal = *pfMult * afCalcinatorQuality * *aiMagnitude;
            pfMult = fPotionT1AleMagMult.GetFloatPtr();
            *aiMagnitude = *pfMult * afAlembicQuality * *aiMagnitude + fCal + *aiMagnitude;
            pfMult = fPotionT1CalMagMult.GetFloatPtr();
            fCal = *pfMult * afCalcinatorQuality * *aiDuration;
            pfMult = fPotionT1AleDurMult.GetFloatPtr();
            *aiDuration = *pfMult * afAlembicQuality * *aiDuration + fCal + *aiDuration;
        }
        else
        {
            *aiMagnitude += fPotionT1CalMagMult.uValue.f * afCalcinatorQuality * *aiMagnitude;
            *aiDuration += fPotionT1CalMagMult.uValue.f * afCalcinatorQuality * *aiDuration;
        }
        // fall through: the calcinator applies once more
    case 3:
        *aiMagnitude += fPotionT1CalMagMult.uValue.f * afCalcinatorQuality * *aiMagnitude;
        *aiDuration += afCalcinatorQuality * fPotionT1CalMagMult.uValue.f * *aiDuration;
        return;
    case 4:
        if (!bhostile && !abPoison)
        {
            // the magnitude takes the calcinator term from the duration
            float* pfMult = fPotionT1RetMagMult.GetFloatPtr();
            double fRet = *pfMult * (*aiMagnitude * afRetortQuality);
            pfMult = fPotionT1CalMagMult.GetFloatPtr();
            *aiMagnitude = *aiDuration * afCalcinatorQuality * *pfMult + fRet + *aiMagnitude;
            pfMult = fPotionT1RetDurMult.GetFloatPtr();
            fRet = *pfMult * (*aiDuration * afRetortQuality);
            pfMult = fPotionT1CalMagMult.GetFloatPtr();
            *aiDuration = *aiDuration * afCalcinatorQuality * *pfMult + fRet + *aiDuration;
        }
        else
        {
            *aiMagnitude += fPotionT1CalMagMult.uValue.f * afCalcinatorQuality * *aiMagnitude;
            *aiDuration += afCalcinatorQuality * fPotionT1CalMagMult.uValue.f * *aiDuration;
        }
        return;
    }
}

// Scaled difference converted to an integer.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005483E0 XB1.2.1 ? PC1.2 0x005484A0 PC1.1 0x0053C3C0 PC1.0 0x0053CA40 XB1.0 ?.
SInt32 GamePlayFormulas::BuyRecharge(float afA, float afB)
{
    return (SInt32)((afA - afB) * fRechargeGoldMult.uValue.f);
}

// Scaled value plus an offset.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00548400 XB1.2.1 ? PC1.2 0x005484C0 PC1.1 0x0053C3E0 PC1.0 0x0053CA60 XB1.0 ?.
float GamePlayFormulas::CalculatePotionStrength(float afValue, float afOffset)
{
    afValue = fPotionMortPestleMult.uValue.f * afValue + afOffset;
    return afValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548960 XB1.2.1 ? PC1.2 0x00548A20 PC1.1 0x0053C810 PC1.0 0x0053CE90 XB1.0 ?.
float GamePlayFormulas::SwimBreathTime(SInt32 aiEndurance)
{
    return aiEndurance * fActorSwimBreathMult.uValue.f + fActorSwimBreathBase.uValue.f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548980 XB1.2.1 ? PC1.2 0x00548A40 PC1.1 0x0053C830 PC1.0 0x0053CEB0 XB1.0 ?.
float GamePlayFormulas::SwimBreathDamage(SInt32 aiMaxHealth)
{
    return aiMaxHealth * fActorSwimBreathDamage.uValue.f;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005489A0 XB1.2.1 ? PC1.2 0x00548A60 PC1.1 0x0053C840 PC1.0 0x0053CEC0 XB1.0 ?.
float GamePlayFormulas::CalculateEnchantmentCost(float afCondition, float afA, float afB)
{
    float fvalue = 0.0f;
    if (afCondition != 0.0f)
        fvalue = afCondition + fEnchantmentPointsMult.uValue.f * afA + fEnchantmentEffectPointsMult.uValue.f * afB;
    return fvalue;
}

// Impact shader magnitude for a distance: fades from the max magnitude at the source to the min at the max distance.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548A10 XB1.2.1 ? PC1.2 0x00548AD0 PC1.1 0x0053C8A0 PC1.0 0x0053CF20 XB1.0 ?.
float GamePlayFormulas::CalcImpactShaderAmount(float afDistance)
{
    if (afDistance > fImpactShaderMaxDistance.uValue.f)
        return 0.0f;
    float fnormalizedDistance = 1.0f - afDistance / fImpactShaderMaxDistance.uValue.f;
    fnormalizedDistance = (fImpactShaderMaxMagnitude.uValue.f - fImpactShaderMinMagnitude.uValue.f) * fnormalizedDistance + fImpactShaderMinMagnitude.uValue.f;
    return fnormalizedDistance;
}

// Scales a skill-based value along a power curve.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00548A60 XB1.2.1 ? PC1.2 0x00548B20 PC1.1 0x0053C920 PC1.0 0x0053CFA0 XB1.0 ?.
float GamePlayFormulas::GetLockPickAutoAttemptOdds(float afBase, float afDifficulty, float afOffset, SInt32 aiPlayerSecurity, SInt32 aiNumTumblers)
{
    if (aiPlayerSecurity > 100)
        aiPlayerSecurity = 100;
    return (float)(pow((double)((afBase + aiPlayerSecurity * afDifficulty) / 100.0f), aiNumTumblers) * 100.0 + afOffset);
}

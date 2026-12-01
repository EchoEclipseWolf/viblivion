// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/bsshaderpplightingproperty_passes_2x.cpp).
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/HairShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeBranchShaderProperty.h"
#include "BSShader/SpeedTreeFrondShaderProperty.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBinaryExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/BSPackedAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>
#include "BSShader/BSShader.h"
#include "BSShader/GethitShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <intrin.h>
#include <malloc.h>
#include "TESShared/BSTCaseInsensitiveStringMap.h"
#include "BSShared/BSTPersistentList.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include <stdarg.h>
#include "BSShader/TallGrassShaderProperty.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESForm.h"
#include "Types.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSTestObjects.h"
#include "BSShared/BSUtilities.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <mbstring.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include <stdexcept>
#include <string>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSBipNode.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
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
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/LipSynchAnim.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include <time.h>
#include "Oblivion/Pathfinding/PathAvoider.h"
#include <vector>
#include <xmmintrin.h>
#include "OblivionVersion.h"

// Builds (abBuild) or counts the pixel shader 2.0+ pass list of the pass kinds set in aiEnabledPasses: the base and per-light passes
// (bit 0), the remaining light passes (bit 1), the parallax/glow pass (bit 2), the specular passes (bit 3), the environment pass and
// the tail passes. Fronds and leaves use their own pass builder, LOD and multi-texture geometry one LOD pass.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x0085AE20 XB1.2.1 0x82764340 PC1.2 0x0086A250 PC1.1 0x00900B50 PC1.0 0x00900930 XB1.0 ?.
void BSShaderPPLightingProperty::GetRenderPasses_2x(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt16* asCount, bool abUpdateList)
{
    UInt16 usMode = (UInt16)BSShaderManager::usRenderMode;
    bool bFlag1 = (ulFlags & 1) > 0;
    bool bFlag10 = (ulFlags & 0x10) > 0;
    bool bspecular = bFlag1 || bFlag10;
    bool bEnvironment = (ulFlags & 0x80) > 0;
    bool bEyeEnv = (ulFlags & PPLSP_FLAG_EYEREFLECT) > 0;
    bool b200000 = (ulFlags & PPLSP_FLAG_ARMORREFLECT) > 0;
    bool b8 = (ulFlags & 8) > 0;
    bool bSkinned = (ulFlags & 2) > 0;
    bool bvertexcolors = (ulFlags & 0x20) > 0 || usMode == 3;
    bool b100 = (ulFlags & 0x100) > 0;
    bool bTexturesC4 = *(UInt32*)pspTexturesC4 != 0;
    bool bFaceGen = (ulFlags & PPLSP_FLAG_FACEGENBLEND) > 0;
    bool bData24 = apGeom->GetModelData()->GetColors() != 0;
    bool bShadowMask = !g_bHDRPassSelect && g_spCanopyShadowTexture && (BSShaderManager::iEnabledPasses & 0x20) && BSShaderManager::eShaderLevel >= 2
        && !((ulFlags & PPLSP_FLAG_NOPROJSHADOW) > 0) && (UInt32)ShadowLightShader::ShadowProjTransform.w && (UInt8)(ulFlags >> 28) != 1;
    NiObject* pBranch = DynamicCast(&SpeedTreeBranchShaderProperty::ms_RTTI);
    bool bBranch = pBranch != 0;
    NiObject* pFrond = DynamicCast(&SpeedTreeFrondShaderProperty::ms_RTTI);
    bool bFrond = pFrond != 0;
    NiObject* pLeaf = DynamicCast(&SpeedTreeLeafShaderProperty::ms_RTTI);
    bool bLeaf = pLeaf != 0;
    bool bF3E = BSShaderManager::bImageSpaceEffects;
    SInt32 iLevel = BSShaderManager::eShaderLevel;
    bool bhair = (ulFlags & PPLSP_FLAG_BILLBOARDTREE) > 0;
    bool bParallax = (ulFlags & PPLSP_FLAG_PARALLAX) > 0;
    bool b1000 = (ulFlags & PPLSP_FLAG_MODELSPACENORMALS) > 0;
    bool bTree = (ulFlags & PPLSP_FLAG_LANDSCAPE) > 0;
    bool bLOD = (ulFlags & PPLSP_FLAG_REFRACTION) > 0;
    bool bMultiTex = (ulFlags & PPLSP_FLAG_REFRACTION_FIRE) > 0;
    bool bFading = BSShaderManager::GetAccumulator()->IsGroupingAlphas();
    bool bFadeOK = !((ulFlags & PPLSP_FLAG_LOCALMAP_CLEAR) > 0) || BSShaderManager::bLiteBrite;
    bool b40000 = (ulFlags & PPLSP_FLAG_HAIR) > 0;
    NiProperty* pprop = apGeom->GetProperty(NiProperty::ALPHA);
    if (!pprop)
        pprop = apGeom->GetPropertyState() ? apGeom->GetPropertyState()->GetAlpha() : 0;
    bool bBlend = pprop && ((NiAlphaProperty*)pprop)->GetAlphaBlending();
    bool balphatest = false;
    if (pprop && ((NiAlphaProperty*)pprop)->GetAlphaTesting())
    {
        balphatest = true;
        b100 = false;
    }
    if (fEnvMapLODFade == 0.0f)
        bEnvironment = false;
    else if (bEyeEnv)
    {
        bEnvironment = true;
        bspecular = false;
    }
    if (fWaterDepthCameraOffset == 0.0f)
        bspecular = false;
    ShadowSceneLight* pMainLight = BSShaderManager::GetShadowSceneNode((UInt8)(ulFlags >> 28))->pSunLight;
    bool bSpecLight = bspecular && ((NiLight*)pMainLight->GetLight())->GetSpecularColor() != NiColor::BLACK;
    UInt8 ucAlphaHint;
    if (fAlpha < 1.0f || bBlend)
    {
        ucAlphaHint = 1;
        if (bFading)
        {
            AddZOnlyPass_1x(apGeom, asCount, abUpdateList, &ucAlphaHint, bSkinned);
            bspecular = false;
        }
        bvertexcolors = true;
    }
    UInt8 ucHint = 1;
    UInt16 usLights = ((BSShaderLightingProperty*)this)->GetNumberofActiveNonShadowLights();
    bool bBase = (aiEnabledPasses & 1) > 0;
    bool bLights = (aiEnabledPasses & 2) > 0;
    bool bGlow = (aiEnabledPasses & 4) > 0;
    UInt32 uiBase = aiEnabledPasses & 1;
    bool bSpecPass = (aiEnabledPasses & 8) > 0 && bspecular;
    bool bEnvPass = bEnvironment && (aiEnabledPasses & 8) > 0;
    bool bAll = (aiEnabledPasses & 0xF) == 0xF;
    bool bMarkLast = bAll;
    bool bfirst = true;
    UInt32 uiLeft = usLights;
    if (bLOD || bMultiTex)
    {
        AddRenderNormalsPass_1x(apGeom, asCount, abUpdateList, &ucHint, bSkinned, bMultiTex);
        return;
    }
    if (bFrond || bLeaf)
    {
        GetRenderPasses_1x(apGeom, aiEnabledPasses, asCount, abUpdateList);
        return;
    }
    if (!bTree)
    {
        if (bFadeOK)
        {
            UInt32 uiStage = 1;
            bool bSplit = false;
            if (!bBase)
                uiStage = 1;
            else if (BSShaderManager::bBlurShader)
                bSplit = true;
            else if (!bvertexcolors && !bLights)
                uiStage = 0;
            else if ((!bvertexcolors && (!bGlow || !bSpecPass || bFaceGen || (bF3E && b100)))
                || (usLights > 1 && !bvertexcolors) || !bSpecLight || (usLights && bShadowMask)
                || (iLevel < 5 && (bParallax || b40000)) || 1.0f != this->fWaterDepthCameraOffset)
                bSplit = true;
            else
            {
                if (bFaceGen)
                    AddAmbDiffTexPass_2x(apGeom, pMainLight, asCount, abUpdateList, &ucHint, bSkinned, bTexturesC4, bFaceGen, b8, bShadowMask, bParallax, b1000, bBranch, bhair, b40000);
                else if (!usLights)
                    AddAmbDiffTexSpecularPass_2x(apGeom, pMainLight, asCount, abUpdateList, &ucHint, bSkinned, bTexturesC4, 0, b8, bShadowMask, bParallax, bBranch, b40000);
                else
                    AddAmbDiffTexSpecular2Pass_2x(apGeom, pMainLight, GetFirstActiveNonShadowLight(), asCount, abUpdateList, &ucHint, bSkinned, bTexturesC4, 0, b8, bShadowMask, bParallax, bBranch, b40000);
                bMarkLast = false;
                uiStage = 3;
            }
            if (bSplit)
            {
                if (!bLights)
                    uiStage = 0;
                else if (bGlow && !(usLights > 1 && !bvertexcolors))
                {
                    if (!usLights)
                        AddAmbDiffTexPass_2x(apGeom, pMainLight, asCount, abUpdateList, &ucHint, bSkinned, bTexturesC4, bFaceGen, b8, bShadowMask, bParallax, b1000, bBranch, bhair, b40000);
                    else
                        AddAmbDiffTex2Pass_2x(apGeom, pMainLight, GetFirstActiveNonShadowLight(), asCount, abUpdateList, &ucHint, bSkinned, bTexturesC4, bFaceGen, b8, bShadowMask, bParallax, bBranch, b40000);
                    if (bSpecPass)
                        uiStage = 2;
                    else
                    {
                        bMarkLast = false;
                        uiStage = 3;
                    }
                }
                else
                {
                    if (usLights <= 1)
                    {
                        AddAmbDiff2Pass_2x(apGeom, pMainLight, GetFirstActiveNonShadowLight(), asCount, abUpdateList, &ucHint, bSkinned, bTexturesC4, bFaceGen, b8, bShadowMask, bParallax, bBranch);
                        uiLeft = 0;
                    }
                    else
                    {
                        ShadowSceneLight* pLight1 = GetFirstActiveNonShadowLight();
                        ShadowSceneLight* pLight2 = GetNextActiveNonShadowLight();
                        AddAmbDiff3Pass_2x(apGeom, pMainLight, pLight1, pLight2, asCount, abUpdateList, &ucHint, bSkinned, bTexturesC4, bFaceGen, b8, bShadowMask, bParallax, bBranch);
                        uiLeft -= 2;
                    }
                    bfirst = false;
                    uiStage = 1;
                }
            }
            if (uiStage == 0)
                AddAmbientPass_1x(apGeom, pMainLight, asCount, abUpdateList, &ucHint, bSkinned, balphatest, bTexturesC4, bBranch);
            if (uiStage <= 1)
            {
                if (bLights)
                {
                    ShadowSceneLight* pLight;
                    if (bfirst)
                    {
                        AddDiffusePass_1x(apGeom, pMainLight, asCount, abUpdateList, &ucHint, bSkinned, 0, b8, bBranch);
                        pLight = GetFirstActiveNonShadowLight();
                    }
                    else
                        pLight = GetNextActiveNonShadowLight();
                    for (; pLight; pLight = GetNextActiveNonShadowLight())
                    {
                        ShadowSceneLight* pLight2 = GetNextActiveNonShadowLight();
                        if (uiLeft <= 2)
                        {
                            AddDiffusePt2Pass_2x(apGeom, pLight, pLight2, asCount, abUpdateList, &ucHint, bSkinned, bFaceGen, b8, bParallax, bBranch);
                            if (uiLeft <= 1)
                                uiLeft = 0;
                            else
                                uiLeft -= 2;
                        }
                        else
                        {
                            ShadowSceneLight* pLight3 = GetNextActiveNonShadowLight();
                            AddDiffusePt3Pass_2x(apGeom, pLight, pLight2, pLight3, asCount, abUpdateList, &ucHint, bSkinned, bFaceGen, b8, bParallax, bBranch);
                            uiLeft -= 3;
                        }
                    }
                }
                if (bGlow)
                    AddTexturePass_2x(apGeom, pMainLight, asCount, abUpdateList, &ucHint, bSkinned, b8, bFaceGen, bData24, bBranch, 0, bParallax, b40000);
                if (bSpecPass)
                    uiStage = 2;
            }
            if (uiStage == 2)
            {
                if (bSpecLight)
                    AddSpecularPass_2x(apGeom, pMainLight, asCount, abUpdateList, &ucHint, bSkinned, b8, bShadowMask, bParallax, bBranch, b40000);
                for (ShadowSceneLight* pLight = GetFirstActiveNonShadowLight(); pLight; pLight = GetNextActiveNonShadowLight())
                    AddSpecularPass_2x(apGeom, pLight, asCount, abUpdateList, &ucHint, bSkinned, b8, bShadowMask, bParallax, bBranch, b40000);
            }
            if (bEnvPass)
            {
                AddEnvmapPass_2x(apGeom, pMainLight, GetFirstActiveNonShadowLight(), asCount, abUpdateList, &ucHint, bSkinned, bEyeEnv, b200000);
                bMarkLast = true;
            }
            if ((pRenderPassList.GetSize() > 2 || *asCount > 2) && BSShaderManager::bOcclusionQuery && !bBranch && !bvertexcolors && !b100)
            {
                if (abUpdateList == true)
                {
                    RenderPass* pPass = new RenderPass(apGeom, BSSM_AMBIENT_OCCLUSION, 1, 0, 0);
                    pRenderPassList.AddHead(pPass);
                }
                else
                {
                    ++*asCount;
                }
            }
        }
    }
    else
        AddLandscapePasses_2x(apGeom, pMainLight, asCount, abUpdateList, &ucHint, bspecular, bShadowMask);
    if (!bMarkLast && pRenderPassList.GetSize())
    {
        RenderPass* pLast = pRenderPassList.GetTail();
        if (pLast->usPassEnum != BSSM_FOG && pLast->usPassEnum != BSSM_FOG_S)
            pLast->bFirstPass = true;
    }
    if (bAll && kDecals.GetSize())
        AddDecalPasses(apGeom, asCount, abUpdateList, &ucHint, b100, kDecals.GetSize());
    if (bMarkLast)
        AddFogPass_1x(apGeom, asCount, abUpdateList, &ucHint, bSkinned, bBranch, pprop && ((NiAlphaProperty*)pprop)->GetAlphaBlending());
    if (spTexEffectData)
        AddTextureEffectPass_2x(apGeom, asCount, abUpdateList, &ucHint, bSkinned);
    if (BSShaderManager::bBlurShader)
    {
        if (uiBase)
            AddSelfIllumAlphaPass(apGeom, asCount, abUpdateList, bSkinned, bTexturesC4);
        if (!bBranch && !bhair && !bParallax && !b1000 && !bTree && !b40000)
            AddSelfIllumAlphaBlockPass(apGeom, asCount, abUpdateList, bSkinned);
    }
    if (BSShaderManager::GetShadows())
    {
        for (ShadowSceneLight* pLight = GetFirstActiveLight(); pLight; pLight = GetNextActiveLight())
        {
            if (pLight->bCastShadow)
            {
                RenderPass* pPass = new RenderPass(apGeom, BSSM_ZONLY, 0, 1, pLight);
                pPass->usPassEnum = bSkinned ? BSSM_2x_SIMPLESHADOW_S : (bTree ? BSSM_2x_SIMPLESHADOW_LAND : (bBranch ? BSSM_2x_SIMPLESHADOW_Sb : BSSM_2x_SIMPLESHADOW));
                pPass->bFirstPass = true;
                pRenderPassList.AddHead(pPass);
            }
        }
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x0085A390 XB1.2.1 0x827636A8 PC1.2 0x008697C0 PC1.1 0x00900110 PC1.0 0x008FFEF0 XB1.0 ?.
void BSShaderPPLightingProperty::AddLandscapePasses_2x(NiGeometry* apGeom, ShadowSceneLight* apSunlight, UInt16* asCount, bool abUpdateList, UInt8* abFirst, UInt32 abSpecular, bool abProjShadow)
{
    BSShaderPPLightingProperty* pProperty = (BSShaderPPLightingProperty*)apGeom->GetProperty(NiProperty::SHADE);
    NiLight* pLight = apSunlight->GetLight();
    AddLandscapePasses_1x(apGeom, apSunlight, asCount, abUpdateList, abFirst, abProjShadow);
    SInt32 iLights;
    if (BSShaderManager::iMaxLandTextures > 0)
    {
        UInt32 uiLimit = BSShaderManager::iMaxLandTextures - 1;
        UInt32 uiCount = usLandscapeTextures;
        iLights = uiCount < uiLimit ? uiCount : uiLimit;
    }
    else
        iLights = usLandscapeTextures;
    if (!BSShaderManager::bLiteBrite)
    {
        ShadowSceneLight* pA = GetFirstActiveNonShadowLight();
        while (pA)
        {
            ShadowSceneLight* pB;
            do
                pB = GetNextActiveNonShadowLight();
            while (pB && pB->GetLight()->GetDiffuseColor() == NiColor::BLACK);
            ShadowSceneLight* pC;
            do
                pC = GetNextActiveNonShadowLight();
            while (pC && pC->GetLight()->GetDiffuseColor() == NiColor::BLACK);
            if (pA && !(pA->GetLight()->GetDiffuseColor() == NiColor::BLACK))
            {
                if (abUpdateList == true)
                {
                    RenderPass* pPass = new RenderPass(apGeom, BSSM_LAND2xDIFF, *abFirst, 3, pA, pB, pC);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*asCount;
                }
            }
            pA = GetNextActiveNonShadowLight();
        }
        for (SInt32 i = 0; i < iLights; ++i)
        {
            if (((BSShaderPPLightingProperty*)apGeom->GetProperty(NiProperty::SHADE))->GetDiffuseTexture(i + 1))
            {
                pA = GetFirstActiveNonShadowLight();
                while (pA)
                {
                    ShadowSceneLight* pB;
                    do
                    {
                        pB = GetNextActiveNonShadowLight();
                    } while (pB && pB->GetLight()->GetDiffuseColor() == NiColor::BLACK);
                    ShadowSceneLight* pC;
                    do
                    {
                        pC = GetNextActiveNonShadowLight();
                    } while (pC && pC->GetLight()->GetDiffuseColor() == NiColor::BLACK);
                    if (!(pA->GetLight()->GetDiffuseColor() == NiColor::BLACK))
                    {
                        if (abUpdateList == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeom, BSSM_LAND2xDIFF_A, *abFirst, 3, pA, pB, pC);
                            pPass->ucNumLights = (UInt8)(i + 1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*asCount;
                        }
                    }
                    pA = GetNextActiveNonShadowLight();
                }
            }
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.0/1.1 have no LANDLO_A pass (see BSSM_LANDLO_A).
    if (abUpdateList == true)
    {
        RenderPass* pPass = new RenderPass(apGeom, BSSM_LANDLO_A, *abFirst, 1, apSunlight);
        pPass->ucNumLights = 9;
        pRenderPassList.AddTail(pPass);
    }
    else
    {
        ++*asCount;
    }
#endif
}

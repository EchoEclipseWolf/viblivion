// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/CameraCaster.cpp).
#include "BSHavok/bhkAabbPhantom.h"
#include "BSHavok/bhkAngularDashpotAction.h"
#include "BSHavok/bhkAvoidBox.h"
#include "BSHavok/bhkBallAndSocketConstraint.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkBoxShape.h"
#include "BSHavok/bhkBreakableConstraint.h"
#include "BSHavok/bhkBvTreeShape.h"
#include "BSHavok/bhkCachingShapePhantom.h"
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterListener.h"
#include "BSHavok/bhkCharacterState.h"
#include "BSHavok/bhkCharacterStateFlying.h"
#include "BSHavok/bhkCharacterStateInAir.h"
#include "BSHavok/bhkCharacterStateJumping.h"
#include "BSHavok/bhkCharacterStateOnGround.h"
#include "BSHavok/bhkCharacterStateProjectile.h"
#include "BSHavok/bhkCharacterStateSwimming.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkConvexSweepShape.h"
#include "BSHavok/bhkConvexTransformShape.h"
#include "BSHavok/bhkConvexVerticesShape.h"
#include "BSHavok/bhkCylinderShape.h"
#include "BSHavok/bhkDashpotAction.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkExtraData.h"
#include "BSHavok/bhkFixedConstraint.h"
#include "BSHavok/bhkHingeConstraint.h"
#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkMalleableConstraint.h"
#include "BSHavok/bhkMemory.h"
#include "BSHavok/bhkMoppBvTreeShape.h"
#include "BSHavok/bhkMotorAction.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkMultiSphereShape.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkNiTriStripsShape.h"
#include "BSHavok/bhkPackedNiTriStripsShape.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkPlaneShape.h"
#include "BSHavok/bhkPrismaticConstraint.h"
#include "BSHavok/bhkRagdollConstraint.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSPCollisionObject.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkSpringAction.h"
#include "BSHavok/bhkStiffSpringConstraint.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSHavok/bhkTriangleShape.h"
#include "BSHavok/bhkTriSampledHeightFieldBvTreeShape.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkWheelConstraint.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSHavok/hkPackedNiTriStripsShape.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSBound.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/basesystem/hkbaseSystem.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/pointcollector/hkClosestCdPointCollector.h>
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/convex/hkConvexShape.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/list/hkListShape.h>
#include <hkcollide/shape/transform/hkTransformShape.h>
#include <hkcollide/shape/triangle/hkTriangleShape.h>
#include <hkconstraintsolver/simplex/hkSimplexSolver.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkAabbPhantom.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkdynamics/phantom/hkSimpleShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/util/hkCollideCapsuleUtil.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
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
#include "Oblivion/Misc/SceneGraph.h"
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
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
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
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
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
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/GlobalFunc.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"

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

class NiAVObject;
class TESObjectREFR;

// Bounding box of a mobile object's avoidance phantom (PathAvoider.cpp).


// Builds a box of the given extents in a colour.

#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00532BC0 XB1.2.1 ? PC1.2 0x00532820 PC1.1 0x00527540 PC1.0 0x00527A50 XB1.0 ?.
CameraCaster::CameraCaster(float afRadius, UInt32 aiGroup)
{
    Init(afRadius, aiGroup);
}

// Sets an identity transform in a phantom cinfo.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void PlayerCameraCaster_SetIdentity(hkShapePhantomCinfo& arInfo)
{
    float* pRows = (float*)&arInfo.m_transform;
    pRows[1] = 0.0f;
    pRows[2] = 0.0f;
    pRows[3] = 0.0f;
    pRows[4] = 0.0f;
    pRows[6] = 0.0f;
    pRows[7] = 0.0f;
    pRows[8] = 0.0f;
    pRows[9] = 0.0f;
    pRows[11] = 0.0f;
    pRows[0] = 1.0f;
    pRows[5] = 1.0f;
    pRows[10] = 1.0f;
    pRows[12] = 0.0f;
    pRows[13] = 0.0f;
    pRows[14] = 0.0f;
    pRows[15] = 0.0f;
}

// Builds two sphere phantoms of a radius: one on a layer, one in a fresh collision group.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00532370 XB1.2.1 0x82286040 PC1.2 0x00531FD0 PC1.1 0x00526CE0 PC1.0 0x005271F0 XB1.0 ?.
void CameraCaster::Init(float afRadius, UInt32 aiGroup)
{
    bhkSphereShape* pplayerShape = new bhkSphereShape(afRadius, true);
    hkSimpleShapePhantomCinfo csi1;
    hkSimpleShapePhantomCinfo csi2;
    UInt32 uiLayerFilter = (aiGroup << 16) | 0x18;
    UInt32 uiGroupFilter = (bhkCollisionFilter::GetNewSystemGroup() << 16) | 0x18;
    csi1.m_collisionFilterInfo = uiLayerFilter;
    csi1.m_shape = pplayerShape ? static_cast<hkShape*>(pplayerShape->phkObject) : 0;
    PlayerCameraCaster_SetIdentity(csi1);
    spPlayerShapePhantom = new bhkSimpleShapePhantom(&csi1);
    csi2.m_collisionFilterInfo = uiGroupFilter;
    csi2.m_shape = pplayerShape ? static_cast<hkShape*>(pplayerShape->phkObject) : 0;
    PlayerCameraCaster_SetIdentity(csi2);
    spHorseShapePhantom = new bhkSimpleShapePhantom(&csi2);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00531E80 XB1.2.1 ? PC1.2 0x00531AD0 PC1.1 0x00526AA0 PC1.0 0x00527010 XB1.0 ?.
void CameraCaster::SetPlayerGroup(UInt32 aiGroup)
{
    spPlayerShapePhantom->SetCollisionGroup(aiGroup);
}

// Linear-casts the player phantom from arFrom to arTo and reports the first hit that is not a mobile object with a
// pass-through character controller.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005326B0 XB1.2.1 0x82286298 PC1.2 0x00532310 PC1.1 0x00527080 PC1.0 0x00527590 XB1.0 ?.
bool CameraCaster::Pick(NiPoint3& arFrom, NiPoint3& arTo, hkRootCdPoint& arPoint)
{
    bhkWorldObject* pWorldObject = (bhkWorldObject*)spPlayerShapePhantom.m_pObject;
    bool bres = false;
    if (pWorldObject)
    {
        hkAllCdPointCollector col;
        hkLinearCastInput input;
        input.m_maxExtraPenetration = FLT_EPSILON;
        input.m_startPointTolerance = FLT_EPSILON;
        hkVector4 hkFrom;
        hkFrom(0) = (float)(arFrom.x * hkFactor);
        hkFrom(1) = (float)(arFrom.y * hkFactor);
        hkFrom(2) = (float)(arFrom.z * hkFactor);
        input.m_to(0) = (float)(arTo.x * hkFactor);
        input.m_to(1) = (float)(arTo.y * hkFactor);
        input.m_to(2) = (float)(arTo.z * hkFactor);
        spPlayerShapePhantom->SetPositionAndLinearCast(hkFrom, input, col, 0);
        bres = col.hasHit();
        if (bres)
        {
            col.sortHits();
            int ipoint = 0;
            bool bFound = false;
            while (!bFound && ipoint < col.getHits().getSize())
            {
                const hkCollidable* pcollide = col.getHits()[ipoint].m_rootCollidableB;
                bFound = true;
                if ((pcollide->getCollisionFilterInfo() & 0x3F) == 0x14)
                {
                    NiAVObject* pav = bhkUtilFunctions::GetNiAVObject(pcollide);
                    if (pav)
                    {
                        TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(pav);
                        if (pref && pref->IsMobileObject())
                        {
                            bhkCharacterController* pcon = ((MobileObject*)pref)->GetCharController();
                            if (pcon && pcon->QChaseBip())
                                bFound = false;
                        }
                    }
                }
                if (!bFound)
                    ipoint++;
            }
            if (bFound)
            {
                arPoint = col.getHits()[ipoint];
                HK2NI(&arTo, &arPoint.m_contact.getPosition());
            }
        }
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00531E90 XB1.2.1 0x82286520 PC1.2 0x00531AE0 PC1.1 0x00526AB0 PC1.0 0x00527020 XB1.0 ?.
void CameraCaster::Add(bhkWorld* apWorld)
{
    if (spPlayerShapePhantom)
    {
        spPlayerShapePhantom->Add(apWorld);
        if (apWorld)
            apWorld->SetDebugObjectColor(spPlayerShapePhantom, hkColor::rgbFromChars(0xFF, 0x2E, 0x2E, 0x19));
    }
    if (spHorseShapePhantom)
    {
        spHorseShapePhantom->Add(apWorld);
        if (apWorld)
            apWorld->SetDebugObjectColor(spHorseShapePhantom, hkColor::rgbFromChars(0xFF, 0x2E, 0x2E, 0x19));
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00531F10 XB1.2.1 0x822865D8 PC1.2 F0x00538B10 PC1.1 0x00526B20 PC1.0 0x0052DAA0 XB1.0 ?.
bhkWorld* CameraCaster::GetWorld()
{
    bhkWorld* pResult = 0;
    if (spPlayerShapePhantom)
    {
        ahkWorld* pWorld = (ahkWorld*)((bhkWorldObject*)spPlayerShapePhantom.m_pObject)->GethkWorld();
        pResult = pWorld ? (bhkWorld*)pWorld->getUserData() : 0;
    }
    return pResult;
}

// FUNCTION PC1.2.1 0x00532180 XB1.2.1 ? PC1.2 0x00531DD0 PC1.1 0x00526A20 PC1.0 0x00526F90 XB1.0 ?.
CameraCaster::~CameraCaster()
{
}

// Places the player (or horse) phantom at arPoint (lowered for the player when the character stands below it) and
// reports whether it has any closest point with the character's phantom, using a temporary shape radius.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005328B0 XB1.2.1 0x82286638 PC1.2 0x00532510 PC1.1 0x00527270 PC1.0 0x00527780 XB1.0 ?.
bool CameraCaster::KeepOutOfCharacter(bhkCharacterController* apController, NiPoint3& arPoint, float afRadius, float afScaleOffset)
{
    bool bres = false;
    hkVector4 cameraPos;
    cameraPos(0) = (float)(arPoint.x * hkFactor);
    cameraPos(1) = (float)(arPoint.y * hkFactor);
    cameraPos(2) = (float)(arPoint.z * hkFactor);
    hkVector4 kCharPos = apController && apController->phkObject
        ? static_cast<hkCharacterProxy*>(apController->GethkObject())->getPosition() : hkVector4Zero;
    bhkWorldObject* pObject;
    if (apController == pPlayer->GetCharController())
    {
        pObject = (bhkWorldObject*)spPlayerShapePhantom.m_pObject;
        if ((hkReal)cameraPos.getSimdAt(2) > (hkReal)kCharPos.getSimdAt(2))
            cameraPos(2) = cameraPos(2) - (float)(afScaleOffset * hkFactor);
    }
    else
        pObject = (bhkWorldObject*)spHorseShapePhantom.m_pObject;
    hkAllCdPointCollector collector;
    hkCollisionInput input;
    input.m_tolerance = 0.0f;
    const hkCdBody* pBodyA = pObject && pObject->phkObject
        ? (const hkCdBody*)static_cast<hkWorldObject*>(pObject->GethkObject())->getCollidable() : 0;
    const hkCdBody* pBodyB = (const hkCdBody*)(apController && apController->phkObject
        ? static_cast<hkCharacterProxy*>(apController->GethkObject())->getShapePhantom() : 0)->getCollidable();
    hkWorld* pWorld = (apController && apController->phkObject
        ? static_cast<hkCharacterProxy*>(apController->GethkObject())->getShapePhantom() : 0)->getWorld();
    bhkWorld* pw = pWorld ? ((ahkWorld*)pWorld)->GetbhkWorld() : 0;
    if (pw)
    {
        pw->MarkForWrite();
        hkCollisionDispatcher* pdis = pw->GethkWorld()->m_collisionDispatcher;
        pw->UnMarkForWrite();
        if (pdis)
        {
            input.m_dispatcher = pdis;
            pw->MarkForWrite();
            input.m_filter = static_cast<const hkShapeCollectionFilter*>(pw->GethkWorld()->getCollisionFilter());
            pw->UnMarkForWrite();
            if (pObject)
            {
                hkShapePhantom* pphantom = (hkShapePhantom*)pObject->GethkObject();
                if (pphantom)
                {
                    pObject->MarkWrite();
                    pphantom->setPosition(cameraPos, 0.0f);
                    pObject->MarkWrite();
                }
            }
            const hkCollidable* pcb = pObject && pObject->phkObject
                ? static_cast<hkWorldObject*>(pObject->GethkObject())->getCollidable() : 0;
            const hkShape* pShape = pcb ? pcb->getShape() : 0;
            hkCollisionDispatcher::GetClosestPointsFunc pfunc
                = pdis->getGetClosestPointsFunc(pBodyA->getShape()->getType(), pBodyB->getShape()->getType());
            if (pfunc)
            {
                hkConvexShape* pConvex = const_cast<hkConvexShape*>(static_cast<const hkConvexShape*>(pShape));
                float foldRad = pConvex->getRadius();
                pConvex->setRadius(afRadius);
                pfunc(*pBodyA, *pBodyB, input, collector);
                bres = collector.hasHit();
                pConvex->setRadius(foldRad);
            }
        }
    }
    return bres;
}

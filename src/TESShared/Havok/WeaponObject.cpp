// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/WeaponObject.cpp).
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkLimitedHingeConstraint.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/inertia/hkInertiaTensorComputer.h>
#include <hkvisualize/hkDebugDisplay.h>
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
#include "Oblivion/Audio/ImpactMixer.h"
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
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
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
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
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
#include "BSHavok/bhkUtilFunctions.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"

// FUNCTION PC1.2.1 0x00539B40 XB1.2.1 0x82796F08 PC1.2 0x00539B90 PC1.1 0x0052E4F0 PC1.0 0x0052EA90 XB1.0 ?.

// INIT PC1.2.1 0x009E4480 XB1.2.1 0x829E5FC8 PC1.2 0x009E41A0 PC1.1 0x009B2EC0 PC1.0 0x009A5240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B365AC XB1.2.1 0x82AF256C PC1.2 0x00B365AC PC1.1 0x00AF517C PC1.0 0x00ADC43C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(WeaponObject, bhkBlendCollisionObject);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008B7180 XB1.2.1 0x82796CD8 PC1.2 F0x0070F560 PC1.1 F0x00710400 PC1.0 F0x00766010 XB1.0 ?.
bool WeaponObject::RegisterStreamables(NiStream& arStream)
{
    return bhkCollisionObject::RegisterStreamables(arStream);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0053A130 XB1.2.1 ? PC1.2 0x0053A180 PC1.1 0x0052EAA0 PC1.0 0x0052F040 XB1.0 ?.
WeaponObject::WeaponObject(float afLength, float afRadius, NiAVObject* apObject, bhkCharacterController* apController)
    : bhkBlendCollisionObject(apObject)
{
    WeaponObject::Init(afLength, afRadius, apController, apObject);
}

// FUNCTION PC1.2.1 0x00539B00 XB1.2.1 ? PC1.2 0x00539B50 PC1.1 0x0052E420 PC1.0 0x0052E9C0 XB1.0 ?.
inline hkMassElement::hkMassElement()
{
    m_transform.setIdentity();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00539E00 XB1.2.1 0x8228E6B8 PC1.2 0x00539E50 PC1.1 0x0052E790 PC1.0 0x0052ED30 XB1.0 ?.
void WeaponObject::Init(float afLength, float afRadius, bhkCharacterController* apController, NiAVObject* apObject)
{
    fHeirGain = 1.0f;
    m_uFlags |= 0x41;
    if (afLength > 64.0f)
        afLength = 64.0f;
    NiPoint3 top;
    top = NiPoint3(0.0f, afLength - afRadius, 0.0f);
    NiPoint3 bottom;
    bottom = NiPoint3(0.0f, afRadius, 0.0f);
    bhkCapsuleShape* pcshape = new bhkCapsuleShape(top, bottom, afRadius);
    bhkRigidBodyCinfo ci;
    ci.m_collisionFilterInfo = 0;
    ci.GetHK().m_collisionFilterInfo = 0;
    hkShape* pHkShape = pcshape ? (hkShape*)pcshape->phkObject : 0;
    ci.m_shape = pHkShape;
    ci.GetHK().m_shape = pHkShape;
    ci.GetHK().m_mass = 2.0f;
    ci.GetHK().m_angularDamping = 2.0f;
    hkMassElement shapeMass;
    hkInertiaTensorComputer::computeShapeVolumeMassProperties(pcshape ? (hkShape*)pcshape->phkObject : 0, 2.0f, shapeMass.m_properties);
    ci.GetHK().m_centerOfMass = shapeMass.m_properties.m_centerOfMass;
    ci.GetHK().m_inertiaTensor = shapeMass.m_properties.m_inertiaTensor;
    ci.SetMotionType(hkMotion::MOTION_KEYFRAMED);
    bhkRigidBody* pbody = new bhkRigidBody(&ci);
    SetWorldObject(pbody);
    Constrain(apObject);
    NiAVObject* pav = GetTargetObject();
    if (pav)
    {
        bhkBlendController* pcon = (bhkBlendController*)pav->GetController(&bhkBlendController::ms_RTTI);
        if (!pcon)
            pcon = new bhkBlendController;
        pcon->SetActive(true);
        pcon->SetTarget(pav);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00539B80 XB1.2.1 0x8228E938 PC1.2 0x00539BD0 PC1.1 0x0052E530 PC1.0 0x0052EAD0 XB1.0 ?.
void WeaponObject::Constrain(NiAVObject* apObject)
{
    if (!apObject)
        return;
    apObject->Update(0.0f, true);
    NiNode* pn = apObject->GetParent();
    if (!pn)
        return;
    bhkCollisionObject* pParentCollision = bhkCollisionObject::GetbhkCollisionObject(pn);
    if (!pParentCollision)
        return;
    hkLimitedHingeConstraintCinfo ci;
    NiAVObject* pTarget = GetTargetObject();
    ci.CreateData();
    bhkRigidBody* prba = (bhkRigidBody*)(bhkWorldObject*)spWorldObject;
    bhkRigidBody* prbb = (bhkRigidBody*)(bhkWorldObject*)pParentCollision->spWorldObject;
    ci.SetEntities(prba, prbb);
    hkTransform fixPointb;
    NI2HK(&fixPointb, &pn->GetWorldTransform());
    ci.SetMinAngularLimit(0.0f);
    ci.SetMaxAngularLimit(0.1f);
    hkTransform fixPointa = fixPointb;
    hkVector4 axis(0.0f, 0.0f, 1.0f, 0.0f);
    ci.SetInWorldSpace(fixPointa, fixPointb, fixPointb.getTranslation(), axis);
    prba->AddActCon(new bhkLimitedHingeConstraint(&ci));
    CFilter ifilter = prbb->GetCollisionFilter();
    ifilter.SetPart(0x16);
    ifilter.SetLayer(L_BIPED);
    prba->SetCollisionFilter(ifilter);
    prba->UpdateCFilter();
    hkWorld* phkw = prbb->GethkWorld();
    bhkWorld* pw = bhkWorld::Getbhk(phkw);
    if (!pw)
    {
        bhkBlendCollisionObject* pblendCol = NiDynamicCast(bhkBlendCollisionObject, pParentCollision);
        if (!pblendCol || !(pw = pblendCol->pStoredWorld))
            return;
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    pw->AddWorldObject(prba);
#else
    prba->Add(pw); // 1.0/1.1 add the body through its virtual Add (call [vtbl+0x5c])
#endif
}

// Removes the blend controller from the target object.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void WeaponObject::Kill()
{
    NiAVObject* pav = GetTargetObject();
    if (pav)
    {
        NiTimeController* pController = pav->GetController(&bhkBlendController::ms_RTTI);
        if (pController)
            pav->RemoveController(pController);
    }
}

// FUNCTION PC1.2.1 0x00539A60 XB1.2.1 0x8228E640 PC1.2 0x00539AB0 PC1.1 0x0052E470 PC1.0 0x0052EA10 XB1.0 ?.
WeaponObject::~WeaponObject()
{
    Kill();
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

extern char g_kRaw_00B39C00[];
extern SettingT<INISettingCollection> bFileSkipModelChecks;
extern SettingT<INISettingCollection> bTreeTops;
extern SettingT<INISettingCollection> bSaveOnTravel;


CRITICAL_SECTION* const g_pFaceGenCS = (CRITICAL_SECTION*)g_kRaw_00B39C00;


// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// FUNCTION PC1.2.1 0x00539AF0 XB1.2.1 ? PC1.2 0x00539B40 PC1.1 0x007919D0 PC1.0 0x0052E9B0 XB1.0 ?.

// Globals the code reaches by their executable address.


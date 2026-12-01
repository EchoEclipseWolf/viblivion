// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/TESWaterListener.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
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
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkmath/linear/hkVector4.h>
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
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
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
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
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
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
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
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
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
#include "TESShared/GlobalFunc.h"
class PlayerCharacter;

// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;

// FUNCTION PC1.2.1 0x00537830 XB1.2.1 ? PC1.2 0x00537750 PC1.1 0x0052C120 PC1.0 0x0052C690 XB1.0 ?.
TESWaterListener::TESWaterListener()
{
    fSplashTimer = 1.0f;
    uiCellArrayWidth = uGridsToLoad.uValue.u;
    UInt32 uiCount = uiCellArrayWidth * uiCellArrayWidth;
    pfWaterLevels = new float[uiCount];
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00537E40 XB1.2.1 ? PC1.2 0x00537D90 PC1.1 0x0052C700 PC1.0 0x0052CC70 XB1.0 ?.
TESWaterListener::TESWaterListener(float afWaterLevel)
{
    fSplashTimer = 1.0f;
    uiCellArrayWidth = 1;
    pfWaterLevels = (float*)FormHeap_Allocate(4);
    *pfWaterLevels = NI2HK(afWaterLevel);
    iBaseCellNumberX = 0;
    iBaseCellNumberY = 0;
}

// FUNCTION PC1.2.1 0x00537ED0 XB1.2.1 0x8228C428 PC1.2 0x00537E20 PC1.1 0x0052C780 PC1.0 0x0052CCF0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00537C10 XB1.2.1 0x8228D240 PC1.2 0x00537B30 PC1.1 0x0052C4E0 PC1.0 0x0052CA50 XB1.0 ?.
bhkRigidBody* TESWaterListener::GetRB(hkEntity* apEntity)
{
    NiObject* pUserData = apEntity ? (NiObject*)apEntity->getUserData() : 0;
    bhkRigidBody* pb = (bhkRigidBody*)pUserData;
    if (pb)
    {
        bool bKind = pUserData->IsKindOf(&bhkRigidBody::ms_RTTI);
        pb = bKind ? pb : 0;
    }
    if (pb->GetDynamicMass() != 0.0f && pb)
    {
        hkRigidBody* pHkBody = static_cast<hkRigidBody*>(pb->phkObject);
        hkCollidable* pCollidable = bhkGetCollidable(pHkBody);
        UInt32 uiFilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
        switch (CFilter(uiFilter).GetLayer())
        {
        case L_CLUTTER:
        case L_WEAPON:
        case L_PROJECTILE:
        case L_BIPED:
        case L_PROPS:
        case L_TRIGGER:
        case L_TERRAIN:
        case L_TRAP:
            return pb;
        }
    }
    return 0;
}

// Sets which layers collide with layer 29.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00538920 XB1.2.1 0x8228E168 PC1.2 0x00538910 PC1.1 0x0052D280 PC1.0 0x0052D7F0 XB1.0 ?.
void InitCustomPick2Collisions()
{
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_STATIC, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_STAIRS, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_ANIMSTATIC, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_TRANSPARENT, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_CLUTTER, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_WEAPON, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_PROJECTILE, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_SPELL, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_BIPED, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_TREES, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_PROPS, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_WATER, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_TRIGGER, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_TERRAIN, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_TRAP, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_NONCOLLIDABLE, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_CLOUDTRAP, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_GROUND, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_PORTAL, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_CHARCONTROLLER, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_AVOIDBOX, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_CAMERA, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_LOS, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_PATHINGPICK, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_CUSTOMPICK1, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_CUSTOMPICK2, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_SPELLEXPLOSION, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK2, L_DROPPINGPICK, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00538860 XB1.2.1 0x8228C500 PC1.2 0x005388A0 PC1.1 0x0052D1B0 PC1.0 0x0052D720 XB1.0 ?.
void TESWaterListener::entityRemovedCallback(hkEntity* apEntity)
{
    NiObject* pUserData = apEntity ? (NiObject*)((hkWorldObject*)apEntity)->getUserData() : 0;
    if (!pUserData)
        return;
    bool bKind = pUserData->IsKindOf(&bhkRigidBody::ms_RTTI);
    bhkRigidBody* pb = bKind ? (bhkRigidBody*)pUserData : 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (pb)
#else
    if (pb && pb->GetRefCount() > 0) // 1.2 addition
#endif
        Entities.Remove(NiPointer<bhkEntity>(pb));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005388D0 XB1.2.1 0x8228C4A8 PC1.2 0x00537650 PC1.1 0x0052D210 PC1.0 0x0052D780 XB1.0 ?.
float TESWaterListener::GetRandom(float afSize)
{
    SInt32 irnd = Random();
    float fres = (float)((irnd - 0x3FFF) / 16383.0f);
    afSize = fres * afSize;
    return afSize;
}

// GLOBAL PC1.2.1 0x00B3659C XB1.2.1 0x82AF1508 PC1.2 0x00B3659C PC1.1 0x00AF501C PC1.0 0x00ADC35C XB1.0 ?. Name src: OR PDB
TESWaterListener* TESWaterListener::pExteriorListener;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00537CC0 XB1.2.1 0x8228D358 PC1.2 0x00537BE0 PC1.1 0x0052C5B0 PC1.0 0x0052CB20 XB1.0 ?.
TESWaterListener* TESWaterListener::GetExteriorListener()
{
    if (!TESWaterListener::pExteriorListener)
        TESWaterListener::pExteriorListener = new TESWaterListener;
    return TESWaterListener::pExteriorListener;
}

// GLOBAL PC1.2.1 0x00A39088 XB1.2.1 0x820BD604 PC1.2 0x00A39110 PC1.1 0x00A05934 PC1.0 0x009F4C34 XB1.0 ?. Name src: EXE
#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
// GLOBAL PC1.2.1 0x00A39088 XB1.2.1 0x820BD604 PC1.2 0x00A39110 PC1.1 0x00A05934 PC1.0 0x009F4C34 XB1.0 ?. Name src: inferred
extern const double hkFactor = 0.1428767293691635;
#endif
// GLOBAL PC1.2.1 0x00B37AD8 XB1.2.1 ? PC1.2 0x00B37AD8 PC1.1 0x00AF6D08 PC1.0 0x00ADDE68 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSubmergedMaxSpeed;
// GLOBAL PC1.2.1 0x00B37AE0 XB1.2.1 ? PC1.2 0x00B37AE0 PC1.1 0x00AF6B38 PC1.0 0x00ADDB28 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSubmergedLODDistance;
// GLOBAL PC1.2.1 0x00B37AE8 XB1.2.1 ? PC1.2 0x00B37AE8 PC1.1 0x00AF6AF0 PC1.0 0x00ADDC68 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSubmergedMaxWaterDistance;
// GLOBAL PC1.2.1 0x00B37AF0 XB1.2.1 ? PC1.2 0x00B37AF0 PC1.1 0x00AF6DF0 PC1.0 0x00ADDF48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSubmergedLinearDampingH;
// GLOBAL PC1.2.1 0x00B37AF8 XB1.2.1 ? PC1.2 0x00B37AF8 PC1.1 0x00AF6FEC PC1.0 0x00ADDAB8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSubmergedLinearDampingV;
// GLOBAL PC1.2.1 0x00B37B00 XB1.2.1 ? PC1.2 0x00B37B00 PC1.1 0x00AF6AB8 PC1.0 0x00ADDF90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSubmergedAngularDamping;
// Submerged-fraction thresholds and the buoyancy used below each.
// GLOBAL PC1.2.1 0x00B118CC XB1.2.1 ? PC1.2 0x00B118CC PC1.1 0x00AD285C PC1.0 0x00ABD25C XB1.0 ?. Name src: inferred
float g_fBuoyancyMaxVertSpeed = 2.0f;
// GLOBAL PC1.2.1 0x00B118D0 XB1.2.1 ? PC1.2 0x00B118D0 PC1.1 0x00AD2860 PC1.0 0x00ABD260 XB1.0 ?. Name src: inferred
float g_fBuoyancyShallow = -0.3f;
// GLOBAL PC1.2.1 0x00B118D4 XB1.2.1 ? PC1.2 0x00B118D4 PC1.1 0x00000024 PC1.0 0x00000024 XB1.0 ?. Name src: inferred
float g_fSubmergedMidThreshold = 0.5f;
// GLOBAL PC1.2.1 0x00B118D8 XB1.2.1 ? PC1.2 0x00B118D8 PC1.1 0x00AD2868 PC1.0 0x00ABD268 XB1.0 ?. Name src: inferred
float g_fBuoyancyDeep = 0.3f;
// GLOBAL PC1.2.1 0x00B118DC XB1.2.1 ? PC1.2 0x00B118DC PC1.1 0x00AD286C PC1.0 0x00ABD26C XB1.0 ?. Name src: inferred
float g_fSubmergedHighThreshold = 0.75f;
// GLOBAL PC1.2.1 0x00B118E0 XB1.2.1 ? PC1.2 0x00B118E0 PC1.1 0x00AD2870 PC1.0 0x00ABD270 XB1.0 ?. Name src: inferred
float g_fSubmergedMaxThreshold = 1.2f;
// GLOBAL PC1.2.1 0x00B365A0 XB1.2.1 ? PC1.2 0x00B365A0 PC1.1 0x00000024 PC1.0 0x00000024 XB1.0 ?. Name src: inferred
float g_fSubmergedLowThreshold;
// GLOBAL PC1.2.1 0x00B365A4 XB1.2.1 ? PC1.2 0x00B365A4 PC1.1 0x00AF507C PC1.0 0x00ADC3BC XB1.0 ?. Name src: inferred
float g_fBuoyancyMid;

// GLOBAL PC1.2.1 0x00B37B28 XB1.2.1 ? PC1.2 0x00B37B28 PC1.1 0x00AF6A7C PC1.0 0x00ADD8F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSplashSoundVelocityMult;
// GLOBAL PC1.2.1 0x00B37B30 XB1.2.1 ? PC1.2 0x00B37B30 PC1.1 0x00AF6BF8 PC1.0 0x00ADE1E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSplashSoundOutMult;
// GLOBAL PC1.2.1 0x00B37B08 XB1.2.1 ? PC1.2 0x00B37B08 PC1.1 0x00AF6CE0 PC1.0 0x00ADDE28 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSplashSoundHeavy;
// GLOBAL PC1.2.1 0x00B37B10 XB1.2.1 ? PC1.2 0x00B37B10 PC1.1 0x00AF705C PC1.0 0x00ADDA10 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSplashSoundMedium;
// GLOBAL PC1.2.1 0x00B37B18 XB1.2.1 ? PC1.2 0x00B37B18 PC1.1 0x00AF68DC PC1.0 0x00ADDFB8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSplashSoundLight;
// GLOBAL PC1.2.1 0x00B37B20 XB1.2.1 ? PC1.2 0x00B37B20 PC1.1 0x00AF700C PC1.0 0x00ADE140 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSplashSoundTimer;
// GLOBAL PC1.2.1 0x00B37B40 XB1.2.1 ? PC1.2 0x00B37B40 PC1.1 0x00AF70AC PC1.0 0x00ADE1D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSplashScale1;
// GLOBAL PC1.2.1 0x00B37B48 XB1.2.1 ? PC1.2 0x00B37B48 PC1.1 0x00AF6788 PC1.0 0x00ADD958 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSplashScale2;
// GLOBAL PC1.2.1 0x00B37B50 XB1.2.1 ? PC1.2 0x00B37B50 PC1.1 0x00AF6B68 PC1.0 0x00ADDCF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSplashScale3;
// GLOBAL PC1.2.1 0x00B37B38 XB1.2.1 ? PC1.2 0x00B37B38 PC1.1 0x00AF6BA4 PC1.0 0x00ADDA60 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSplashParticles;

// Plays the splash of a body crossing the water surface at a height: a large, medium or small water sound by the
// splash energy (mass plus scaled vertical speed, scaled again when leaving the water) and, when the player's cell
// has safe water, splash particles; then restarts the splash timer. Nothing happens while the timer runs or when the
// splash is below the current water.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005378B0 XB1.2.1 0x8228C5A8 PC1.2 0x005377D0 PC1.1 0x0052C1B0 PC1.0 0x0052C720 XB1.0 ?.
void TESWaterListener::PlaySplashSound(bhkRigidBody* apBody, float afWaterHeight)
{
    if (!apBody || this->fSplashTimer > 0.0f)
        return;
    float fmass = apBody->GetMass();
    NiPoint3 kVelocity;
    HK2NI(&kVelocity, &apBody->GetLinearVelocity());
    float fSpeed = fabs(kVelocity.z);
    fmass = fSplashSoundVelocityMult.uValue.f * fSpeed + fmass;
    if (kVelocity.z > 0.0f)
        fmass = fSplashSoundOutMult.uValue.f * fmass;
    NiPoint3 location;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    static_cast<bhkRigidBody*>(apBody)->GetPosition(location);
#else // 1.2 change: the position goes through the NiPoint3 GetPosition wrapper.
    {
        hkVector4 kPosition;
        HK2NI(&location, &apBody->GetPosition(kPosition));
    }
#endif
    float flandHeight = afWaterHeight;
    if (!tes->GetInterior() && tes->GetLandHeight(location, flandHeight) && flandHeight > afWaterHeight)
        return;
    AudioManager* paudioManager = appMain->GetAudioManager();
    if (paudioManager)
    {
        TESGameSoundHandle* pwaterSound = 0;
        float fsize;
        if (fmass > fSplashSoundHeavy.uValue.f)
        {
            pwaterSound = paudioManager->GetSoundHandleByEditorName("CWaterLarge", 0x102, true);
            fsize = fSplashScale1.uValue.f;
        }
        if (!pwaterSound && fmass > fSplashSoundMedium.uValue.f)
        {
            pwaterSound = paudioManager->GetSoundHandleByEditorName("CWaterMedium", 0x102, true);
            fsize = *fSplashScale2.GetFloatPtr();
        }
        if (!pwaterSound && fmass > fSplashSoundLight.uValue.f)
        {
            pwaterSound = paudioManager->GetSoundHandleByEditorName("CWaterSmall", 0x102, true);
            fsize = *fSplashScale3.GetFloatPtr();
        }
        if (pwaterSound)
        {
            location.z = afWaterHeight;
            pwaterSound->SetPosition(location.x, location.y, location.z);
            pwaterSound->Play(false);
            if (fsize > 0.0f && pPlayer->GetParentCell() && pPlayer->GetParentCell()->GetWaterType()
                && !pPlayer->GetParentCell()->GetWaterType()->GetDangerous())
            {
                SInt32 quad = pPlayer->GetParentCell()->GetQuadForRef(pPlayer);
                NiNode* pparentnode = pPlayer->GetParentCell()->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
                g_processManager.AddTempEffect((BSTempEffect*)new BSTempEffectParticle(pPlayer->GetParentCell(), 1.0f,
                    pparentnode, sSplashParticles.uValue.str, NiPoint3::UNIT_Y, location, fsize, 1));
            }
        }
    }
    this->fSplashTimer = fSplashSoundTimer.uValue.f;
}

template <> NiPointer<bhkEntity> NiTSimpleList<NiPointer<bhkEntity> >::GetItem() const;

// Applies buoyancy, a righting torque point and water damping to the listened bodies near the player that are in water.
// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00537F10 XB1.2.1 0x8228C890 PC1.2 0x00537E60 PC1.1 0x0052C7A0 PC1.0 0x0052CD10 XB1.0 ?.
void TESWaterListener::Update(float afTime)
{
    if (!bEnabled)
        return;

    fSplashTimer -= afTime;
    float fdistanceLODSquared = fSubmergedLODDistance.uValue.f;
    float fRange = fdistanceLODSquared * fdistanceLODSquared;
    fdistanceLODSquared = fRange * hkFactor;
    float fTopOffset = hkFactor * fSubmergedMaxWaterDistance.uValue.f;
    float* pPlayerPos = ((float*)&((TESObjectREFR*)pPlayer)->GetLocationOnReference());
    hkVector4 positionPlayer;
    positionPlayer(0) = pPlayerPos[0] * hkFactor;
    positionPlayer(1) = pPlayerPos[1] * hkFactor;
    positionPlayer(2) = hkFactor * pPlayerPos[2];

    NiTSimpleList<NiPointer<bhkEntity> >* plist = &Entities;
    while (plist && plist->GetItem())
    {
        bhkRigidBody* pb = (bhkRigidBody*)(bhkEntity*)plist->GetItem();
        hkRigidBody* phkBody = static_cast<hkRigidBody*>(pb->phkObject);
        if (phkBody && !phkBody->isFixedOrKeyframed())
        {
            hkVector4 kPos = phkBody->getTransform().getTranslation();
            hkVector4 kDelta;
            kDelta.setSub4(kPos, positionPlayer);
            float fDistSq = kDelta.lengthSquared3();
            if (fdistanceLODSquared < fDistSq)
            {
                if (pb->QFlags(bhkRigidBody::UNDERWATER) && phkBody->isActive())
                    pb->Deactivate();
                plist = plist->GetNext();
                continue;
            }

            float fwaterHeight;
            if (uiCellArrayWidth > 1)
            {
                NiPoint3 positionNI;
                HK2NI(&positionNI, &kPos);
                SInt32 ix = FastFloatToInt(positionNI.x);
                fwaterHeight = GetWaterHeight((ix >> 12) - iBaseCellNumberX, (FastFloatToInt(positionNI.y) >> 12) - iBaseCellNumberY);
            }
            else
                fwaterHeight = GetWaterHeight(0, 0);
            if (fwaterHeight + fTopOffset < (hkReal)kPos.getSimdAt(2))
            {
                plist = plist->GetNext();
                continue;
            }

            hkAabb abb;
            pb->GetAabb(abb);
            if (abb.m_min(2) <= fwaterHeight)
            {

                hkVector4 gravity = phkBody->getWorld()->getGravity();
                hkVector4 linVelocity = phkBody->getLinearVelocity();
                float fmass = phkBody->getRigidMotion()->getMass();
                float fheight = abb.m_max(2) - abb.m_min(2);
                float flowPoint = abb.m_min(2) + fheight * 0.25f;
                float fhighPoint = abb.m_min(2) + fheight * 0.85f;
                float fsubmergedPercent = (fwaterHeight - flowPoint) / (fhighPoint - flowPoint);
                if (fsubmergedPercent <= 0.0f)
                {
                    plist = plist->GetNext();
                    continue;
                }

                float fbuoyancy = TESHavokUtilities::GetTotalBuoyancy(pb);
                bool bdoVerticalDamping = true;
                if (fsubmergedPercent < g_fSubmergedMaxThreshold && fbuoyancy > 0.0f)
                {
                    if (fsubmergedPercent > g_fSubmergedHighThreshold)
                        fbuoyancy = g_fBuoyancyDeep;
                    else if (fsubmergedPercent > g_fSubmergedMidThreshold)
                        fbuoyancy = g_fBuoyancyMid;
                    else if (fsubmergedPercent > g_fSubmergedLowThreshold)
                        fbuoyancy = g_fBuoyancyShallow;
                    if (hkMath::fabs(linVelocity.getSimdAt(2)) < g_fBuoyancyMaxVertSpeed)
                        bdoVerticalDamping = false;
                }

                fbuoyancy = -fbuoyancy;
                hkVector4 waterForce;
                waterForce.setMul4(fbuoyancy * fmass, gravity);
                hkVector4 forceLocation;
                if (phkBody->getNumConstraints() == 0)
                {
                    hkAabb localAabb;
                    pb->GetAabbLocal(localAabb);
                    hkVector4 offset;
                    offset(0) = 0.0f;
                    offset(1) = 0.0f;
                    offset(2) = 0.0f;
                    offset(3) = 0.0f;
                    hkVector4 dimensions;
                    dimensions.setSub4(localAabb.m_max, localAabb.m_min);
                    int imajor = dimensions(0) < dimensions(1) ? (dimensions(1) < dimensions(2) ? 2 : 1) : (dimensions(0) < dimensions(2) ? 2 : 0);
                    int iminor = dimensions(0) > dimensions(1) ? (dimensions(1) > dimensions(2) ? 2 : 1) : (dimensions(0) > dimensions(2) ? 2 : 0);
                    float* pfMax = &dimensions(imajor);
                    if (*pfMax > dimensions(iminor) * 1.5f)
                    {
                        offset(iminor) = *pfMax / dimensions(iminor) * 0.1f * NiSign(fbuoyancy);
                        hkQuaternion rotate;
                        pb->GetRotation(rotate);
                        const hkReal fW = rotate.m_vec(3);
                        const hkReal fW2MinusOne = 2.0f * fW * fW - 1.0f;
                        forceLocation.setMul4(fW2MinusOne, offset);
                        hkVector4 kAxis = rotate.m_vec;
                        kAxis(3) = 0.0f;
                        hkReal fDot = 2.0f * kAxis.dot3(offset);
                        forceLocation.addMul4(fDot, kAxis);
                        hkVector4 kCross;
                        kCross.setCross(kAxis, offset);
                        forceLocation.addMul4(2.0f * fW, kCross);
                        forceLocation.add4(phkBody->getCenterOfMassInWorld());
                        hkDebugDisplay::getInstance().displayLine(phkBody->getCenterOfMassInWorld(), forceLocation, 0xFF7FFF00, 0);
                    }
                    else
                    {
                        forceLocation = phkBody->getCenterOfMassInWorld();
                    }
                }
                else
                {
                    forceLocation = phkBody->getCenterOfMassInWorld();
                }

                phkBody->applyForce(afTime, waterForce, forceLocation);
                hkVector4 antiGravity;
                antiGravity.setMul4(fmass * -1.0f, gravity);
                phkBody->applyForce(afTime, antiGravity);

                hkVector4 velocity = phkBody->getLinearVelocity();
                float fvelocityZ = velocity(2);
                velocity(2) = 0.0f;
                if (bdoVerticalDamping)
                    fvelocityZ = NiExp(fSubmergedLinearDampingV.uValue.f * -1.0f * afTime) * fvelocityZ;
                if (velocity.length3() > fSubmergedMaxSpeed.uValue.f)
                    velocity.mul4(NiExp(fSubmergedLinearDampingH.uValue.f * -1.0f * afTime));
                velocity(2) = fvelocityZ;
                phkBody->activate();
                phkBody->getRigidMotion()->setLinearVelocity(velocity);

                hkVector4 angVelocity;
                angVelocity.setMul4(NiExp(fSubmergedAngularDamping.uValue.f * -1.0f * afTime), phkBody->getAngularVelocity());
                phkBody->activate();
                phkBody->getRigidMotion()->setAngularVelocity(angVelocity);

                if (!pb->QFlags(bhkRigidBody::UNDERWATER))
                {
                    pb->SetFlags(bhkRigidBody::UNDERWATER, true);
                    PlaySplashSound(pb, fwaterHeight * 6.99904f);
                }
            }
            else
            {
                if (pb->QFlags(bhkRigidBody::UNDERWATER))
                    PlaySplashSound(pb, fwaterHeight * 6.99904f);
                pb->ClearFlags(bhkRigidBody::UNDERWATER);
            }
        }
        plist = plist->GetNext();
    }
}

// GLOBAL PC1.2.1 0x00A3B888 XB1.2.1 0x820BD59C PC1.2 0x00A3B92C PC1.1 0x00A0D050 PC1.0 0x009FC208 XB1.0 ?. Name src: inferred
extern const float g_fNoWaterHeight = -3.402823466e+38f;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x005388D0 XB1.2.1 ? PC1.2 F0x00537650 PC1.1 F0x0052D210 PC1.0 F0x0052D780 XB1.0 ?.
float TESWindListener::GetRandom(float afSize)
{
    int irnd = Random();
    float fres = (float)((irnd - 0x3FFF) / 16383.0);
    afSize = fres * afSize;
    return afSize;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <> NiPointer<bhkEntity> NiTSimpleList<NiPointer<bhkEntity> >::GetItem() const
{
    return m_item;
}

// FUNCTION PC1.2.1 F0x004CD260 XB1.2.1 ? PC1.2 F0x004CD2B0 PC1.1 F0x004C1DF0 PC1.0 F0x004C1C10 XB1.0 ?.
TESWindListener::~TESWindListener()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00537D40 XB1.2.1 0x8228D418 PC1.2 0x00537C60 PC1.1 0x0052C620 PC1.0 0x0052CB90 XB1.0 ?.
void TESWaterListener::RefreshExteriorWaterHeights()
{
    TESWaterListener* pwater = GetExteriorListener();
    pwater->fHighestWaterLevel = g_fNoWaterHeight;
    SInt32 iSizeX = pwater->uiCellArrayWidth;
    SInt32 iSizeY = pwater->uiCellArrayWidth;
    for (SInt32 x = 0; x < iSizeX; x++)
    {
        for (SInt32 y = 0; y < iSizeY; y++)
        {
            float fHeight = g_fNoWaterHeight;
            TESObjectCELL* pCell = tes->GetGridCell(x, y)->pCell;
            if (pCell && pCell->HasWater())
                fHeight = pCell->GetWaterHeight();
            pwater->SetWaterHeight(fHeight, x, y);
        }
    }
    TESObjectCELL* pCenter = tes->GetGridCell(0, 0)->pCell;
    if (pCenter)
    {
        pwater->iBaseCellNumberX = pCenter->GetDataX();
        pwater->iBaseCellNumberY = pCenter->GetDataY();
    }
    pwater->bEnabled = (pwater->fHighestWaterLevel != -3.402823466e+38F) ? true : false;
}

// FUNCTION PC1.2.1 0x00537820 XB1.2.1 0x82210748 PC1.2 0x00537740 PC1.1 0x004C1E50 PC1.0 0x004C1C70 XB1.0 ?.
void EmitbhkWaterListenerDtor(bhkWaterListener* apThis)
{
    apThis->bhkWaterListener::~bhkWaterListener();
}

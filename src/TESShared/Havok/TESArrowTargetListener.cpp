// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/TESArrowTargetListener.cpp).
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
#include "BSShader/BSShaderManager.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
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
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkTransform.h>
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
#include "BSHavok/bhkUtilFunctions.h"
#include "TESShared/GlobalFunc.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004C66F0 PC1.0 0x0052B0B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x005360F0 XB1.2.1 0x82289ED0 PC1.2 0x00535FE0 PC1.1 0x0052AB40 PC1.0 0x0052B090 XB1.0 ?.
TESArrowTargetListener::TESArrowTargetListener()
{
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

// GLOBAL PC1.2.1 0x00B36594 XB1.2.1 ? PC1.2 0x00B36594 PC1.1 0x00AF4F2C PC1.0 0x00ADC2C4 XB1.0 ?. Name src: OR PDB
BSSimpleList<ArrowTargetGroup*> TESArrowTargetListener::TargetList;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00535B10 XB1.2.1 0x82289F30 PC1.2 0x00535A20 PC1.1 0x0052A4F0 PC1.0 0x0052AA40 XB1.0 ?.
void TESArrowTargetListener::entityRemovedCallback(hkEntity* apEntity)
{
    if (TESArrowTargetListener::TargetList.IsEmpty())
        return;
    bhkRigidBody* pb = (bhkRigidBody*)NiObject::DynamicCast(&bhkRigidBody::ms_RTTI,
        (NiObject*)(apEntity ? apEntity->getUserData() : 0));
    if (!pb || !(pb->GetDynamicMass() > 0.0f))
        return;
    if (TESArrowTargetListener::TargetList.IsEmpty())
        return;
    BSSimpleList<ArrowTargetGroup*>* plast = &TESArrowTargetListener::TargetList;
    BSSimpleList<ArrowTargetGroup*>* pcurrent = &TESArrowTargetListener::TargetList;
    while (pcurrent)
    {
        if (pcurrent->IsEmpty())
            break;
        ArrowTargetGroup* pitem = pcurrent->m_item;
        if (!pitem || pitem->pBody != pb)
        {
            plast = pcurrent;
            pcurrent = pcurrent->m_pkNext;
        }
        else
        {
            TESArrowTargetListener::TargetList.Remove(pitem);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            bhkCollisionObject* pcol = bhkCollisionObject::Getbhk((hkRigidBody*)pb->GethkObject());
#else
            bhkCollisionObject* pcol = bhkCollisionObject::Getbhk((hkRigidBody*)pb->MarkRead());
#endif
            if (pcol)
            {
                NiAVObject* pav = pcol->GetTargetObject();
                if (pav)
                    ClearArrowsStuckTo(pav, true);
            }
            pcurrent = plast->m_pkNext;
        }
    }
}

extern SettingT<GameSettingCollection> fArrowFakeMass;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00535B10 XB1.2.1 ? PC1.2 F0x00535A20 PC1.1 F0x0052A4F0 PC1.0 F0x0052AA40 XB1.0 ?.
void TESArrowTargetListener::entityDeletedCallback(hkEntity* apEntity)
{
    if (TESArrowTargetListener::TargetList.IsEmpty())
        return;
    bhkRigidBody* pb = (bhkRigidBody*)NiObject::DynamicCast(&bhkRigidBody::ms_RTTI,
        (NiObject*)(apEntity ? apEntity->getUserData() : 0));
    if (!pb || !(pb->GetDynamicMass() > 0.0f))
        return;
    if (TESArrowTargetListener::TargetList.IsEmpty())
        return;
    BSSimpleList<ArrowTargetGroup*>* plast = &TESArrowTargetListener::TargetList;
    BSSimpleList<ArrowTargetGroup*>* pcurrent = &TESArrowTargetListener::TargetList;
    while (pcurrent)
    {
        if (pcurrent->IsEmpty())
            break;
        ArrowTargetGroup* pitem = pcurrent->m_item;
        if (!pitem || pitem->pBody != pb)
        {
            plast = pcurrent;
            pcurrent = pcurrent->m_pkNext;
        }
        else
        {
            TESArrowTargetListener::TargetList.Remove(pitem);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            bhkCollisionObject* pcol = bhkCollisionObject::Getbhk((hkRigidBody*)pb->GethkObject());
#else
            bhkCollisionObject* pcol = bhkCollisionObject::Getbhk((hkRigidBody*)pb->MarkRead());
#endif
            if (pcol)
            {
                NiAVObject* pav = pcol->GetTargetObject();
                if (pav)
                    ClearArrowsStuckTo(pav, true);
            }
            pcurrent = plast->m_pkNext;
        }
    }
}

// FUNCTION PC1.2.1 F0x004CD260 XB1.2.1 ? PC1.2 F0x004CD2B0 PC1.1 F0x004C1DF0 PC1.0 F0x004C1C10 XB1.0 ?.
TESArrowTargetListener::~TESArrowTargetListener()
{
}

// Moves the centre of mass of the body an arrow hit at a point towards that point by the fake arrow mass.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00535BE0 XB1.2.1 0x8228A078 PC1.2 0x00535AF0 PC1.1 0x0052A5C0 PC1.0 0x0052AB10 XB1.0 ?.
void TESArrowTargetListener::AddArrowTarget(hkVector4& aArrowCenterOfMassWorld, NiAVObject* apTargetObject)
{
    NiAVObject* pObject = apTargetObject;
    if (!pObject)
        return;
    bhkCollisionObject* pcol = bhkCollisionObject::GetbhkCollisionObject(pObject);
    if (!pcol)
        return;
    bhkRigidBody* ptargetBody = (bhkRigidBody*)pcol->GetWorldObject();
    if (!ptargetBody)
        return;
    ArrowTargetGroup* ptarget = 0;
    if (!TargetList.IsEmpty())
    {
        BSSimpleList<ArrowTargetGroup*>* pcurrent = &TargetList;
        while (pcurrent && !pcurrent->IsEmpty() && !ptarget)
        {
            ArrowTargetGroup* pitem = pcurrent->m_item;
            if (pitem && pitem->pBody == ptargetBody)
                ptarget = pitem;
            pcurrent = pcurrent->m_pkNext;
        }
    }
    if (!ptarget)
    {
        ptarget = new ArrowTargetGroup();
        ptarget->pBody = ptargetBody;
        ptarget->pObject = pObject;
        ptarget->fTotalMass = ptargetBody->GetDynamicMass();
        ptarget->iArrowCount = 0;
        TargetList.AddHead(ptarget);
    }
    float fMass = ptarget->fTotalMass;
    hkTransform arrowTransform;
    arrowTransform.getTranslation() = aArrowCenterOfMassWorld;
    arrowTransform.getRotation().set(hkQuaternionIdentity);
    hkTransform targetTransform;
    ptargetBody->GetTransform(targetTransform);
    hkTransform targetTransformInverse;
    targetTransformInverse.setInverse(targetTransform);
    hkTransform arrowTransformLocal;
    arrowTransformLocal.setMul(targetTransformInverse, arrowTransform);
    hkVector4 kWeighted;
    kWeighted.setMul4(fArrowFakeMass.uValue.f, arrowTransformLocal.getTranslation());
    hkVector4 oldCenterOfMass;
    ptargetBody->GetCenterOfMassLocal(oldCenterOfMass);
    float fInv = 1.0f / (fArrowFakeMass.uValue.f + fMass);
    oldCenterOfMass.mul4(fMass);
    hkVector4 kSum;
    kSum.setAdd4(oldCenterOfMass, kWeighted);
    hkVector4 newCenterOfMass;
    newCenterOfMass.setMul4(fInv, kSum);
    ((hkRigidBody*)ptargetBody->GethkObject())->setCenterOfMassLocal(newCenterOfMass);
    ((hkRigidBody*)ptargetBody->GethkObject())->activate();
    ptarget->fTotalMass = fArrowFakeMass.uValue.f + fMass;
    ptarget->iArrowCount++;
}

// Takes the fake mass of an arrow leaving a body back out of its centre of mass and gives the body a push along
// the shift, dropping the entry with its last arrow.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00535DD0 XB1.2.1 0x8228A328 PC1.2 0x00535CE0 PC1.1 0x0052A7A0 PC1.0 0x0052ACF0 XB1.0 ?.
void TESArrowTargetListener::RemoveArrowTarget(hkVector4& aArrowCenterOfMassWorld, NiAVObject* apTargetObject)
{
    NiAVObject* pObject = apTargetObject;
    ArrowTargetGroup* ptarget = 0;
    if (!TargetList.IsEmpty())
    {
        for (BSSimpleList<ArrowTargetGroup*>* pcurrent = &TargetList; pcurrent && !pcurrent->IsEmpty() && !ptarget; pcurrent = pcurrent->m_pkNext)
        {
            if (pcurrent->m_item && pcurrent->m_item->pObject == pObject)
                ptarget = pcurrent->m_item;
        }
    }
    if (!ptarget || !pObject)
        return;
    bhkCollisionObject* pcol = bhkCollisionObject::GetbhkCollisionObject(pObject);
    if (!pcol)
        return;
    bhkRigidBody* ptargetBody = (bhkRigidBody*)pcol->GetWorldObject();
    if (!ptargetBody)
        return;
    float fMass = ptarget->fTotalMass;
    hkTransform arrowTransform;
    arrowTransform.getTranslation() = aArrowCenterOfMassWorld;
    arrowTransform.getRotation().set(hkQuaternionIdentity);
    hkTransform targetTransformInverse;
    hkTransform targetTransform;
    ptargetBody->GetTransform(targetTransform);
    targetTransformInverse.setInverse(targetTransform);
    hkTransform arrowTransformLocal;
    arrowTransformLocal.setMul(targetTransformInverse, arrowTransform);
    hkVector4 kWeighted;
    kWeighted.setMul4(fArrowFakeMass.uValue.f, arrowTransformLocal.getTranslation());
    hkVector4 oldCenterOfMass;
    ptargetBody->GetCenterOfMassLocal(oldCenterOfMass);
    float fInv = 1.0f / (fMass - fArrowFakeMass.uValue.f);
    oldCenterOfMass.mul4(fMass);
    hkVector4 kDiff;
    kDiff.setSub4(oldCenterOfMass, kWeighted);
    hkVector4 newCenterOfMass;
    newCenterOfMass.setMul4(fInv, kDiff);
    ((hkRigidBody*)ptargetBody->GethkObject())->setCenterOfMassLocal(newCenterOfMass);
    hkVector4 kShift;
    kShift.setSub4(oldCenterOfMass, kWeighted);
    kShift.normalize3();
    kShift.mul4(1.5f);
    kShift.getQuad() = _mm_add_ps(kShift.getQuad(), ptargetBody->GetLinearVelocity().getQuad());
    hkRigidBody* pHk = (hkRigidBody*)ptargetBody->GethkObject();
    if (pHk)
    {
        ptargetBody->MarkWrite();
        pHk->setLinearVelocity(kShift);
        ptargetBody->MarkWrite();
    }
    ptarget->fTotalMass = fMass - fArrowFakeMass.uValue.f;
    if (--ptarget->iArrowCount <= 0)
    {
        operator delete(ptarget);
        TargetList.Remove(ptarget);
    }
}

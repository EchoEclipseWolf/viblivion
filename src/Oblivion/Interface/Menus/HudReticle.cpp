// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/HudReticle.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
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
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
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
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESGlobal.h"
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
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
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

class TESObjectREFR;
// GLOBAL PC1.2.1 0x00B14E90 XB1.2.1 ? PC1.2 0x00B14E90 PC1.1 0x00AFDF4C PC1.0 0x00AE47F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bHealthBarShowing;

// FUNCTION PC1.2.1 0x005A82A0 XB1.2.1 0x82315FF0 PC1.2 0x005A8140 PC1.1 0x0059A360 PC1.0 0x0059A520 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B3B350 XB1.2.1 0x82AF157C PC1.2 0x00B3B350 PC1.1 0x00AFC160 PC1.0 0x00AE2B60 XB1.0 ?. Name src: OR PDB
Tile* pCrossHair;
// GLOBAL PC1.2.1 0x00B3B354 XB1.2.1 ? PC1.2 0x00B3B354 PC1.1 0x00AFC164 PC1.0 0x00AE2B64 XB1.0 ?. Name src: OR PDB
Tile* pSneak;
// GLOBAL PC1.2.1 0x00B3B358 XB1.2.1 ? PC1.2 0x00B3B358 PC1.1 0x00AFC168 PC1.0 0x00AE2B68 XB1.0 ?. Name src: OR PDB
Tile* pEnemyHealth;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A8260 XB1.2.1 ? PC1.2 0x005A8100 PC1.1 0x0059AA40 PC1.0 0x0059AC00 XB1.0 ?.
Tile* HUDReticle::GetCrosshairTile()
{
    return pCrossHair;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A8270 XB1.2.1 ? PC1.2 0x005A8110 PC1.1 0x0059AA50 PC1.0 INLINEE XB1.0 ?.
Tile* HUDReticle::GetSneakTile()
{
    return pSneak;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A8280 XB1.2.1 ? PC1.2 0x005A8120 PC1.1 0x0059AA60 PC1.0 INLINEE XB1.0 ?.
Tile* HUDReticle::GetEnemyHealthTile()
{
    return pEnemyHealth;
}

// GLOBAL PC1.2.1 0x00B37120 XB1.2.1 ? PC1.2 0x00B37120 PC1.1 0x00AF61A0 PC1.0 0x00ADD328 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fEnemyHealthBarTimer;

// GLOBAL PC1.2.1 0x00B3B35C XB1.2.1 ? PC1.2 0x00B3B35C PC1.1 0x00AFC16C PC1.0 0x00AE2B6C XB1.0 ?. Name src: OR PDB
float fdisplaytimer;

// GLOBAL PC1.2.1 0x00B140C0 XB1.2.1 ? PC1.2 0x00B140C0 PC1.1 0x00AD4B70 PC1.0 0x00ABF580 XB1.0 ?. Name src: OR PDB
float fFadeEnemySpeed = 0.25f;

// GLOBAL PC1.2.1 0x00B3B362 XB1.2.1 ? PC1.2 0x00B3B362 PC1.1 0x00AFC17D PC1.0 0x00AE2B7D XB1.0 ?. Name src: OR PDB
bool HUDReticle::bWasFighting;

// GLOBAL PC1.2.1 0x00B3B364 XB1.2.1 ? PC1.2 0x00B3B364 PC1.1 0x00AFC174 PC1.0 0x00AE2B74 XB1.0 ?. Name src: OR PDB
Actor* HUDReticle::pCurrentEnemy;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A89A0 XB1.2.1 0x82315B18 PC1.2 0x005A8840 PC1.1 0x0059A830 PC1.0 0x0059A9F0 XB1.0 ?.
void HUDReticle::SetEnemyActor(Actor* target)
{
    if (bHealthBarShowing.uValue.b)
        return;
    if (target && target->IsDead(false))
        return;
    if (HUDReticle::pCurrentEnemy != target)
    {
        HUDReticle::pCurrentEnemy = target;
        if (target)
        {
            float ffull_health = target->GetActorBase(false)->GetActorValue(ActorValue::HEALTH);
            float fcurrent_health = ((Actor*)HUDReticle::pCurrentEnemy)->GetActorValue(ActorValue::HEALTH);
            Tile3D* p3dtile = dynamic_cast<Tile3D*>(pEnemyHealth);
            if (!p3dtile->IsPlaying())
            {
                p3dtile->PlaySequence(pEnemyHealth->GetString(Tile::eAnimation));
                if (!p3dtile->IsPlaying())
                    return;
            }
            float fend = p3dtile->GetCurrentSequence()->GetEndKeyTime();
            float fperhealth = 0.0f;
            if (ffull_health > 0.0f)
                fperhealth = fcurrent_health / ffull_health;
            float fchaseTime = fend - fperhealth * fend;
            if (fchaseTime > fend)
                fchaseTime = fend;
            Tile* enemyHealth = pEnemyHealth;
            ((Tile3D*)enemyHealth)->SetTime(fchaseTime);
            pEnemyHealth->AddFadeControl(Tile::eUser8, enemyHealth->GetFloat(Tile::eUser8), 255.0f, fFadeEnemySpeed);
            HUDReticle::bWasFighting = 1;
        }
    }
    fdisplaytimer = fEnemyHealthBarTimer.uValue.f;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A8B20 XB1.2.1 0x823BBF58 PC1.2 0x005A89C0 PC1.1 0x0059A9A0 PC1.0 0x0059AB60 XB1.0 ?.
void HUDReticle::SaveGame()
{
    float ftimer = 0.0f;
    if (pEnemyHealth && !bHealthBarShowing.uValue.b)
        ftimer = ((Tile3D*)pEnemyHealth)->GetTime();
    pSaveLoadGame->SaveGameData(&ftimer, 4);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A8B60 XB1.2.1 ? PC1.2 0x005A8A00 PC1.1 0x0059A9E0 PC1.0 0x0059ABA0 XB1.0 ?.
void HUDReticle::LoadGame()
{
    float ftimer;
    pSaveLoadGame->LoadGameData(&ftimer, 4);
    if (pEnemyHealth && !bHealthBarShowing.uValue.b)
        ((Tile3D*)pEnemyHealth)->SetTime(ftimer);
    HUDReticle::pCurrentEnemy = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A8BA0 XB1.2.1 ? PC1.2 0x005A8A40 PC1.1 0x0059AA20 PC1.0 0x0059ABE0 XB1.0 ?.
void HUDReticle::Revert()
{
    if (pEnemyHealth && !bHealthBarShowing.uValue.b)
        ((Tile3D*)pEnemyHealth)->SetTime(0.0f);
    HUDReticle::pCurrentEnemy = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A8BC0 XB1.2.1 0x82315D40 PC1.2 0x005A8A60 PC1.1 0x0059AE20 PC1.0 0x0059AFC0 XB1.0 ?.
void HUDReticle::SetTargetType(Interface::enumTargetType aeType)
{
    if (pCrossHair)
    {
        BSStringT<char> strFilename;
        pCrossHair->Set(Tile::eUser4, 1.0f);
        pCrossHair->Set(Tile::eUser4, 2.0f);
        pCrossHair->Set(Tile::eUser5, (float)aeType);
        pCrossHair->Set(Tile::eUser0, strFilename.m_data);
        pCrossHair->Set(Tile::eUser1, 1.0f);
    }
}

// GLOBAL PC1.2.1 0x00B3B361 XB1.2.1 ? PC1.2 0x00B3B361 PC1.1 0x00AFC17C PC1.0 0x00AE2B7C XB1.0 ?. Name src: OR PDB
bool HUDReticle::bWasSneaking;

// FUNCTION PC1.2.1 0x005A7FE0 XB1.2.1 ? PC1.2 0x005A7E80 PC1.1 0x0059A330 PC1.0 0x0059A4F0 XB1.0 ?.
HUDReticle::HUDReticle()
{
    bWasSneaking = false;
    bWasFighting = false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A8090 XB1.2.1 0x82314E00 PC1.2 0x005A7F30 PC1.1 0x0059A420 PC1.0 0x0059A5E0 XB1.0 ?.
void HUDReticle::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pCrossHair = apTile;
    else if (aiID == 3)
        pEnemyHealth = apTile;
    else if (aiID == 2)
        pSneak = apTile;
}

// Icon names of the activation reticle.
// INIT PC1.2.1 0x009FBF20 XB1.2.1 0x82A08428 PC1.2 0x009FBC40 PC1.1 0x009CBD70 PC1.0 0x009BBFC0 XB1.0 ?.
// DEST PC1.2.1 0x00A24B60 XB1.2.1 ? PC1.2 0x00A24880 PC1.1 0x009F9940 PC1.0 0x009E82C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B370 XB1.2.1 ? PC1.2 0x00B3B370 PC1.1 0x00AFC1B8 PC1.0 0x00AE2BB8 XB1.0 ?. Name src: OR PDB
BSStringT<char> strReticleIcons[12] =
{
    BSStringT<char>(""),
    BSStringT<char>("item_pickup"),
    BSStringT<char>("open_container"),
    BSStringT<char>("chair_sit"),
    BSStringT<char>("activate_pull_push"),
    BSStringT<char>("bed_sleep"),
    BSStringT<char>("book_scroll_read"),
    BSStringT<char>("npc_talk"),
    BSStringT<char>("open_door"),
    BSStringT<char>("horses"),
    BSStringT<char>("crown"),
    BSStringT<char>("vampire")
};

// GLOBAL PC1.2.1 0x00B140BC XB1.2.1 ? PC1.2 0x00B140BC PC1.1 0x00AD4B6C PC1.0 0x00ABF57C XB1.0 ?. Name src: OR PDB
float fFadeReticleSpeed = 0.25f;
// GLOBAL PC1.2.1 0x00B140C4 XB1.2.1 ? PC1.2 0x00B140C4 PC1.1 0x00AD4B74 PC1.0 0x00ABF584 XB1.0 ?. Name src: OR PDB
float fFadeSneakSpeed = 0.25f;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A8000 XB1.2.1 0x82314CB0 PC1.2 0x005A7EA0 PC1.1 0x0059A390 PC1.0 0x0059A550 XB1.0 ?.
Tile* HUDReticle::Create(Tile* apTile)
{
    if (apTile)
    {
        pCrossHair = Tile::SearchForTileByID(apTile, 1);
        pEnemyHealth = Tile::SearchForTileByID(apTile, 2);
        pSneak = Tile::SearchForTileByID(apTile, 3);
        if (pCrossHair && pEnemyHealth && pSneak)
        {
            fFadeReticleSpeed = pCrossHair->GetFloat(Tile::eUser3);
            fFadeEnemySpeed = pEnemyHealth->GetFloat(Tile::eUser9);
            fFadeSneakSpeed = pSneak->GetFloat(Tile::eUser9);
        }
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A8250 XB1.2.1 ? PC1.2 0x005A80F0 PC1.1 0x0059A990 PC1.0 0x0059AB50 XB1.0 ?.
UInt16 HUDReticle::GetSaveSize()
{
    return 4;
}

// GLOBAL PC1.2.1 0x00B140B8 XB1.2.1 ? PC1.2 0x00B140B8 PC1.1 0x00AD4B68 PC1.0 0x00ABF578 XB1.0 ?. Name src: OR PDB
float fsceenlevel = 200.0f;

// GLOBAL PC1.2.1 0x00B3B368 XB1.2.1 ? PC1.2 0x00B3B368 PC1.1 0x00AFC178 PC1.0 0x00AE2B78 XB1.0 ?. Name src: OR PDB
SInt32 HUDReticle::iDetectionLevel;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A80D0 XB1.2.1 0x823158C0 PC1.2 0x005A7F70 PC1.1 0x0059A6D0 PC1.0 0x0059A890 XB1.0 ?.
void HUDReticle::AlphaRecticleSneak()
{
    switch (g_processManager.GetHighestDetectionLevelForActor(pPlayer, false))
    {
    case DETECTION_LOST:
        fsceenlevel = 50.0f;
        pSneak->AddFadeControl(Tile::eUser8, pSneak->GetFloat(Tile::eUser8), fsceenlevel, fFadeSneakSpeed);
        HUDReticle::iDetectionLevel = 0;
        bWasSneaking = true;
        break;
    case DETECTION_UNSEEN:
        fsceenlevel = 50.0f;
        pSneak->AddFadeControl(Tile::eUser8, pSneak->GetFloat(Tile::eUser8), fsceenlevel, fFadeSneakSpeed);
        bWasSneaking = true;
        HUDReticle::iDetectionLevel = 1;
        break;
    case DETECTION_NOTICED:
        fsceenlevel = 50.0f;
        pSneak->AddFadeControl(Tile::eUser8, pSneak->GetFloat(Tile::eUser8), fsceenlevel, fFadeSneakSpeed);
        HUDReticle::iDetectionLevel = 2;
        bWasSneaking = true;
        break;
    case DETECTION_SEEN:
        fsceenlevel = 200.0f;
        pSneak->AddFadeControl(Tile::eUser8, pSneak->GetFloat(Tile::eUser8), fsceenlevel, fFadeSneakSpeed);
        HUDReticle::iDetectionLevel = 3;
        bWasSneaking = true;
        break;
    }
}

// GLOBAL PC1.2.1 0x00B13210 XB1.2.1 ? PC1.2 0x00B13210 PC1.1 0x00AFAA34 PC1.0 0x00AE14E4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bCrossHair;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A8710 XB1.2.1 0x82315460 PC1.2 0x005A85B0 PC1.1 0x0059A460 PC1.0 0x0059A620 XB1.0 ?.
void HUDReticle::ToggleReticle(SInt32 abForceSetTo)
{
    if (pCrossHair && pSneak)
    {
        if (Interface::GetTopMenuID() == 0x414)
        {
            pCrossHair->Set(Tile::eVisible, 1.0f);
            pSneak->Set(Tile::eVisible, 1.0f);
            pEnemyHealth->Set(Tile::eVisible, 1.0f);
        }
        else
        {
            pCrossHair->Set(Tile::eVisible, (float)((bCrossHair.uValue.b != 0) + 1));
            pSneak->Set(Tile::eVisible, 2.0f);
            pEnemyHealth->Set(Tile::eVisible, 2.0f);
        }
        bool bis_visible = pCrossHair->GetFadeEndFor(Tile::eUser2) == 255.0f;
        bool bshow;
        if (abForceSetTo == 2)
            bshow = bis_visible;
        else
            bshow = abForceSetTo > 0;
        if (!bis_visible)
        {
            if (bshow && !pPlayer->GetControlsDisabled())
            {
            if (pPlayer->IsSneaking())
            {
                pSneak->AddFadeControl(Tile::eUser8, pSneak->GetFloat(Tile::eUser8), fsceenlevel, fFadeSneakSpeed);
                bWasSneaking = true;
            }
            else
            {
                pSneak->AddFadeControl(Tile::eUser8, pSneak->GetFloat(Tile::eUser8), 0.0f, fFadeSneakSpeed);
                bWasSneaking = false;
            }
            if (bCrossHair.uValue.b)
                pCrossHair->AddFadeControl(Tile::eUser2, pCrossHair->GetFloat(Tile::eUser2), 255.0f, fFadeReticleSpeed);
            }
        }
        else if (!bshow)
        {
                if (bCrossHair.uValue.b)
                    pCrossHair->AddFadeControl(Tile::eUser2, pCrossHair->GetFloat(Tile::eUser2), 0.0f, fFadeReticleSpeed);
                pSneak->AddFadeControl(Tile::eUser8, pSneak->GetFloat(Tile::eUser8), 0.0f, fFadeSneakSpeed);
                bWasSneaking = true;
                if (pEnemyHealth && !bHealthBarShowing.uValue.b)
                    pEnemyHealth->AddFadeControl(Tile::eUser8, pEnemyHealth->GetFloat(Tile::eUser8), 0.0f, fFadeEnemySpeed);
        }
    }
}

// GLOBAL PC1.2.1 0x00B13238 XB1.2.1 ? PC1.2 0x00B13238 PC1.1 0x00AFAA20 PC1.0 0x00AE14D0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisableDynamicCrosshair;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A8C90 XB1.2.1 0x82315E50 PC1.2 0x005A8B30 PC1.1 0x0059AEE0 PC1.0 0x0059B080 XB1.0 ?.
void HUDReticle::SetTargetType(TESObjectREFR* apObject)
{
    if (bDisableDynamicCrosshair.uValue.b || !apObject)
    {
        SetTargetType(Interface::eNone);
        return;
    }
    TESObjectREFR* pRef = apObject;
    Actor* pactor;
    SInt32 etarget = pRef->GetTargetType();
    pactor = pRef->GetObjectReference()->GetFormType() == NPC__ID ? (Actor*)pRef : 0;
    if ((etarget == 7 || etarget == 10) && (pPlayer->IsinDialogue() || (pactor && pactor->IsInCombat(true)))
        || (etarget == 1 && pactor && (pactor->IsInCombat(etarget) || pactor->GetCurrentAIProcess()->GetPickpocketed())))
    {
        SetTargetType(Interface::eNone);
        return;
    }
    SetTargetType((Interface::enumTargetType)etarget);
    if (pCrossHair && etarget != 7 && etarget != 0 && pRef->IsCrimeToActivate() && !dynamic_cast<ArrowProjectile*>(pRef))
        pCrossHair->Set(Tile::eUser1, 2.0f);
}

extern void (Error)(const char* format, ...);

class NiAVObject;
class TESObjectREFR;

#include "TESShared/BSTimer.h"
#include "TESShared/GlobalFunc.h"
// GLOBAL PC1.2.1 0x00B3B360 XB1.2.1 ? PC1.2 0x00B3B360 PC1.1 0x00AFC170 PC1.0 0x00AE2B70 XB1.0 ?. Name src: OR PDB
bool bpop;
extern SettingT<INISettingCollection> bHealthBarShowing;

void DetachLoadedCellTrees(bool abNearOnly, float afNear, float afFar);
void (Error)(const char* format, ...);
// GLOBAL PC1.2.1 0x00B32B01 XB1.2.1 ? PC1.2 0x00B32B01 PC1.1 0x00000169 PC1.0 0x00000169 XB1.0 ?. Name src: inferred
UInt8 g_bFirstMemoryProblem;

NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

// Fades the sneak eye for the sneaking player and slides the enemy health bar towards the target's health, fading
// it in while its timer runs and out when the target dies, is cleared, or a menu is open.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A82D0 XB1.2.1 0x82314E48 PC1.2 0x005A8170 PC1.1 0x0059AA70 PC1.0 0x0059AC10 XB1.0 ?.
void HUDReticle::Idle()
{
    if (pCrossHair && pSneak)
    {
        if (pPlayer->IsSneaking() && !Interface::GetMenuMode())
        {
            if (pPlayer->Is3rdPerson())
                pCrossHair->AddFadeControl(Tile::eUser2, pCrossHair->GetFloat(Tile::eUser2), 0.0f, fFadeReticleSpeed);
            else
                pCrossHair->AddFadeControl(Tile::eUser2, pCrossHair->GetFloat(Tile::eUser2), 255.0f, fFadeReticleSpeed);
            pSneak->AddFadeControl(Tile::eUser8, pSneak->GetFloat(Tile::eUser8), fsceenlevel, fFadeSneakSpeed);
            HUDReticle::bWasSneaking = true;
            HUDReticle::AlphaRecticleSneak();
        }
        else if (HUDReticle::bWasSneaking)
        {
            pSneak->AddFadeControl(Tile::eUser8, pSneak->GetFloat(Tile::eUser8), 0.0f, fFadeSneakSpeed);
            HUDReticle::bWasSneaking = false;
        }
    }
    if (!pEnemyHealth || bHealthBarShowing.uValue.b)
        return;
    bool bShown = false;
    if (!Interface::GetMenuMode())
    {
        float fOffset = ((Tile3D*)pEnemyHealth)->GetTime();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        if (fOffset < 0.0f)
            fOffset = 0.0f;
#endif
        if (HUDReticle::pCurrentEnemy && HUDReticle::pCurrentEnemy->IsDead(false))
        {
            pEnemyHealth->AddFadeControl(Tile::eUser8, pEnemyHealth->GetFloat(Tile::eUser8), 0.0f, fFadeEnemySpeed);
            HUDReticle::bWasFighting = false;
        }
        if (!HUDReticle::pCurrentEnemy)
        {
            pEnemyHealth->AddFadeControl(Tile::eUser8, pEnemyHealth->GetFloat(Tile::eUser8), 0.0f, fFadeEnemySpeed);
            HUDReticle::bWasFighting = false;
        }
        if (HUDReticle::pCurrentEnemy)
        {
            float fModifier = ((Actor*)HUDReticle::pCurrentEnemy)->GetCurrentAIProcess() ? ((Actor*)HUDReticle::pCurrentEnemy)->GetCurrentAIProcess()->GetMagicModifier(ActorValue::HEALTH) : 0.0f;
            float fMax = ((Actor*)HUDReticle::pCurrentEnemy)->GetBaseActorFloatValue(ActorValue::HEALTH) + fModifier;
            float fHealth = ((Actor*)HUDReticle::pCurrentEnemy)->GetActorFloatValue(ActorValue::HEALTH);
            if (fHealth < fMax)
            {
                NiControllerSequence* pModel = dynamic_cast<Tile3D*>(pEnemyHealth)->GetCurrentSequence();
                if (!pModel)
                    return;
                float fWidth = (float)(pModel->GetEndKeyTime() * 0.45f);
                float fRatio = fHealth / fMax;
                float fTarget = fWidth - fRatio * fWidth;
                if (fTarget > fWidth)
                    fTarget = fWidth;
                if (!bpop)
                {
                    if (fTarget > fOffset)
                    {
                        fOffset = fOffset + appTimer.GetSeconds();
                        if (fOffset > fTarget)
                            fOffset = fTarget;
                    }
                    else if (fTarget < fOffset)
                    {
                        fOffset = fOffset - appTimer.GetSeconds();
                        if (fOffset < fTarget)
                            fOffset = fTarget;
                    }
                }
                else
                {
                    bpop = false;
                    fOffset = 0.0f;
                }
                ((Tile3D*)pEnemyHealth)->SetTime(fOffset);
                fdisplaytimer = fdisplaytimer - appTimer.GetSeconds();
                bShown = fdisplaytimer > 0.0f && !HUDReticle::pCurrentEnemy->IsDead(false);
                if (bShown)
                {
                    pEnemyHealth->AddFadeControl(Tile::eUser8, pEnemyHealth->GetFloat(Tile::eUser8), 255.0f, fFadeEnemySpeed);
                    HUDReticle::bWasFighting = true;
                }
            }
        }
    }
    if ((Interface::GetMenuMode() || !bShown) && !bHealthBarShowing.uValue.b)
    {
        pEnemyHealth->AddFadeControl(Tile::eUser8, pEnemyHealth->GetFloat(Tile::eUser8), 0.0f, fFadeEnemySpeed);
        HUDReticle::bWasFighting = false;
    }
}


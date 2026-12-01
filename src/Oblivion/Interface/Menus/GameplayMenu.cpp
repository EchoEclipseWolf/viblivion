// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/GameplayMenu.cpp).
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
#include <hkdynamics/Phantom/hkShapePhantom.h>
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
#include "Oblivion/Interface/Menus/GameplayMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#ifdef XENON
#include "Oblivion/Misc/XNotifyListener.h"
#endif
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
#ifdef XENON
#include "Oblivion/Misc/XGamerProfile.h"
#endif
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
extern SettingT<GameSettingCollection> sOnButtonText;
extern SettingT<GameSettingCollection> sOffButtonText;

// FUNCTION PC1.2.1 0x005A3430 XB1.2.1 0x8230DFE0 PC1.2 0x005A32E0 PC1.1 0x00595CB0 PC1.0 0x00595EB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005A3310 XB1.2.1 ? PC1.2 0x005A31C0 PC1.1 0x00595A10 PC1.0 0x00595C10 XB1.0 ?.
GameplayMenu::GameplayMenu()
{
    pReturnButton = 0;
    pSaveTravelButton = 0;
    pSaveWaitButton = 0;
    pSaveRestButton = 0;
    pCrossHairButton = 0;
    pDialogueSubtitlesButton = 0;
    pGeneralSubtitlesButton = 0;
    pDifficultyScrollBarMarker = 0;
    pDifficultyScrollBar = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A3460 XB1.2.1 0x8230E048 PC1.2 0x005A3310 PC1.1 0x00595A60 PC1.0 0x00595C60 XB1.0 ?.
void GameplayMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 2)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorX();
        float fmarker = ((float)v - pDifficultyScrollBar->GetRealX()) / pDifficultyScrollBarMarker->GetFloat(Tile::eUser8);
        fmarker = RoundToMultiple(fmarker, pDifficultyScrollBar->GetFloat(Tile::eUser3));
        pDifficultyScrollBarMarker->Set(Tile::eUser9, -1000000000.0f);
        pDifficultyScrollBarMarker->Set(Tile::eUser9, fmarker);
        pDifficultyScrollBarMarker->Set(Tile::eUser9, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A3380 XB1.2.1 0x8230E718 PC1.2 0x005A3230 PC1.1 0x00595BB0 PC1.0 0x00595DB0 XB1.0 ?.
void GameplayMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 0xA:
        pReturnButton = apTile;
        break;
    case 0x1:
        pDifficultyScrollBar = apTile;
        break;
    case 0x2:
        pDifficultyScrollBarMarker = apTile;
        break;
    case 0x3:
        pGeneralSubtitlesButton = apTile;
        break;
    case 0x4:
        pDialogueSubtitlesButton = apTile;
        break;
    case 0x5:
        pCrossHairButton = apTile;
        break;
    case 0x6:
        pSaveRestButton = apTile;
        break;
    case 0x7:
        pSaveWaitButton = apTile;
        break;
    case 0x8:
        pSaveTravelButton = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A3B90 XB1.2.1 0x8230EC50 PC1.2 0x005A3A40 PC1.1 0x00595C50 PC1.0 0x00595E50 XB1.0 ?.
void GameplayMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 10)
        pReturnButton->Set(Tile::eAlpha, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A3BB0 XB1.2.1 0x8230EC98 PC1.2 0x005A3A60 PC1.1 0x00595C80 PC1.0 0x00595E80 XB1.0 ?.
void GameplayMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 10)
        pReturnButton->Set(Tile::eAlpha, 255.0f);
}

// The INI settings.
// Gameplay INI settings.
// GLOBAL PC1.2.1 0x00B14EB0 XB1.2.1 ? PC1.2 0x00B14EB0 PC1.1 0x00AFDF44 PC1.0 0x00AE47EC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDifficulty;
// GLOBAL PC1.2.1 0x00B13200 XB1.2.1 0x82A74C04 PC1.2 0x00B13200 PC1.1 0x00AFA9F8 PC1.0 0x00AE14A8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDialogueSubtitles;
// GLOBAL PC1.2.1 0x00B13210 XB1.2.1 ? PC1.2 0x00B13210 PC1.1 0x00AFAA34 PC1.0 0x00AE14E4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bCrossHair;
// GLOBAL PC1.2.1 0x00B13218 XB1.2.1 ? PC1.2 0x00B13218 PC1.1 0x00AFAA08 PC1.0 0x00AE14B8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bSaveOnRest;
// GLOBAL PC1.2.1 0x00B13220 XB1.2.1 ? PC1.2 0x00B13220 PC1.1 0x00AFA9CC PC1.0 0x00AE147C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bSaveOnWait;
// GLOBAL PC1.2.1 0x00B13228 XB1.2.1 ? PC1.2 0x00B13228 PC1.1 0x00AFA9E0 PC1.0 0x00AE1490 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bSaveOnTravel;
// Difficulty slider range.
// GLOBAL PC1.2.1 0x00B37B70 XB1.2.1 ? PC1.2 0x00B37B70 PC1.1 0x00AF6D90 PC1.0 0x00ADDD78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDifficultyMinValue;
// GLOBAL PC1.2.1 0x00B37B80 XB1.2.1 ? PC1.2 0x00B37B80 PC1.1 0x00AF69FC PC1.0 0x00ADD868 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDifficultyDefaultValue;
// Inlined accessors.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline INISettingCollection* GameplayMenu_INI() { return &SettingT<INISettingCollection>::stCollection; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline Setting& GameplayMenu_Setting13208() { return bGeneralSubtitles; }

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A3860 XB1.2.1 0x8230E7B0 PC1.2 0x005A3710 PC1.1 0x00595F70 PC1.0 0x00596170 XB1.0 ?.
void GameplayMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    switch (aiID)
    {
    case 10:
    {
        float foldDiff = pPlayer->GetDifficultyLevel();
        float fnewDiff = pDifficultyScrollBar->GetFloat(Tile::eUser7);
#ifdef XENON // the Xbox keeps the difficulty in the gamer profile, not the INI
        if (foldDiff != fnewDiff)
            XGamerProfile::Instance()->bSettingsChanged = true;
#else
        if (foldDiff != fnewDiff)
        {
            fDifficulty.uValue.f = fnewDiff;
            GameplayMenu_INI()->WriteSetting(fDifficulty);
        }
#endif
        pPlayer->SetDifficultyLevel(fnewDiff);
        Close();
        OptionsMenu::Show();
        break;
    }
    case 3:
#ifdef XENON
        XGamerProfile::Instance()->bSettingsChanged = true;
#endif
        GameplayMenu_Setting13208().uValue.b = !GameplayMenu_Setting13208().uValue.b;
        SetOnOffText(apTarget, GameplayMenu_Setting13208().uValue.b);
        GameplayMenu_INI()->WriteSetting(GameplayMenu_Setting13208());
        break;
    case 4:
#ifdef XENON
        XGamerProfile::Instance()->bSettingsChanged = true;
#endif
        bDialogueSubtitles.uValue.b = !bDialogueSubtitles.uValue.b;
        SetOnOffText(apTarget, bDialogueSubtitles.uValue.b);
        GameplayMenu_INI()->WriteSetting(bDialogueSubtitles);
        break;
    case 5:
#ifdef XENON
        XGamerProfile::Instance()->bSettingsChanged = true;
#endif
        bCrossHair.uValue.b = !bCrossHair.uValue.b;
        SetOnOffText(apTarget, bCrossHair.uValue.b);
        GameplayMenu_INI()->WriteSetting(bCrossHair);
        break;
    case 6:
#ifdef XENON
        XGamerProfile::Instance()->bSettingsChanged = true;
#endif
        bSaveOnRest.uValue.b = !bSaveOnRest.uValue.b;
        SetOnOffText(apTarget, bSaveOnRest.uValue.b);
        GameplayMenu_INI()->WriteSetting(bSaveOnRest);
        break;
    case 7:
#ifdef XENON
        XGamerProfile::Instance()->bSettingsChanged = true;
#endif
        bSaveOnWait.uValue.b = !bSaveOnWait.uValue.b;
        SetOnOffText(apTarget, bSaveOnWait.uValue.b);
        GameplayMenu_INI()->WriteSetting(bSaveOnWait);
        break;
    case 8:
#ifdef XENON
        XGamerProfile::Instance()->bSettingsChanged = true;
#endif
        bSaveOnTravel.uValue.b = !bSaveOnTravel.uValue.b;
        SetOnOffText(apTarget, bSaveOnTravel.uValue.b);
        GameplayMenu_INI()->WriteSetting(bSaveOnTravel);
        break;
    case 9:
#ifdef XENON
        XGamerProfile::Instance()->bSettingsChanged = true;
#endif
        pDifficultyScrollBar->Set(Tile::eUser5, -99999.0f);
        pDifficultyScrollBar->Set(Tile::eUser5, fDifficultyDefaultValue.uValue.f - fDifficultyMinValue.uValue.f);
        pDifficultyScrollBar->Set(Tile::eUser5, 0.0f);
#ifdef XENON // general subtitles default off on the Xbox
        GameplayMenu_Setting13208().uValue.b = 0;
        SetOnOffText(pGeneralSubtitlesButton, false);
#else
        GameplayMenu_Setting13208().uValue.b = 1;
        SetOnOffText(pGeneralSubtitlesButton, true);
#endif
        bDialogueSubtitles.uValue.b = 1;
        SetOnOffText(pDialogueSubtitlesButton, true);
        bCrossHair.uValue.b = 1;
        SetOnOffText(pCrossHairButton, true);
        bSaveOnRest.uValue.b = 1;
        SetOnOffText(pSaveRestButton, true);
        bSaveOnWait.uValue.b = 1;
        SetOnOffText(pSaveWaitButton, true);
        bSaveOnTravel.uValue.b = 1;
        SetOnOffText(pSaveTravelButton, true);
        GameplayMenu_INI()->WriteSetting(GameplayMenu_Setting13208());
        GameplayMenu_INI()->WriteSetting(bDialogueSubtitles);
        GameplayMenu_INI()->WriteSetting(bCrossHair);
        GameplayMenu_INI()->WriteSetting(bSaveOnRest);
        GameplayMenu_INI()->WriteSetting(bSaveOnWait);
        GameplayMenu_INI()->WriteSetting(bSaveOnTravel);
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A3810 XB1.2.1 0x8230E688 PC1.2 0x005A36C0 PC1.1 0x00595B20 PC1.0 0x00595D20 XB1.0 ?.
void GameplayMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eGameplayMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
        {
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

extern SettingT<GameSettingCollection> fDifficultyMaxValue;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A3540 XB1.2.1 0x8230E1C8 PC1.2 0x005A33F0 PC1.1 0x00595CD0 PC1.0 0x00595ED0 XB1.0 ?.
bool GameplayMenu::Create()
{
    Tile* pOld = (Tile*)Tile::GetMenuByClass(Interface::eGameplayMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
    Tile* pTile = pManager->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Options\\gameplay_menu.xml");
    Menu* pBase = pTile->GetMenu();
    if (!pBase)
        return false;
    if (pBase->GetClass() == 0x3FC)
    {
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        GameplayMenu* pMenu = dynamic_cast<GameplayMenu*>(pBase);
        if (!pMenu->IsWellFormedMenu())
        {
            Warning("Gameplay Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        float fRange = fDifficultyMaxValue.uValue.f - fDifficultyMinValue.uValue.f;
        pMenu->pDifficultyScrollBar->Set(Tile::eUser1, fDifficultyMinValue.uValue.f);
        pMenu->pDifficultyScrollBar->Set(Tile::eUser2, fDifficultyMaxValue.uValue.f);
        pMenu->pDifficultyScrollBar->Set(Tile::eUser3, (float)(fRange / 100.0f));
        pMenu->pDifficultyScrollBar->Set(Tile::eUser4, (float)(fRange * 0.25f));
        pMenu->pDifficultyScrollBar->Set(Tile::eUser5, pPlayer->GetDifficultyLevel());
        pMenu->pDifficultyScrollBar->Set(Tile::eUser5, 0.0f);
        if (bDialogueSubtitles.uValue.b)
            pMenu->pDialogueSubtitlesButton->Set(Tile::eString, sOnButtonText.uValue.str);
        else
            pMenu->pDialogueSubtitlesButton->Set(Tile::eString, sOffButtonText.uValue.str);
        if (GameplayMenu_Setting13208().uValue.b)
            pMenu->pGeneralSubtitlesButton->Set(Tile::eString, sOnButtonText.uValue.str);
        else
            pMenu->pGeneralSubtitlesButton->Set(Tile::eString, sOffButtonText.uValue.str);
        if (bCrossHair.uValue.b)
            pMenu->pCrossHairButton->Set(Tile::eString, sOnButtonText.uValue.str);
        else
            pMenu->pCrossHairButton->Set(Tile::eString, sOffButtonText.uValue.str);
        if (bSaveOnRest.uValue.b)
            pMenu->pSaveRestButton->Set(Tile::eString, sOnButtonText.uValue.str);
        else
            pMenu->pSaveRestButton->Set(Tile::eString, sOffButtonText.uValue.str);
        if (bSaveOnWait.uValue.b)
            pMenu->pSaveWaitButton->Set(Tile::eString, sOnButtonText.uValue.str);
        else
            pMenu->pSaveWaitButton->Set(Tile::eString, sOffButtonText.uValue.str);
        if (bSaveOnTravel.uValue.b)
            pMenu->pSaveTravelButton->Set(Tile::eString, sOnButtonText.uValue.str);
        else
            pMenu->pSaveTravelButton->Set(Tile::eString, sOffButtonText.uValue.str);
        pBase->PrepForVisibility(0);
        return true;
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A3340 XB1.2.1 ? PC1.2 0x005A31F0 PC1.1 0x00595B60 PC1.0 0x00595D60 XB1.0 ?.
bool GameplayMenu::IsWellFormedMenu()
{
    return pDifficultyScrollBar && pDifficultyScrollBarMarker && pGeneralSubtitlesButton && pDialogueSubtitlesButton
        && pCrossHairButton && pSaveRestButton && pSaveWaitButton && pSaveTravelButton && pReturnButton;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetDifficultyLevel(float a)
{
    fDifficultyLevel = a;
}

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8230ECE0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void GameplayMenu::DoIdle()
{
    XNotifyListener* pListener = XNotifyListener::Instance();
    bool bClose = pListener->bSaveDeviceChanged;
    pListener->bSaveDeviceChanged = false;
    if (bClose)
    {
        Close();
        OptionsMenu::Show();
    }
}
#endif

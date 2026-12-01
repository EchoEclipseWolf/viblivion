// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TileText.cpp).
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
#include "BSShared/BSArchive.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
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
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Interface/TileText.h"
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
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSScissorTriShape.h"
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
#include "TESShared/Settings/XGameSetting.h"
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
#include "TESShared/MenuGameSettings.h"

// FUNCTION PC1.2.1 0x0058FD90 XB1.2.1 ? PC1.2 0x0058FCF0 PC1.1 0x00582DB0 PC1.0 0x00583080 XB1.0 ?.
TileText::TileText(Tile* apParent)
{
    if (apParent)
        SetParent(apParent, 0);
    bIsHyper = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058FEC0 XB1.2.1 ? PC1.2 0x0058FE20 PC1.1 0x00582E60 PC1.0 0x00583130 XB1.0 ?.
Tile* TileText::BuildTile(Tile* apParent)
{
    return new TileText(0);
}

// FUNCTION PC1.2.1 0x0058FF30 XB1.2.1 0x822F0FE0 PC1.2 0x0058FE90 PC1.1 0x00582EC0 PC1.0 0x00583190 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00592250 XB1.2.1 0x822F3B88 PC1.2 0x005921C0 PC1.1 0x005851B0 PC1.0 0x00585360 XB1.0 ?.
void TileText::Init(Tile* apParent, const char* apName, Tile* apReplacedTile)
{
    Tile::Init(apParent, apName, apReplacedTile);
    Set(Tile::eString, " ");
    Set(Tile::eRed, 117.0f);
    Set(Tile::eGreen, 59.0f);
    Set(Tile::eBlue, 33.0f);
    Set(Tile::eAlpha, 255.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00592390 XB1.2.1 0x822F3C58 PC1.2 0x00592300 PC1.1 0x005852D0 PC1.0 0x00585480 XB1.0 ?.
NiNode* TileText::MakeNode()
{
    NiNode* apParent = GetParentModel();
    float fx = GetFloat(Tile::eX);
    float fy = -GetFloat(Tile::eY);
    SInt32 iwidth = (SInt32)GetFloat(Tile::eWrapWidth);
    SInt32 iheight = (SInt32)GetFloat(Tile::eWrapLimit);
    SInt32 ilines = (SInt32)GetFloat(Tile::eWrapLines);
    SInt32 ijust = (SInt32)GetFloat(Tile::eJustify);
    float fontValue = GetFloat(Tile::eFont) > 1 ? GetFloat(Tile::eFont) : 1.0f;
    SInt32 ifont = (SInt32)(fontValue - 1.0f);
    FontManager* pfontManager = FontManager::Instance();
    Font* pfont = pfontManager->GetFont(ifont);
    SInt32 ipage_num = (SInt32)GetFloat(Tile::ePageNum);
    bool bishtml = GetFloat(Tile::eIsHTML) > 0;
    float fred = IsFloat(Tile::eRed) ? GetFloat(Tile::eRed) : 0.0f;
    float fgreen = IsFloat(Tile::eGreen) ? GetFloat(Tile::eGreen) : 0.0f;
    float fblue = IsFloat(Tile::eBlue) ? GetFloat(Tile::eBlue) : 0.0f;
    float falpha = IsFloat(Tile::eAlpha) ? GetFloat(Tile::eAlpha) : 255.0f;
    NiColorA xColor(fred != 0.0f ? fred / 255.0f : 0.0f, fgreen != 0.0f ? fgreen / 255.0f : 0.0f,
        fblue != 0.0f ? fblue / 255.0f : 0.0f, falpha != 0.0f ? falpha / 255.0f : 0.0f);
    BSStringT<char> xtext(" ");
    if (GetString(Tile::eString) && *GetString(Tile::eString))
        xtext = GetString(Tile::eString);
    else
        xtext.SPrintF("%0.f", GetFloat(Tile::eString));
    if (iwidth < 1)
        iwidth = (SInt32)InterfaceManager::GetScreenWidth();
    if (ilines < 1)
        ilines = 0x7FFFFFFF;
    if (bishtml || FontManager::Instance()->bUseNewFonts)
    {
        pModel = new NiNode(0);
        FontManager::TextData xTextData;
        xTextData.iDefaultFont = ifont;
        xTextData.iWidth = iwidth ? iwidth : 0x7FFFFFFF;
        xTextData.iJustification = ijust;
        xTextData.xColor = xColor;
        xTextData.iHeight = iheight ? iheight : 0x7FFFFFFF;
        xTextData.iPageNum = ipage_num;
        xTextData.iLines = ilines;
        xTextData.bIsHypertext = bishtml;
        if (!FontManager::Instance()->CreateText(xtext, xTextData, pModel))
            return 0;
        iwidth = xTextData.GetWidth();
        iheight = xTextData.GetHeight();
        Set(Tile::ePageCount, (float)xTextData.iNumPages);
        bIsHyper = xTextData.bIsHypertext;
    }
    else
    {
        pModel = new NiNode(0);
        NiAVObject* pshape = pfont->CreateText(xtext, iwidth, iheight, 0, ilines, ijust, 10, xColor, 1);
        SetTextOffset(pshape->GetTranslate());
        float depth = (float)(GetFloat(Tile::eDepth) * -0.00800000037997961f);
        NiPoint3 translate;
        translate.x = fx;
        translate.y = depth;
        translate.z = fy;
        pshape->SetTranslate(translate);
        pModel->AttachChild(pshape, false);
    }
    Set(Tile::eWidth, (float)iwidth);
    Set(Tile::eHeight, (float)iheight);
    bfNeedsUpdate |= 1;
    if (GetFloat(Tile::eClips) == 2.0f)
        bfNeedsUpdate |= 0x200;
    if (!apParent)
        apParent = InterfaceManager::Instance(false, true)->GetInterfaceRoot();
    apParent->AttachChild(pModel, true);
    pModel->SetAppCulled(GetFloat(Tile::eVisible) == 1.0f);
    pModel->UpdateEffects();
    pModel->UpdateProperties();
    InterfaceManager::Instance(false, true)->bNeedToUpdate = 1;
    pModel->AddExtraData(new Extra(this, pModel));
    return pModel;
}

// FUNCTION PC1.2.1 0x0058FE50 XB1.2.1 ? PC1.2 0x0058FDB0 PC1.1 0x00582EE0 PC1.0 0x005831B0 XB1.0 ?.
TileText::~TileText()
{
    if (!bReleased)
        Release();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005922E0 XB1.2.1 0x822F47B8 PC1.2 0x00592250 PC1.1 0x00585230 PC1.0 0x005853E0 XB1.0 ?.
Tile* TileText::PostParse(SInt32 aiTrait, float afValue, const char* axString)
{
    if (aiTrait == 0xFDE)
    {
        if ((!GetString(Tile::eString) && axString)
            || (GetString(Tile::eString) && !_mbscmp((const unsigned char*)axString, (const unsigned char*)GetString(Tile::eString))))
        {
            bfNeedsUpdate |= 2;
            return this;
        }
    }
    else if (aiTrait == 0xFD1)
    {
        if (afValue != GetFloat(Tile::eJustify))
        {
            bfNeedsUpdate |= 2;
            return this;
        }
    }
    return 0;
}

// FUNCTION PC1.2.1 0x005738C0 XB1.2.1 ? PC1.2 0x005737E0 PC1.1 0x00566DA0 PC1.0 0x00566F80 XB1.0 ?.
template class NiTListBase<DFALL<FontManager::CharData *>,FontManager::CharData *>;

// FUNCTION PC1.2.1 0x005738F0 XB1.2.1 0x822D1D28 PC1.2 0x00573810 PC1.1 0x00566DE0 PC1.0 0x00566FC0 XB1.0 ?.
template class NiTListBase<DFALL<FontManager::CharData * >, FontManager::CharData * >;

// FUNCTION PC1.2.1 0x00573D50 XB1.2.1 ? PC1.2 0x00573C50 PC1.1 0x00567970 PC1.0 0x00567B90 XB1.0 ?.
template class NiTPointerListBase<DFALL<FontManager::CharData *>,FontManager::CharData *>;

template class NiTList<FontManager::CharData *>;

// FUNCTION PC1.2.1 0x00575740 XB1.2.1 0x822D1E08 PC1.2 0x00575640 PC1.1 0x00567AD0 PC1.0 0x00567C80 XB1.0 ?.

// FUNCTION PC1.2.1 0x005738D0 XB1.2.1 ? PC1.2 0x005737F0 PC1.1 0x00566DB0 PC1.0 0x00566F90 XB1.0 ?.
template class NiTListBase<DFALL<FontManager::TextLine *>,FontManager::TextLine *>;

// FUNCTION PC1.2.1 0x00573910 XB1.2.1 0x822D1B68 PC1.2 0x00573830 PC1.1 0x00566E00 PC1.0 0x00566FE0 XB1.0 ?.
template class NiTListBase<DFALL<FontManager::TextLine * >, FontManager::TextLine * >;

// FUNCTION PC1.2.1 0x00573DB0 XB1.2.1 ? PC1.2 0x00573CB0 PC1.1 0x005679C0 PC1.0 0x00567BE0 XB1.0 ?.
template class NiTPointerListBase<DFALL<FontManager::TextLine *>,FontManager::TextLine *>;

template class NiTList<FontManager::TextLine *>;

// FUNCTION PC1.2.1 0x00575760 XB1.2.1 0x822D1BC0 PC1.2 0x00575660 PC1.1 0x00567AF0 PC1.0 0x00567CA0 XB1.0 ?.

// FUNCTION PC1.2.1 0x005738E0 XB1.2.1 ? PC1.2 0x00573800 PC1.1 0x00566DC0 PC1.0 0x00566FA0 XB1.0 ?.
template class NiTListBase<DFALL<FontManager::TextPage *>,FontManager::TextPage *>;

// FUNCTION PC1.2.1 0x00573930 XB1.2.1 0x822D1EF0 PC1.2 0x00573850 PC1.1 0x00566E20 PC1.0 0x00567000 XB1.0 ?.
template class NiTListBase<DFALL<FontManager::TextPage * >, FontManager::TextPage * >;

// FUNCTION PC1.2.1 0x00573E10 XB1.2.1 ? PC1.2 0x00573D10 PC1.1 0x00567A10 PC1.0 0x00567C30 XB1.0 ?.
template class NiTPointerListBase<DFALL<FontManager::TextPage *>,FontManager::TextPage *>;

// FUNCTION PC1.2.1 0x00575710 XB1.2.1 ? PC1.2 0x00575610 PC1.1 F0x00567A10 PC1.0 F0x00567C30 XB1.0 ?.
template class NiTList<FontManager::TextPage *>;

// FUNCTION PC1.2.1 0x00575780 XB1.2.1 0x822D22C0 PC1.2 0x00575680 PC1.1 0x00567B10 PC1.0 0x00567CC0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00575720 XB1.2.1 ? PC1.2 0x00575620 PC1.1 0x00568670 PC1.0 0x00568870 XB1.0 ?.

// Glyph record of a font file.
// Builds a point. Inlined by the game.
// NiPoint3 built from three floats (Gamebryo's NiPoint3(float, float, float) constructor).
// Type location src: inferred.
struct FontPoint3 : public NiPoint3
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FontPoint3(float afX, float afY, float afZ)
    {
        x = afX;
        y = afY;
        z = afZ;
    }
};

// Entity names (&name;) and the strings they stand for.

// Font file settings. Names unknown.

// Justified x of a laid out line. Inlined by the game.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt8 FontManager_FoldQuoteResult(UInt8 aucChar)
{
    UInt8 ucResult = aucChar;
    switch (aucChar)
    {
    case 0x91:
    case 0x92:
        ucResult = 0x27;
        break;
    case 0x93:
    case 0x94:
        ucResult = 0x22;
        break;
    }
    return ucResult;
}

// Scratch buffer shared by the fonts.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00573D20 XB1.2.1 ? PC1.2 0x00573C20 PC1.1 0x00566E60 PC1.0 0x00567040 XB1.0 ?.
SInt32 Font::TextData::FindLineWidth(SInt32 aiLine)
{
    BSSimpleList<SInt32>* pNode = &xLineWidths;
    for (SInt32 i = 0; i < aiLine; i++)
    {
        if (!pNode)
            return -1;
        pNode = pNode->m_pkNext;
    }
    if (pNode)
        return pNode->m_item;
    return -1;
}

// FUNCTION PC1.2.1 0x00575610 XB1.2.1 ? PC1.2 0x00575510 PC1.1 0x00568480 PC1.0 0x00568680 XB1.0 ?.
Font::TextData::TextData(SInt32 aiWidth, SInt32 aiHeight, SInt32 aiLineStart, SInt32 aiLineEnd, char acLineSep)
{
    xNewText.Set("", 0);
    iWidth = aiWidth;
    iHeight = aiHeight;
    iLineStart = aiLineStart;
    iLineEnd = aiLineEnd;
    iCharCount = 0;
    cLineSep = acLineSep;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TileText::SetTextOffset(const NiPoint3& arOffset)
{
    xOffset = arOffset;
}


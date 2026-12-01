// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataLandscape.cpp).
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
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <malloc.h>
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
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionDataWeather.h"
#include "TESShared/RegionSystem/TESRegionGrassObject.h"
#include "TESShared/RegionSystem/TESRegionGrassObjectList.h"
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
#include "TESShared/TESGrass.h"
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
#include <time.h>
#include "TESShared/GlobalFunc.h"
float RandomFloat(float max);

// FUNCTION PC1.2.1 0x004A3BF0 XB1.2.1 0x821D2860 PC1.2 0x004A3A20 PC1.1 0x0049C860 PC1.0 0x0049C950 XB1.0 ?.
TESRegionDataLandscape::~TESRegionDataLandscape()
{
    if (pCanopyShadowTexture)
        delete this->pCanopyShadowTexture;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A3B90 XB1.2.1 0x821D28E0 PC1.2 0x004A39C0 PC1.1 0x0049C800 PC1.0 0x0049C8F0 XB1.0 ?.
void TESRegionDataLandscape::Save()
{
    TESRegionData::Save();
    pCanopyShadowTexture->Save(ICON_ID);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A3E20 XB1.2.1 0x821D2990 PC1.2 0x004A3C50 PC1.1 0x0049CC00 PC1.0 0x0049CCF0 XB1.0 ?.
void TESRegionDataLandscape::GetCanopyShadowTexture(BSStringT<char>& aDest) const
{
    if (!pCanopyShadowTexture)
    {
        aDest.Set("", 0);
        return;
    }
    aDest.Set(this->pCanopyShadowTexture->GetTextureName(), 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A3EE0 XB1.2.1 0x821D2A90 PC1.2 0x004A3D10 PC1.1 0x0049CCB0 PC1.0 0x0049CDA0 XB1.0 ?.
TESRegionData* TESRegionDataLandscape::Copy() const
{
    return new TESRegionDataLandscape(static_cast<const TESRegionData&>(*this));
}

// FUNCTION PC1.2.1 0x004A3D60 XB1.2.1 0x821D2800 PC1.2 0x004A3B90 PC1.1 0x0049CB50 PC1.0 0x0049CC40 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A41A0 XB1.2.1 0x821D2DC0 PC1.2 0x004A3FD0 PC1.1 0x0049C8D0 PC1.0 0x0049C9C0 XB1.0 ?.
bool TESRegionDataLandscape::Validate() const
{
    if (pCanopyShadowTexture && pCanopyShadowTexture->GetTextureNameLength())
        return true;
    return false;
}

// FUNCTION PC1.2.1 0x004A3CD0 XB1.2.1 ? PC1.2 0x004A3B00 PC1.1 0x0049CAD0 PC1.0 0x0049CBC0 XB1.0 ?.
TESRegionDataLandscape::TESRegionDataLandscape()
{
    pCanopyShadowTexture = new TESTexture();
    this->pCanopyShadowTexture->SetTextureName("Trees\\CanopyShadow.dds");
}

// FUNCTION PC1.2.1 0x004A3D80 XB1.2.1 ? PC1.2 0x004A3BB0 PC1.1 0x0049CB70 PC1.0 0x0049CC60 XB1.0 ?.
TESRegionDataLandscape::TESRegionDataLandscape(const TESRegionData& aData)
    : TESRegionData(aData)
{
    pCanopyShadowTexture = new TESTexture();
    const char* path = static_cast<const TESRegionDataLandscape&>(aData).pCanopyShadowTexture->GetTextureName();
    this->pCanopyShadowTexture->SetTextureName(path);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A3BB0 XB1.2.1 0x821D2920 PC1.2 0x004A39E0 PC1.1 0x0049C820 PC1.0 0x0049C910 XB1.0 ?.
bool TESRegionDataLandscape::LoadRegionDataLandscape(TESFile* apFile)
{
    if (!apFile)
        return false;
    CHUNK_ID chunk = apFile->GetTESChunk();
    if (chunk == 'NOCI')
        TESTexture::LoadTextureChunk(pCanopyShadowTexture, apFile);
    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int CompareCanopy(BSStringT<char>& own, const char* incoming) { return _stricmp(own.c_str(), incoming); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A3E60 XB1.2.1 0x821D29D0 PC1.2 0x004A3C90 PC1.1 0x0049CC40 PC1.0 0x0049CD30 XB1.0 ?.
bool TESRegionDataLandscape::SetCanopyShadowTexture(const BSStringT<char>& aCanopyShadowTexture)
{
    if (pCanopyShadowTexture)
    {
        if (!this->pCanopyShadowTexture->GetTextureNameLength() || CompareCanopy(this->pCanopyShadowTexture->TextureName, aCanopyShadowTexture.m_data))
        {
            pCanopyShadowTexture->SetTextureName(aCanopyShadowTexture.m_data);
            return true;
        }
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A3F50 XB1.2.1 0x821D2B60 PC1.2 0x004A3D80 PC1.1 0x0049CD10 PC1.0 0x0049CE00 XB1.0 ?.
void TESRegionDataLandscape::BlendInto(const TESRegionData* apRegionData, UInt32 aiTotalBlending)
{
    BSStringT<char> strtemp;
    if (!apRegionData || apRegionData->GetID() != REGION_DATA_LANDSCAPE_ID || !aiTotalBlending)
        return;
    const TESRegionDataLandscape* pdataIn = static_cast<const TESRegionDataLandscape*>(apRegionData);
    if (GetIgnore())
    {
        SetOverride(pdataIn->GetOverride());
        SetPriority(pdataIn->GetPriority());
        pdataIn->GetCanopyShadowTexture(strtemp);
        SetCanopyShadowTexture(strtemp);
    }
    else
    {
        if (pdataIn->GetIgnore())
            return;
        if (GetOverride())
        {
            if (pdataIn->GetOverride() && pdataIn->GetPriority() > GetPriority())
            {
                SetOverride(pdataIn->GetOverride());
                SetPriority(pdataIn->GetPriority());
                pdataIn->GetCanopyShadowTexture(strtemp);
                SetCanopyShadowTexture(strtemp);
            }
            return;
        }
        else if (pdataIn->GetOverride())
        {
            SetOverride(pdataIn->GetOverride());
            SetPriority(pdataIn->GetPriority());
            pdataIn->GetCanopyShadowTexture(strtemp);
            SetCanopyShadowTexture(strtemp);
        }
        else
        {
            if (pdataIn->GetPriority() > GetPriority())
            {
                pdataIn->GetCanopyShadowTexture(strtemp);
                SetCanopyShadowTexture(strtemp);
            }
            float fnewPriority = (float)(SInt32)((100 - GetPriority()) * pdataIn->GetPriority() + GetPriority() * GetPriority());
            fnewPriority += (SInt32)((100 - pdataIn->GetPriority()) * GetPriority() + pdataIn->GetPriority() * pdataIn->GetPriority());
            fnewPriority = fnewPriority * 0.005f;
            SetPriority((UInt8)(SInt32)FloorF(fnewPriority));
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A3C60 XB1.2.1 ? PC1.2 0x004A3A90 PC1.1 0x0049CA70 PC1.0 0x0049CB60 XB1.0 ?.
void TESRegionDataLandscape::ClearDefaultTextureProps()
{
    spDefaultEmptyMaskTextureProp = 0;
    spDefaultFullMaskTextureProp = 0;
}

// INIT PC1.2.1 0x009E0690 XB1.2.1 ? PC1.2 0x009E03B0 PC1.1 0x009A71D0 PC1.0 0x0099F2D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A9A0 XB1.2.1 ? PC1.2 0x00A1A6C0 PC1.1 0x009F1090 PC1.0 0x009DFA10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35414 XB1.2.1 ? PC1.2 0x00B35414 PC1.1 0x00AF11A4 PC1.0 0x00AD9C50 XB1.0 ?. Name src: OR PDB
NiPointer<NiTexturingProperty> TESRegionDataLandscape::spDefaultEmptyMaskTextureProp;

// INIT PC1.2.1 0x009E06A0 XB1.2.1 ? PC1.2 0x009E03C0 PC1.1 0x009A71E0 PC1.0 0x0099F2E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A9D0 XB1.2.1 ? PC1.2 0x00A1A6F0 PC1.1 0x009F10C0 PC1.0 0x009DFA40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35418 XB1.2.1 ? PC1.2 0x00B35418 PC1.1 0x00AF1174 PC1.0 0x00AD9C4C XB1.0 ?. Name src: OR PDB
NiPointer<NiTexturingProperty> TESRegionDataLandscape::spDefaultFullMaskTextureProp;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004A5000 XB1.2.1 ? PC1.2 F0x004A55A0 PC1.1 F0x0049C540 PC1.0 F0x0049DB70 XB1.0 ?.
TESRegionData* TESRegionDataLandscape::Blend(const TESRegionData* apRegionData) const
{
    TESRegionData* pdata = Copy();
    pdata->BlendInto(apRegionData, 2);
    return pdata;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A5000 XB1.2.1 0x821D47D8 PC1.2 F0x004A55A0 PC1.1 F0x0049C540 PC1.0 0x0049DB70 XB1.0 ?.
TESRegionData* TESRegionDataSound::Blend(const TESRegionData* apRegionData) const
{
    TESRegionData* pdata = Copy();
    pdata->BlendInto(apRegionData, 2);
    return pdata;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00924E30 XB1.2.1 ? PC1.2 F0x006C07F0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
REGION_DATA_ID TESRegionDataLandscape::GetID() const
{
    return REGION_DATA_LANDSCAPE_ID;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A41E0 XB1.2.1 0x821D2E18 PC1.2 0x004A4010 PC1.1 0x0049C900 PC1.0 0x0049C9F0 XB1.0 ?.
NiTexturingProperty* TESRegionDataLandscape::GetDefaultFullMaskTextureProp()
{
    if (!TESRegionDataLandscape::spDefaultEmptyMaskTextureProp)
    {
        NiPixelData* ppixeldata = new NiPixelData(64, 64, NiPixelFormat::RGBA32, 1, 1);
        UInt8* pDst = ppixeldata->GetPixels();
        for (int y = 0; y < 64; y++)
        {
            for (int x = 0; x < 64; x += 1)
            {
                pDst[x*4 + 0] = (UInt8)(int)RandomFloat(255.0f);
                pDst[x*4 + 1] = (UInt8)(int)RandomFloat(255.0f);
                pDst[x*4 + 2] = (UInt8)(int)RandomFloat(255.0f);
                pDst[x*4 + 3] = (UInt8)(int)RandomFloat(255.0f);
            }
            pDst += 256;
        }
        ppixeldata->MarkAsChanged();
        TESRegionDataLandscape::spDefaultEmptyMaskTextureProp = new NiTexturingProperty(ppixeldata);
        ((NiTexturingProperty*)(NiRefObject*)TESRegionDataLandscape::spDefaultEmptyMaskTextureProp)->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    }
    return TESRegionDataLandscape::spDefaultEmptyMaskTextureProp;
}

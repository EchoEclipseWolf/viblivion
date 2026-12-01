// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESModel.cpp).
#include "OblivionVersion.h"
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
#include "BSShared/BSXFlags.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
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
#include <hkdynamics/Phantom/hkShapePhantom.h>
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
#include "TESShared/Havok/XBlendSettings.h"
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
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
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
#include "TESShared/TESForm.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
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
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "BSShared/BSArchive.h"
#include "BSShared/BSAssert.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DBFE0 XB1.2.1 ? PC1.2 0x009DBD00 PC1.1 0x009A04A0 PC1.0 0x0099BFC0 XB1.0 ?.
// DEST PC1.2.1 0x00A18550 XB1.2.1 ? PC1.2 0x00A18270 PC1.1 0x009F0120 PC1.0 0x009DEAD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06310 XB1.2.1 ? PC1.2 0x00B06310 PC1.1 0x00AEE0D8 PC1.0 0x00AD7AD0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bWarnOnMissingFileEntry("bWarnOnMissingFileEntry:General", false);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046D4A0 XB1.2.1 0x82195BF8 PC1.2 0x0046D380 PC1.1 0x00467390 PC1.0 0x004673F0 XB1.0 ?.
void TESModel::InitializeDataComponent()
{
    cModel.Free();
    fBoundSize = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    TextureList.cTextureCount = 0;
    TextureList.pTextureOffsetArray = 0;
#endif
}

// FUNCTION PC1.2.1 0x0046D7E0 XB1.2.1 0x82195B28 PC1.2 0x0046D6C0 PC1.1 0x004673C0 PC1.0 0x00467440 XB1.0 ?.
TESModel::TESModel()
{
    cModel.Free(0);
    fBoundSize = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    TextureList.cTextureCount = 0;
    TextureList.pTextureOffsetArray = 0;
#endif
}

// FUNCTION PC1.2.1 0x0046D850 XB1.2.1 0x82195C40 PC1.2 0x0046D730 PC1.1 0x00467420 PC1.0 0x004674A0 XB1.0 ?.
TESModel::~TESModel()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    ClearDataComponent();
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046D4D0 XB1.2.1 0x82195CA0 PC1.2 0x0046D3B0 PC1.1 0x00466DF0 PC1.0 0x00466E30 XB1.0 ?.
void TESModel::ClearDataComponent()
{
    TextureList.ClearData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046D540 XB1.2.1 ? PC1.2 0x0046D420 PC1.1 0x00466E60 PC1.0 0x00466EA0 XB1.0 ?.
void TESModel::GetDistantModelName(char* apModelName, TESForm* apForm)
{
    if (apForm)
    {
        TESModel* pmodel = dynamic_cast<TESModel*>(apForm);
        if (pmodel)
            pmodel->GetDistantModelName(apModelName);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046D570 XB1.2.1 0x82195FB8 PC1.2 0x0046D450 PC1.1 0x00467030 PC1.0 0x00467090 XB1.0 ?.
void TESModel::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESModel* pCopy = dynamic_cast<TESModel*>(apCopyFC);
    if (pCopy)
    {
        SetModel(pCopy->GetModel());
        fBoundSize = pCopy->fBoundSize;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046D980 XB1.2.1 0x82196030 PC1.2 0x0046D860 PC1.1 0x00467220 PC1.0 0x00467280 XB1.0 ?.
bool TESModel::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESModel* pCompare = dynamic_cast<TESModel*>(apCompareFC);
    if (!pCompare)
        return true;
    if (GetModelLength() || pCompare->GetModelLength())
    {
        if (GetModelLength() != pCompare->GetModelLength())
            return true;
        if (_stricmp(GetModel(), pCompare->GetModel()))
            return true;
    }
    if (fBoundSize != pCompare->fBoundSize)
        return true;
    return false;
}

// Editor bound size of a form's model, or of a reference's base model.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046D5C0 XB1.2.1 0x82196328 PC1.2 0x0046D4A0 PC1.1 0x004670D0 PC1.0 0x00467130 XB1.0 ?.
const float TESModel::GetModelBoundSize(TESForm* apObj)
{
    TESModel* pmodel = dynamic_cast<TESModel*>(apObj);
    if (!pmodel)
        pmodel = TESBipedModelForm::GetWorldTESModel(apObj, dynamic_cast<TESObjectREFR*>(apObj));
    if (pmodel)
        return pmodel->GetModelBoundSize();
    return 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005201C0 XB1.2.1 0x82195B98 PC1.2 0x004B9980 PC1.1 0x00515070 PC1.0 0x005155E0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00412AB0 XB1.2.1 0x82124DC0 PC1.2 0x00412B40 PC1.1 0x00412390 PC1.0 0x00412540 XB1.0 ?.
const char* TESModel::GetModel() const
{
    return cModel.c_str();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046E080 XB1.2.1 0x82197D08 PC1.2 0x0046DF70 PC1.1 0x004677A0 PC1.0 0x00467420 XB1.0 ?.
void TESModel::SetModel(const char* apModel)
{
    cModel.Set(apModel, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046D8B0 XB1.2.1 0x82195D68 PC1.2 0x0046D790 PC1.1 0x00467120 PC1.0 0x00467180 XB1.0 ?.
void TESModel::Save(CHUNK_ID aeModelID, CHUNK_ID aeBoundID, CHUNK_ID aeTextureID)
{
    if (GetModelLength())
    {
        TESForm::AddChunk(aeModelID, (const void*)GetModel(), GetModelLength() + 1);
        TESForm::AddChunk(aeBoundID, fBoundSize);
        // The texture hash subrecord is not written in the game; only the path
        // lookup is left (1.0 has neither).
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        GetModel();
#endif
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046D3D0 XB1.2.1 ? PC1.2 0x0046D2B0 PC1.1 0x00466E90 PC1.0 0x00466ED0 XB1.0 ?.
bool TESModel::IsModelChunk(CHUNK_ID aChunk)
{
    if (aChunk == 'BDOM' || aChunk == 'LDOM' || aChunk == 'TDOM')
        return true;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046DB00 XB1.2.1 0x82195E50 PC1.2 0x0046D9E0 PC1.1 0x00467190 PC1.0 0x004671F0 XB1.0 ?.
void TESModel::LoadModelChunk(TESModel* apModel, TESFile* apFile)
{
    if (!apFile || !apModel)
        return;
    CHUNK_ID chunk = apFile->GetTESChunk();
    switch (chunk)
    {
    case 'TDOM':
        LoadModelTextureChunk(apModel, apFile);
        break;
    case 'LDOM':
        {
            char* pmessage = (char*)_alloca(apFile->GetChunkSize());
            apFile->GetChunkData(pmessage, 0);
            apModel->SetModel(pmessage);
        }
        break;
    case 'BDOM':
        {
            float ftemp;
            apFile->GetChunkData(ftemp);
#ifdef XENON
            *(UInt32*)&ftemp = __loadwordbytereverse(0, &ftemp);
#endif
            apModel->fBoundSize = ftemp;
        }
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00449190 XB1.2.1 ? PC1.2 0x00449370 PC1.1 0x004432C0 PC1.0 0x00418900 XB1.0 ?.
UInt32 TESModel::GetModelLength() const
{
    return cModel.Length();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046D450 XB1.2.1 0x821963C0 PC1.2 0x0046D330 PC1.1 - PC1.0 - XB1.0 ?.
bool TESTextureList::ClearData()
{
    bool freed = false;
    if (pTextureOffsetArray)
    {
        delete pTextureOffsetArray;
        pTextureOffsetArray = 0;
        freed = true;
    }
    cTextureCount = 0;
    return freed;
}

// FUNCTION PC1.2.1 0x00449140 XB1.2.1 0x8216FF68 PC1.2 0x00449320 PC1.1 0x00444B60 PC1.0 0x00444CB0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, TESForm *, bool >;

// FUNCTION PC1.2.1 0x00449160 XB1.2.1 0x82170190 PC1.2 0x00449340 PC1.1 0x00444C70 PC1.0 0x00444DA0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, TESForm *, bool >;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046D4F0 XB1.2.1 0x82195CA8 PC1.2 0x0046D3D0 PC1.1 0x00466E10 PC1.0 0x00466E50 XB1.0 ?.
void TESModel::GetDistantModelName(char* apModelName)
{
    strcpy(apModelName, GetModel());
    char* pmodel = strrchr(apModelName, '.');
    if (pmodel)
        strcpy(pmodel, "_far.NIF");
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046D610 XB1.2.1 0x82196420 PC1.2 0x0046D4F0 PC1.1 - PC1.0 - XB1.0 ?.
void TESTextureList::LoadFromBuffer(BSHashData* apBuffer, UInt32 aiCount, TESForm* apParentForm, const char* apModelName)
{
    cTextureCount = aiCount;
    BS_ASSERT_LINE(!pTextureOffsetArray, "C:\\Projects\\tes4\\TES Shared\\TESModel.cpp", 290);
    pTextureOffsetArray = new BSFileEntry*[aiCount];
    BSHashData* pRecord = apBuffer;
    for (UInt32 i = 0; i < aiCount; i++, pRecord++)
    {
        BSHash filehash;
        filehash.cLast = pRecord->cLast;
        filehash.cLast2 = pRecord->cLast2;
        filehash.cLength = pRecord->cLength;
        filehash.cFirst = pRecord->cFirst;
        filehash.iCRC = pRecord->iCRC;
        BSHash dirhash;
        dirhash.cLast = pRecord->cDirLast;
        dirhash.cLast2 = pRecord->cDirLast2;
        dirhash.cLength = pRecord->cDirLength;
        dirhash.cFirst = pRecord->cDirFirst;
        dirhash.iCRC = pRecord->iDirCRC;
        pTextureOffsetArray[i] = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES, dirhash, filehash, 0);
        if (bWarnOnMissingFileEntry.uValue.b && ArchiveManager::bUseArchives.uValue.b && !pTextureOffsetArray[i])
        {
            if (apParentForm && apModelName)
                Warning("Failed to find archive file entry for texture on model '%s' for form %s (%08X).", apModelName, apParentForm->GetFormEditorID(), apParentForm->GetFormID());
            else if (!apParentForm && apModelName)
                Warning("Failed to find archive file entry for texture on model '%s' on UNKNOWN form.", apModelName);
            else
                Warning("Failed to find archive file entry for texture on UNKNOWN Model");
        }
    }
}

#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046D750 XB1.2.1 0x82196518 PC1.2 0x0046D630 PC1.1 - PC1.0 - XB1.0 ?.
void TESTextureList::Load(TESFile* apFile, TESForm* apParentForm, const char* apModelName)
{
    UInt32 uiSize = apFile->GetChunkSize();
    if (uiSize % 24 == 0)
    {
        UInt32 uiCount = uiSize / 24;
        UInt32 uiBytes = uiCount * 24;
        if (uiCount)
        {
            void* pBuffer = _alloca(uiBytes);
            memset(pBuffer, 0, uiBytes);
            apFile->GetChunkData(pBuffer, uiBytes);
            BSHashData* pdata = (BSHashData*)pBuffer;
            LoadFromBuffer(pdata, uiCount, apParentForm, apModelName);
        }
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046D940 XB1.2.1 0x82195F40 PC1.2 0x0046D820 PC1.1 0x00466EB0 PC1.0 0x00466EF0 XB1.0 ?.
void TESModel::LoadModelTextureChunk(TESModel* apModel, TESFile* apFile)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the subrecord is read by TESTextureList::Load.
    if (apModel && apFile)
    {
        UInt32 uiSize = apFile->GetChunkSize();
        if (uiSize % 24 == 0)
        {
            UInt32 uiCount = uiSize / 24;
            UInt32 uiBytes = uiCount * 24;
            if (uiCount)
            {
                void* pBuffer = _alloca(uiBytes);
                memset(pBuffer, 0, uiBytes);
                apFile->GetChunkData(pBuffer, uiBytes);
                TESTextureList& rList = apModel->TextureList;
                rList.cTextureCount = uiCount;
                BS_ASSERT_LINE(!rList.pTextureOffsetArray, "C:\Projects\tes4\TES Shared\TESModel.cpp", 290);
                rList.pTextureOffsetArray = new BSFileEntry*[uiCount];
                BSHashData* pRecord = (BSHashData*)pBuffer;
                for (UInt32 i = 0; i < uiCount; i++, pRecord++)
                {
                    BSHash filehash;
                    filehash.cLast = pRecord->cLast;
                    filehash.cLast2 = pRecord->cLast2;
                    filehash.cLength = pRecord->cLength;
                    filehash.cFirst = pRecord->cFirst;
                    filehash.iCRC = pRecord->iCRC;
                    BSHash dirhash;
                    dirhash.cLast = pRecord->cDirLast;
                    dirhash.cLast2 = pRecord->cDirLast2;
                    dirhash.cLength = pRecord->cDirLength;
                    dirhash.cFirst = pRecord->cDirFirst;
                    dirhash.iCRC = pRecord->iDirCRC;
                    rList.pTextureOffsetArray[i] = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES, dirhash, filehash, 0);
                    if (bWarnOnMissingFileEntry.uValue.b && ArchiveManager::bUseArchives.uValue.b && !rList.pTextureOffsetArray[i])
                    {
                        TESForm* pParentForm = dynamic_cast<TESForm*>(apModel);
                        if (pParentForm)
                            Warning("Failed to find archive file entry for texture on model '%s' for form %s (%08X).", apModel->GetModel(), pParentForm->GetFormEditorID(), pParentForm->GetFormID());
                        else
                            Warning("Failed to find archive file entry for texture on model '%s' on UNKNOWN form.", apModel->GetModel());
                    }
                }
            }
        }
    }
#else
    if (apModel && apFile)
        apModel->TextureList.Load(apFile, dynamic_cast<TESForm*>(apModel), apModel->GetModel());
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046D3F0 XB1.2.1 0x82196280 PC1.2 0x0046D2D0 PC1.1 0x00467080 PC1.0 0x004670E0 XB1.0 ?.
const char* TESModel::GetModel(TESForm* apObj)
{
    TESForm* form = apObj;
    TESModel* pmodel = dynamic_cast<TESModel*>(form);
    if (!pmodel)
        pmodel = TESBipedModelForm::GetWorldTESModel(form, dynamic_cast<TESObjectREFR*>(form));
    if (pmodel)
        return pmodel->GetModel();
    return "";
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046DA90 XB1.2.1 0x821961B8 PC1.2 0x0046D970 PC1.1 0x00467320 PC1.0 0x00467380 XB1.0 ?.
UInt32 TESModel::GetModelLength(TESForm* apObj)
{
    TESModel* pmodel = dynamic_cast<TESModel*>(apObj);
    if (!pmodel)
        pmodel = TESBipedModelForm::GetWorldTESModel(apObj, dynamic_cast<TESObjectREFR*>(apObj));
    if (pmodel)
        return pmodel->GetModelLength();
    return 0;
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00467460 PC1.0 0x004674E0 XB1.0 ?.

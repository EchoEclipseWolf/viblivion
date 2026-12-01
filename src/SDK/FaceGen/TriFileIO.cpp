// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/TriFileIO.cpp).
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
#include "BSShared/BSStream.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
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
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/FaceGen/binaryFile.hpp"
#include "SDK/FaceGen/fffModes.hpp"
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
#include "TESShared/FaceGen/BSFaceGenImage.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenMorphData.h"
#include "SDK/FaceGen/FanControls.hpp"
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
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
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
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

void __cdecl ReportFileError(int error, std::string fileName);



// TRI file header after the "FRTRI003" magic.
// Type location src: FNV PDB.
// CLASS FffTriHeaderS. Name src: OR PDB
struct FffTriHeaderS
{
    UInt32 numVtx;       // 00. Name src: OR PDB
    UInt32 numTri;      // 04. Name src: OR PDB
    UInt32 numQuad;          // 08. Name src: OR PDB
    UInt32 numVtxLabel;  // 0C. Name src: OR PDB
    UInt32 numSurfLabel;  // 10. Name src: OR PDB
    UInt32 numTexPts;      // 14. Name src: OR PDB
    UInt32 extraInfo;         // 18, bit 0: texture coordinates follow. Name src: OR PDB
    UInt32 numDiffMorphs;     // 1C. Name src: OR PDB
    UInt32 numStatMorphs;         // 20. Name src: OR PDB
    UInt32 numStatMorphVtx;  // 24. Name src: OR PDB
    char reserve[16];      // 28. Name src: OR PDB

    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FffTriHeaderS() { memset(this, 0, sizeof(*this)); }
};

// Reads a TRI mesh: vertices, faces, optional texture faces, labels and morphs.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006F4B50 XB1.2.1 0x8259E538 PC1.2 0x009527A0 PC1.1 0x0095C4E0 PC1.0 0x0095C350 XB1.0 ?.
bool fffReadTriFile(const std::string& fname, FffTriFileDataS* triData)
{
    FffTriHeaderS triHdr;
    BSFaceGenBinaryFile file(std::string("FRTRI003"));
    if (!file.openForRead(std::string(fname, 0, std::string::npos)))
        return false;
    if (!file.readHeader(&triHdr, 1, sizeof(triHdr)))
        return false;

    triData->vtxList.resize(triHdr.numVtx + triHdr.numStatMorphVtx);
    triData->triList.resize(triHdr.numTri, FR2Vect3TC<int>(0, 0, 0));
    triData->quadList.resize(triHdr.numQuad, FutVect4TC<int>(0, 0, 0, 0));
    triData->vtxLabelList.resize(triHdr.numVtxLabel);
    triData->surfLabelList.resize(triHdr.numSurfLabel);
    triData->diffMorphList.resize(triHdr.numDiffMorphs);
    triData->statMorphList.resize(triHdr.numStatMorphs);

    UInt32 ii;
    UInt32 xx;
    UInt32 vtx;
    if (triHdr.numVtx + triHdr.numStatMorphVtx && !file.read(&triData->vtxList[0], 12, triHdr.numVtx + triHdr.numStatMorphVtx))
        return false;
    if (triHdr.numTri && !file.read(&triData->triList[0], 12, triHdr.numTri))
        return false;
    if (triHdr.numQuad && !file.read(&triData->quadList[0], 16, triHdr.numQuad))
        return false;

    for (ii = 0; ii < triHdr.numVtxLabel; ii++)
    {
        if (!file.read(&triData->vtxLabelList[ii].idx, 4, 1))
            return false;
        UInt32 nn;
        if (!file.read(&nn, 4, 1))
            return false;
        if (nn)
        {
            std::vector<unsigned char> vec(nn);
            if (!file.read(&vec[0], 1, nn))
                return false;
            if (nn > 1)
            {
                triData->vtxLabelList[ii].label.resize(nn - 1);
                for (xx = 0; xx < nn - 1; xx++)
                triData->vtxLabelList[ii].label[xx] = vec[xx];
            }
            else
                triData->vtxLabelList[ii].label = std::string("");
        }
    }
    for (ii = 0; ii < triHdr.numSurfLabel; ii++)
    {
        if (!file.read(&triData->surfLabelList[ii].idx, 4, 1))
            return false;
        if (!file.read(&triData->surfLabelList[ii].vtxIntWgt, 12, 1))
            return false;
        UInt32 nn;
        if (!file.read(&nn, 4, 1))
            return false;
        if (nn)
        {
            std::vector<char> vec(nn);
            if (!file.read(&vec[0], 1, nn))
                return false;
            if (nn > 1)
            {
                triData->surfLabelList[ii].label.resize(nn - 1);
                for (xx = 0; xx < nn - 1; xx++)
                triData->surfLabelList[ii].label[xx] = vec[xx];
            }
            else
                triData->surfLabelList[ii].label = std::string("");
        }
    }

    if (triHdr.extraInfo & 1)
    {
        if (!triHdr.numTexPts)
        {
            triData->txtData.resize(triHdr.numVtx);
            if (triHdr.numVtx && !file.read(&triData->txtData[0], 8, triHdr.numVtx))
                return false;
            triData->txtTriList.clear();
            triData->txtQuadList.clear();
        }
        else
        {
            triData->txtData.resize(triHdr.numTexPts);
            if (!file.read(&triData->txtData[0], 8, triHdr.numTexPts))
                return false;
            triData->txtTriList.resize(triHdr.numTri, FR2Vect3TC<int>(0, 0, 0));
            if (triHdr.numTri && !file.read(&triData->txtTriList.front(), 12, triHdr.numTri))
                return false;
            triData->txtQuadList.resize(triHdr.numQuad, FutVect4TC<int>(0, 0, 0, 0));
            if (triHdr.numQuad && !file.read(&triData->txtQuadList.front(), 16, triHdr.numQuad))
                return false;
        }
    }

    for (ii = 0; ii < triHdr.numDiffMorphs; ii++)
    {
        UInt32 nn;
        if (!file.read(&nn, 4, 1))
            return false;
        if (nn)
        {
            std::vector<char> vec(nn);
            if (!file.read(&vec[0], 1, nn))
                return false;
            if (nn > 1)
            {
                triData->diffMorphList[ii].label.resize(nn - 1);
                for (xx = 0; xx < nn - 1; xx++)
                triData->diffMorphList[ii].label[xx] = vec[xx];
            }
            else
                triData->diffMorphList[ii].label = std::string("");
        }
        float scale;
        if (!file.read(&scale, 4, 1))
            return false;
        triData->diffMorphList[ii].vtxDelta.resize(triHdr.numVtx, FR2Vect3TC<float>(0.0f, 0.0f, 0.0f));
        for (vtx = 0; vtx < triHdr.numVtx; vtx++)
        {
            SInt16 deltas[3];
            if (!file.read(deltas, 2, 3))
                return false;
            triData->diffMorphList[ii].vtxDelta[vtx] = FR2Vect3TC<float>(deltas[0] * scale, deltas[1] * scale, deltas[2] * scale);
        }
    }

    UInt32 morphVtxOffset = triHdr.numVtx;
    for (ii = 0; ii < triHdr.numStatMorphs; ii++)
    {
        UInt32 nn;
        if (!file.read(&nn, 4, 1))
            return false;
        if (nn)
        {
            std::vector<char> vec(nn);
            if (!file.read(&vec[0], 1, nn))
                return false;
            if (nn > 1)
            {
                triData->statMorphList[ii].label.resize(nn - 1);
                for (xx = 0; xx < nn - 1; xx++)
                triData->statMorphList[ii].label[xx] = vec[xx];
            }
            else
                triData->statMorphList[ii].label = std::string("");
        }
        triData->statMorphList[ii].firstVtxOffset = morphVtxOffset;
        if (!file.read(&nn, 4, 1))
            return false;
        triData->statMorphList[ii].vtxIdxList.resize(nn);
        if (nn && !file.read(&triData->statMorphList[ii].vtxIdxList[0], 4, nn))
            return false;
        morphVtxOffset += nn;
    }
    if (morphVtxOffset != triHdr.numVtx + triHdr.numStatMorphVtx)
    {
        ReportFileError(1, std::string(fname));
        return false;
    }
    return true;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSubSpace.cpp).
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
#include "TESShared/TESFile.h"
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
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSubSpace.h"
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESSubSpace::SetDimensions(UInt16 ausX, UInt16 ausY, UInt16 ausZ)
{
    sXDim = ausX;
    sYDim = ausY;
    sZDim = ausZ;
}

// Size as a vector. Needs NiPoint3 to be defined by the includer.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Point>
    Point TESSubSpace::GetDimensions()
{
    return Point(sXDim, sYDim, sZDim);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004A9730 XB1.2.1 ? PC1.2 0x004BBE50 PC1.1 F0x004A1FB0 PC1.0 F0x004A20F0 XB1.0 ?.
float TESSubSpace::GetRadius()
{
    return fRadius;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BC290 XB1.2.1 ? PC1.2 0x004BBFD0 PC1.1 0x004B3140 PC1.0 0x004B3280 XB1.0 ?.
NiPoint3 TESSubSpace::GetHalfDimensions()
{
    return NiPoint3((float)(sXDim * 0.5f), (float)(sYDim * 0.5f), (float)(sZDim * 0.5f));
}

// Whether a point lies inside the box of a sub-space reference.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BC2E0 XB1.2.1 0x821F0AA0 PC1.2 0x004BC020 PC1.1 0x004B3220 PC1.0 0x004B3360 XB1.0 ?.
bool TESSubSpace::IsPointInSubSpace(const NiPoint3& apPos, TESObjectREFR* apRef)
{
    bool bResult = false;
    if (apRef && !apRef->GetDelete() && apRef->GetObjectReference()->GetFormType() == SBSP_ID)
    {
        TESSubSpace* pSubSpace = (TESSubSpace*)apRef->GetObjectReference();
        if (pSubSpace)
        {
            float fScale = apRef->GetScale();
            NiPoint3* pRefPos = (NiPoint3*)&apRef->GetLocationOnReference();
            NiPoint3 kDelta = apPos - *pRefPos;
            float fDist = sqrt(kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z);
            if (fDist < pSubSpace->fRadius * fScale)
            {
                kDelta = kDelta * apRef->GetOrientation();
                NiPoint3 kHalf = pSubSpace->GetHalfDimensions();
                kHalf.x *= fScale;
                kHalf.y *= fScale;
                kHalf.z *= fScale;
                if (kDelta.x < kHalf.x && kDelta.y < kHalf.y && kDelta.z < kHalf.z
                    && kDelta.x > -kHalf.x && kDelta.y > -kHalf.y && kDelta.z > -kHalf.z)
                    bResult = true;
            }
        }
    }
    return bResult;
}

// FUNCTION PC1.2.1 0x004BCA00 XB1.2.1 ? PC1.2 0x004BC740 PC1.1 0x004B36C0 PC1.0 0x004B3800 XB1.0 ?.
TESSubSpace::TESSubSpace()
{
    SetFormType(SBSP_ID);
    InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BC530 XB1.2.1 0x821F02E0 PC1.2 0x004BC270 PC1.1 0x004B33C0 PC1.0 0x004B3500 XB1.0 ?.
void TESSubSpace::InitializeData()
{
    SetDimensions(400, 400, 200);
    fRadius = sqrt(90000.0f);
    TESForm::InitializeData();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004BC570 XB1.2.1 0x821F0308 PC1.2 0x004BC2B0 PC1.1 0x004B33F0 PC1.0 0x004B3530 XB1.0 ?.
bool TESSubSpace::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != SBSP_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'MAND':
            {
                NiPoint3 dims;
                apFile->GetChunkData(&dims, 0xC);
                sXDim = (UInt16)dims.x;
                sYDim = (UInt16)dims.y;
                sZDim = (UInt16)dims.z;
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    NiPoint3 half = GetHalfDimensions();
    fRadius = half.Length();
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BC1E0 XB1.2.1 0x821F04F0 PC1.2 0x004BBF20 PC1.1 0x004B30E0 PC1.0 0x004B3220 XB1.0 ?.
void TESSubSpace::Save()
{
    StartForm();
    float dims[3];
    dims[0] = sXDim;
    dims[1] = sYDim;
    dims[2] = sZDim;
    AddChunk(DNAM_ID, dims, sizeof(dims));
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BC240 XB1.2.1 0x821F0590 PC1.2 0x004BBF80 PC1.1 0x004B3520 PC1.0 0x004B3660 XB1.0 ?.
void TESSubSpace::Copy(TESForm* apCopy)
{
    TESSubSpace* pcopy = dynamic_cast<TESSubSpace*>(apCopy);
    if (pcopy)
    {
        CopyAllComponents(pcopy);
        SetDimensions(pcopy->sXDim, pcopy->sYDim, pcopy->sZDim);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BC710 XB1.2.1 0x821F0610 PC1.2 0x004BC450 PC1.1 0x004B3570 PC1.0 0x004B36B0 XB1.0 ?.
bool TESSubSpace::Compare(TESForm* apCompare)
{
    TESSubSpace* pcomp = dynamic_cast<TESSubSpace*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    else
    {
        return (GetDimensions<NiPoint3>() != pcomp->GetDimensions<NiPoint3>()) ? true : false;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BC120 XB1.2.1 0x821F08D8 PC1.2 0x004BBE60 PC1.1 0x004B3190 PC1.0 0x004B32D0 XB1.0 ?.
NiAVObject* TESSubSpace::Clone3D(TESObjectREFR* apRequester)
{
    NiNode* p3D = 0;
    if (apRequester && apRequester->GetObjectReference() == this)
        p3D = new NiNode(0);
    return p3D;
}

// Picks the sub-space of a ref list that holds a point, preferring the smallest.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BC4A0 XB1.2.1 0x821F0C88 PC1.2 0x004BC1E0 PC1.1 0x004B3630 PC1.0 0x004B3770 XB1.0 ?.
TESObjectREFR* TESSubSpace::GetSubSpaceForPoint(const NiPoint3& aCoord, BSSimpleList<TESObjectREFR*>* apRefList)
{
    float fbestsize = FLT_MAX;
    TESObjectREFR* pretref = 0;
    for (BSSimpleList<TESObjectREFR*>* plist = apRefList; plist; plist = plist->m_pkNext)
    {
        TESObjectREFR* pref = plist->m_item;
        if (pref && pref->GetObjectReference() && pref->GetObjectReference()->GetFormType() == SBSP_ID && IsPointInSubSpace(aCoord, pref))
        {
            TESSubSpace* psubspace = (TESSubSpace*)pref->GetObjectReference();
            if (psubspace->fRadius < fbestsize)
            {
                pretref = pref;
                fbestsize = psubspace->fRadius;
            }
        }
    }
    return pretref;
}

// FUNCTION PC1.2.1 0x004BC0C0 XB1.2.1 ? PC1.2 0x004BBDF0 PC1.1 0x004B3090 PC1.0 0x004B31D0 XB1.0 ?.
TESSubSpace::~TESSubSpace()
{
    TESForm::ClearData();
}

class NiAVObject;
class TESObjectREFR;

// Builds a box of the given extents in a colour.

// Builds the debug volume of a reference whose base form is type 0x29: a translucent cyan box of the base's extents,
// alpha blended and lit by its vertex colours only.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BC7D0 XB1.2.1 0x821F0750 PC1.2 0x004BC510 PC1.1 0x004B3730 PC1.0 0x004B3870 XB1.0 ?.
NiAVObject* TESSubSpace::Create3DForReference(TESObjectREFR* apRef)
{
    NiAVObject* pResult = 0;
    if (apRef && apRef->GetObjectReference()->GetFormType() == SBSP_ID)
    {
        TESSubSpace* pBase = (TESSubSpace*)apRef->GetObjectReference();
        pResult = MakeTriBox((float)pBase->sXDim, (float)pBase->sYDim,
            (float)pBase->sZDim, NiColorA(0.0f, 1.0f, 1.0f, 0.5f));
        NiAlphaProperty* pAlpha = new NiAlphaProperty;
        pAlpha->SetAlphaBlending(true);
        pResult->AttachProperty(pAlpha);
        NiVertexColorProperty* pVertexColor = new NiVertexColorProperty;
        pVertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
        pVertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
        pResult->AttachProperty(pVertexColor);
    }
    return pResult;
}

// Adds a temporary debug object for each reference in a list.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BC920 XB1.2.1 0x821F0968 PC1.2 0x004BC660 PC1.1 0x004B3890 PC1.0 0x004B39D0 XB1.0 ?.
void TESSubSpace::CreateTemp3DForRefList(BSSimpleList<TESObjectREFR*>* apRefList)
{
    if (!apRefList)
        return;
    for (; apRefList && !apRefList->IsEmpty(); apRefList = apRefList->m_pkNext)
    {
        TESObjectREFR* pref = apRefList->m_item;
        if (pref->GetDelete() || pref->GetObjectReference()->GetFormType() != SBSP_ID)
            continue;
        NiAVObject* pDebug = TESSubSpace::Create3DForReference(pref);
        if (!pDebug)
            continue;
        pDebug->SetTranslate(pref->GetLocationOnReference());
        pDebug->SetRotate(pref->GetOrientation());
        pDebug->SetScale(pref->GetScale());
        tes->AddTempDebugObject(pDebug, 50.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESSubSpace::UnClone3D(TESObjectREFR* apRequester)
{
}

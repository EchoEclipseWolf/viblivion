// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESIdleForm.cpp).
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
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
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
#include "BSHavok/bhkUtilFunctions.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 TESIdleForm::GetIndexForChild(TESIdleForm* apChild)
{
    SInt32 iIndex = -1;
    if (pChildIdles)
        iIndex = pChildIdles->GetIndexForForm(apChild);
    return iIndex;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005201E0 XB1.2.1 0x82270170 PC1.2 0x00520410 PC1.1 0x00515090 PC1.0 0x00515600 XB1.0 ?.
void TESIdleForm::InitializeData()
{
    TESForm::InitializeData();
    cAnimData = 4;
    pParentIdle = 0;
    pPrevIdle = 0;
}

// FUNCTION PC1.2.1 0x00520320 XB1.2.1 0x822710D8 PC1.2 0x00520550 PC1.1 0x00515360 PC1.0 0x005158D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00520E90 XB1.2.1 0x8226FFB0 PC1.2 0x005210C0 PC1.1 0x00515D30 PC1.0 0x005162A0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00520490 XB1.2.1 0x822709B8 PC1.2 0x005206C0 PC1.1 0x00515210 PC1.0 0x00515780 XB1.0 ?.
void TESIdleForm::InitItem()
{
    if (!GetInitialized())
    {
        Conditions.InitItem(this);
        SetInitialized(1);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00520330 XB1.2.1 0x822702F0 PC1.2 0x00520560 PC1.1 0x005150B0 PC1.0 0x00515620 XB1.0 ?.
void TESIdleForm::Copy(TESForm* apCopy)
{
    TESIdleForm* pcopy = dynamic_cast<TESIdleForm*>(apCopy);
    if (pcopy)
    {
        CopyAllComponents(pcopy);
        Conditions.Copy(pcopy->GetConditions());
        cAnimData = pcopy->cAnimData;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00520380 XB1.2.1 0x82270370 PC1.2 0x005205B0 PC1.1 0x00515100 PC1.0 0x00515670 XB1.0 ?.
bool TESIdleForm::Compare(TESForm* apCompare)
{
    TESIdleForm* pcomp = dynamic_cast<TESIdleForm*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    else if (Conditions.Compare(&pcomp->Conditions))
        return true;
    else
        return cAnimData != pcomp->cAnimData ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005203E0 XB1.2.1 0x822708D0 PC1.2 0x00520610 PC1.1 0x00515160 PC1.0 0x005156D0 XB1.0 ?.
void TESIdleForm::Save()
{
    StartForm();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    Conditions.Save();
    AddChunk(ANAM_ID, &cAnimData, 1);
    UInt32 ids[2];
    memset(ids, 0, sizeof(ids));
    if (pParentIdle)
        ids[0] = this->pParentIdle->GetFormIDForSave();
    if (!GetDelete())
    {
        // The previous sibling, skipping deleted ones.
        for (TESIdleForm* pprev = pPrevIdle; pprev; pprev = pprev->pPrevIdle)
        {
            if (!pprev->GetDelete())
            {
                ids[1] = pprev->GetFormIDForSave();
                break;
            }
        }
    }
    AddChunk(DATA_ID, ids, sizeof(ids));
    CloseForm();
}

extern TESIdleManager* pIdleManager;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00520620 XB1.2.1 0x822701B0 PC1.2 0x00520850 PC1.1 0x005154B0 PC1.0 0x00515A20 XB1.0 ?.
void TESIdleForm::ClearData()
{
    TESForm::ClearData();
    Conditions.ClearAllConditionItems();
    if (pDataHandler->GetClearingData())
        return;
    TESIdleForm* pnextidle = pParentIdle;
    if (pnextidle)
    {
        if (pnextidle->pChildIdles)
            pnextidle->RemoveChild(this);
        return;
    }
    NiFormArray* parray = pIdleManager->GetRootIdleArray(this);
    if (!parray)
        return;
    UInt32 iindex = parray->GetIndexForForm(this);
    if (iindex == -1)
        return;
    TESIdleForm* next = (TESIdleForm*)parray->GetFormAt(iindex + 1);
    if (next)
        next->pPrevIdle = pPrevIdle;
    parray->RemoveAt(iindex);
    parray->Compact();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00520970 XB1.2.1 0x82270420 PC1.2 0x00520BA0 PC1.1 0x00515820 PC1.0 0x00515D90 XB1.0 ?.
bool TESIdleForm::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != IDLE_ID)
        return false;
    LoadForm(apFile);
    for (SInt32 type = apFile->GetTESChunk(); type; type = apFile->GetTESChunk())
    {
        switch (type)
        {
        case 'ATAD':
            {
                IDLE_PARENT_IDS ids;
                memset(&ids, 0, sizeof(ids));
                apFile->GetChunkData(&ids, sizeof(ids));
                TESIdleForm* parentIdle = 0;
                if (ids.iparentID)
                {
                    AddCompileIndex(ids.iparentID, GetFile(-1));
                    parentIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(ids.iparentID));
                    if (!parentIdle)
                    {
                        BSStringT<char> tempstring;
                        GetFormDetailedString(tempstring);
                        Warning("Could not find parent idle (%08X) for %s.", ids.iparentID, tempstring.m_data);
                    }
                }
                pParentIdle = parentIdle;
                TESIdleForm* previousIdle = 0;
                if (ids.iprevID)
                {
                    AddCompileIndex(ids.iprevID, GetFile(-1));
                    previousIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(ids.iprevID));
                    if (!previousIdle)
                    {
                        BSStringT<char> tempstring;
                        GetFormDetailedString(tempstring);
                        Warning("Could not find previous idle (%08X) for %s.", ids.iprevID, tempstring.m_data);
                    }
                }
                pPrevIdle = previousIdle;
                if (parentIdle)
                {
                    SInt32 index = 0;
                    if (previousIdle)
                    {
                        index = parentIdle->GetIndexForChild(previousIdle);
                        if (index != -1)
                            index++;
                    }
                    else if (GetDelete())
                        index = -1;
                    parentIdle->InsertChildAtIndex(index, this);
                }
                else
                {
                    NiFormArray* roots = pIdleManager->AddRootIdleArray(this);
                    if (roots)
                    {
                        UInt32 index = 0;
                        if (previousIdle)
                        {
                            UInt32 found = roots->GetIndexForForm(previousIdle);
                            if (found != -1)
                                found++;
                            index = found;
                        }
                        UInt32 size = roots->m_uiSize;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        if (size)
                        {
                            // 1.0/1.1 put a deleted idle before the last root and do not clamp the index
                            if (!index && GetDelete())
                                index = size - 1;
#else
                        if (size || index)
                        {
                            if ((!index && GetDelete()) || index > size)
                                index = size;
#endif
                            TESIdleForm* next = dynamic_cast<TESIdleForm*>((TESForm*)roots->GetFormAt(index));
                            if (next)
                                next->pPrevIdle = this;
                            this->pPrevIdle = dynamic_cast<TESIdleForm*>((TESForm*)roots->GetFormAt(index - 1));
                        }
                        roots->InsertFormAt(index, this);
                    }
                }
            }
            break;
        case 'DIDE':
            {
                char* buffer = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(buffer, 0x200);
                SetFormEditorID(buffer);
            }
            break;
        case 'MANA':
            apFile->GetChunkData(&cAnimData, 1);
            break;
        case 'ADTC':
        case 'TDTC':
            Conditions.Load(apFile);
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00520780 XB1.2.1 0x82270DC0 PC1.2 0x005209B0 PC1.1 0x00515610 PC1.0 0x00515B80 XB1.0 ?.
void TESIdleForm::InsertChildAtIndex(UInt32 aiIndex, TESIdleForm* apNewChild)
{
    if (!apNewChild)
        return;
    if (!pChildIdles)
        this->pChildIdles = new NiFormArray;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    UInt32 pos = aiIndex; // 1.0/1.1 do not clamp the index to the child count
#else
    UInt32 count = pChildIdles->m_uiSize;
    UInt32 pos = aiIndex;
    if (pos > count)
        pos = count;
#endif
    apNewChild->pParentIdle = this;
    if (pos)
    {
        apNewChild->pPrevIdle = GetChildByIndex(pos - 1);
    }
    else
        apNewChild->pPrevIdle = 0;
    TESIdleForm* next = GetChildByIndex(pos);
    if (next)
        next->pPrevIdle = apNewChild;
    pChildIdles->InsertFormAt(pos, apNewChild);
}

// FUNCTION PC1.2.1 0x00520880 XB1.2.1 0x82270010 PC1.2 0x00520AB0 PC1.1 0x00515740 PC1.0 0x00515CB0 XB1.0 ?.
TESIdleForm::~TESIdleForm()
{
    ClearData();
    if (pChildIdles)
    {
        UInt32 count = this->pChildIdles->m_uiSize;
        if (count)
        {
            for (UInt32 i = 0; i < count; i++)
            {
                TESIdleForm* child = 0;
                if (pChildIdles)
                    child = dynamic_cast<TESIdleForm*>((TESForm*)pChildIdles->GetFormAt(i));
                child->pParentIdle = 0;
                delete child;
            }
        }
        delete pChildIdles;
    }
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00446C50 XB1.2.1 ? PC1.2 0x005A5600 PC1.1 0x00452D00 PC1.0 0x00452D30 XB1.0 ?.
template <>
void NiTLargeArray<TESForm*>::SetAt(UInt32 index, TESForm* const& idle)
{
    if (index >= m_uiSize)
    {
        m_uiSize = index + 1;
        if (idle)
            ++m_uiESize;
    }
    else if (idle)
    {
        if (!m_pBase[index])
            ++m_uiESize;
    }
    else if (m_pBase[index])
    {
        --m_uiESize;
    }
    m_pBase[index] = idle;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00520590 XB1.2.1 0x82270FF0 PC1.2 0x005207C0 PC1.1 0x00515420 PC1.0 0x00515990 XB1.0 ?.
bool TESIdleForm::ContainsChild(TESIdleForm* apChild)
{
    bool found = false;
    if (apChild)
    {
        if (apChild == this)
            found = true;
        else
        {
            UInt32 count = GetChildCount();
            for (UInt32 i = 0; i < count; i++)
            {
                TESIdleForm* child = GetChildByIndex(i);
                if (child && child->ContainsChild(apChild))
                {
                    found = true;
                    break;
                }
            }
        }
    }
    return found;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005204F0 XB1.2.1 0x82270F20 PC1.2 0x00520720 PC1.1 0x00515380 PC1.0 0x005158F0 XB1.0 ?.
void TESIdleForm::RemoveChildAtIndex(UInt32 aiIndex)
{
    if (!pChildIdles)
        return;
    TESIdleForm* next = dynamic_cast<TESIdleForm*>((TESForm*)this->pChildIdles->GetFormAt(aiIndex + 1));
    TESIdleForm* prev = 0;
    if (pChildIdles)
        prev = dynamic_cast<TESIdleForm*>((TESForm*)pChildIdles->GetFormAt(aiIndex - 1));
    if (next)
        next->pPrevIdle = prev;
    NiFormArray* array = pChildIdles;
    if ((UInt32)aiIndex < array->m_uiSize)
    {
        TESIdleForm* old = (TESIdleForm*)array->m_pBase[aiIndex];
        array->m_pBase[aiIndex] = 0;
        if (old)
            array->m_uiESize--;
        if (aiIndex == array->m_uiSize - 1)
            array->m_uiSize--;
    }
    pChildIdles->Compact();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00520200 XB1.2.1 ? PC1.2 0x00520430 PC1.1 0x00515240 PC1.0 0x005157B0 XB1.0 ?.
ANIM_GROUP_SECTION TESIdleForm::GetIdleAnimGroupSection()
{
    return (ANIM_GROUP_SECTION)(cAnimData & 0x7F);
}

// Whether the idle may play without an animation file.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00520210 XB1.2.1 ? PC1.2 0x00520440 PC1.1 0x00515250 PC1.0 0x005157C0 XB1.0 ?.
bool TESIdleForm::GetAllowNoFile()
{
    UInt8 value = cAnimData >> 7;
    return value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005204C0 XB1.2.1 ? PC1.2 0x005206F0 PC1.1 0x00515370 PC1.0 0x005158E0 XB1.0 ?.
UInt32 TESIdleForm::GetChildCount()
{
    UInt32 count = 0;
    if (pChildIdles)
        count = this->pChildIdles->m_uiSize;
    return count;
}

// FUNCTION PC1.2.1 0x00520290 XB1.2.1 ? PC1.2 0x005204C0 PC1.1 0x005152D0 PC1.0 0x00515840 XB1.0 ?.
TESIdleForm::TESIdleForm()
{
    SetFormType(IDLE_ID);
    pChildIdles = 0;
    TESForm::InitializeData();
    cAnimData = 4;
    pParentIdle = 0;
    pPrevIdle = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005206B0 XB1.2.1 0x82270C50 PC1.2 0x005208E0 PC1.1 0x00515540 PC1.0 0x00515AB0 XB1.0 ?.
TESIdleForm* TESIdleForm::GetIdleToPlay(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef)
{
    TESIdleForm* pretidle = 0;
    if (!GetDelete())
    {
        if (Conditions.IsTrue((TESObjectREFR*)apActionRef, (TESObjectREFR*)apTargetRef))
        {
            if (GetAllowNoFile() || CheckIdleFile())
                pretidle = this;
            UInt32 uiCount = GetChildCount();
            if (uiCount)
            {
                for (UInt32 i = 0; i < uiCount; i++)
                {
                    TESIdleForm* pChild = GetChildByIndex(i);
                    if (pChild)
                    {
                        TESIdleForm* pgoodchild = pChild->GetIdleToPlay(apActionRef, apTargetRef);
                        if (pgoodchild)
                        {
                            pretidle = pgoodchild;
                            break;
                        }
                    }
                }
            }
        }
    }
    return pretidle;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00520260 XB1.2.1 ? PC1.2 0x00520490 PC1.1 0x005152A0 PC1.0 0x00515810 XB1.0 ?.
TESIdleForm* TESIdleForm::GetChildByIndex(UInt32 aiIndex)
{
    TESIdleForm* pretidle = 0;
    if (pChildIdles)
        pretidle = dynamic_cast<TESIdleForm*>((TESForm*)this->pChildIdles->GetFormAt(aiIndex));
    return pretidle;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00520220 XB1.2.1 0x82270BE8 PC1.2 0x00520450 PC1.1 0x00515260 PC1.0 0x005157D0 XB1.0 ?.
bool TESIdleForm::CheckIdleFile()
{
    bool bretval = false;
    const char* pext = strrchr(GetModel(), '.');
    if (pext && !_stricmp(pext, ".kf"))
        bretval = true;
    return bretval;
}

// FUNCTION PC1.2.1 0x005204D0 XB1.2.1 ? PC1.2 0x00520700 PC1.1 0x00515370 PC1.0 0x005158E0 XB1.0 ?.

// Name src: OR PDB
void TESIdleForm::RemoveChild(TESIdleForm* apChild)
{
    RemoveChildAtIndex(GetIndexForChild(apChild));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00520CF0 XB1.2.1 0x82270A08 PC1.2 0x00520F20 PC1.1 0x00515B90 PC1.0 0x00516100 XB1.0 ?.
bool TESIdleForm::SavesBefore(TESForm* apForm)
{
    bool bretval = false;
    if (apForm)
    {
        if (apForm->GetFormType() == IDLE_ID)
        {
            TESIdleForm* ptestidle = dynamic_cast<TESIdleForm*>(apForm);
            if (ptestidle)
            {
                BSStringT<char> idledir;
                TESIdleManager::GetIdleDirName(GetModel(), idledir);
                BSStringT<char> testidledir;
                TESIdleManager::GetIdleDirName(ptestidle->GetModel(), testidledir);
                int cmp = idledir.CompareI(testidledir.m_data);
                if (!cmp)
                {
                    bool deleted = GetDelete();
                    if (deleted && !ptestidle->GetDelete())
                        bretval = false;
                    else if (ptestidle->GetDelete() && !deleted)
                        bretval = true;
                    else
                    {
                        bretval = true;
                        for (TESIdleForm* pidle = this; pidle; pidle = pidle->pParentIdle)
                        {
                            if (!bretval)
                                break;
                            if (pidle == ptestidle)
                                bretval = false;
                            for (TESIdleForm* pprevidle = pidle->pPrevIdle; pprevidle && bretval; pprevidle = pprevidle->pPrevIdle)
                            {
                                if (pprevidle->ContainsChild(ptestidle))
                                    bretval = false;
                            }
                        }
                    }
                }
                else
                    bretval = cmp < 0;
            }
        }
        else
            bretval = TESForm::SavesBefore(apForm);
    }
    return bretval;
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00452BB0 PC1.0 0x00452D00 XB1.0 ?.

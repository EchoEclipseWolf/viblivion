// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESTopicInfo.cpp).
#include "BSShared/BSAssert.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include <intrin.h>
#include <malloc.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include <time.h>
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSShared/BSArchive.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/LowProcess.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Interface/Tile.h"
#include <stdexcept>
#include <string>
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/DistantLODLoader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TES.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include "xmmintrin.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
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
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "BSShared/BSTPersistentList.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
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
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTexture.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"

// Speaker and target of the running dialogue result script.
// GLOBAL PC1.2.1 0x00B36528 XB1.2.1 ? PC1.2 0x00B36528 PC1.1 0x00AF4C28 PC1.0 0x00ADC178 XB1.0 ?. Name src: OR PDB
TESTopicInfo* pCurrentResponsesInfo;

// GLOBAL PC1.2.1 0x00B3652C XB1.2.1 ? PC1.2 0x00B3652C PC1.1 0x00AF4C2C PC1.0 0x00ADC17C XB1.0 ?. Name src: OR PDB
TESTopicInfo* pCurrentResultScriptInfo;

// GLOBAL PC1.2.1 0x00B36580 XB1.2.1 ? PC1.2 0x00B36580 PC1.1 0x00AF4C30 PC1.0 0x00ADC180 XB1.0 ?. Name src: OR PDB
static BSSimpleList<TESResponse*> m_listResponses;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00530C40 XB1.2.1 0x82285658 PC1.2 0x00530880 PC1.1 0x00525640 PC1.0 0x00525B30 XB1.0 ?.
BSSimpleList<TESResponse*>* TESTopicInfo::GetResponseList()
{
    if (this != pCurrentResponsesInfo)
    {
        pCurrentResponsesInfo = this;
        ClearResponseList();
        TESFile* pFile = GetFile(-1);
        if (pFile && iFileOffset)
        {
            TESFile* pParent = pFile->GetThreadSafeFile();
            if (!pParent->SetOffset(this->iFileOffset))
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESTopicInfo.cpp", 1811);
            else if ((UInt8)pParent->GetTESForm() != formEnumString[cFormType].cFormID)
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESTopicInfo.cpp", 1817);
            else
            {
                TESResponse* pNewResponse = 0;
                UInt32 chunkid = pParent->GetTESChunk();
                if (chunkid)
                {
                    do
                    {
                        switch (chunkid)
                        {
                        case 'TDRT':
                            pNewResponse = new TESResponse;
                            pNewResponse->Load(pParent);
                            ((BSSimpleList<void*>*)GetResponseList())->Append(pNewResponse);
                            break;
                        case '1MAN':
                            if (pNewResponse)
                            {
                                UInt32 isize = pParent->GetChunkSize();
                                char* pMessage = (char*)_alloca(isize);
                                pParent->GetChunkData(pMessage, isize);
                                pNewResponse->SetResponseText(pMessage);
                            }
                            break;
                        }
                        if (!pParent->NextChunk())
                            break;
                        chunkid = pParent->GetTESChunk();
                    } while (chunkid);
                }
            }
        }
    }
    return &m_listResponses;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00531290 XB1.2.1 0x82285848 PC1.2 0x00530ED0 PC1.1 0x00525C40 PC1.0 0x00526150 XB1.0 ?.
Script* TESTopicInfo::GetResultScript()
{
    if (this != pCurrentResultScriptInfo)
    {
        pCurrentResultScriptInfo = this;
        Script tempScript;
        cResultScript.CopyResultScript(&tempScript);
        cResultScript.SetInitialized(0);
        cResultScript.SetTemporary();
        TESFile* pFile = GetFile(-1);
        if (pFile && iFileOffset)
        {
            TESFile* pParent = pFile->GetThreadSafeFile();
            if (!pParent->SetOffset(this->iFileOffset))
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESTopicInfo.cpp", 1887);
            else if ((UInt8)pParent->GetTESForm() != formEnumString[cFormType].cFormID)
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESTopicInfo.cpp", 1893);
            else
            {
                CHUNK_ID chunkid = pParent->GetTESChunk();
                if (chunkid)
                {
                    do
                    {
                        switch (chunkid)
                        {
                        case 'RHCS':
                            pParent->GetChunkData(cResultScript.GetHeader(), 0);
                            cResultScript.GetHeader()->Endian();
                            break;
                        case 'ORCS':
                            {
                                SCRIPT_REFERENCED_OBJECT* pNewItem = new SCRIPT_REFERENCED_OBJECT;
                                UInt32 tempID;
                                pParent->GetChunkData(tempID);
                                pNewItem->pForm = (TESForm*)(uintptr_t)tempID;
                                cResultScript.GetReferencedObjectList()->Append(pNewItem);
                            }
                            break;
                        case 'ADCS':
                            {
                                UInt32 size = pParent->GetChunkSize();
                                char* tmpdata = (char*)_alloca(size);
                                memset(tmpdata, 0, size);
                                pParent->GetChunkData(tmpdata, 0);
                                cResultScript.SetCompileData(size, tmpdata);
                            }
                            break;
                        }
                        if (!pParent->NextChunk())
                            break;
                        chunkid = pParent->GetTESChunk();
                    } while (chunkid);
                }
                cResultScript.InitItem(this);
            }
        }
    }
    return &cResultScript;
}

// Renumbers the infos of an array after a change.

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00530AE0 XB1.2.1 ? PC1.2 0x00530720 PC1.1 0x005254E0 PC1.0 0x005259D0 XB1.0 ?.
TESTopicInfo::TESTopicInfo(DIALOGUE_TYPE aeType)
{
    iFileOffset = 0;
    bSaidOnce = 0;
    iInfoIndex = 0xFFFF;
    SetFormType(INFO_ID);
    m_pConversationData = 0;
    InitializeData();
    m_Data.type = (UInt8)aeType;
    if (aeType == DT_CONVERSATION)
    {
        this->m_pConversationData = new TESConversationData;
        SetRandom(true);
    }
}

// FUNCTION PC1.2.1 0x00531880 XB1.2.1 0x822C4430 PC1.2 0x005314C0 PC1.1 0x00526220 PC1.0 0x00526750 XB1.0 ?.
TESTopicInfo::~TESTopicInfo()
{
    ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005308E0 XB1.2.1 0x82285D00 PC1.2 0x00530520 PC1.1 0x00525170 PC1.0 0x00525620 XB1.0 ?.
void ResponseListWrapper::ClearResponseList()
{
    BSSimpleList<TESResponse*>* list = &m_listResponses;
    {
        while (list && !list->IsEmpty())
        {
            TESResponse* response = list->m_item;
            if (response)
                delete response;
            list->RemoveHead();
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00530930 XB1.2.1 0x82285C10 PC1.2 0x00530570 PC1.1 0x005251D0 PC1.0 0x00525680 XB1.0 ?.
void ResponseListWrapper::CopyResponseList(BSSimpleList<TESResponse*>* apHead)
{
    ClearResponseList();
    while (apHead && apHead->m_item)
    {
        TESResponse* source = apHead->m_item;
        apHead = apHead->m_pkNext;
        TESResponse* response = new TESResponse;
        response->Copy(source);
        if (response)
            m_listResponses.AddTail(response);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00530500 XB1.2.1 ? PC1.2 0x00530140 PC1.1 - PC1.0 - XB1.0 ?.
void TESConversationData::ClearLists()
{
    m_listLinkTo.RemoveAll();
    m_listLinkFrom.RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00530560 XB1.2.1 0x82284380 PC1.2 0x005301A0 PC1.1 0x00524E40 PC1.0 0x00525210 XB1.0 ?.
void TESTopicInfo::InitializeData()
{
    memset(&m_Data, 0, sizeof(m_Data));
    iFileOffset = 0;
    bSaidOnce = 0;
    iInfoIndex = 0xFFFF;
    SetFormType(INFO_ID);
    m_pConversationData = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00530DB0 XB1.2.1 0x822843B0 PC1.2 0x005309F0 PC1.1 0x005257A0 PC1.0 0x00525CB0 XB1.0 ?.
void TESTopicInfo::ClearData()
{
    if (!GetTemporary())
    {
        if (GetInfoIndex() != 0xFFFF)
        {
            TESTopic* ptopic = TESTopic::GetOwnerTopic(this);
            if (ptopic)
                RemoveInfoFromTopic(ptopic);
        }
        objConditions.ClearAllConditionItems();
        ClearResponseList();
        ClearAddTopicList();
        Script tempScript;
        cResultScript.CopyResultScript(&tempScript);
    }
    TESConversationData* infoChoices = m_pConversationData;
    pCurrentResponsesInfo = 0;
    pCurrentResultScriptInfo = 0;
    if (infoChoices)
    {
        delete infoChoices;
    }
    TESForm::ClearData();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00530590 XB1.2.1 0x822844A8 PC1.2 0x005301D0 PC1.1 0x005252B0 PC1.0 0x00525760 XB1.0 ?.
void TESTopicInfo::RemoveInfoFromTopic(TESTopic* apTopic)
{
    if (!apTopic || iInfoIndex == 0xFFFF)
        return;
    QUEST_INFO* pQuestInfo = apTopic->GetQuestInfoElement(this);
    TopicQuestInfoArray* pInfoArray = &pQuestInfo->infoArray;
    if (pInfoArray->base[this->iInfoIndex] == this)
        pInfoArray->RemoveAt(this->iInfoIndex);
    else
    {
        BS_ASSERT_LINE(GetDeleted(), "C:\\Projects\\tes4\\TES Shared\\TESTopicInfo.cpp", 790);
        int isize = pInfoArray->size;
        for (int i = 0; i < isize; i++)
        {
            if (pInfoArray->base[i] == this)
            {
                if ((UInt32)i < pInfoArray->size)
                {
                    TESTopicInfo* old = pInfoArray->base[i];
                    pInfoArray->base[i] = 0;
                    if (old)
                        pInfoArray->eSize--;
                    if (i == pInfoArray->size - 1)
                        pInfoArray->size = pInfoArray->size - 1;
                }
                pInfoArray->Compact();
                TESTopic::ResetInfoIndexes(pInfoArray);
                return;
            }
        }
        BS_ASSERT_LINE(false, "C:\\Projects\\tes4\\TES Shared\\TESTopicInfo.cpp", 805);
    }
    pInfoArray->Compact();
    TESTopic::ResetInfoIndexes(pInfoArray);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00530620 XB1.2.1 0x82284670 PC1.2 0x00530260 PC1.1 0x00525340 PC1.0 0x00525830 XB1.0 ?.
void TESTopicInfo::ClearResponseList()
{
    BSSimpleList<TESResponse*>* list = &m_listResponses;
    while (list && !list->IsEmpty())
    {
        delete list->GetItem();
        list->RemoveHead();
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00530690 XB1.2.1 0x82284710 PC1.2 0x005302D0 PC1.1 0x005253A0 PC1.0 0x00525890 XB1.0 ?.
void TESTopicInfo::ClearAddTopicList()
{
    BSSimpleList<TESTopic*>* pTopicList = &m_listAddTopics;
    while (pTopicList && !pTopicList->IsEmpty())
        pTopicList->RemoveHead();
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00526280 PC1.0 0x005267B0 XB1.0 ?.
void TESTopicInfo::InitItem(TESTopic* apTopic)
{
    if (GetInitialized())
        return;
    TESFile* pownerFile = apTopic ? apTopic->GetFile(-1) : 0;
#else
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005318F0 XB1.2.1 0x82284780 PC1.2 0x00531530 PC1.1 - PC1.0 - XB1.0 -.
void TESTopicInfo::InitItem()
{
    if (GetInitialized())
        return;
    TESFile* pownerFile = GetFile(-1);
#endif
    BSSimpleList<TESTopic*>* pLastList = 0;
    for (BSSimpleList<TESTopic*>* pList = &m_listAddTopics; pList && pList->GetItem(); )
    {
        UInt32 tempint = (UInt32)(uintptr_t)pList->m_item;
        AddCompileIndex(tempint, pownerFile);
        TESTopic* ptopic = dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(tempint));
        if (!ptopic)
        {
            if (!pList->GetNext() && pLastList)
            {
                pLastList->Remove((TESTopic*)(uintptr_t)tempint);
                pList = pLastList->m_pkNext;
            }
            else
                pList->RemoveHead();
            TESTopic* pTopic = TESTopic::GetOwnerTopic(this);
            TESQuest* pquest = pTopic->GetOwnerQuest(this);
            BSStringT<char> infotext;
            char formstring[260];
            GetInfoDisplayText(infotext, true);
            if (pTopic && pquest)
                sprintf(formstring, "TopicInfo %08X \"%s\" in Quest %s (%08x) Topic %s (%08x)", GetFormID(), infotext.m_data,
                        pquest->GetFormEditorID(), pquest->GetFormID(), pTopic->GetFormEditorID(), pTopic->GetFormID());
            else
                sprintf(formstring, "TopicInfo %08X \"%s\"", GetFormID(), infotext.m_data);
            Warning("Unable to find topic (%08X) for %s", tempint, formstring);
        }
        else
        {
            pList->m_item = ptopic;
            pLastList = pList;
            pList = pList->m_pkNext;
        }
    }
    if (&objConditions)
        this->objConditions.InitItem(this);
    if (GetConversationData())
        this->m_pConversationData->InitItem(this);
    SetInitialized(1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005306D0 XB1.2.1 0x822849F0 PC1.2 0x00530310 PC1.1 0x00524E70 PC1.0 0x00525240 XB1.0 ?.
void TESTopicInfo::SetAltered(bool abVal)
{
    if (!GetTemporary() && abVal && GetInitialized())
    {
        TESTopic* powner = TESTopic::GetOwnerTopic(this);
        if (powner)
            powner->SetAltered(true);
    }
    TESForm::SetAltered(abVal);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00530360 XB1.2.1 0x82284B88 PC1.2 0x0052FFE0 PC1.1 0x00524F70 PC1.0 0x005253F0 XB1.0 ?.
bool TESTopicInfo::BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        TESTopic* pparenttopic = TESTopic::GetOwnerTopic(this);
        if (pparenttopic)
        {
            if (abAllowParentGroups)
                bretval = pparenttopic->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!bretval && apGroupFORM->iFormID == 7 && pparenttopic->FormIDMatchesWithoutIndex(apGroupFORM->flags))
                bretval = true;
        }
    }
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00530720 XB1.2.1 0x82284A78 PC1.2 0x00530360 PC1.1 0x00524EC0 PC1.0 0x00525290 XB1.0 ?.
bool TESTopicInfo::SavesBefore(TESForm* apForm)
{
    bool bretval = false;
    switch (apForm->GetFormType())
    {
    case DIAL_ID:
        {
            TESTopic* pothertopic = dynamic_cast<TESTopic*>(apForm);
            if (pothertopic)
            {
                TESTopic* pourtopic = TESTopic::GetOwnerTopic(this);
                if (pourtopic != pothertopic)
                    bretval = pourtopic->SavesBefore(pothertopic);
            }
        }
        break;
    case INFO_ID:
        {
            TESTopicInfo* pinfo = dynamic_cast<TESTopicInfo*>(apForm);
            if (pinfo)
            {
                TESTopic* pourtopic = TESTopic::GetOwnerTopic(this);
                TESTopic* pothertopic = TESTopic::GetOwnerTopic(pinfo);
                if (pothertopic && pothertopic != pourtopic)
                    bretval = pourtopic->SavesBefore(pothertopic);
            }
        }
        break;
    default:
        bretval = TESForm::SavesBefore(apForm);
        break;
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005307D0 XB1.2.1 0x82284C48 PC1.2 0x00530410 PC1.1 0x00524FF0 PC1.0 0x00525470 XB1.0 ?.
void TESTopicInfo::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (apOutGroupFORM)
    {
        FORM* parentGroup = &apParentGroup->GroupData;
        apOutGroupFORM->form = 0;
        if (!parentGroup)
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESTopicInfo.cpp", 1131);
        else if (parentGroup->iFormID == 0
            && parentGroup->flags == formEnumString[DIAL_ID].iFormString)
        {
            TESTopic* pparenttopic = TESTopic::GetOwnerTopic(this);
            if (pparenttopic)
            {
                apOutGroupFORM->form = formEnumString[GRUP_ID].iFormString;
                apOutGroupFORM->iFormID = 7;
                apOutGroupFORM->flags = pparenttopic->GetFormID();
                apOutGroupFORM->length = 0;
                apOutGroupFORM->iVersionControl = 0;
            }
        }
        BS_ASSERT_LINE(apOutGroupFORM->form, "C:\\Projects\\tes4\\TES Shared\\TESTopicInfo.cpp", 1164);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00530E90 XB1.2.1 0x82284CC8 PC1.2 0x00530AD0 PC1.1 0x00525880 PC1.0 0x00525D90 XB1.0 ?.
void TESTopicInfo::GetFormDetailedString(BSStringT<char>& aString)
{
    char ptopicstring[260];
    ptopicstring[0] = 0;
    TESTopic* ptopic = TESTopic::GetOwnerTopic(this);
    if (ptopic)
    {
        sprintf(ptopicstring, ", Topic '%s' (%08X)", ptopic->GetFormEditorID(), ptopic->GetFormID());
    }
    char pqueststring[260];
    pqueststring[0] = 0;
    if (ptopic)
    {
        TESQuest* pquest = ptopic->GetOwnerQuest(this);
        if (pquest)
            sprintf(pqueststring, "Quest '%s' (%08X)", pquest->GetFormEditorID(), pquest->GetFormID());
    }
    char ptextstring[260];
    ptextstring[0] = 0;
    TESResponse* presponse = GetResponseList()->GetItem();
    if (presponse)
        sprintf(ptextstring, ", Text: \"%s\"", presponse->GetResponseText());
    aString.SPrintF("%s Form '%s' (%08X): %s%s%s", TESForm::GetFormTypeString(cFormType), "", GetFormID(),
                 pqueststring, ptopicstring, ptextstring);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005303E0 XB1.2.1 0x82284DF8 PC1.2 0x00530060 PC1.1 0x00525050 PC1.0 0x00525500 XB1.0 ?.
void TESTopicInfo::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    if (aiFlags & CHANGE_TOPIC_SAIDONCE)
        bSaidOnce = 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00530410 XB1.2.1 0x82284E48 PC1.2 0x00530090 PC1.1 0x00525080 PC1.0 0x00525530 XB1.0 ?.
void TESTopicInfo::Revert(UInt32 aiFlags)
{
    TESForm::Revert(aiFlags);
    if (aiFlags & CHANGE_TOPIC_SAIDONCE)
        bSaidOnce = 0;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00530FB0 XB1.2.1 0x82284E60 PC1.2 0x00530BF0 PC1.1 0x00525990 PC1.0 0x00525EA0 XB1.0 ?.
bool TESTopicInfo::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != INFO_ID)
        return false;
    if (!apFile->GetOptimizedFile())
        iFileOffset = apFile->GetOffset();
    UInt32 iPrevInfoID = 0xFFFFFFFF;
    UInt32 questID = 0;
    LoadForm(apFile);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            apFile->GetChunkData(&m_Data, 3);
            if ((SInt8)m_Data.type >= 7)
                SetDelete(true);
            if (m_Data.type == 1)
                SetConversationData(0);
            break;
        case 'EMAN':
            {
                UInt32 formID = 0;
                apFile->GetChunkData(formID);
                GetAddTopicList()->Append((TESTopic*)(uintptr_t)formID);
            }
            break;
        case 'FLCT':
            {
                if (!m_pConversationData)
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
                    SetConversationData(0);
#else
                    this->m_pConversationData = new TESConversationData;
#endif
                UInt32 formID = 0;
                apFile->GetChunkData(formID);
                m_pConversationData->m_listLinkFrom.Append((TESTopic*)(uintptr_t)formID);
            }
            break;
        case 'ITSQ':
            apFile->GetChunkData(questID);
            AddCompileIndex(questID, apFile);
            break;
        case 'MANP':
            apFile->GetChunkData(iPrevInfoID);
            if (iPrevInfoID)
                AddCompileIndex(iPrevInfoID, apFile);
            break;
        case 'ADTC':
        case 'TDTC':
            objConditions.Load(apFile);
            break;
        case 'TLCT':
            {
                if (!m_pConversationData)
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
                    SetConversationData(0);
#else
                    m_pConversationData = new TESConversationData;
#endif
                UInt32 formID = 0;
                apFile->GetChunkData(formID);
                m_pConversationData->GetLinkToList()->Append((TESTopic*)(uintptr_t)formID);
            }
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    if (!GetDelete())
    {
        if (!TESTopic::pLastTopic->InsertInfo((TESQuest*)(uintptr_t)questID, this, iPrevInfoID))
        {
            TESTopic* topic = TESTopic::pLastTopic;
            UInt32 topicID = topic->GetFormID();
            Warning("Unable to insert topic info (%08X) into topic '%s' (%08X), quest (%08X).",
                         (GetFormID()), topic->GetFormEditorID(), topicID, questID);
        }
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00530BA0 XB1.2.1 0x82285138 PC1.2 0x005307E0 PC1.1 0x00525590 PC1.0 0x00525A80 XB1.0 ?.
void TESTopicInfo::SetConversationData(TESConversationData* apConversationData)
{
    if (apConversationData)
    {
        if (!m_pConversationData)
            this->m_pConversationData = new TESConversationData;
        m_pConversationData->Copy(this, apConversationData);
    }
    else
    {
        if (m_pConversationData)
        {
            delete m_pConversationData;
            m_pConversationData = 0;
        }
        m_pConversationData = new TESConversationData;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00531200 XB1.2.1 0x82285290 PC1.2 0x00530E40 PC1.1 0x00525BB0 PC1.0 0x005260C0 XB1.0 ?.
void TESTopicInfo::GetInfoDisplayText(BSStringT<char>& aString, bool abFirstOnly)
{
    aString.Free();
    for (BSSimpleList<TESResponse*>* pList = GetResponseList(); pList; )
    {
        TESResponse* pItem = pList->m_item;
        pList = pList->m_pkNext;
        if (pItem)
        {
            aString.operator+=(pItem->GetResponseText());
            if (pList && pList->GetItem())
                aString.operator+=(" | ");
        }
        if (abFirstOnly)
            break;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00531B40 XB1.2.1 0x82285340 PC1.2 0x00531780 PC1.1 0x005264D0 PC1.0 0x00526A00 XB1.0 ?.
void TESTopicInfo::Copy(TESForm* apCopy)
{
    TESTopicInfo* pInfoToCopy = dynamic_cast<TESTopicInfo*>(apCopy);
    if (!pInfoToCopy)
        return;
    CopyAllComponents(apCopy);
    m_Data = pInfoToCopy->m_Data;
    ClearAddTopicList();
    BSSimpleList<TESTopic*>* pTopicList = &pInfoToCopy->m_listAddTopics;
    while (pTopicList && pTopicList->m_item)
    {
        TESTopic* pTopic = pTopicList->m_item;
        pTopicList = pTopicList->m_pkNext;
        m_listAddTopics.AddTail(pTopic);
    }
    ClearResponseList();
    for (BSSimpleList<TESResponse*>* pTopicList = pInfoToCopy->GetResponseList(); pTopicList; )
    {
        TESResponse* pNewResponse = pTopicList->m_item;
        if (!pNewResponse)
            break;
        pTopicList = pTopicList->m_pkNext;
        TESResponse* pResponse = new TESResponse;
        pResponse->Copy(pNewResponse);
        BSSimpleList<TESResponse*>* pResponseList = GetResponseList();
        pResponseList->AddTail(pResponse);
    }
    GetResultScript()->CopyResultScript(pInfoToCopy->GetResultScript());
    this->iInfoIndex = pInfoToCopy->iInfoIndex;
    SetInfoConditions(&pInfoToCopy->objConditions);
    if (pInfoToCopy->m_pConversationData)
        SetConversationData(pInfoToCopy->m_pConversationData);
    SetInitialized(pInfoToCopy->GetInitialized());
}


// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00530430 XB1.2.1 ? PC1.2 0x005300B0 PC1.1 0x005250A0 PC1.0 0x00525550 XB1.0 ?.
void TESTopicInfo::SetInfoConditions(TESCondition* apCond)
{
    if (apCond)
    {
        objConditions.Copy(apCond);
        return;
    }
    TESCondition temp;
    this->objConditions.Copy(&temp);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00530830 XB1.2.1 0x82285568 PC1.2 0x00530470 PC1.1 0x005253E0 PC1.0 0x005258D0 XB1.0 ?.
bool TESTopicInfo::CheckCondition(bool& abDispositionFailure, TESQuest* apQuest, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef)
{
    bool bGoodbye = GetDelete();
    if (bGoodbye)
        return false;
    if (!apQuest)
        return false;
    if (IsSayOnce() && bSaidOnce)
        return false;
    TESCondition* pQuestList = apQuest->GetConditions();
    if (!pQuestList->listConditions.m_pkNext && !pQuestList->listConditions.m_item)
        return this->objConditions.IsTrue(apActionRef, apTargetRef, abDispositionFailure, 0);
    TESCondition* pInfoList = &objConditions;
    if (!pInfoList->listConditions.m_pkNext && !pInfoList->listConditions.m_item)
        return pQuestList->IsTrue(apActionRef, apTargetRef, abDispositionFailure, 0);
    return pQuestList->IsTrue(apActionRef, apTargetRef, abDispositionFailure, pInfoList);
}

// Name & args src: Gamebryo 2.3.0.1. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x005304C0 XB1.2.1 ? PC1.2 0x0046AE80 PC1.1 0x00525130 PC1.0 0x005255E0 XB1.0 ?.
template <>
TESForm* NiTLargeArray<TESForm*>::RemoveAt(UInt32 uiIndex)
{
    if (uiIndex >= m_uiSize)
        return 0;
    TESForm* element = m_pBase[uiIndex];
    m_pBase[uiIndex] = 0;
    if (element)
        m_uiESize--;
    if (uiIndex == m_uiSize - 1)
        m_uiSize = m_uiSize - 1;
    return element;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0052EC70 XB1.2.1 ? PC1.2 F0x0052FF40 PC1.1 F0x00523750 PC1.0 F0x00523BB0 XB1.0 ?.
bool TESTopicInfo::SavesBefore(FORM* apGroupFORM)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString)
    {
        switch (apGroupFORM->iFormID)
        {
        case 0:
            bretval = TESForm::SavesBefore(apGroupFORM);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            bretval = false;
            break;
        case 7:
            {
                TESTopic* pothertopic = dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(apGroupFORM->flags));
                if (pothertopic)
                    bretval = SavesBefore(pothertopic);
            }
            break;
#if OBLIVION_VERSION < OBLIVION_1_1_425
        default:
            BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESTopicInfo.cpp", 1045);
            break;
#endif
        }
    }
    return bretval;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00530A10 XB1.2.1 ? PC1.2 0x00530650 PC1.1 0x00525480 PC1.0 0x00525970 XB1.0 ?.
void TESConversationData::Copy(TESTopicInfo* apOwner, TESConversationData* apDataToCopy)
{
    if (!apDataToCopy)
        return;
    ClearLists();
    BSSimpleList<TESTopic*>* pIter = 0;
    TESTopic* pTopic = 0;
    pIter = apDataToCopy->GetLinkToList();
    while (pIter && pIter->GetItem())
    {
        pTopic = pIter->GetItem();
        pIter = pIter->GetNext();
        GetLinkToList()->AddTail(pTopic);
    }
    pIter = &apDataToCopy->m_listLinkFrom;
    pTopic = 0;
    while (pIter && pIter->GetItem())
    {
        pTopic = pIter->GetItem();
        pIter = pIter->GetNext();
        m_listLinkFrom.AddTail(pTopic);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00531270 XB1.2.1 ? PC1.2 0x00530EB0 PC1.1 0x00525C20 PC1.0 0x00526130 XB1.0 ?.
void TESTopicInfo::CloneResponseList(ResponseListWrapper& aResponseListWrapper)
{
    aResponseListWrapper.CopyResponseList(GetResponseList());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005308D0 XB1.2.1 ? PC1.2 0x00530510 PC1.1 0x00525120 PC1.0 0x005255D0 XB1.0 ?.
void TESTopicInfo::AddTopicList()
{
    pPlayer->AddTopics(&m_listAddTopics);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00531470 XB1.2.1 0x82285B58 PC1.2 0x005310B0 PC1.1 0x00525E20 PC1.0 0x00526350 XB1.0 ?.
void TESTopicInfo::RunResult(TESObjectREFR* apRef)
{
    if (!apRef)
        return;
    Script* apResultScript = GetResultScript();
    if (Script::GetProcessScripts() && apResultScript && apResultScript->GetHeader()->dataSize)
        apResultScript->Run(apRef, apRef->GetExtra()->GetScriptLocals(), 0, 1);
    if (!IsInfoRefusal())
    {
        bSaidOnce = 1;
        AddChange(CHANGE_TOPIC_SAIDONCE);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005314D0 XB1.2.1 0x82283F50 PC1.2 0x00531110 PC1.1 0x00525E80 PC1.0 0x005263B0 XB1.0 ?.
void TESConversationData::InitItem(TESForm* apOwner)
{
    BSSimpleList<TESTopic*>* pLastList = 0;
    BSSimpleList<TESTopic*>* pList = &m_listLinkTo;
    TESFile* pownerFile = apOwner ? apOwner->GetFile(-1) : 0;
    {
        while (pList && pList->GetItem())
        {
            UInt32 tempint = (UInt32)(uintptr_t)pList->GetItem();
            TESForm::AddCompileIndex(tempint, pownerFile);
            TESTopic* pTopic = dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(tempint));
            if (!pTopic)
            {
                if (!pList->GetNext() && pLastList)
                {
                    pLastList->Remove((TESTopic*)(uintptr_t)tempint);
                    pList = pLastList->m_pkNext;
                }
                else
                    pList->RemoveHead();
                TESTopicInfo* pinfo = dynamic_cast<TESTopicInfo*>(apOwner);
                TESTopic* ptopic = TESTopic::GetOwnerTopic(pinfo);
                TESQuest* pquest = ptopic->GetOwnerQuest(pinfo);
                BSStringT<char> infotext;
                pinfo->GetInfoDisplayText(infotext, true);
                char formstring[0x104];
                UInt32 uiTopicID = ptopic->GetFormID();
                UInt32 uiQuestID = ((TESForm*)pquest)->GetFormID();
                UInt32 uiInfoID = pinfo->GetFormID();
                sprintf(formstring, "TopicInfo %08X \"%s\" in Quest %s (%08x) Topic %s (%08x)", uiInfoID, infotext.m_data,
                    ((TESForm*)pquest)->GetFormEditorID(), uiQuestID, ptopic->GetFormEditorID(), uiTopicID);
                Warning("Unable to find topic (%08X) for conversation data 'Link To' on %s", tempint, formstring);
            }
            else
            {
                pList->m_item = pTopic;
                pLastList = pList;
                pList = pList->m_pkNext;
            }
        }
    }
    pLastList = 0;
    pList = &m_listLinkFrom;
    {
        while (pList && pList->GetItem())
        {
            UInt32 tempint = (UInt32)(uintptr_t)pList->GetItem();
            TESForm::AddCompileIndex(tempint, pownerFile);
            TESTopic* pTopic = dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(tempint));
            if (!pTopic)
            {
                if (!pList->GetNext() && pLastList)
                {
                    pLastList->Remove((TESTopic*)(uintptr_t)tempint);
                    pList = pLastList->m_pkNext;
                }
                else
                    pList->RemoveHead();
                TESTopicInfo* pinfo = dynamic_cast<TESTopicInfo*>(apOwner);
                TESTopic* ptopic = TESTopic::GetOwnerTopic(pinfo);
                TESQuest* pquest = ptopic->GetOwnerQuest(pinfo);
                BSStringT<char> infotext;
                pinfo->GetInfoDisplayText(infotext, true);
                char formstring[0x104];
                UInt32 uiTopicID = ptopic->GetFormID();
                UInt32 uiQuestID = ((TESForm*)pquest)->GetFormID();
                UInt32 uiInfoID = pinfo->GetFormID();
                sprintf(formstring, "TopicInfo %08X \"%s\" in Quest %s (%08x) Topic %s (%08x)", uiInfoID, infotext.m_data,
                    ((TESForm*)pquest)->GetFormEditorID(), uiQuestID, ptopic->GetFormEditorID(), uiTopicID);
                Warning("Unable to find topic (%08X) for conversation data 'Link From' on %s", tempint, formstring);
            }
            else
            {
                pList->m_item = pTopic;
                pLastList = pList;
                pList = pList->m_pkNext;
            }
        }
    }
}

// INIT PC1.2.1 0x009E4220 XB1.2.1 0x829E5E10 PC1.2 0x009E3F40 PC1.1 0x009B1C00 PC1.0 0x009A4A80 XB1.0 ?.
// DEST PC1.2.1 0x00A1C540 XB1.2.1 ? PC1.2 0x00A1C260 PC1.1 0x009F2470 PC1.0 0x009E0DF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36530 XB1.2.1 ? PC1.2 0x00B36530 PC1.1 0x00AF4C70 PC1.0 0x00ADC1C0 XB1.0 ?. Name src: OR PDB
Script cResultScript;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESResponse::SetResponseText(const char* apText)
{
    cResponseText.Set(apText, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<TESTopic*>* TESTopicInfo::GetAddTopicList()
{
    return &m_listAddTopics;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESTopicInfo::SetRandom(bool abSet)
{
    if (abSet) m_Data.flags |= 0x2;
    else m_Data.flags &= ~0x2;
}

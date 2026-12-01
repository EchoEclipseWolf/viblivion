// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Dialogue/DialogueItem.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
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
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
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
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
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
#include "TESShared/TESForm.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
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
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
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

// FUNCTION PC1.2.1 0x006B81D0 XB1.2.1 0x82283CB8 PC1.2 0x006B7BB0 PC1.1 0x0069EE80 PC1.0 0x0069EE80 XB1.0 ?.
DialogueItem::~DialogueItem()
{
    BSSimpleList<DialogueResponse*>* pList = this ? &lResponses : 0;
    while (pList && !pList->IsEmpty())
    {
        delete pList->m_item;
        pList->RemoveHead();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7BA0 XB1.2.1 ? PC1.2 0x006B7590 PC1.1 0x0069E810 PC1.0 0x0069E850 XB1.0 ?.
bool DialogueItem::FirstResponse()
{
    pCurrentResponse = &lResponses;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7C00 XB1.2.1 ? PC1.2 0x006B75F0 PC1.1 0x0069E8A0 PC1.0 0x0069E8E0 XB1.0 ?.
bool DialogueItem::NextResponse()
{
    if (pCurrentResponse)
        this->pCurrentResponse = this->pCurrentResponse->m_pkNext;
    return pCurrentResponse != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7C20 XB1.2.1 ? PC1.2 0x006B6ED0 PC1.1 0x0069E1A0 PC1.0 0x0069E1A0 XB1.0 ?.
DialogueResponse* DialogueItem::GetCurrentResponse()
{
    if (pCurrentResponse)
        return this->pCurrentResponse->m_item;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
DialogueItem* Conversation::GetCurrentItem()
{
    BSSimpleList<DialogueItem*>* pCurrent = pCurrentItem;
    return pCurrent ? pCurrent->m_item : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7C30 XB1.2.1 0x82473B18 PC1.2 0x006B7610 PC1.1 0x0069E820 PC1.0 0x0069E860 XB1.0 ?.
void DialogueItem::RunResult()
{
    if (!pInfo)
        return;
    if (!this->pInfo->IsRunImmediately())
    {
        pInfo->AddTopicList();
        pInfo->RunResult(pSpeaker);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x006B74F0 XB1.2.1 ? PC1.2 F0x006B6EE0 PC1.1 F0x0069E8C0 PC1.0 F0x0069E1B0 XB1.0 ?.
void DialogueItem::SetCurrentResponse(DialogueResponse* apDialogueResponse)
{
    for (BSSimpleList<DialogueResponse*>* plist = &lResponses; plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
    {
        if (apDialogueResponse == plist->m_item)
        {
            pCurrentResponse = plist;
            return;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B74F0 XB1.2.1 ? PC1.2 0x006B6EE0 PC1.1 0x0069E8C0 PC1.0 0x0069E1B0 XB1.0 ?.
void Conversation::SetCurrentItem(DialogueItem* apDialogueItem)
{
    for (BSSimpleList<DialogueItem*>* plist = &lDialogueItems; plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
    {
        if (apDialogueItem == plist->m_item)
        {
            pCurrentItem = plist;
            return;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B7520 XB1.2.1 ? PC1.2 0x006B6F10 PC1.1 0x0069E1B0 PC1.0 0x0069E1F0 XB1.0 ?.
UInt16 Conversation::GetDialogueItemIndex(DialogueItem* apDialogueItem)
{
    SInt16 iindex = 0;
    for (BSSimpleList<DialogueItem*>* plist = &lDialogueItems; plist && (plist->m_pkNext || plist->m_item); plist = plist->m_pkNext)
    {
        if (apDialogueItem == plist->m_item)
            return iindex;
        iindex++;
    }
    Warning("When trying to get a dialogue item index, the dialogue item was not found in the dialogue items list.");
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B7C60 XB1.2.1 ? PC1.2 0x006B7640 PC1.1 0x0069E900 PC1.0 0x0069E900 XB1.0 ?.
UInt16 DialogueItem::GetDialogueResponseIndex(DialogueResponse* apDialogueResponse)
{
    SInt16 iindex = 0;
    for (BSSimpleList<DialogueResponse*>* plist = &lResponses; plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
    {
        if (apDialogueResponse == plist->m_item)
            return iindex;
        iindex++;
    }
    Warning("When trying to get a dialogue response index, the dialogue item was not found in the dialogue responses list.");
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B7560 XB1.2.1 ? PC1.2 0x006B6F50 PC1.1 0x0069E1F0 PC1.0 0x0069E230 XB1.0 ?.
DialogueItem* Conversation::GetDialogueItemByIndex(SInt16 aiIndex)
{
    SInt16 iindex = 0;
    for (BSSimpleList<DialogueItem*>* plist = &lDialogueItems; plist && (plist->m_pkNext || plist->m_item); plist = plist->m_pkNext)
    {
        if (iindex == aiIndex)
            return plist->m_item;
        iindex++;
    }
    Warning("When trying to get a dialogue item by its index, the index was larger than the size of the dialogue items list.");
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B7CA0 XB1.2.1 ? PC1.2 0x006B7680 PC1.1 0x0069E940 PC1.0 0x0069E940 XB1.0 ?.
DialogueResponse* DialogueItem::GetDialogueResponseByIndex(SInt16 aiIndex)
{
    SInt16 iindex = 0;
    for (BSSimpleList<DialogueResponse*>* plist = &lResponses; plist && (plist->m_pkNext || plist->m_item); plist = plist->m_pkNext)
    {
        if (iindex == aiIndex)
            return plist->m_item;
        iindex++;
    }
    Warning("When trying to get a dialogue response by its index, the index was larger than the size of the dialogue responses list.");
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B7CF0 XB1.2.1 ? PC1.2 0x006B76D0 PC1.1 0x0069E990 PC1.0 0x0069E990 XB1.0 ?.
UInt16 DialogueItem::GetSaveSize()
{
    UInt16 isize = 1;
    for (BSSimpleList<DialogueResponse*>* plist = &lResponses; plist && (plist->m_pkNext || plist->m_item); plist = plist->m_pkNext)
        isize += plist->m_item->GetSaveSize();
    return isize + 0x11;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B7D30 XB1.2.1 0x82473C48 PC1.2 0x006B7710 PC1.1 0x0069E9D0 PC1.0 0x0069E9D0 XB1.0 ?.
void DialogueItem::SaveGame()
{
    UInt8 ccount = 0;
    UInt8* pcount = (UInt8*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&ccount, 1);
    BSSimpleList<DialogueResponse*>* plist = &lResponses;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        plist->m_item->SaveGame();
        ccount++;
        plist = plist->m_pkNext;
    }
    *pcount = ccount;
    char ccurrentResponse = -1;
    if (pCurrentResponse)
    {
        ccurrentResponse = (SInt8)GetDialogueResponseIndex(pCurrentResponse->GetItem());
    }
    pSaveLoadGame->SaveGameData(&ccurrentResponse, 1);
    UInt32 iinfoID = 0;
    if (pInfo)
        iinfoID = this->pInfo->GetFormID();
    pSaveLoadGame->SaveNumericID(&iinfoID, 4);
    UInt32 itopicID = 0;
    if (pTopic)
        itopicID = this->pTopic->GetFormID();
    pSaveLoadGame->SaveNumericID(&itopicID, 4);
    UInt32 iquestID = 0;
    if (pQuest)
        iquestID = this->pQuest->GetFormID();
    pSaveLoadGame->SaveNumericID(&iquestID, 4);
    UInt32 ispeakerID = 0;
    if (pSpeaker)
        ispeakerID = this->pSpeaker->GetFormID();
    pSaveLoadGame->SaveNumericID(&ispeakerID, 4);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7E50 XB1.2.1 0x82473DB8 PC1.2 0x006B7830 PC1.1 0x0069EAF0 PC1.0 0x0069EAF0 XB1.0 ?.
void DialogueItem::LoadGame()
{
    UInt8 ccount;
    pSaveLoadGame->LoadGameData(&ccount, 1);
    UInt32 i = 0;
    while (i < ccount)
    {
        DialogueResponse* presponse = new DialogueResponse();
        presponse->LoadGame();
        if (presponse)
            lResponses.AddTail(presponse);
        ++i;
    }
    char ccurrentResponse;
    pSaveLoadGame->LoadGameData(&ccurrentResponse, 1);
    if (ccurrentResponse != -1)
    {
        DialogueResponse* pItem = GetDialogueResponseByIndex(ccurrentResponse);
        for (BSSimpleList<DialogueResponse*>* pNode = &this->lResponses; pNode; pNode = pNode->m_pkNext)
        {
            if (pNode->IsEmpty())
                break;
            if (pItem == pNode->m_item)
            {
                pCurrentResponse = pNode;
                break;
            }
        }
    }
    else
        this->pCurrentResponse = 0;
    UInt32 iinfoID;
    pSaveLoadGame->LoadNumericID(&iinfoID, 4);
    if (iinfoID)
        pInfo = dynamic_cast<TESTopicInfo*>(TESForm::GetFormByNumericID(iinfoID));
    UInt32 itopicID;
    pSaveLoadGame->LoadNumericID(&itopicID, 4);
    if (itopicID)
        pTopic = dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(itopicID));
    UInt32 iquestID;
    pSaveLoadGame->LoadNumericID(&iquestID, 4);
    if (iquestID)
        pQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(iquestID));
    UInt32 ispeakerID;
    pSaveLoadGame->LoadNumericID(&ispeakerID, 4);
    pSpeaker = (TESObjectREFR*)(uintptr_t)ispeakerID;
}

// FUNCTION PC1.2.1 0x006B7BE0 XB1.2.1 ? PC1.2 0x006B75D0 PC1.1 0x0069E880 PC1.0 0x0069E8C0 XB1.0 ?.
DialogueItem::DialogueItem()
{
    pInfo = 0;
    pTopic = 0;
    pQuest = 0;
    pSpeaker = 0;
}

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B80D0 XB1.2.1 0x82473A20 PC1.2 0x006B7AB0 PC1.1 0x0069ED00 PC1.0 0x0069ED00 XB1.0 ?.
DialogueItem::DialogueItem(TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo, TESObjectREFR* apSpeaker)
{
    pCurrentResponse = 0;
    this->pInfo = 0;
    if (apTopic && apInfo && apQuest)
    {
        this->pQuest = apQuest;
        this->pInfo = apInfo;
        this->pTopic = apTopic;
        this->pSpeaker = apSpeaker;
        ResponseListWrapper lResponseList;
        apInfo->CloneResponseList(lResponseList);
        BSSimpleList<TESResponse*>* pList = &lResponseList.m_listResponses;
        while (pList)
        {
            if (!pList->GetItem())
                break;
            TESResponse* pResponse = pList->m_item;
            pList = pList->m_pkNext;
            lResponses.Append(new DialogueResponse(apQuest, apTopic, apInfo, apSpeaker, pResponse));
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B7BB0 XB1.2.1 ? PC1.2 0x006B75A0 PC1.1 0x0069E850 PC1.0 0x0069E890 XB1.0 ?.
void DialogueItem::InitLoadGame()
{
    UInt32 ispeakerID = (UInt32)(uintptr_t)pSpeaker;
    if (ispeakerID)
        this->pSpeaker = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(ispeakerID));
}

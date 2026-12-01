// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/ReferenceProcessList.cpp).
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
#include "BSShared/BSFurnitureMarker.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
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
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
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
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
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
#include "TESShared/BSTaskManager.h"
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
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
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
#include "TESShared/TempEffects/BSTempEffectDecal.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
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
#include "TESShared/TESFurniture.h"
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
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

#ifndef __clang__  // defined in another unit; clang rejects instantiating it here
template void BSSimpleList<void*>::Append(void* item);
#endif

// Orders actors by the date, then the time they were last processed, oldest last.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067B080 XB1.2.1 0x824300E0 PC1.2 0x0067AAC0 PC1.1 0x00665080 PC1.0 0x006651F0 XB1.0 ?.
SInt32 CompareLastProcessTime(Actor* apA, Actor* apB)
{
    float fTimeA = apA->GetLastTimeProcessed();
    float fDateA = apA->GetLastDateProcessed();
    float fTimeB = apB->GetLastTimeProcessed();
    float fDateB = apB->GetLastDateProcessed();
    if (fDateB > fDateA)
        return 1;
    if (fDateB < fDateA)
        return -1;
    if (fTimeB > fTimeA)
        return 1;
    if (fTimeB < fTimeA)
        return -1;
    return 0;
}

// FUNCTION PC1.2.1 0x0067B240 XB1.2.1 ? PC1.2 0x0067AC20 PC1.1 0x00665230 PC1.0 0x00665340 XB1.0 ?.
ReferenceProcessList::ReferenceProcessList()
{
    MobList.m_item = 0;
    MobList.m_pkNext = 0;
    pTail = &MobList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
BSSimpleList<MobileObject*>* ReferenceProcessList::GetHead()
{
    return &MobList;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067B260 XB1.2.1 0x8242FE60 PC1.2 0x0067AC40 PC1.1 0x00665260 PC1.0 0x00665370 XB1.0 ?.
void ReferenceProcessList::AddReference(MobileObject* apActor, bool abAfter, bool abInsert, MobileObject* apInsertActor)
{
    if (apActor == (Actor*)pPlayer)
        return;
    if (!abInsert)
    {
        if (!abAfter)
        {
            MobList.AddHead(apActor);
            apActor->GetCurrentAIProcess()->GetLastTimeProcessed();
            pTail->m_item->GetCurrentAIProcess()->GetLastTimeProcessed();
        }
        else
        {
            pTail->Append(apActor);
            apActor->GetCurrentAIProcess()->GetLastTimeProcessed();
            MobList.m_item->GetCurrentAIProcess()->GetLastTimeProcessed();
        }
    }
    else
    {
        for (BSSimpleList<MobileObject*>* plist = &MobList; plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            if (plist->m_item == apInsertActor)
            {
                if (abAfter)
                {
                    if (plist->m_pkNext)
                        plist->m_pkNext->AddHead(apActor);
                    else
                        plist->Append(apActor);
                }
                else
                    plist->AddHead(apActor);
                break;
            }
        }
    }
    if (pTail->GetNext())
        pTail = pTail->GetNext();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067B320 XB1.2.1 0x8242FF20 PC1.2 0x0067AD00 PC1.1 0x00665320 PC1.0 0x00665430 XB1.0 ?.
bool ReferenceProcessList::RemoveReference(MobileObject* apActor, BSSimpleList<MobileObject*>* apStartSearch)
{
    bool bResult = false;
    BSSimpleList<MobileObject*>* plist = &MobList;
    BSSimpleList<MobileObject*>* pprev = 0;
    ReferenceProcessList* pHigh = &g_processManager.HighReferenceProcessList;
    if ((this == pHigh && MobList.ItemsInList() == 2) || (g_processManager.pprevmoblist && apActor == g_processManager.pprevmoblist->GetItem()))
        g_processManager.pprevmoblist = 0;
    if (g_processManager.pmoblist && apActor == g_processManager.pmoblist->GetItem())
        g_processManager.pmoblist = 0;
    if (apStartSearch)
        plist = apStartSearch;
    MobileObject*pitem = 0;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        pitem = (Actor*)plist->m_item;
        if (pitem == apActor)
            break;
        pprev = plist;
        plist = plist->m_pkNext;
    }
    if (plist && pitem == apActor)
    {
    if (pprev)
    {
        pprev->Remove(apActor);
        if (plist == pTail)
            pTail = pprev;
    }
    else
    {
        MobList.RemoveHead();
        if (!MobList.GetNext())
            pTail = &MobList;
    }
    bool bDeleted = apActor->GetDelete();
    if (bDeleted && !pSaveLoadGame->GetLoading())
        apActor->DeleteCurrentProcess();
    bResult = true;
    }
    return bResult;
}

// Sorts an array of actors between two indices.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067B110 XB1.2.1 0x824301D0 PC1.2 0x0067AB50 PC1.1 0x00665110 PC1.0 0x00665280 XB1.0 ?.
void QuickSortMobArray(Actor** apMobArray, SInt32 aiLeft, SInt32 aiRight)
{
    SInt32 itempLeft = aiLeft;
    SInt32 iRightHold = aiRight;
    Actor* ppivot = apMobArray[aiLeft];
    while (aiLeft < aiRight)
    {
        while (CompareLastProcessTime(apMobArray[aiRight], ppivot) <= 0 && aiLeft < aiRight)
            aiRight--;
        if (aiLeft != aiRight)
            apMobArray[aiLeft++] = apMobArray[aiRight];
        while (CompareLastProcessTime(apMobArray[aiLeft], ppivot) >= 0 && aiLeft < aiRight)
            aiLeft++;
        if (aiLeft != aiRight)
            apMobArray[aiRight--] = apMobArray[aiLeft];
    }
    apMobArray[aiLeft] = ppivot;
    SInt32 iPivot = aiLeft;
    aiLeft = itempLeft;
    aiRight = iRightHold;
    if (aiLeft < iPivot)
        QuickSortMobArray(apMobArray, aiLeft, iPivot - 1);
    if (aiRight > iPivot)
        QuickSortMobArray(apMobArray, iPivot + 1, aiRight);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067B430 XB1.2.1 0x82430300 PC1.2 0x0067AE10 PC1.1 0x00665440 PC1.0 0x00665550 XB1.0 ?.
void ReferenceProcessList::SortProcessList()
{
    if (!this)
        return;
    UInt32 icounter = MobList.ItemsInList();
    if (!icounter)
        return;
    Actor** pmobArray = new Actor*[icounter];
    BSSimpleList<MobileObject*>* plist = &MobList;
    Actor** ppOut = pmobArray;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        *ppOut++ = (Actor*)plist->m_item;
        plist = plist->m_pkNext;
    }
    MobList.RemoveAll();
    QuickSortMobArray(pmobArray, 0, icounter - 1);
    for (SInt32 i = icounter - 1; i >= 0; i--)
        MobList.AddHead(pmobArray[i]);
    delete pmobArray;
    pTail = &MobList;
    while (pTail->GetNext())
        pTail = pTail->GetNext();
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
ReferenceProcessList::~ReferenceProcessList()
{
    MobList.RemoveAll();
}

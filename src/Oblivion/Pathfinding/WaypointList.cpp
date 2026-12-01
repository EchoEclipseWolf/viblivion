// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/WaypointList.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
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
#include "Oblivion/AI/Creature.h"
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
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/WaypointNode.h"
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
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

class GameSettingCollection;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068C6E0 XB1.2.1 ? PC1.2 0x0068C0B0 PC1.1 0x00675EB0 PC1.0 0x006761F0 XB1.0 ?.
void WaypointList::ClearList()
{
    ClearNodeAndAfter(pRootNode);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068C0F0 XB1.2.1 0x82443C40 PC1.2 0x0068BAC0 PC1.1 0x00675750 PC1.0 0x00675A90 XB1.0 ?.
void WaypointList::ClearNodeAndAfter(WaypointNode* apNode)
{
    if (!apNode)
        return;
    WaypointNode* ptestnode = pRootNode;
    if (apNode == ptestnode)
    {
        pRootNode = 0;
        pTailNode = 0;
    }
    WaypointNode* plastnode = 0;
    while (ptestnode)
    {
        if (ptestnode == apNode)
        {
            WaypointNode* pkillnode = apNode;
            do
            {
                WaypointNode* pnext = pkillnode->GetNext();
                delete pkillnode;
                pkillnode = pnext;
            } while (pkillnode);
            break;
        }
        plastnode = ptestnode;
        ptestnode = ptestnode->GetNext();
    }
    if (plastnode)
    {
        plastnode->SetNext(0);
        pTailNode = plastnode;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068BED0 XB1.2.1 0x82443FC8 PC1.2 0x0068B8A0 PC1.1 0x006754B0 PC1.0 0x006757F0 XB1.0 ?.
WaypointNode* WaypointList::AddNode(const NiPoint3& aCoord)
{
    WaypointNode* pnewnode = new WaypointNode;
    pnewnode->SetCoord(aCoord);
    if (GetTailNode())
        GetTailNode()->SetNext(pnewnode);
    else
        pRootNode = pnewnode;
    pTailNode = pnewnode;
    return pnewnode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068C280 XB1.2.1 0x82444068 PC1.2 0x0068BC50 PC1.1 0x006758E0 PC1.0 0x00675C20 XB1.0 ?.
WaypointNode* WaypointList::InsertNodeAfter(const NiPoint3& aCoord, WaypointNode* apAfterNode)
{
    if (apAfterNode)
    {
        WaypointNode* pPrevious;
        if (FindNode(apAfterNode, pPrevious))
        {
            WaypointNode* pnewnode = new WaypointNode;
            pnewnode->SetCoord(aCoord);
            pnewnode->SetNext(apAfterNode->GetNext());
            apAfterNode->SetNext(pnewnode);
            return pnewnode;
        }
        return AddNode(aCoord);
    }
    WaypointNode* pnewnode = new WaypointNode;
    pnewnode->SetCoord(aCoord);
    if (GetRootNode())
        pnewnode->SetNext(GetRootNode());
    else
        pTailNode = pnewnode;
    pRootNode = pnewnode;
    return pnewnode;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068C010 XB1.2.1 ? PC1.2 0x0068B9E0 PC1.1 0x00675670 PC1.0 0x006759B0 XB1.0 ?.
bool WaypointList::CheckNodeCount(UInt32 aiMaxCount)
{
    UInt32 icount = 0;
    WaypointNode* pnode = pRootNode;
    while (pnode)
    {
        icount++;
        pnode = pnode->GetNext();
        if (!pnode)
            break;
        if (icount >= aiMaxCount)
            return false;
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068BE80 XB1.2.1 ? PC1.2 0x0068B850 PC1.1 0x00675460 PC1.0 0x006757A0 XB1.0 ?.
void WaypointList::RemoveNode(WaypointNode* apNode, WaypointNode* apPrecedingNode)
{
    if (!apNode)
        return;
    if (apPrecedingNode)
        apPrecedingNode->SetNext(apNode->GetNext());
    if (apNode == pRootNode)
        pRootNode = apNode->GetNext();
    if (apNode == pTailNode)
        pTailNode = apPrecedingNode;
    delete apNode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068C170 XB1.2.1 ? PC1.2 0x0068BB40 PC1.1 0x006757D0 PC1.0 0x00675B10 XB1.0 ?.
void WaypointList::RemoveNode(WaypointNode* apNode)
{
    WaypointNode* pPrevious = 0;
    if (FindNode(apNode, pPrevious))
        RemoveNode(apNode, pPrevious);
}

// GLOBAL PC1.2.1 0x00B3C0A0 XB1.2.1 ? PC1.2 0x00B3C0A0 PC1.1 0x00AFEC80 PC1.0 0x00AE53A8 XB1.0 ?. Name src: inferred
extern NiPointer<NiRefObject> g_spWaypointMarker;

// Number of live waypoint lists.
// GLOBAL PC1.2.1 0x00B3C09C XB1.2.1 ? PC1.2 0x00B3C09C PC1.1 0x00AFEC44 PC1.0 0x00AE536C XB1.0 ?. Name src: inferred
UInt32 g_uiWaypointMarkerRefCount;
// Debug marker shared by the waypoint lists.

class NiTriShape;
NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);

// FUNCTION PC1.2.1 0x0068C040 XB1.2.1 ? PC1.2 0x0068BA10 PC1.1 0x006756A0 PC1.0 0x006759E0 XB1.0 ?.
WaypointList::WaypointList()
{
    pRootNode = 0;
    pTailNode = 0;
    if (!g_uiWaypointMarkerRefCount)
        g_spWaypointMarker = (NiRefObject*)MakeTriPoint(10.0f, NiColorA(0.0f, 1.0f, 0.0f, 1.0f));
    g_uiWaypointMarkerRefCount++;
}

bool CloseEnough(const NiPoint3* apA, const NiPoint3* apB, float afDistance);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068BE10 XB1.2.1 0x82443D58 PC1.2 0x0068B7E0 PC1.1 0x006753F0 PC1.0 0x00675730 XB1.0 ?.
bool WaypointList::RemoveBeforeNode(const NiPoint3& aCoord, UInt32 aiCheckDepth)
{
    WaypointNode* plastnode = 0;
    WaypointNode* pnode = pRootNode;
    while (pnode)
    {
        if (CloseEnough(&aCoord, &pnode->GetCoord(), 1.0f))
            break;
        if (!--aiCheckDepth)
        {
            pnode = 0;
            break;
        }
        plastnode = pnode;
        pnode = pnode->GetNext();
    }
    bool bResult = false;
    if (pnode)
    {
        if (plastnode)
            ClearNodesBetweenNodes(pRootNode, plastnode);
        bResult = true;
    }
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068C1B0 XB1.2.1 0x82443EE8 PC1.2 0x0068BB80 PC1.1 0x00675810 PC1.0 0x00675B50 XB1.0 ?.
void WaypointList::RemoveRedundantNodes()
{
    for (WaypointNode* ptestnode = pRootNode; ptestnode; ptestnode = ptestnode->GetNext())
    {
        WaypointNode* pduplicatenode = 0;
        for (WaypointNode* pcompnode = ptestnode->GetNext(); pcompnode; pcompnode = pcompnode->GetNext())
        {
            const NiPoint3* pPos = &ptestnode->GetCoord();
            const NiPoint3* pOtherPos = &pcompnode->GetCoord();
            if (pOtherPos->x == pPos->x && pOtherPos->y == pPos->y && pOtherPos->z == pPos->z)
                pduplicatenode = pcompnode;
        }
        if (pduplicatenode)
        {
            WaypointNode* pdeletenode = ptestnode->GetNext();
            ptestnode->SetNext(pduplicatenode->GetNext());
            if (!pduplicatenode->GetNext())
            {
                ClearNodeAndAfter(pdeletenode);
                pTailNode = ptestnode;
            }
            else
                ClearNodesBetweenNodes(pdeletenode, pduplicatenode);
        }
    }
}

// INIT PC1.2.1 0x009FE9F0 XB1.2.1 ? PC1.2 0x009FE710 PC1.1 0x009D2E30 PC1.0 0x009C26E0 XB1.0 ?.
// DEST PC1.2.1 0x00A25F60 XB1.2.1 ? PC1.2 0x00A25C80 PC1.1 0x009FA110 PC1.0 0x009E8A90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0A0 XB1.2.1 ? PC1.2 0x00B3C0A0 PC1.1 0x00AFEC80 PC1.0 0x00AE53A8 XB1.0 ?. Name src: inferred
NiPointer<NiRefObject> g_spWaypointMarker;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068C9B0 XB1.2.1 ? PC1.2 0x0068C380 PC1.1 0x00675F10 PC1.0 0x00676250 XB1.0 ?.
WaypointList::~WaypointList()
{
    ClearNodeAndAfter(pRootNode);
    if (!--g_uiWaypointMarkerRefCount)
        g_spWaypointMarker = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068C6F0 XB1.2.1 ? PC1.2 0x0068C0C0 PC1.1 0x00675EC0 PC1.0 0x00676200 XB1.0 ?.
void WaypointList::CopyList(WaypointList* apCopy)
{
    ClearNodeAndAfter(pRootNode);
    if (apCopy)
    {
        WaypointNode* pcopynode = (WaypointNode*)apCopy->pRootNode;
        while (pcopynode)
        {
            AddNode(pcopynode->GetCoord());
            pcopynode = pcopynode->GetNext();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068BDA0 XB1.2.1 0x82443CD0 PC1.2 0x0068B770 PC1.1 0x00675380 PC1.0 0x006756C0 XB1.0 ?.
void WaypointList::ClearNodesBetweenNodes(WaypointNode* apFirst, WaypointNode* apLast)
{
    if (apFirst && apLast)
    {
        WaypointNode* pCurrent = apFirst;
        WaypointNode* pAfter = apLast->GetNext();
        do
        {
            WaypointNode* pNext = pCurrent->GetNext();
            delete pCurrent;
            if (pCurrent == apLast)
                break;
            pCurrent = pNext;
        } while (pCurrent);
        WaypointList* pList = this;
        if (apFirst == pList->pRootNode)
            pList->pRootNode = pAfter;
        if (apLast == pList->pTailNode)
            pList->pTailNode = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068C3A0 XB1.2.1 0x82444108 PC1.2 0x0068BD70 PC1.1 0x006759F0 PC1.0 0x00675D30 XB1.0 ?.
void WaypointList::InsertSegmentBefore(const NiPoint3& aStartCoord, const NiPoint3& aEndCoord, WaypointNode* apBeforeNode)
{
    if (apBeforeNode)
    {
        WaypointNode* pPrevious = 0;
        if (FindNode(apBeforeNode, pPrevious))
        {
            WaypointNode* pendnode = new WaypointNode;
            pendnode->SetCoord(aEndCoord);
            WaypointNode* pstartnode = new WaypointNode;
            pstartnode->SetCoord(aStartCoord);
            pstartnode->SetNext(pendnode);
            pendnode->SetNext(apBeforeNode);
            if (pPrevious)
                pPrevious->SetNext(pstartnode);
            else
                pRootNode = pstartnode;
            return;
        }
    }
    AddNode(aStartCoord);
    AddNode(aEndCoord);
}

// Adds a waypoint for each path point from one point back along its parents, ahead of a waypoint
// (at the end when there is none), so the waypoints run from the first parent to the point.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068C4E0 XB1.2.1 0x82444268 PC1.2 0x0068BEB0 PC1.1 0x00675B20 PC1.0 0x00675E60 XB1.0 ?.
void WaypointList::InsertPathPointsBefore(TESPathGridPoint* apPathPoint, WaypointNode* apBeforeNode, bool abNoPreferred)
{
    if (!apPathPoint)
        return;
    WaypointNode* pprevnode = pTailNode;
    WaypointNode* pnextnode = 0;
    if (apBeforeNode && FindNode(apBeforeNode, pprevnode))
        pnextnode = apBeforeNode;
    WaypointNode* pnewnode;
    do
    {
        pnewnode = new WaypointNode;
        pnewnode->SetCoord(apPathPoint->GetCoord());
        pnewnode->SetPathPoint(true);
        if (!abNoPreferred)
            pnewnode->SetPreferred(apPathPoint->IsPreferredPoint());
        pnewnode->SetWadePoint(apPathPoint->IsWadeNode());
        pnewnode->SetSwimPoint(apPathPoint->IsSwimNode());
        pnewnode->SetDataSet(true);
        pnewnode->SetNext(pnextnode);
        if (!pnextnode)
            pTailNode = pnewnode;
        pnextnode = pnewnode;
        apPathPoint = (TESPathGridPoint*)apPathPoint->GetParentNode();
    } while (apPathPoint);
    if (pprevnode)
        pprevnode->SetNext(pnewnode);
    else
        pRootNode = pnewnode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068BF60 XB1.2.1 ? PC1.2 0x0068B930 PC1.1 0x00675530 PC1.0 0x00675870 XB1.0 ?.
bool WaypointList::FindNode(WaypointNode* apNode, WaypointNode*& apOutPrevNode)
{
    apOutPrevNode = 0;
    WaypointNode* plastnode = 0;
    WaypointNode* pnode = pRootNode;
    while (pnode && pnode != apNode)
    {
        plastnode = pnode;
        pnode = pnode->GetNext();
    }
    bool bFound = false;
    if (pnode)
    {
        apOutPrevNode = plastnode;
        bFound = true;
    }
    return bFound;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0042B410 XB1.2.1 ? PC1.2 F0x0042B220 PC1.1 F0x007FF180 PC1.0 F0x006756B0 XB1.0 ?.
void* WaypointList::GetFirstNode()
{
    return pRootNode;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
WaypointNode* WaypointList::ItemsInList()
{
    return pTailNode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068BFB0 XB1.2.1 ? PC1.2 0x0068B980 PC1.1 0x00675580 PC1.0 0x006758C0 XB1.0 ?.
bool WaypointList::FindNextToLastSegment(WaypointNode*& apOutSegStart, WaypointNode*& apOutSegEnd)
{
    apOutSegStart = 0;
    apOutSegEnd = 0;
    WaypointNode* pnode = pRootNode;
    WaypointNode* plastnode = 0;
    if (pnode)
    {
        do
        {
            if (pnode->GetNext() == GetTailNode())
                break;
            plastnode = pnode;
            pnode = pnode->GetNext();
        } while (pnode);
    }
    bool bFound = false;
    if (pnode)
    {
        apOutSegStart = plastnode;
        apOutSegEnd = pnode;
        bFound = true;
    }
    return bFound;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068C610 XB1.2.1 ? PC1.2 0x0068BFE0 PC1.1 0x006755E0 PC1.0 0x00675920 XB1.0 ?.
float WaypointList::CalcLength(Actor* apActor)
{
    float fdist = 0.0f;
    WaypointNode* pnode = pRootNode;
    if (pnode && apActor)
    {
        fdist = apActor->GetDistanceFromPoint(pnode->GetCoord()) + 0.0;
        for (WaypointNode* pnextnode = pnode->GetNext(); pnextnode; pnextnode = pnextnode->GetNext())
        {
            fdist += (pnextnode->GetCoord() - pnode->GetCoord()).Length();
            pnode = pnextnode;
        }
    }
    return fdist;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068C740 XB1.2.1 ? PC1.2 0x0068C110 PC1.1 0x00675C50 PC1.0 0x00675F90 XB1.0 ?.
NiNode* WaypointList::DrawWaypointList()
{
    NiNode* pNode = 0;
    UInt32 uiCount = 0;
    WaypointNode* pCount = pRootNode;
    while (pCount)
    {
        uiCount++;
        pCount = pCount->GetNext();
    }
    if (uiCount)
    {
        pNode = new NiNode(0);
        NiPoint3* pVertices = new NiPoint3[uiCount];
        NiColorA* pColors = new NiColorA[uiCount];
        UInt8* pConnect = new UInt8[uiCount];
        WaypointNode* pWaypoint = pRootNode;
        for (UInt32 i = 0; i < uiCount; i++)
        {
            if (pWaypoint)
            {
                NiAVObject* pMarker = (NiAVObject*)((NiObject*)(NiRefObject*)g_spWaypointMarker)->Clone();
                pMarker->SetTranslate(pWaypoint->GetCoord());
                pNode->AttachChild(pMarker, false);
                pVertices[i] = pWaypoint->GetCoord();
                pColors[i] = NiColorA(0.0f, 1.0f, 0.0f, 1.0f);
                pConnect[i] = 1;
                pWaypoint = pWaypoint->GetNext();
            }
        }
        UInt32 uiLast = uiCount - 1;
        pConnect[uiLast] = 0;
        pNode->AttachChild(new NiLines(uiCount, pVertices, pColors, 0, 0, NiGeometryData::NBT_METHOD_NONE, pConnect), false);
    }
    return pNode;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathLow.cpp).
#include "BSShared/BSAssert.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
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
#include "Oblivion/Misc/calendar.h"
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
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathLow.h"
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
#include "Oblivion/Pathfinding/AStarWorld.h"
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
#include "TESShared/TeleportData.h"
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
#include "TESShared/TESRoad.h"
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
#include "TESShared/GlobalFunc.h"
extern SettingT<GameSettingCollection> fPathPointReachDistance;


// FUNCTION PC1.2.1 0x0068B000 XB1.2.1 0x82440E98 PC1.2 0x0068A9D0 PC1.1 0x006746C0 PC1.0 0x006749F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0068A9F0 XB1.2.1 ? PC1.2 0x0068A3C0 PC1.1 0x00673170 PC1.0 0x00673450 XB1.0 ?.
PathLow::PathLow()
{
    fDestRadius = fPathPointReachDistance.uValue.f;
    bTempPath = true;
}

// FUNCTION PC1.2.1 0x0068AA10 XB1.2.1 ? PC1.2 0x0068A3E0 PC1.1 0x00674120 PC1.0 0x00674450 XB1.0 ?.
PathLow::~PathLow()
{
    ClearLowPathTargets();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068AA20 XB1.2.1 0x82440F00 PC1.2 0x0068A3F0 PC1.1 0x00674130 PC1.0 0x00674460 XB1.0 ?.
void PathLow::Copy(PathLow* apCopy)
{
    ClearLowPathTargets();
    if (!apCopy)
        return;
    BSSimpleList<PathLowTarget*>* plastlist = 0;
    BSSimpleList<PathLowTarget*>* pcopylist = &apCopy->LowPathTargets;
    while (pcopylist)
    {
        if (pcopylist->IsEmpty())
            break;
        PathLowTarget* ptarg = new PathLowTarget();
        ptarg->Copy(pcopylist->m_item);
        if (plastlist)
        {
            plastlist->Append(ptarg);
            plastlist = plastlist->m_pkNext;
        }
        else
        {
            plastlist = &LowPathTargets;
            plastlist->AddHead(ptarg);
        }
        pcopylist = pcopylist->m_pkNext;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006899E0 XB1.2.1 ? PC1.2 0x006893B0 PC1.1 0x00673190 PC1.0 0x00673470 XB1.0 ?.
bool PathLow::IsLowPathTargetListEmpty()
{
    return LowPathTargets.IsEmpty();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068AB20 XB1.2.1 ? PC1.2 0x0068A4F0 PC1.1 0x00674220 PC1.0 0x00674550 XB1.0 ?.
bool PathLow::BuildLowPath(TESForm* apStartSpace, const NiPoint3& aStartCoord, TESForm* apEndSpace, const NiPoint3& aEndCoord, Actor* apActor)
{
    bool bsuccess = false;
    ClearLowPathTargets();
    if (apStartSpace && apEndSpace)
    {
        BSSimpleList<TESObjectREFR*> reflist;
        bsuccess = AStarWorld::BuildFullPath(apStartSpace, aStartCoord, apEndSpace, aEndCoord, &reflist, apActor);
        if (bsuccess)
            FillLowPathTargetsFromReferenceList(&reflist);
        reflist.RemoveAll();
    }
    RemoveRedundantSpaceChanges();
    if (bsuccess)
        AddLowPathFinalTarget(aEndCoord);
    return bsuccess;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00689C10 XB1.2.1 0x82441370 PC1.2 0x006895E0 PC1.1 0x006733C0 PC1.0 0x006736A0 XB1.0 ?.
void PathLow::AdvanceLowPath()
{
    BSSimpleList<PathLowTarget*>* plist = &LowPathTargets;
    if (plist && (!plist->IsEmpty()))
    {
        PathLowTarget* target = plist->m_item;
        if (target)
            delete target;
        plist->RemoveHead();
    }
}

// Length of the low path from the actor through every target.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00689DC0 XB1.2.1 0x82441A80 PC1.2 0x00689790 PC1.1 0x00673570 PC1.0 0x00673890 XB1.0 ?.
void PathLow::AddRoadsToLowPath(Actor* apActor)
{
    if (!apActor || apActor->IsCreature())
        return;
    TESWorldSpace* pstepworld = dynamic_cast<TESWorldSpace*>((TESForm*)apActor->GetSpace());
    NiPoint3 stepstartcoord = apActor->GetLocationOnReference();
    BSSimpleList<PathLowTarget*>* plist = &LowPathTargets;
    BSSimpleList<PathLowTarget*>* plastlist = 0;
    while (plist && (plist->m_pkNext || plist->GetItem()))
    {
        PathLowTarget* ptarg = plist->GetItem();
        PathLowTarget* plasttarg = plastlist ? plastlist->GetItem() : 0;
        if (plasttarg)
        {
            TESObjectREFR* pdoor = plasttarg->GetReference();
            if (pdoor)
            {
                DoorTeleportData* ptel = (DoorTeleportData*)pdoor->GetTeleport();
                if (ptel)
                {
                    pstepworld = ptel->GetTeleportWorldSpace();
                    stepstartcoord = ptel->GetTeleportPosition();
                    if (pstepworld && pstepworld->GetSubSpaceForPoint(stepstartcoord))
                        pstepworld = 0;
                }
            }
        }
        plastlist = plist;
        plist = plist->m_pkNext;
        if (pstepworld && pstepworld->GetRoad())
        {
            pstepworld->GetRoad()->InsertRoadPathInPathLowTargets(&LowPathTargets, plasttarg, stepstartcoord, ptarg->GetTargetCoord());
            pstepworld = 0;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00689A60 XB1.2.1 0x82441108 PC1.2 0x00689430 PC1.1 0x00673210 PC1.0 0x006734F0 XB1.0 ?.
void PathLow::FillLowPathTargetsFromReferenceList(BSSimpleList<TESObjectREFR*>* apDoors)
{
    ClearLowPathTargets();
    BSSimpleList<PathLowTarget*>* pCursor = 0;
    for (BSSimpleList<TESObjectREFR*>* pNode = apDoors; pNode && (!pNode->IsEmpty()); pNode = pNode->m_pkNext)
    {
        PathLowTarget* pTarget = new PathLowTarget;
        pTarget->SetTargetType(PATHLOWTARGET_REFERENCE);
        pTarget->SetReference(pNode->m_item);
        if (pCursor)
        {
            if (pTarget)
            {
                BSSimpleList<PathLowTarget*>* last = pCursor;
                while (last->m_pkNext)
                    last = last->m_pkNext;
                if (last->m_item)
                    last->m_pkNext = new BSSimpleList<PathLowTarget*>(pTarget);
                else
                    last->m_item = pTarget;
            }
            pCursor = pCursor->m_pkNext;
        }
        else
        {
            pCursor = &LowPathTargets;
            if (pTarget)
            {
                BSSimpleList<PathLowTarget*>* last = pCursor;
                while (last->m_pkNext)
                    last = last->m_pkNext;
                if (last->m_item)
                    last->m_pkNext = new BSSimpleList<PathLowTarget*>(pTarget);
                else
                    last->m_item = pTarget;
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00689F00 XB1.2.1 0x82441C60 PC1.2 0x006898D0 PC1.1 0x006736B0 PC1.0 0x006739D0 XB1.0 ?.
NiNode* PathLow::DrawCurrentLowPath(Actor* apActor)
{
    NiNode* pdrawnode = 0;
    if (apActor)
    {
        BSSimpleList<PathLowTarget*>* plist = &LowPathTargets;
        if (LowPathTargets.m_pkNext || plist->m_item)
        {
            pdrawnode = new NiNode(0);
            NiPoint3 lastcoord = apActor->GetLocationOnReference();
            NiTriShape* ptri = MakeTriPoint(15.0f, NiColorA(1.0f, 0.0f, 1.0f, 1.0f));
            ptri->SetTranslate(lastcoord);
            pdrawnode->AttachChild(ptri, true);
            for (; plist && (plist->m_pkNext || plist->m_item); plist = plist->m_pkNext)
            {
                PathLowTarget* ptarg = plist->m_item;
                NiPoint3 coord = ptarg->GetTargetCoord();
                ptri = MakeTriPoint(15.0f, NiColorA(1.0f, 0.0f, 1.0f, 1.0f));
                ptri->SetTranslate(coord);
                NiAVObject* plines = MakeLine(lastcoord, NiColorA(1.0f, 0.0f, 1.0f, 1.0f), coord, NiColorA(1.0f, 0.0f, 1.0f, 1.0f));
                pdrawnode->AttachChild(ptri, true);
                pdrawnode->AttachChild(plines, true);
                if (!ptarg->GetTargetType())
                    break;
                lastcoord = coord;
            }
        }
    }
    return pdrawnode;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068A110 XB1.2.1 ? PC1.2 0x00689AE0 PC1.1 0x006738E0 PC1.0 0x00673C00 XB1.0 ?.
bool PathLow::IsCurrentLowTargetRoadPoint()
{
    bool bretval = false;
    PathLowTarget* ptarg = LowPathTargets.m_item;
    if (ptarg && ptarg->GetTargetType() == PATHLOWTARGET_COORD && LowPathTargets.GetNext())
        bretval = true;
    return bretval;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068A160 XB1.2.1 ? PC1.2 0x00689B30 PC1.1 0x00673930 PC1.0 0x00673C50 XB1.0 ?.
const NiPoint3& PathLow::GetCurrentLowTargetCoord()
{
    PathLowTarget* ptarg = LowPathTargets.m_item;
    if (ptarg)
        return ptarg->GetTargetCoord();
    return NiPoint3::ZERO;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068A190 XB1.2.1 0x82441ED8 PC1.2 0x00689B60 PC1.1 0x00673960 PC1.0 0x00673C80 XB1.0 ?.
TESObjectCELL* PathLow::GetCurrentLowTargetCell()
{
    PathLowTarget* ptarg = LowPathTargets.m_item;
    if (ptarg)
        return ptarg->GetTargetCell();
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068A1A0 XB1.2.1 0x82441F40 PC1.2 0x00689B70 PC1.1 0x00673970 PC1.0 0x00673C90 XB1.0 ?.
TESWorldSpace* PathLow::GetCurrentLowTargetWorld()
{
    PathLowTarget* ptarg = LowPathTargets.m_item;
    if (ptarg)
        return ptarg->GetTargetWorld();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068A1B0 XB1.2.1 ? PC1.2 0x00689B80 PC1.1 0x00673980 PC1.0 0x00673CA0 XB1.0 ?.
TESObjectREFR* PathLow::GetFirstReference()
{
    TESObjectREFR* pResult = 0;
    for (BSSimpleList<PathLowTarget*>* plist = &LowPathTargets; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
    {
        PathLowTarget* ptarg = plist->m_item;
        if (ptarg->IsReference())
        {
            pResult = ptarg->GetReference();
            break;
        }
    }
    return pResult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068AE80 XB1.2.1 0x82442148 PC1.2 0x0068A850 PC1.1 0x00674550 PC1.0 0x00674880 XB1.0 ?.
void PathLow::MoveActor(Actor* apActor)
{
    if (!apActor || !apActor->CanMove())
        return;
    TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
    float fhour = appCalendar.GetHour();
    if (fhour < apActor->GetLastTimeProcessed())
        fhour += 24.0f;
    float ftimedelta = fhour - apActor->GetLastTimeProcessed();
    ftimedelta = 3600.0f / ptimescale->GetValue() * ftimedelta;
    bool bsafe = true;
    while (ftimedelta > 0.0f && bsafe)
    {
        ftimedelta = MoveActorTimeDelta(apActor, ftimedelta);
        if (!apActor->GetNeedtoChangeProcess())
        {
            if (!(ftimedelta > 0.0f) || !MoveActorToNextLowPathStep(apActor))
                return;
            if (!apActor->GetNeedtoChangeProcess())
            {
                if (IsLowPathTargetListEmpty())
                {
                    apActor->SetMovementComplete(1);
                    return;
                }
                continue;
            }
        }
        bsafe = false;
        continue;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068A6E0 XB1.2.1 0x824427C8 PC1.2 0x0068A0B0 PC1.1 0x00673E70 PC1.0 0x00674190 XB1.0 ?.
bool PathLow::IsActorAtCurrentLowTarget(Actor* apActor)
{
    bool bAtCurrentLowTarget = true;
    PathLowTarget* ptarg = LowPathTargets.m_item;
    if (ptarg && apActor)
    {
        bAtCurrentLowTarget = false;
        bAtCurrentLowTarget = apActor->GetDistanceFromPoint(ptarg->GetTargetCoord()) <= fDestRadius ? true : bAtCurrentLowTarget;
    }
    return bAtCurrentLowTarget;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068AFB0 XB1.2.1 0x82442850 PC1.2 0x0068A980 PC1.1 0x00674670 PC1.0 0x006749A0 XB1.0 ?.
void PathLow::ExtendPathToNewTarget(Actor* apActor, const NiPoint3& aDestPoint)
{
    if (apActor)
    {
        if (pPathBuilder->ActorHasPathQueued(apActor))
            pPathBuilder->AdjustFinalCoord(apActor, aDestPoint);
        else
            AdjustLowPathFinalTarget(aDestPoint);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068A720 XB1.2.1 0x82442938 PC1.2 0x0068A0F0 PC1.1 0x00673EB0 PC1.0 0x006741D0 XB1.0 ?.
float PathLow::CalcCurrentLowPathStepLength(Actor* apActor)
{
    float length = 0.0f;
    PathLowTarget* ptarg = LowPathTargets.m_item;
    if (apActor && ptarg)
        length = apActor->GetDistanceFromPoint(ptarg->GetTargetCoord());
    return length;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068A760 XB1.2.1 0x824429B8 PC1.2 0x0068A130 PC1.1 0x00673EE0 PC1.0 0x00674200 XB1.0 ?.
float PathLow::CalcTotalLowPathLength(Actor* apActor)
{
    float fretval = 0.0f;
    if (apActor)
    {
        NiPoint3 lastcoord = apActor->GetLocationOnReference();
        for (BSSimpleList<PathLowTarget*>* plist = &LowPathTargets; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
        {
            PathLowTarget* ptarg = plist->m_item;
            NiPoint3 dist = ptarg->GetTargetCoord() - lastcoord;
            fretval += dist.Length();
            if (ptarg->GetTargetType() == PATHLOWTARGET_COORD)
                lastcoord = ptarg->GetTargetCoord();
            else
            {
                TESObjectREFR* pdoor = ptarg->GetReference();
                if (pdoor && pdoor->GetTeleport())
                    lastcoord = pdoor->GetTeleport()->GetTeleportPosition();
                else
                    BS_ASSERT_FAIL("C:\\Projects\\tes4\\Oblivion\\Pathfinding\\PathLow.cpp", 1026);
            }
        }
    }
    return fretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068A9D0 XB1.2.1 ? PC1.2 0x0068A3A0 PC1.1 0x00673140 PC1.0 0x00673420 XB1.0 ?.
void PathLow::SetDestRadius(float afVal)
{
    if (afVal < 0.0f)
        fDestRadius = fPathPointReachDistance.uValue.f;
    else
        fDestRadius = afVal;
}

// GLOBAL PC1.2.1 0x00B3A4C8 XB1.2.1 0x82A74B74 PC1.2 0x00B3A4C8 PC1.1 0x00AFA240 PC1.0 0x00AE0FE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fLowActorSpeedBoost;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00689A00 XB1.2.1 0x82441008 PC1.2 0x006893D0 PC1.1 0x006731B0 PC1.0 0x00673490 XB1.0 ?.
void PathLow::ClearLowPathTargets()
{
    BSSimpleList<PathLowTarget*>* plist = &LowPathTargets;
    while (plist && !plist->IsEmpty())
    {
        delete plist->m_item;
        plist->RemoveHead();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00689BB0 XB1.2.1 ? PC1.2 0x00689580 PC1.1 0x00673360 PC1.0 0x00673640 XB1.0 ?.
void PathLow::FillReferenceListFromLowPathTargets(BSSimpleList<TESObjectREFR*>* apRefList)
{
    if (!apRefList)
        return;
    apRefList->RemoveAll();
    for (BSSimpleList<PathLowTarget*>* plist = &LowPathTargets; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        PathLowTarget* ptarg = plist->m_item;
        if (ptarg->GetTargetType() == PATHLOWTARGET_REFERENCE)
            apRefList->Append(ptarg->GetReference());
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068B030 XB1.2.1 0x82441200 PC1.2 0x0068AA00 PC1.1 0x006746F0 PC1.0 0x00674A20 XB1.0 ?.
bool PathLow::BuildLowPathForActor(Actor* apActor, const NiPoint3& aDestPt, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld)
{
    bool bbuiltpath = false;
    if (apDestIntCell && !apDestIntCell->GetInterior())
        apDestIntCell = 0;
    TESForm* pdestspace = 0;
    if (apDestIntCell)
    {
        pdestspace = (TESForm*)apDestIntCell->GetSubSpaceForPoint(aDestPt);
        if (!pdestspace)
            pdestspace = apDestIntCell;
    }
    else if (apDestWorld)
    {
        pdestspace = (TESForm*)apDestWorld->GetSubSpaceForPoint(aDestPt);
        if (!pdestspace)
            pdestspace = apDestWorld;
    }
    if (apActor && pdestspace)
    {
        bbuiltpath = BuildLowPath((TESForm*)apActor->GetSpace(), apActor->GetLocationOnReference(), pdestspace, aDestPt, apActor);
        if (bbuiltpath)
            AddRoadsToLowPath(apActor);
    }
    return bbuiltpath;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068ABA0 XB1.2.1 0x82441428 PC1.2 0x0068A570 PC1.1 0x006742A0 PC1.0 0x006745D0 XB1.0 ?.
bool PathLow::MoveActorToNextLowPathStep(Actor* apActor)
{
    char ptempstring[MAX_PATH];
    bool bretval = false;
    if (apActor)
    {
        TESObjectREFR* pdoorref = GetCurrentLowTargetReference();
        if (pdoorref && pdoorref->GetTeleport())
        {
            ClearHighPath();
            if (apActor->GetHorse())
                apActor->GetOffHorseQuick();
            PathLowTarget* ptarg = new PathLowTarget();
            ptarg->Copy(LowPathTargets.m_item);
            AdvanceLowPath();
            TESForm* poldspace = apActor->GetSpace();
            bool bMoved = false;
            if (pdoorref->Activate(apActor, 0, 0, 1) && apActor->GetSpace() != poldspace)
                bMoved = true;
            else
            {
                HighProcess* pprocess = dynamic_cast<HighProcess*>(apActor->GetCurrentAIProcess());
                if (pprocess && pprocess->GetFadeState() == BaseProcess::FADE_TELEPORT_OUT)
                    bMoved = true;
            }
            if (bMoved)
            {
                bretval = true;
                if (apActor->GetHorse())
                {
                    apActor->GetHorse()->SetRider(0);
                    apActor->SetHorse(0);
                }
                if (ptarg)
                    delete ptarg;
            }
            else
            {
                LowPathTargets.AddHead(ptarg);
                apActor->InitiateMovementBlockedPackage(pdoorref, false);
            }
        }
        else
        {
            AdvanceLowPath();
            if (!IsLowPathTargetListEmpty())
            {
                UInt16 smove = apActor->GetCurrentAIProcess()->GetMoveMode();
                BuildPathToPoint(apActor, GetCurrentLowTargetCoord(), false);
                apActor->SetMovementComplete(0);
                apActor->GetCurrentAIProcess()->SetMoveMode(smove);
            }
            bretval = true;
        }
    }
    if (Main::pDebugTextReference == apActor)
    {
        sprintf(ptempstring, "Actor '%s' MoveToNextLowPathStep: %s.", apActor->GetFormEditorID(), bretval ? "SUCCESS" : "FAILED");
        Interface::PrintLine(ptempstring);
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068A250 XB1.2.1 ? PC1.2 0x00689C20 PC1.1 0x00673A20 PC1.0 0x00673D40 XB1.0 ?.
const NiPoint3& PathLow::GetFinalLowTargetCoord()
{
    for (BSSimpleList<PathLowTarget*>* pNode = &LowPathTargets; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->IsEmpty())
            break;
        PathLowTarget* pTarget = pNode->m_item;
        if (pTarget && !pNode->m_pkNext)
            return pTarget->GetTargetCoord();
    }
    return NiPoint3::ZERO;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool PathLow::IsHighPathTargetListEmpty(void)
{
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void PathLow::ClearHighPath(void)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void PathLow::BuildPathToPoint(class Actor * apActor,class NiPoint3 const & aDestPoint,bool abForcePath)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00689C60 XB1.2.1 0x82441770 PC1.2 0x00689630 PC1.1 0x00673410 PC1.0 0x006736F0 XB1.0 ?.
void PathLow::RemoveRedundantSpaceChanges()
{
    BSSimpleList<PathLowTarget*>* pOuter = LowPathTargets.m_pkNext;
    while (pOuter)
    {
        if (pOuter->IsEmpty())
            return;
        PathLowTarget* ptarg = pOuter->m_item;
        BSSimpleList<PathLowTarget*>* pPrev;
        bool bFound = false;
        TESObjectREFR* pstartdoor = ptarg->GetReference();
        if (pstartdoor)
        {
            DoorTeleportData* ptel = pstartdoor->GetTeleport();
            if (ptel && ptel->GetLinkedDoor())
            {
                TESForm* pCell = ptel->GetLinkedDoor()->GetSpace();
                if (pCell)
                {
                    BSSimpleList<PathLowTarget*>* pInner = &LowPathTargets;
                    pPrev = 0;
                    for (; pInner; pInner = pInner->m_pkNext)
                    {
                        if (pInner->IsEmpty() || pInner == pOuter)
                            break;
                        TESObjectREFR* pdoor = pInner->m_item->GetReference();
                        if (pdoor && pdoor->GetSpace() == pCell)
                        {
                            bFound = true;
                            break;
                        }
                        pPrev = pInner;
                    }
                }
            }
        }
        if (bFound)
        {
            bool bContinue = true;
            if (!pPrev)
            {
                do
                {
                    PathLowTarget* pItem = LowPathTargets.m_item;
                    if (pItem == ptarg)
                        bContinue = false;
                    delete pItem;
                    LowPathTargets.RemoveHead();
                } while (!LowPathTargets.IsEmpty() && bContinue);
                BS_ASSERT_LINE(!bContinue, "C:\\Projects\\tes4\\Oblivion\\Pathfinding\\PathLow.cpp", 422);
                pOuter = &LowPathTargets;
            }
            else
            {
                do
                {
                    BSSimpleList<PathLowTarget*>* pNode = pPrev->m_pkNext;
                    PathLowTarget* pItem = pNode->m_item;
                    if (pItem == ptarg)
                        bContinue = false;
                    delete pItem;
                    ((BSSimpleList<void*>*)pPrev)->Remove(pNode->m_item);
                } while (pPrev->m_pkNext && bContinue);
                BS_ASSERT_LINE(!bContinue, "C:\\Projects\\tes4\\Oblivion\\Pathfinding\\PathLow.cpp", 451);
                pOuter = pPrev->m_pkNext;
            }
        }
        else
            pOuter = pOuter->m_pkNext;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068A140 XB1.2.1 0x82441EB0 PC1.2 0x00689B10 PC1.1 0x00673910 PC1.0 0x00673C30 XB1.0 ?.
bool PathLow::IsCurrentLowTargetFinalTarget()
{
    bool bretval = true;
    if (LowPathTargets.GetItem() && LowPathTargets.GetNext())
        bretval = false;
    return bretval;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068A180 XB1.2.1 ? PC1.2 0x00689B50 PC1.1 0x00673950 PC1.0 0x00673C70 XB1.0 ?.
TESObjectREFR* PathLow::GetCurrentLowTargetReference()
{
    PathLowTarget* ptarg = LowPathTargets.m_item;
    if (ptarg)
        return ptarg->GetReference();
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068AE20 XB1.2.1 0x82442058 PC1.2 0x0068A7F0 PC1.1 0x006744F0 PC1.0 0x00674820 XB1.0 ?.
void PathLow::AdjustLowPathFinalTarget(const NiPoint3& aPoint)
{
    BSSimpleList<PathLowTarget*>* plist;
    for (plist = &LowPathTargets; plist; plist = plist->GetNext())
    {
        if (plist->IsEmpty() || !plist->GetNext())
            break;
    }
    PathLowTarget* ptarg = plist ? plist->GetItem() : 0;
    if (ptarg && ptarg->GetTargetType() == PATHLOWTARGET_COORD)
        ptarg->SetCoord(aPoint);
    else
        AddLowPathFinalTarget(aPoint);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068A1F0 XB1.2.1 ? PC1.2 0x00689BC0 PC1.1 0x006739C0 PC1.0 0x00673CE0 XB1.0 ?.
TESForm* PathLow::GetFinalLowTargetSpace()
{
    TESForm* pResult = 0;
    for (BSSimpleList<PathLowTarget*>* pNode = &LowPathTargets; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->IsEmpty())
            break;
        TESObjectREFR* pRef = pNode->m_item->GetReference();
        if (pRef)
        {
            DoorTeleportData* pTeleport = pRef->GetTeleport();
            if (pTeleport)
            {
                TESObjectREFR* pDoor = pTeleport->GetLinkedDoor();
                if (pDoor)
                    pResult = pDoor->GetSpace();
            }
        }
    }
    return pResult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068A280 XB1.2.1 0x824420D0 PC1.2 0x00689C50 PC1.1 0x00673A50 PC1.0 0x00673D70 XB1.0 ?.
void PathLow::AddLowPathFinalTarget(const NiPoint3& aPoint)
{
    PathLowTarget* plasttarg = new PathLowTarget();
    plasttarg->SetTargetType(PATHLOWTARGET_COORD);
    plasttarg->SetCoord(aPoint);
    GetLowPathTargetList()->Append(plasttarg);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068A300 XB1.2.1 0x82442340 PC1.2 0x00689CD0 PC1.1 0x00673AD0 PC1.0 0x00673DF0 XB1.0 ?.
float PathLow::MoveActorTimeDelta(Actor* apActor, float afTimeDelta)
{
    if (!apActor || afTimeDelta <= 0.0f || !apActor->CanMove() || (apActor->GetHorse() && !apActor->GetHorse()->CanMove()))
        return 0.0f;
    NiPoint3 direction = GetCurrentLowTargetCoord() - apActor->GetLocationOnReference();
    float factorspeed = apActor->GetCurrentSpeed() * fLowActorSpeedBoost.uValue.f;
    float ftime = direction.Length();
    ftime = ftime / factorspeed;
    NiPoint3 newloc;
    float ftimeleft;
    if (afTimeDelta > ftime)
    {
        newloc = GetCurrentLowTargetCoord();
        ftimeleft = afTimeDelta - ftime;
    }
    else
    {
        direction.Unitize();
        NiPoint3 velocity = direction * factorspeed;
        newloc = NiPoint3(velocity.x * afTimeDelta, velocity.y * afTimeDelta, velocity.z * afTimeDelta) + apActor->GetLocationOnReference();
        ftimeleft = 0.0f;
    }
    TESObjectCELL* pnewcell = apActor->GetParentCell();
    if (!pnewcell || !pnewcell->GetInterior())
    {
        bool bnewcell = false;
        SInt32 icurrcellX = FastFloatToInt(apActor->GetLocationOnReference().x);
        SInt32 inewcellX = FastFloatToInt(newloc.x);
        SInt32 oldY = FastFloatToInt(apActor->GetLocationOnReference().y);
        SInt32 newY = FastFloatToInt(newloc.y);
        if ((icurrcellX >> 12) != (inewcellX >> 12) || ((newY ^ oldY) & ~0xFFF))
            bnewcell = true;
        if (!pnewcell)
            pnewcell = pDataHandler->GetCellFromWorldCoord(newloc.x, newloc.y, apActor->GetWorldSpace(), 0);
        if (bnewcell && !tes->GetInterior() && tes->GetWorldSpace() == apActor->GetWorldSpace())
        {
            NiPoint3 newloadedloc;
            if (tes->LineIntersectsLoadedCells(apActor->GetLocationOnReference(), newloc, newloadedloc, 32.0f))
            {
                pnewcell = pDataHandler->GetCellFromWorldCoord(newloadedloc.x, newloadedloc.y, tes->GetWorldSpace(), 0);
                newloc = newloadedloc;
            }
        }
    }
    Actor* phorse = apActor->GetHorse();
    apActor->SetLocationOnReference(newloc);
    apActor->SetAngleOnReferenceX(3.402823466e+38f);
    if (phorse)
    {
        phorse->SetLocationOnReference(newloc);
        phorse->SetAngleOnReferenceX(3.402823466e+38f);
    }
    if (pnewcell != apActor->GetParentCell())
    {
        if (phorse)
            TESObjectREFR::MoveRefToNewSpace(phorse, pnewcell, phorse->GetWorldSpace());
        TESObjectREFR::MoveRefToNewSpace(apActor, pnewcell, apActor->GetWorldSpace());
    }
    return ftimeleft;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006899D0 XB1.2.1 ? PC1.2 0x006893A0 PC1.1 0x00673130 PC1.0 0x00673410 XB1.0 ?.
float PathLow::GetDestRadius()
{
    return fDestRadius;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068A890 XB1.2.1 0x82442B68 PC1.2 0x0068A260 PC1.1 0x00673FE0 PC1.0 0x00674310 XB1.0 ?.
TESObjectREFR* PathLow::FindWorldSpaceDoor(TESWorldSpace* apWorld, bool abNearestTarget)
{
    TESObjectREFR* pbestref = 0;
    for (BSSimpleList<PathLowTarget*>* plist = &LowPathTargets; plist; )
    {
        PathLowTarget* ptarg = plist->m_item;
        plist = plist->m_pkNext;
        if (ptarg)
        {
            TESObjectREFR* pref = ptarg->GetReference();
            if (pref)
            {
                TESForm* prefspace = (TESForm*)pref->GetSpace();
                TESWorldSpace* prefworld = dynamic_cast<TESWorldSpace*>(prefspace);
                if (!prefworld)
                {
                    TESObjectREFR* prefsubspace = dynamic_cast<TESObjectREFR*>(prefspace);
                    if (prefsubspace)
                        prefworld = prefsubspace->GetWorldSpace();
                }
                if (prefworld && (!apWorld || prefworld == apWorld || prefworld->GetParent() == apWorld))
                    pbestref = pref;
                else
                {
                    DoorTeleportData* ptel = pref->GetTeleport();
                    if (ptel)
                    {
                        prefspace = (TESForm*)ptel->GetLinkedDoor()->GetSpace();
                        prefworld = dynamic_cast<TESWorldSpace*>(prefspace);
                        if (!prefworld)
                        {
                            TESObjectREFR* prefsubspace = dynamic_cast<TESObjectREFR*>(prefspace);
                            if (prefsubspace)
                                prefworld = prefsubspace->GetWorldSpace();
                        }
                        if (prefworld && (!apWorld || prefworld == apWorld || prefworld->GetParent() == apWorld))
                            pbestref = ptel->GetLinkedDoor();
                    }
                }
            }
        }
        if (pbestref && !abNearestTarget)
            break;
    }
    return pbestref;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/TESTrapListener.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterListener.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkUtilFunctions.h"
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
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/phantom/hkAabbPhantom.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkdynamics/phantom/hkSimpleShapePhantom.h>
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
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005369D0 XB1.2.1 ? PC1.2 0x005368C0 PC1.1 0x0052B3F0 PC1.0 0x0052B930 XB1.0 ?.
inline void TrapEntry::EmptyList()
{
    TargetEntry* pTarget = pTargets;
    while (pTarget)
    {
        TargetEntry* pNextTarget = pTarget->QNextEntry();
        delete pTarget;
        pTarget = pNextTarget;
    }
    pTargets = 0;
}


// Collision layer of trap phantoms.
static const UInt8 kTrapLayer = 0xC;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00536980 XB1.2.1 ? PC1.2 0x00536870 PC1.1 0x0052B3A0 PC1.0 0x0052B8E0 XB1.0 ?.
TTNode* TTNode::RemoveFromList(TTNode* apHead)
{
    TTNode* pResult = apHead;
    if (this == apHead)
        pResult = pNext;
    else
    {
        TTNode* pPrev = apHead;
        while (pPrev)
        {
            TTNode* pEntry = pPrev->pNext;
            if (this == pEntry)
            {
                pPrev->pNext = pEntry->pNext;
                break;
            }
            pPrev = pEntry;
        }
    }
    return pResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005369B0 XB1.2.1 ? PC1.2 0x005368A0 PC1.1 0x0052B3D0 PC1.0 0x0052B910 XB1.0 ?.
TrapEntry* TrapEntry::GetTrapEntry(TESObjectREFR* apRef)
{
    TrapEntry* pEntry = this;
    while (pEntry && pEntry->pRef != apRef)
        pEntry = pEntry->QNextEntry();
    return pEntry;
}

// FUNCTION PC1.2.1 0x00536E10 XB1.2.1 ? PC1.2 0x00536CF0 PC1.1 0x0052B7E0 PC1.0 0x0052BD50 XB1.0 ?.
TESTrapListener::TESTrapListener()
{
    pTraps = 0;
    pTriggers = 0;
}

// FUNCTION PC1.2.1 0x00537480 XB1.2.1 ? PC1.2 0x00537360 PC1.1 0x0052B940 PC1.0 0x0052BEB0 XB1.0 ?.
TESTrapListener::~TESTrapListener()
{
    EmptyList();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00536E50 XB1.2.1 ? PC1.2 0x00536D30 PC1.1 0x0052B820 PC1.0 0x0052BD90 XB1.0 ?.
void TESTrapListener::EmptyList()
{
    TrapEntry* pEntry = pTraps;
    while (pEntry)
    {
        TrapEntry* pNextEntry = pEntry->QNextEntry();
        delete pEntry;
        pEntry = pNextEntry;
    }
    pTraps = 0;
    TriggerEntry* pTrigger = pTriggers;
    while (pTrigger)
    {
        TriggerEntry* pNextTrigger = pTrigger->QNextEntry();
        delete pTrigger;
        pTrigger = pNextTrigger;
    }
    pTriggers = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005374F0 XB1.2.1 ? PC1.2 0x005373D0 PC1.1 0x0052B9A0 PC1.0 0x0052BF10 XB1.0 ?.
void TESTrapListener::RemoveTarget(TESObjectREFR* apTarget)
{
    if (!apTarget)
        return;
    TrapEntry* pt = pTraps;
    while (pt)
    {
        TrapEntry* pnext = pt->QNextEntry();
        pt->RemoveTarget(apTarget);
        if (pt && !pt->QTargetEntryList())
            RemoveTrapEntry(pt);
        pt = pnext;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TargetEntry::Run(TrapEntry* apTrap)
{
    QReference()->DoTrap(apTrap, this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TrapEntry::Run()
{
    TargetEntry* pTarget = QTargetEntryList();
    while (pTarget)
    {
        TargetEntry* pNextTarget = pTarget->QNextEntry();
        pTarget->Run(this);
        pTarget = pNextTarget;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00536D30 XB1.2.1 0x8228C108 PC1.2 0x00536C50 PC1.1 0x0052B740 PC1.0 0x0052BCB0 XB1.0 ?.
void TESTrapListener::RemoveTrapEntry(TrapEntry* apTrap)
{
    if (!apTrap)
        return;
    pTraps = static_cast<TrapEntry*>(apTrap->RemoveFromList(pTraps));
    delete apTrap;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00537580 XB1.2.1 0x8228BE20 PC1.2 0x00537460 PC1.1 0x0052BA30 PC1.0 0x0052BFA0 XB1.0 ?.
void TESTrapListener::entityRemovedCallback(hkEntity* apEntity)
{
    hkCollidable* pcol = apEntity->getCollidable();
    UInt32 elayer = CFilter(pcol->getCollisionFilterInfo()).GetLayer();
    if (elayer == 0xE || elayer == 0x10 || elayer == 0x14)
    {
        TESObjectREFR* pref = TESHavokUtilities::FindCollidableRef(pcol);
        if (pref)
        {
            if (elayer != 0xE && elayer != 0x10)
            {
                RemoveTarget(pref);
                return;
            }
            RemoveTrapEntry(FindTrap(pref));
        }
    }
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TrapEntry::~TrapEntry()
{
    EmptyList();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00536B30 XB1.2.1 ? PC1.2 0x00536A50 PC1.1 0x0052B550 PC1.0 0x0052BAC0 XB1.0 ?.
TargetEntry* TrapEntry::AddTarget(TESObjectREFR* apTarget, const hkCollidable* apCollidable, UInt32 auiFlags)
{
    TargetEntry* pTarget = GetTargetEntry(apTarget);
    if (!pTarget)
    {
        pTarget = new TargetEntry(apTarget, apCollidable);
        pTarget->SetFlags(auiFlags, true);
        pTarget->SetNext(pTargets);
        pTargets = pTarget;
    }
    return pTarget;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00536D80 XB1.2.1 0x8228BED8 PC1.2 0x00536CA0 PC1.1 0x0052B790 PC1.0 0x0052BD00 XB1.0 ?.
void TESTrapListener::phantomRemovedCallback(hkPhantom* apPhantom)
{
    hkCollidable* pcol = apPhantom->getCollidable();
    if (pTriggers && CFilter(pcol->getCollisionFilterInfo()).GetLayer() == kTrapLayer)
    {
        TriggerEntry* pTrigger = pTriggers->GetTriggerEntry(pcol);
        if (pTrigger)
        {
            pTriggers = static_cast<TriggerEntry*>(pTrigger->RemoveFromList(pTriggers));
            delete pTrigger;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00536A70 XB1.2.1 0x8228BF70 PC1.2 0x00536960 PC1.1 0x0052B490 PC1.0 0x0052B9D0 XB1.0 ?.
void TESTrapListener::phantomAddedCallback(hkPhantom* apPhantom)
{
    hkCollidable* pcol = apPhantom->getCollidable();
    if (CFilter(pcol->getCollisionFilterInfo()).GetLayer() == kTrapLayer)
    {
        TESObjectREFR* pref = TESHavokUtilities::FindCollidableRef(pcol);
        if (pref)
        {
            TriggerEntry* pentry = new TriggerEntry(pref, pcol);
            pentry->SetNext(pTriggers);
            pTriggers = pentry;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00536F20 XB1.2.1 0x8228C1E8 PC1.2 0x00536E00 PC1.1 0x0052B8F0 PC1.0 0x0052BE60 XB1.0 ?.
TESTrapListener* TESTrapListener::GetListener(TESObjectREFR* apTrap)
{
    TESTrapListener* pListener = 0;
    if (apTrap)
    {
        TESObjectCELL* pcell = apTrap->GetParentCell();
        if (pcell)
        {
            bhkWorld* pw;
            if (pcell->GetInterior())
                pw = (bhkWorld*)pcell->GetExtra()->GetBHKWorld();
            else
                pw = TESObjectCELL::ExteriorWorld();
            if (pw)
                pListener = (TESTrapListener*)pw->pTrapListener;
        }
    }
    return pListener;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00537630 XB1.2.1 0x8228C250 PC1.2 0x00537510 PC1.1 0x0052C090 PC1.0 0x0052C600 XB1.0 ?.
void TESTrapListener::Update(float afDelta)
{
    for (TriggerEntry* ptriggers = pTriggers; ptriggers; ptriggers = ptriggers->QNextEntry())
        ptriggers->Update(afDelta);
    for (TrapEntry* ptrap = pTraps; ptrap; ptrap = ptrap->QNextEntry())
        ptrap->Run();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00536AE0 XB1.2.1 ? PC1.2 0x005369D0 PC1.1 0x0052B500 PC1.0 0x0052BA40 XB1.0 ?.
bool TESTrapListener::IsCurrentTrigger(TESObjectREFR* apRef)
{
    for (TriggerEntry* ptriggers = pTriggers; ptriggers; ptriggers = ptriggers->QNextEntry())
    {
        if (ptriggers->QReference() == apRef)
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00536BC0 XB1.2.1 ? PC1.2 0x00536AE0 PC1.1 0x0052B5E0 PC1.0 0x0052BB50 XB1.0 ?.
TrapEntry* TESTrapListener::AddTrap(TESObjectREFR* apTrap, const hkCollidable* apCollidable)
{
    TrapEntry* pEntry = pTraps->GetTrapEntry(apCollidable);
    if (!pEntry)
    {
        pEntry = new TrapEntry(apTrap, apCollidable);
        pEntry->SetNext(pTraps);
        pTraps = pEntry;
    }
    return pEntry;
}

// FUNCTION PC1.2.1 0x00536E40 XB1.2.1 0x8228C300 PC1.2 0x00536D20 PC1.1 0x0052B810 PC1.0 0x0052BD80 XB1.0 ?.
// FUNCTION PC1.2.1 0x005376C0 XB1.2.1 0x8228BA58 PC1.2 0x005375A0 PC1.1 0x0052BFE0 PC1.0 0x0052C550 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005376E0 XB1.2.1 0x8228C008 PC1.2 0x005375C0 PC1.1 0x0052C000 PC1.0 0x0052C570 XB1.0 ?.
bool TESTrapListener::TrapAddedCallback(const hkRootCdPoint& arPoint, HKTRAP_ACTION aeAction)
{
    bool bres = false;
    TESObjectREFR* ptrap = TESHavokUtilities::FindCollidableRef(arPoint.m_rootCollidableB);
    TESObjectREFR* pTargetRef = TESHavokUtilities::FindCollidableRef(arPoint.m_rootCollidableA);
    if (ptrap && pTargetRef && pTargetRef->IsActor())
    {
        TESTrapListener* ptrapRef = GetListener(ptrap);
        if (ptrapRef)
        {
            if (!aeAction)
                bres = ptrapRef->AddTrapTargetPair(arPoint, ptrap, pTargetRef, 0) != 0;
            else
            {
                ptrapRef->RemoveTargetFromTrap(arPoint.m_rootCollidableB, pTargetRef);
                bres = true;
            }
        }
    }
    return bres;
}

// Trap collision callback of the havok layer.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00537760 XB1.2.1 ? PC1.2 0x00537640 PC1.1 0x0052C080 PC1.0 0x0052C5F0 XB1.0 ?.
void TESTrapListener::InitCallback()
{
    bhkCharacterListener::SetTrapCallbackFunction(TrapAddedCallback);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00536A10 XB1.2.1 ? PC1.2 0x00536900 PC1.1 0x0052B430 PC1.0 0x0052B970 XB1.0 ?.
void TrapEntry::RemoveTargetEntry(TargetEntry* apTarget)
{
    if (!apTarget)
        return;
    pTargets = static_cast<TargetEntry*>(apTarget->RemoveFromList(pTargets));
    delete apTarget;
}

// Removes the hit of a target, and the entry once it has no hits left.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00536EE0 XB1.2.1 ? PC1.2 0x00536DC0 PC1.1 0x0052B8B0 PC1.0 0x0052BE20 XB1.0 ?.
void TESTrapListener::RemoveTargetFromTrap(TrapEntry* apTrap, TESObjectREFR* apTarget)
{
    apTrap->RemoveTarget(apTarget);
    if (!apTrap->QTargetEntryList())
        RemoveTrapEntry(apTrap);
}

// Whether the trap already touches the target; removes that hit if so.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005375F0 XB1.2.1 ? PC1.2 0x005374D0 PC1.1 0x0052BAA0 PC1.0 0x0052C010 XB1.0 ?.
bool TESTrapListener::RemoveTargetFromTrap(const hkCollidable* apTrap, TESObjectREFR* apTarget)
{
    bool bResult = false;
    TrapEntry* pEntry = pTraps->GetTrapEntry(apTrap);
    if (pEntry)
    {
        RemoveTargetFromTrap(pEntry, apTarget);
        bResult = true;
    }
    return bResult;
}


// Runs the trap scripts of the references touching the trap phantom.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00537020 XB1.2.1 0x8228B4F0 PC1.2 0x00536F00 PC1.1 0x0052BB90 PC1.0 0x0052C100 XB1.0 ?.
bool TriggerEntry::Update(float afDelta)
{
    bool btriggered = false;
    TESObjectREFR* ptriggerRef = QReference();
    if (!ptriggerRef || ptriggerRef->GetDisabled() || ptriggerRef->GetDeleted() || !ptriggerRef->Get3D())
        return false;
    hkPhantom* pp = (hkPhantom*)pCollidable->getOwner();
    if (pp->getType() == HK_PHANTOM_SIMPLE_SHAPE)
    {
        hkSimpleShapePhantom* pShapePhantom = (hkSimpleShapePhantom*)pp;
        if (!pShapePhantom->getCollisionDetails().isEmpty())
        {
        hkAllCdBodyPairCollector collector;
        collector.reset();
        pShapePhantom->getPenetrations(collector);
        if (!collector.getHits().isEmpty())
        {
        int isize = collector.getHits().getSize();
        hkArray<TESObjectREFR*> prefA;
        prefA.reserve(isize);
        bool bactionRefSet = false;
        for (int i = 0; i < isize; i++)
        {
            hkCollidable* pcolEntry = (hkCollidable*)collector.getHits()[i].m_rootCollidableB;
            if (!pcolEntry)
                continue;
            TESObjectREFR* ptriggeredRef = TESHavokUtilities::FindCollidableRef(pcolEntry);
            if (!ptriggeredRef || prefA.indexOf(ptriggeredRef) != -1)
                continue;
            prefA.pushBack(ptriggeredRef);
            ExtraDataList* pextraList = QReference()->GetExtra();
            bool bres = Script::SetActionFlag(ptriggeredRef, pextraList, 0x10000000);
            TESObjectREFR* pMobile = ptriggeredRef->IsMobileObject() ? ptriggeredRef : 0;
            if (pMobile)
            {
                bres |= Script::SetActionFlag(ptriggeredRef, pextraList, 0x40000000);
                TESObjectREFR* pactor = ptriggeredRef->IsActor() ? ptriggeredRef : 0;
                if (pactor && !pactor->IsDead(false))
                    bres |= Script::SetActionFlag(ptriggeredRef, pextraList, 0x20000000);
            }
            if (!bactionRefSet)
            {
                QReference()->SetActionRef(ptriggeredRef);
                bactionRefSet = true;
            }
            if (bres)
                btriggered = true;
            else if (!pSaveLoadGame->GetSaveGameLoading())
                pp->removeOverlappingCollidable(pcolEntry);
        }
        }
        }
    }
    else if (pp->getType() == HK_PHANTOM_AABB)
    {
        hkAabbPhantom* pAabbPhantom = (hkAabbPhantom*)pp;
        if (!pAabbPhantom->getOverlappingCollidables().isEmpty())
        {
        int isize = pAabbPhantom->getOverlappingCollidables().getSize();
        hkArray<TESObjectREFR*> prefA;
        prefA.reserve(isize);
        for (int i = 0; i < isize; i++)
        {
            hkCollidable* pcolEntry = pAabbPhantom->getOverlappingCollidables()[i];
            if (!pcolEntry)
                continue;
            TESObjectREFR* ptriggeredRef = TESHavokUtilities::FindCollidableRef(pcolEntry);
            if (prefA.indexOf(ptriggeredRef) != -1)
                continue;
            prefA.pushBack(ptriggeredRef);
            if (Script::SetActionFlag(ptriggeredRef, QReference()->GetExtra(), 0x10000000))
                btriggered = true;
            else
                pp->removeOverlappingCollidable(pcolEntry);
        }
        }
    }
    return btriggered;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00536C30 XB1.2.1 0x8228BB80 PC1.2 0x00536B50 PC1.1 0x0052B650 PC1.0 0x0052BBC0 XB1.0 ?.
TrapEntry* TESTrapListener::AddTrapTargetPair(const hkRootCdPoint& arPoint, TESObjectREFR* apTrap, TESObjectREFR* apTarget, UInt32 aiFlags)
{
    TrapEntry* pEntry = AddTrap(apTrap, arPoint.m_rootCollidableB);
    if (pEntry)
    {
        TargetEntry* pHit = pEntry->AddTarget(apTarget, arPoint.m_rootCollidableA, aiFlags);
        if (pHit)
        {
            pHit->SetPositionAtHit(arPoint.m_contact.getPosition());
            const hkCollidable* pCollidable = pEntry->QCollidable();
            hkRigidBody* prb;
            __m128 vVelocity;
            if (pCollidable->getType() == 1 && (prb = (hkRigidBody*)pCollidable->getOwner()) != 0)
            {
                vVelocity = prb->getLinearVelocity().getQuad();
                bhkWorldObject* pObject = (bhkWorldObject*)prb->getUserData();
                bhkShape* pshape;
                if (pObject && (pshape = GetWorldObjectShape(pObject)) != 0)
                {
                    bhkShapeCollection* pcoll = pshape->FindShapeCollection();
                    SInt32 iKey;
                    if (pcoll && (iKey = arPoint.m_shapeKeyB) != -1)
                        pHit->SetMaterialAtHit(pcoll->QSubMaterial(iKey));
                    else
                        pHit->SetMaterialAtHit(pshape->QMaterial());
                }
            }
            else
                vVelocity = _mm_setzero_ps();
            pHit->SetVelocityAtHit(reinterpret_cast<const hkVector4&>(vVelocity));
        }
    }
    return pEntry;
}


// FUNCTION PC1.2.1 0x00536DD0 XB1.2.1 ? PC1.2 0x006E41B0 PC1.1 0x007A2680 PC1.0 0x007058B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00536B10 XB1.2.1 ? PC1.2 0x00536A30 PC1.1 0x0052B530 PC1.0 0x0052BAA0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESTrapListener::entityAddedCallback(hkEntity* apEntity)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkCharacterListener::SetTrapCallbackFunction(bool (*apCallback)(const hkRootCdPoint&, HKTRAP_ACTION))
{
    pTrapCallback = apCallback;
}

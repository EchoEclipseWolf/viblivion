// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathBuilder.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "SDK/BSMemory/CriticalSection.h"
#include <stdio.h>
#include "TESShared/InventoryChanges.h"
#include "TESShared/Package.h"
#include "TESShared/Renderer.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/SleepManager.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESWorldSpace.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkRigidBody.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkdynamics/Phantom/hkAabbPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESWater.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkvisualize/type/hkColor.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include "TESShared/GlobalFunc.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void PathBuilder::PathBuildLockLeave()
{
    PathBuilderThreadLock.LockLeave();
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void PathBuilder::PathBuildLockEnter()
{
    PathBuilderThreadLock.LockEnter();
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void PathBuilder::BackgroundBuildFinish()
{
    DoBackgroundLoadCleanup();
    m_eStatus = IDLE;
}


// ---- settings this TU defines (OR PDB; initializer order) ----
#if OBLIVION_VERSION < OBLIVION_1_1_511  // 1.0 INI key bBackgroundPathing, off by default
#define BACKGROUND_PATHING_SETTING "bBackgroundPathing:PathFinding", 0
#else
#define BACKGROUND_PATHING_SETTING "bUseBackgroundPathing:PathFinding", 1
#endif
// INIT PC1.2.1 0x009FE7B0 XB1.2.1 ? PC1.2 0x009FE4D0 PC1.1 0x009D2690 PC1.0 0x009C20A0 XB1.0 ?.
// DEST PC1.2.1 0x00A25E40 XB1.2.1 ? PC1.2 0x00A25B60 PC1.1 0x009FA0B0 PC1.0 0x009E8A30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B15800 XB1.2.1 0x82A75108 PC1.2 0x00B15800 PC1.1 0x00AFE9AC PC1.0 0x00AE512C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseBackgroundPathing(BACKGROUND_PATHING_SETTING);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00682E60 XB1.2.1 0x8243A058 PC1.2 0x006827F0 PC1.1 0x0066CE70 PC1.0 0x0066D150 XB1.0 ?.
template <>
NiTPointerMap<Actor*, PathingData*>::~NiTPointerMap()
{
    RemoveAll();
}

// FUNCTION PC1.2.1 0x00683A10 XB1.2.1 0x82438C48 PC1.2 0x006833A0 PC1.1 0x0066D660 PC1.0 0x0066D940 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00682500 XB1.2.1 0x82439E90 PC1.2 0x00681E90 PC1.1 0x0066C0F0 PC1.0 0x0066C480 XB1.0 ?.
void PathBuilder::BackgroundBuildBegin(PathingData* apData)
{
    BackgroundLoadActivate("PathBuilder", 2);
    BackgroundLoadWait(false);
    pDataBuilding = apData;
    BackgroundLoadBegin();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006824F0 XB1.2.1 0x82439E78 PC1.2 0x00681E80 PC1.1 0x0066C0E0 PC1.0 0x0066C470 XB1.0 ?.
void PathBuilder::BackgroundLoad()
{
    BuildThePath(pDataBuilding);
}

// FUNCTION PC1.2.1 0x00682EF0 XB1.2.1 ? PC1.2 0x00682880 PC1.1 0x0066D450 PC1.0 0x0066D730 XB1.0 ?.
PathBuilder::PathBuilder() : BackgroundLoader(true, 0, 1, 0, 1)
{
    pCurrentPath = 0;
    pDataBuilding = 0;
}

// FUNCTION PC1.2.1 0x00683980 XB1.2.1 ? PC1.2 0x00683310 PC1.1 0x0066D570 PC1.0 0x0066D850 XB1.0 ?.
PathBuilder::~PathBuilder()
{
    ClearData();
}

// Sleeps, or only accounts for the time when sleep is false.

// A queued path request.
// Type location src: inferred.
// CLASS PathingData. Name src: OR PDB
struct PathingData
{
    // Name src: OR PDB
    // Type location src: OR PDB.
    enum PathDataState
    {
        WORKING = 0,
        CANCELED = 1,
        DONE = 2,
    };

    // FUNCTION PC1.2.1 0x00682580 XB1.2.1 ? PC1.2 0x00681F10 PC1.1 0x0066BFE0 PC1.0 0x0066C370 XB1.0 ?.
    PathingData();
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~PathingData()
    {
        delete pThreadActor;
        delete pThreadPathSystem;
    }

    Actor* pRealActor;              // 00. Name src: OR PDB
    Actor* pThreadActor;            // 04 copy of the actor the background thread paths with. Name src: OR PDB
    PathLow* pThreadPathSystem;     // 08. Name src: OR PDB
    TESObjectCELL* pDestInt;        // 0C. Name src: OR PDB
    TESWorldSpace* pDestWorld;      // 10. Name src: OR PDB
    NiPoint3 DestCoord;             // 14. Name src: OR PDB
    PathDataState eState;           // 20. Name src: OR PDB
    bool bSuccess;                  // 24. Name src: OR PDB
    UInt8 pad25[3];                 // 25. Name src: inferred
};

// FUNCTION PC1.2.1 0x00682580 XB1.2.1 ? PC1.2 0x00681F10 PC1.1 0x0066BFE0 PC1.0 0x0066C370 XB1.0 ?.
PathingData::PathingData()
{
    pRealActor = 0;
    pThreadActor = 0;
    pThreadPathSystem = 0;
    pDestInt = 0;
    pDestWorld = 0;
    DestCoord = NiPoint3::ZERO;
    eState = PathingData::WORKING;
    bSuccess = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00682450 XB1.2.1 0x824399C0 PC1.2 0x00681DE0 PC1.1 0x0066C040 PC1.0 0x0066C3D0 XB1.0 ?.
void PathBuilder::BuildThePath(PathingData* apPath)
{
    PathingData* pData = (PathingData*)apPath;
    if (!pData || pData->eState == PathingData::DONE)
        return;
    if (!pData->pThreadPathSystem)
        pData->pThreadPathSystem = new PathLow;
    if (!(pData->pThreadPathSystem)->BuildLowPathForActor(pData->pThreadActor, pData->DestCoord, pData->pDestInt, pData->pDestWorld))
        pData->bSuccess = false;
    pData->eState = PathingData::DONE;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006826D0 XB1.2.1 0x82439878 PC1.2 0x00682060 PC1.1 0x0066C610 PC1.0 0x0066C8F0 XB1.0 ?.
void PathBuilder::RemovePathForActor(Actor* apActor)
{
    if (!apActor)
        return;
    PathBuilder::PathBuildLockEnter();
    PathingData* pdata = 0;
    if (PathMap.GetAt(apActor, pdata) && pdata)
    {
        PathMap.RemoveAt(apActor);
        if (pdata == pCurrentPath)
            pdata->eState = PathingData::CANCELED;
        else
        {
            delete pdata;
            pdata = 0;
        }
    }
    if (HighPathMap.GetAt(apActor, pdata) && pdata)
    {
        HighPathMap.RemoveAt(apActor);
        if (pdata == pCurrentPath)
            pdata->eState = PathingData::CANCELED;
        else
        {
            delete pdata;
            pdata = 0;
        }
    }
    if (CompletedPathMap.GetAt(apActor, pdata) && pdata)
    {
        CompletedPathMap.RemoveAt(apActor);
        delete pdata;
    }
    PathBuilder::PathBuildLockLeave();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00682820 XB1.2.1 0x82439A90 PC1.2 0x006821B0 PC1.1 0x0066C750 PC1.0 0x0066CA30 XB1.0 ?.
bool PathBuilder::CheckPathForActor(Actor* apActor, bool& abOutSuccess)
{
    bool bretval = false;
    if (apActor && apActor->GetCurrentAIProcess())
    {
        PathBuilder::PathBuildLockEnter();
        PathingData* pdata = 0;
        if (CompletedPathMap.GetAt(apActor, pdata) && pdata)
        {
            PathLow* pactorpath = apActor->GetCurrentAIProcess()->GetPathSystem();
            if (!pactorpath)
            {
                apActor->GetCurrentAIProcess()->CreatePathSystem();
                pactorpath = apActor->GetCurrentAIProcess()->GetPathSystem();
            }
            (pdata->pThreadPathSystem)->AdjustLowPathFinalTarget(pdata->DestCoord);
            pactorpath->Copy(pdata->pThreadPathSystem);
            abOutSuccess = pdata->bSuccess;
            CompletedPathMap.RemoveAt(apActor);
            delete pdata;
            bretval = true;
        }
        else
        {
            BaseProcess* pproc = apActor->GetCurrentAIProcess();
            if (apActor->GetCurrentProccesType() == PROCESS_TYPE_HIGH)
            {
                HighProcess* phigh = dynamic_cast<HighProcess*>(pproc);
                if (phigh)
                    phigh->ClearMoveTurning();
            }
        }
        PathBuilder::PathBuildLockLeave();
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00682950 XB1.2.1 0x82439C20 PC1.2 0x006822E0 PC1.1 0x0066C870 PC1.0 0x0066CB50 XB1.0 ?.
void PathBuilder::HandlePathCompletion(PathingData* apData)
{
    PathingData* pData = apData;
    if (pData)
    {
        switch (pData->eState)
        {
        case PathingData::CANCELED:
            delete pData;
            break;
        case PathingData::DONE:
            PathMap.RemoveAt(pData->pRealActor);
            HighPathMap.RemoveAt(pData->pRealActor);
            CompletedPathMap.SetAt(pData->pRealActor, pData);
            break;
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00683420 XB1.2.1 0x82439D28 PC1.2 0x00682DB0 PC1.1 0x0066D3C0 PC1.0 0x0066D6A0 XB1.0 ?.
void PathBuilder::UpdateBackgroundPathing()
{
    PathBuilder::PathBuildLockEnter();
    if (!pCurrentPath)
        StartNextPath();
    if (pCurrentPath)
    {
        SleepManager::RequestSleep(1, false);
        if (!BackgroundBuildPoll())
        {
            PathingData* pdata = pCurrentPath;
            pCurrentPath = 0;
            BackgroundBuildFinish();
            HandlePathCompletion(pdata);
            StartNextPath();
        }
    }
    PathBuilder::PathBuildLockLeave();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00683490 XB1.2.1 0x82439CA8 PC1.2 0x00682E20 PC1.1 0x0066C8E0 PC1.0 0x0066CBC0 XB1.0 ?.
void PathBuilder::FinishCurrentPath()
{
    PathBuilder::PathBuildLockEnter();
    if (pCurrentPath)
    {
        while (BackgroundBuildPoll())
            SleepManager::RequestSleep(1, true);
        PathingData* pdata = pCurrentPath;
        pCurrentPath = 0;
        BackgroundBuildFinish();
        HandlePathCompletion(pdata);
    }
    PathBuilder::PathBuildLockLeave();
}

// GLOBAL PC1.2.1 0x00B3BF80 XB1.2.1 0x82AF1688 PC1.2 0x00B3BF80 PC1.1 0x00AFE980 PC1.0 0x00AE5100 XB1.0 ?. Name src: OR PDB
PathBuilder* pPathBuilder;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00683030 XB1.2.1 ? PC1.2 0x006829C0 PC1.1 0x0066D5F0 PC1.0 0x0066D8D0 XB1.0 ?.
void PathBuilder::Initialize()
{
    if (!pPathBuilder)
        pPathBuilder = new PathBuilder;
}
// Clones an actor reference with its quest items and process.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006830B0 XB1.2.1 0x82439040 PC1.2 0x00682A40 PC1.1 0x0066C250 PC1.0 0x0066C530 XB1.0 ?.
Actor* PathBuilder::CreateLocalActorCopy(Actor* apActor)
{
    Actor* pnewactor = 0;
    if (apActor)
    {
        TESObjectREFR* plocalref = TESObjectREFR::CreateReference(apActor->GetFormType(), 0);
        pnewactor = dynamic_cast<Actor*>(plocalref);
        if (pnewactor)
        {
            pnewactor->SetObjectReference(apActor->GetObjectReference());
            pnewactor->SetTemporary();
            pnewactor->SetFormID(apActor->GetFormID(), 1);
            pnewactor->SetRefPersists(apActor->GetRefPersists());
            pnewactor->SetLocationOnReference(apActor->GetData()->Location);
            pnewactor->SetAngleOnReference(apActor->GetData()->Angle);
            if (apActor->GetParentCell() && apActor->GetParentCell()->GetInterior())
            {
                pnewactor->SetParentCell(apActor->GetParentCell());
            }
            else
            {
                TESObjectCELL* psavecell = static_cast<TESChildCell*>(apActor)->GetSaveParentCell();
                if (psavecell)
                    pnewactor->GetExtra()->SetPersistentCell(psavecell);
                else
                    pnewactor->SetParentCell(apActor->GetParentCell());
            }
            TESActorBase* pBase = apActor->GetActorBase(0);
            InventoryChanges* pint = InventoryChanges::GetInventoryChanges(apActor, pBase ? static_cast<TESContainer*>(pBase) : 0);
            if (pint && !pint->IsEmpty())
            {
                TESActorBase* pCloneBase = pnewactor->GetActorBase(0);
                InventoryChanges* pcopyint = InventoryChanges::GetInventoryChanges(pnewactor, pCloneBase ? static_cast<TESContainer*>(pCloneBase) : 0);
                for (BSSimpleList<ItemChange*>* plist = pint->pListofChanges; plist; plist = plist->m_pkNext)
                {
                    ItemChange* pitem = plist->m_item;
                    if (!pitem)
                        continue;
                    TESBoundObject* pForm = pitem->GetContainerObject();
                    bool bAdd = false;
                    switch (pForm->GetFormType())
                    {
                    case MISC_ID:
                        bAdd = (pForm == pLockpick || pForm == pSkeletonKey);
                        break;
                    case KEYM_ID:
                        bAdd = true;
                        break;
                    }
                    if (bAdd)
                    {
                        ItemChange* pnew = new ItemChange(pitem->GetContainerObject(), pitem->GetCount());
                        pcopyint->AddChangeItem(pnew, 1);
                    }
                }
            }
            BaseProcess* poldproc = apActor->GetCurrentAIProcess();
            if (poldproc)
            {
                BaseProcess* pcopyproc = 0;
                switch (poldproc->GetProcessLevel())
                {
                case PROCESS_TYPE_LOW:
                    pcopyproc = new LowProcess();
                    break;
                case PROCESS_TYPE_MIDDLE_LOW:
                    pcopyproc = new MiddleLowProcess();
                    break;
                case PROCESS_TYPE_MIDDLE_HIGH:
                    pcopyproc = new MiddleHighProcess();
                    break;
                case PROCESS_TYPE_HIGH:
                    pcopyproc = new HighProcess();
                    break;
                }
                if (poldproc->pCurrentPackage && poldproc->pCurrentPackage->GetPackType() == 1 && !poldproc->pCurrentPackage->GetIsCreated())
                {
                    pcopyproc->pCurrentPackage = poldproc->pCurrentPackage;
                    pcopyproc->SetTarget((TESObjectREFR*)poldproc->GetTarget());
                }
                if (pnewactor->GetCurrentAIProcess())
                    delete pnewactor->GetCurrentAIProcess();
                pnewactor->pCurrentProcess = pcopyproc;
            }
        }
    }
    return pnewactor;
}

// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006825C0 XB1.2.1 0x82438F78 PC1.2 0x00681F50 PC1.1 0x0066C1D0 PC1.0 0x0066C4B0 XB1.0 ?.
bool PathBuilder::ActorHasPathQueued(Actor* apActor)
{
    bool bretval = false;
    PathBuilder::PathBuildLockEnter();
    PathingData* pData = 0;
    if ((PathMap.GetAt(apActor, pData) && pData) || (HighPathMap.GetAt(apActor, pData) && pData) || (CompletedPathMap.GetAt(apActor, pData) && pData))
        bretval = true;
    PathBuilder::PathBuildLockLeave();
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00682640 XB1.2.1 ? PC1.2 0x00681FD0 PC1.1 0x0066C580 PC1.0 0x0066C860 XB1.0 ?.
void PathBuilder::AdjustFinalCoord(Actor* apActor, const NiPoint3& aCoord)
{
    if (!apActor)
        return;
    PathBuilder::PathBuildLockEnter();
    PathingData* pdata = 0;
    PathMap.GetAt(apActor, pdata);
    if (!pdata)
    {
        HighPathMap.GetAt(apActor, pdata);
        if (!pdata)
            CompletedPathMap.GetAt(apActor, pdata);
    }
    if (pdata)
        pdata->DestCoord = aCoord;
    PathBuilder::PathBuildLockLeave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006829C0 XB1.2.1 ? PC1.2 0x00682350 PC1.1 0x0066C950 PC1.0 0x0066CC30 XB1.0 ?.
void PathBuilder::StartNextPath()
{
    PathBuilder::PathBuildLockEnter();
    if (!pCurrentPath)
    {
        Actor* pActor;
        NiTMapIterator iter = HighPathMap.GetFirstPos();
        if (iter)
            HighPathMap.GetNext(iter, pActor, pCurrentPath);
        if (!pCurrentPath)
        {
            iter = PathMap.GetFirstPos();
            if (iter)
                PathMap.GetNext(iter, pActor, pCurrentPath);
        }
        PathingData* pData = pCurrentPath;
        if (pData)
        {
            BackgroundLoadActivate("PathBuilder", 2);
            BackgroundLoadWait(0);
            pDataBuilding = pData;
            BackgroundLoadBegin();
        }
    }
    PathBuilder::PathBuildLockLeave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00682A90 XB1.2.1 ? PC1.2 0x00682420 PC1.1 0x0066CA40 PC1.0 0x0066CD20 XB1.0 ?.
void PathBuilder::DisplayBackgroundBuildDebugText(SInt32 aiLineHeight, SInt32* apLeftY, SInt32* apRightY)
{
    char acBuffer[0x190];
    PathBuilder::PathBuildLockEnter();
    SInt32 iLeftY = *apLeftY;
    SInt32 iRightY = *apRightY;
    sprintf(acBuffer, "Paths to build: %d", PathMap.m_uiCount + HighPathMap.m_uiCount);
    Interface::Print(acBuffer, (float)iDebugTextLeftRightOffset.uValue.i, (float)iLeftY, 1, -1);
    iLeftY += aiLineHeight;
    NiTMapIterator pos = HighPathMap.GetFirstPos();
    while (pos)
    {
        Actor* pActor = 0;
        PathingData* pData = 0;
        HighPathMap.GetNext(pos, pActor, pData);
        if (pActor && pData)
        {
            BaseProcess* pProcess = pActor->GetCurrentAIProcess();
            SInt32 iLevel = -1;
            if (pProcess)
                iLevel = pProcess->GetProcessLevel();
            sprintf(acBuffer, "HIGH: \"%s\" (%08x) - %i", pActor->GetFullName(), pActor->GetFormID(), iLevel);
            Interface::Print(acBuffer, (float)iDebugTextLeftRightOffset.uValue.i, (float)iLeftY, 1, -1);
            iLeftY += aiLineHeight;
            if (iLeftY > Renderer::GetScreenHeight() - 10)
                break;
        }
    }
    pos = PathMap.GetFirstPos();
    while (pos)
    {
        Actor* pActor = 0;
        PathingData* pData = 0;
        PathMap.GetNext(pos, pActor, pData);
        if (pActor && pData)
        {
            BaseProcess* pProcess = pActor->GetCurrentAIProcess();
            SInt32 iLevel = -1;
            if (pProcess)
                iLevel = pProcess->GetProcessLevel();
            sprintf(acBuffer, "\"%s\" (%08x) - %i", pActor->GetFullName(), pActor->GetFormID(), iLevel);
            Interface::Print(acBuffer, (float)iDebugTextLeftRightOffset.uValue.i, (float)iLeftY, 1, -1);
            iLeftY += aiLineHeight;
            if (iLeftY > Renderer::GetScreenHeight() - 10)
                break;
        }
    }
    sprintf(acBuffer, "Paths Completed: %d", CompletedPathMap.m_uiCount);
    Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iRightY, 3, -1);
    iRightY += aiLineHeight;
    pos = CompletedPathMap.GetFirstPos();
    while (pos)
    {
        Actor* pActor = 0;
        PathingData* pData = 0;
        CompletedPathMap.GetNext(pos, pActor, pData);
        if (pActor && pData)
        {
            BaseProcess* pProcess = pActor->GetCurrentAIProcess();
            SInt32 iLevel = -1;
            if (pProcess)
                iLevel = pProcess->GetProcessLevel();
            sprintf(acBuffer, "\"%s\" (%08x) - %i", pActor->GetFullName(), pActor->GetFormID(), iLevel);
            Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iRightY, 3, -1);
            iRightY += aiLineHeight;
            if (iRightY > Renderer::GetScreenHeight() - 10)
                break;
        }
    }
    *apLeftY = iLeftY;
    *apRightY = iRightY;
    PathBuilder::PathBuildLockLeave();
}

// INIT PC1.2.1 0x009FE790 XB1.2.1 ? PC1.2 0x009FE4B0 PC1.1 0x009D2670 PC1.0 0x009C2080 XB1.0 ?.
// DEST PC1.2.1 0x00A25E30 XB1.2.1 ? PC1.2 0x00A25B50 PC1.1 0x009FA0A0 PC1.0 0x009E8A20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C000 XB1.2.1 0x82AF3680 PC1.2 0x00B3C000 PC1.1 0x00AFEA00 PC1.0 0x00AE5180 XB1.0 ?. Name src: OR PDB
ThreadLock PathBuilder::PathBuilderThreadLock;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00683500 XB1.2.1 0x82438CD0 PC1.2 0x00682E90 PC1.1 0x0066CF20 PC1.0 0x0066D200 XB1.0 ?.
void PathBuilder::ClearData()
{
    if (pCurrentPath)
    {
        FinishCurrentPath();
        pCurrentPath = 0;
    }
    NiTMapIterator iter;
    iter = PathMap.GetFirstPos();
    while (iter)
    {
        Actor* pActor;
        PathingData* pdata = 0;
        PathMap.GetNext(iter, pActor, pdata);
        if (pdata)
            delete pdata;
    }
    PathMap.RemoveAll();
    iter = HighPathMap.GetFirstPos();
    while (iter)
    {
        Actor* pActor;
        PathingData* pdata = 0;
        HighPathMap.GetNext(iter, pActor, pdata);
        if (pdata)
            delete pdata;
    }
    HighPathMap.RemoveAll();
    iter = CompletedPathMap.GetFirstPos();
    while (iter)
    {
        Actor* pActor;
        PathingData* pdata = 0;
        CompletedPathMap.GetNext(iter, pActor, pdata);
        if (pdata)
            delete pdata;
    }
    CompletedPathMap.RemoveAll();
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006836E0 XB1.2.1 0x82439420 PC1.2 0x00683070 PC1.1 0x0066D120 PC1.0 0x0066D400 XB1.0 ?.
void PathBuilder::BuildPathForActor(Actor* apActor, TESObjectCELL* apDestInt, TESWorldSpace* apDestWorld, NiPoint3 aDestCoord, bool abImmediately)
{
    if (!apActor || (!apDestInt && !apDestWorld))
        return;
    if (apActor->PathFindImmediate())
        abImmediately = true;
    if (apDestInt && !apDestInt->GetInterior())
        apDestInt = 0;
    PathBuilder::PathBuildLockEnter();
    PathingData* pdata = 0;
    PathMap.GetAt(apActor, pdata);
    if (!pdata)
    {
        HighPathMap.GetAt(apActor, pdata);
        if (!pdata)
        {
            CompletedPathMap.GetAt(apActor, pdata);
        }
    }
    bool bQueued = false;
    if (pdata)
    {
        if (CloseEnough(&pdata->DestCoord, &aDestCoord, 5.0f) && pdata->pDestInt == apDestInt && pdata->pDestWorld == apDestWorld)
            bQueued = true;
        else
            RemovePathForActor(apActor);
    }
    if (!bQueued)
    {
        pdata = new PathingData;
        pdata->pDestInt = apDestInt;
        pdata->pDestWorld = apDestWorld;
        pdata->DestCoord = aDestCoord;
        pdata->pRealActor = apActor;
        pdata->pThreadActor = CreateLocalActorCopy(apActor);
        {
            TESForm* pspace = apActor->GetSpace();
            NiTPointerMap<Actor*, PathingData*>* pMap;
            TESForm* ptargetspace;
            if (apDestInt && apDestInt->GetInterior())
            {
                ptargetspace = apDestInt->GetSubSpaceForPoint(aDestCoord);
                if (!ptargetspace)
                    ptargetspace = apDestInt;
            }
            else
            {
                if (!apDestWorld)
                    ptargetspace = 0;
                else
                {
                    ptargetspace = apDestWorld->GetSubSpaceForPoint(aDestCoord);
                    if (!ptargetspace)
                        ptargetspace = apDestWorld;
                }
            }
            if (ptargetspace && pspace == ptargetspace)
            {
                if (!pdata->pThreadPathSystem)
                    pdata->pThreadPathSystem = new PathLow;
                (pdata->pThreadPathSystem)->ClearLowPathTargets();
                (pdata->pThreadPathSystem)->AddLowPathFinalTarget(aDestCoord);
                (pdata->pThreadPathSystem)->AddRoadsToLowPath(pdata->pThreadActor);
                pdata->eState = PathingData::DONE;
                pMap = &CompletedPathMap;
            }
            else
                pMap = !apActor->GetCurrentProccesType() ? &HighPathMap : &PathMap;
            pMap->SetAt(apActor, pdata);
        }
    }
    if (abImmediately && pdata->eState != PathingData::DONE)
    {
        if (pCurrentPath)
            FinishCurrentPath();
        BuildThePath(pdata);
        if (pdata->eState == PathingData::DONE)
        {
            HighPathMap.RemoveAt(apActor);
            PathMap.RemoveAt(apActor);
            CompletedPathMap.SetAt(apActor, pdata);
        }
    }
    else if (!pCurrentPath)
    {
        if (pdata->eState != PathingData::DONE)
        {
            pCurrentPath = pdata;
            BackgroundBuildBegin(pdata);
        }
        else
            StartNextPath();
    }
    PathBuilder::PathBuildLockLeave();
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BackgroundLoader::LoadStatus PathBuilder::BackgroundBuildPoll()
{
    return BackgroundLoadPoll(false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00682430 XB1.2.1 ? PC1.2 0x00681DC0 PC1.1 0x0066C020 PC1.0 0x0066C3B0 XB1.0 ?.
void PathBuilder::Release()
{
    if (pPathBuilder)
    {
        delete pPathBuilder;
        pPathBuilder = 0;
    }
}

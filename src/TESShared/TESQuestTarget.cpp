// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESQuestTarget.cpp).
#include <float.h>
#include <intrin.h>
#include <malloc.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/TESFile.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include <time.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/world/hkWorld.h>
#include <math.h>
#include "Oblivion/Pathfinding/WaypointNode.h"
#include <stdio.h>
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include <xmmintrin.h>

// FUNCTION PC1.2.1 0x0052B310 XB1.2.1 ? PC1.2 0x0052B040 PC1.1 0x0051FE30 PC1.0 0x00520290 XB1.0 ?.
TESQuestTarget::TESQuestTarget()
{
    m_pTargetRef = 0;
    cFlags = 0;
}

// FUNCTION PC1.2.1 0x0052B330 XB1.2.1 ? PC1.2 0x0052B060 PC1.1 0x0051FE50 PC1.0 0x005202B0 XB1.0 ?.
TESQuestTarget::~TESQuestTarget()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052B340 XB1.2.1 ? PC1.2 0x0052B070 PC1.1 0x0051FE60 PC1.0 0x005202C0 XB1.0 ?.
void TESQuestTarget::InitItem(TESForm* apOwner)
{
    if (m_pTargetRef)
    {
        UInt32 tempID = (UInt32)(uintptr_t)this->m_pTargetRef;
        TESForm::AddCompileIndex(tempID, apOwner->GetFile(-1));
        TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(tempID));
        m_pTargetRef = (TESObjectREFR*)ref;
        if (!ref)
        {
            Warning("Could not find target reference (%08X) on quest (%08X) '%s'.", tempID, (apOwner->GetFormID()), apOwner->GetFormEditorID());
        }
    }
    else
    {
        Warning("No reference on target for quest (%08X) '%s'.", (apOwner->GetFormID()), apOwner->GetFormEditorID());
    }
    if (&objConditions)
        this->objConditions.InitItem(apOwner);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052B3F0 XB1.2.1 ? PC1.2 0x0052B120 PC1.1 0x0051FF10 PC1.0 0x00520370 XB1.0 ?.
void TESQuestTarget::Load(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == 'ATSQ')
    {
        // Type location src: inferred.
        // CLASS Data. Name src: Gamebryo 2.6.0.0
        struct Data
        {
            UInt32 target;  // Name src: inferred
            UInt32 flags;  // Name src: inferred
        } filedata;
        memset(&filedata, 0, sizeof(filedata));
        apFile->GetChunkData(&filedata, 0);
        m_pTargetRef = (TESObjectREFR*)(uintptr_t)filedata.target;
        cFlags = filedata.flags;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0068CA20 XB1.2.1 ? PC1.2 F0x0068C400 PC1.1 F0x0051FF60 PC1.0 F0x005203C0 XB1.0 ?.
bool TESQuestTarget::GetIgnoreLocks()
{
    return (cFlags & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068CA20 XB1.2.1 ? PC1.2 0x0068C400 PC1.1 0x0051FF60 PC1.0 0x005203C0 XB1.0 ?.
bool WaypointNode::IsPathPoint()
{
    return (cFlags & WaypointNode::WPF_PATHPOINT) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void TESQuestTarget::Save()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052B440 XB1.2.1 0x8227DBA0 PC1.2 0x0052B170 PC1.1 0x0051FF70 PC1.0 0x005203D0 XB1.0 ?.
TESObjectREFR* TESQuestTarget::GetReference(bool abAllowPickUpActor)
{
    TESObjectREFR* pretref = (TESObjectREFR*)m_pTargetRef;
    TESObjectREFR* ref = pretref;
    if (ref && ref->GetDelete() && abAllowPickUpActor)
    {
        TESObjectREFR* pactor = ref->GetExtra()->GetReferencePointer();
        if (pactor)
            return pactor;
    }
    return ref;
}

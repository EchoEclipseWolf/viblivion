// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/PackageSchedule.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include "TESShared/Animation.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESTopic.h"
#include <time.h>

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569DD0 XB1.2.1 ? PC1.2 0x00569D50 PC1.1 0x0055D500 PC1.0 0x0055DB50 XB1.0 ?.
void PackageSchedule::Copy(PackageSchedule* apCopy)
{
    if (apCopy)
    {
        SetStartDayOfWeek((PSDAYOFWEEK)apCopy->PSData.eDayOfWeek);
        SetStartMonth((PSMONTH)apCopy->PSData.eMonth);
        PSData.cDate = apCopy->PSData.cDate;
        PSData.cTime = apCopy->PSData.cTime;
        PSData.iDuration = apCopy->PSData.iDuration;
    }
}

// FUNCTION PC1.2.1 0x00569D60 XB1.2.1 ? PC1.2 0x00569CE0 PC1.1 0x0055D4B0 PC1.0 0x0055DB00 XB1.0 ?.
PackageSchedule::PackageSchedule()
{
    PSData.eMonth = -1;
    PSData.eDayOfWeek = -1;
    PSData.cDate = 0;
    PSData.cTime = -1;
    PSData.iDuration = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569E00 XB1.2.1 ? PC1.2 0x00569D80 PC1.1 0x0055D530 PC1.0 0x0055DB80 XB1.0 ?.
bool PackageSchedule::Compare(PackageSchedule* apCompare)
{
    if (!apCompare)
        return true;
    if (PSData.eDayOfWeek != apCompare->PSData.eDayOfWeek)
        return true;
    if (PSData.eMonth != apCompare->PSData.eMonth)
        return true;
    if (PSData.cDate != apCompare->PSData.cDate)
        return true;
    if (PSData.cTime != apCompare->PSData.cTime)
        return true;
    return PSData.iDuration != apCompare->PSData.iDuration ? true : false;
}

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
PackageSchedule::~PackageSchedule()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PackageSchedule::SetStartDayOfWeek(PSDAYOFWEEK aeDay)
{
    PSData.eDayOfWeek = (char)aeDay;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PackageSchedule::SetStartMonth(PSMONTH aeMonth)
{
    PSData.eMonth = (char)aeMonth;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569DB0 XB1.2.1 ? PC1.2 0x00569D30 PC1.1 0x0055D570 PC1.0 0x0055DBC0 XB1.0 ?.
void PackageSchedule::Save()
{
    TESForm::AddChunk(PSDT_ID, this, 8);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00569D80 XB1.2.1 ? PC1.2 0x00569D00 PC1.1 0x0055D4D0 PC1.0 0x0055DB20 XB1.0 ?.
PackageSchedule::PackageSchedule(PACK_SCHED_DATA* apPSData)
{
    PSData.eMonth = apPSData->eMonth;
    PSData.eDayOfWeek = apPSData->eDayOfWeek;
    PSData.cDate = apPSData->cDate;
    PSData.cTime = apPSData->cTime;
    PSData.iDuration = apPSData->iDuration;
}

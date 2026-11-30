// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/PackageList.cpp).
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Package.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESSaveLoadGame.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004526E0 XB1.2.1 ? PC1.2 F0x004F5EE0 PC1.1 F0x00534DA0 PC1.0 F0x004E5720 XB1.0 ?.
void PackageList::FreePackageList()
{
    listPackages.RemoveAll();
}

// Whether an hour lies in a package schedule window that may wrap past midnight.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00568EB0 XB1.2.1 ? PC1.2 0x00568E20 PC1.1 0x0055C680 PC1.0 0x0055CCD0 XB1.0 ?.
bool TestHour(SInt32 aitime, SInt32 aiduration, float afhour)
{
    SInt32 iHour = (SInt32)afhour;
    SInt32 iEnd = aitime + aiduration;
    if (iHour == aitime)
        return true;
    float fEnd = (float)iEnd;
    if (fEnd > 23.0f)
    {
        if ((iHour > aitime || iHour < (SInt32)(fEnd - 24.0f)) && iHour < iEnd)
            return true;
    }
    else if (iHour > aitime && iHour < iEnd)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00568F20 XB1.2.1 ? PC1.2 0x00568EA0 PC1.1 0x0055C6F0 PC1.0 0x0055CD40 XB1.0 ?.
void PackageList::AddPackage(TESPackage* apPack)
{
    listPackages.Append(apPack);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00568F30 XB1.2.1 ? PC1.2 0x00568EB0 PC1.1 0x0055C700 PC1.0 0x0055CD50 XB1.0 ?.
void PackageList::Copy(PackageList* apPackList)
{
    FreePackageList();
    BSSimpleList<TESPackage*>* pList = &apPackList->listPackages;
    if (pList->IsEmpty())
        return;
    for (; pList; pList = pList->m_pkNext)
    {
        TESPackage* pPack = pList->m_item;
        if (pPack)
        {
            BSSimpleList<TESPackage*>* last = &listPackages;
            while (last->m_pkNext)
                last = last->m_pkNext;
            if (last->m_item)
                last->m_pkNext = new BSSimpleList<TESPackage*>(pPack);
            else
                last->m_item = pPack;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00568FD0 XB1.2.1 ? PC1.2 0x00568F50 PC1.1 0x0055C740 PC1.0 0x0055CD90 XB1.0 ?.
bool PackageList::Compare(PackageList* apCompare)
{
    BSSimpleList<TESPackage*>* pList = &listPackages;
    BSSimpleList<TESPackage*>* pCompareList = &apCompare->listPackages;
    if (!IsEmpty())
    {
        do
        {
            if (!pList->m_item || !pCompareList || !pCompareList->m_item)
                break;
            if (pList->m_item != pCompareList->m_item)
                return true;
            pList = pList->m_pkNext;
            pCompareList = pCompareList->m_pkNext;
        } while (pList);
        if (pList || pCompareList)
            return true;
    }
    else if (!pCompareList->IsEmpty())
        return true;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00569540 XB1.2.1 0x822C2618 PC1.2 0x005694C0 PC1.1 0x0055CC80 PC1.0 0x0055D2D0 XB1.0 ?.
void PackageList::InitItem(TESForm* apOwner)
{
    BSSimpleList<TESPackage*>* plastlist = 0;
    TESFile* pownerFile = apOwner ? apOwner->GetFile(-1) : 0;
    BSSimpleList<TESPackage*>* plist = &listPackages;
    while (plist && (!plist->IsEmpty()))
    {
        UInt32 tempint = (UInt32)(uintptr_t)plist->m_item;
        if (apOwner)
            TESForm::AddCompileIndex(tempint, pownerFile);
        TESPackage* ppack = dynamic_cast<TESPackage*>(TESForm::GetFormByNumericID(tempint));
        if (!ppack)
        {
            BSStringT<char> tempstring;
            if (apOwner)
                apOwner->GetFormDetailedString(tempstring);
            else
                tempstring.Set("UNKNOWN form", 0);
            Warning("Could not find Package (%08X) for %s.", tempint, tempstring.m_data);
            if (plastlist)
            {
                plastlist->Remove((TESPackage*)(uintptr_t)tempint);
                plist = plastlist->m_pkNext;
            }
            else
                plist->RemoveHead();
        }
        else
        {
            plist->m_item = ppack;
            plastlist = plist;
            plist = plist->m_pkNext;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569020 XB1.2.1 0x822C2810 PC1.2 0x00568FA0 PC1.1 0x0055C7A0 PC1.0 0x0055CDF0 XB1.0 ?.
TESPackage* PackageList::FindCurrentPackage(Actor* apActor)
{
    BSSimpleList<TESPackage*>* pList = &listPackages;
    TESPackage* apCurrentPack = 0;
    if (apActor)
        apCurrentPack = apActor->GetCurrentPackage();
    if (!IsEmpty())
    for (; pList; pList = pList->m_pkNext)
    {
        TESPackage* pPack = pList->m_item;
        if (!pPack)
            break;
        if (pPack->IsNeverToRun() || pPack->GetOncePerDay())
        {
            if (!pPack->GetOncePerDay())
                continue;
            if (apActor->GetExtra()->IsInRunOnceDayPackageList(pPack))
                continue;
        }
        if (pPack->GetMustComplete() && apCurrentPack == pPack && pPack->HasActorCompletedPackage(apActor))
            continue;
        PackageSchedule* pSchedule = pPack->GetPackageSchedule();
        if (!pSchedule)
            continue;
        bool bOverlapdayof = false;
        bool bOverlapday = false;
        bool bOverlapmonth = false;
        if (pSchedule->GetStartTime() + pSchedule->GetDuration() > 24)
        {
            bOverlapdayof = pPack->IsitDayofTheWeek(true);
            SInt32 day = appCalendar.GetDay() - 1;
            if (day < 0)
                day = 30;
            if ((SInt8)pSchedule->GetStartDate() == day)
                bOverlapday = true;
            SInt32 imonth = appCalendar.GetMonth() - 1;
            if (imonth < 0)
                imonth = 12;
            if (pSchedule->GetStartMonth() == imonth)
                bOverlapmonth = true;
        }
        if (pSchedule->GetStartMonth() != PSM_NONE && pSchedule->GetStartMonth() != (SInt32)appCalendar.GetMonth() && !bOverlapmonth)
            continue;
        SInt8 cDate = pSchedule->GetStartDate();
        if (cDate != 0 && cDate != appCalendar.GetDay() && !bOverlapday)
            continue;
        if (pSchedule->GetStartDayOfWeek() != PSD_NONE && !pPack->IsitDayofTheWeek(false) && !bOverlapdayof)
            continue;
        SInt8 cTime = pSchedule->GetStartTime();
        if (cTime != -1)
        {
            SInt32 iDuration = pSchedule->GetDuration();
            if (!TestHour(cTime, iDuration, appCalendar.GetHour()))
                continue;
        }
        Actor* pact = 0;
        if (pPack->GetPackageTarget())
            pact = (Actor*)pPack->GetPackageTarget()->GetTargReference();
        if (!pPack->GetPackageConditions()->IsTrue(apActor, pact))
            continue;
        if (Interface::GetTargetREFR() == apActor)
        {
            char string[300];
            const char* pID = pPack->GetFormEditorID();
            const char* pType = PackageTypeNames[pPack->GetPackType()];
            sprintf(string, "%s Picked Package %s (%s)", apActor->GetFullName(), pType, pID);
            Interface::PrintLine(string);
        }
        if (pPack->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_NONE)
            pPack->CalculateProcedureType();
        if (apCurrentPack)
        {
            if (apCurrentPack == pPack)
                return pPack;
            if (apCurrentPack->GetPackType() == 1)
            {
                Actor* pact = dynamic_cast<Actor*>(apActor->GetCurrentAIProcess()->GetTarget());
                if (pact)
                    pact->GetExtra()->RemoveFollower(apActor);
            }
            Script::SetActionFlag(apCurrentPack, apActor->GetExtra(), 0x800);
        }
        if (pPack != apCurrentPack)
            Script::SetActionFlag(pPack, apActor->GetExtra(), 0x200);
        return pPack;
    }
    return apCurrentPack;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005692E0 XB1.2.1 0x822C2D90 PC1.2 0x00569260 PC1.1 0x0055CA50 PC1.0 0x0055D0A0 XB1.0 ?.
void PackageList::FindMissedPackages(Actor* apActor, BSSimpleList<TESPackage*>* apPacks, float afStartdate, float afhour)
{
    BaseProcess* pProcess = apActor->GetCurrentAIProcess();
    SInt32 iday = pProcess->GetProcessedDay();
    SInt32 imonth = apActor->GetCurrentAIProcess()->GetProcessedMonth();
    apActor->GetCurrentAIProcess()->GetProcessedYear();
    float fhour = afhour;
    SInt32 iendday = appCalendar.GetDay();
    SInt32 iendmonth = appCalendar.GetMonth();
    while (iday)
    {
        BSSimpleList<TESPackage*>* pList = &listPackages;
        TESPackage* apCurrentPack = apActor->GetCurrentPackage();
        if (pList->IsEmpty())
            break;
        {
            for (; pList; pList = pList->m_pkNext)
            {
                TESPackage* pPack = pList->m_item;
                if (!pPack)
                    break;
                PackageSchedule* pSchedule = pPack->GetPackageSchedule();
                if (!pSchedule)
                    continue;
                if (pSchedule->GetStartMonth() != PSM_NONE && pSchedule->GetStartMonth() > imonth)
                    continue;
                if (pSchedule->GetStartDate() && (SInt8)pSchedule->GetStartDate() > iday)
                    continue;
                if (pSchedule->GetStartDayOfWeek() != PSD_NONE && pSchedule->GetStartDayOfWeek() > (SInt32)appCalendar.GetDayOfTheWeek())
                    continue;
                if (pSchedule->GetStartTime() != -1 && !((float)pSchedule->GetStartTime() < fhour))
                    continue;
                if (pPack == apCurrentPack)
                    continue;
                if (apPacks->IsInList(pPack))
                    continue;
                if (pPack->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_NONE)
                    pPack->CalculateProcedureType();
                apPacks->Append(pPack);
            }
        }
        fhour = fhour + 1.0f;
        if (fhour > 23.0f)
        {
            iday++;
            fhour = 0.0f;
            UInt16 sDaysInMonth = Date::GetDaysInMonth((CALENDAR_MONTH)((SInt8)imonth));
            if (iday > sDaysInMonth)
            {
                iday -= sDaysInMonth;
                imonth++;
                if (imonth >= 12)
                    imonth -= 12;
            }
        }
        if (iday == iendday && imonth == iendmonth && (SInt32)fhour >= (SInt32)appCalendar.GetHour())
            break;
    }
    BSSimpleList<TESPackage*>* pFirst = apPacks;
    if (!apPacks)
        return;
    SInt32 iCount = apPacks->ItemsInList();
    bool bSwappedItems = true;
    for (; iCount; iCount--, pFirst = pFirst->m_pkNext)
    {
        if (!bSwappedItems)
            break;
        bSwappedItems = false;
        for (BSSimpleList<TESPackage*>* pSecond = pFirst; pSecond; pSecond = pSecond->m_pkNext)
        {
            TESPackage* pSecondData = pSecond->m_item;
            TESPackage* pFirstData = pFirst->m_item;
            if (pFirstData->ComparePackageSchedule(pSecondData->GetPackageSchedule()) == 1)
            {
                if (pSecondData)
                    pFirst->m_item = pSecondData;
                if (pFirstData)
                    pSecond->m_item = pFirstData;
                bSwappedItems = true;
            }
        }
    }
}


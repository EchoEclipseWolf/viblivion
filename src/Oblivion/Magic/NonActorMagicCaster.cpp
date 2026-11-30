// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/NonActorMagicCaster.cpp).
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/NonActorMagicCaster.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESObjectREFR.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0095F870 XB1.2.1 0x82838670 PC1.2 0x0053AEC0 PC1.1 F0x007B5FA0 PC1.0 F0x005300C0 XB1.0 ?.
TESObjectREFR* NonActorMagicCaster::GetCasterStatsObject()
{
    return pCasterObject;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
MagicItem* NonActorMagicCaster::GetCurrentSpell()
{
    return pCurrentSpell;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A2FC0 XB1.2.1 0x82629548 PC1.2 F0x009008D0 PC1.1 0x0068B350 PC1.0 0x00668AE0 XB1.0 ?.
void NonActorMagicCaster::SetCurrentSpell(MagicItem* apCurrentSpell)
{
    pCurrentSpell = apCurrentSpell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 ? PC1.2 F0x00810390 PC1.1 F0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
MagicTarget* NonActorMagicCaster::GetDesiredTarget()
{
    return pDesiredTarget;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A2FD0 XB1.2.1 0x82460308 PC1.2 0x0068C3F0 PC1.1 0x0068B360 PC1.0 F0x0066AD30 XB1.0 ?.
void NonActorMagicCaster::SetDesiredTarget(MagicTarget* apDesiredTarget)
{
    pDesiredTarget = apDesiredTarget;
}

// Folded with TESPathGrid::SetParentCell (identical code).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004A6D70 XB1.2.1 ? PC1.2 F0x006A2B90 PC1.1 0x0068B340 PC1.0 F0x0066ACA0 XB1.0 ?.
void NonActorMagicCaster::SetCasterStatsObject(TESObjectREFR* apCaster)
{
    pCasterObject = apCaster;
}

// FUNCTION PC1.2.1 0x006A32A0 XB1.2.1 0x82460270 PC1.2 0x006A2E60 PC1.1 0x0068B590 PC1.0 0x0068B800 XB1.0 ?.

// FUNCTION PC1.2.1 0x006A3210 XB1.2.1 ? PC1.2 0x006A2DD0 PC1.1 0x0068B510 PC1.0 0x0068B780 XB1.0 ?.
NonActorMagicCaster::~NonActorMagicCaster()
{
    bool unloading = pDataHandler->GetClearingData();
    if (!unloading)
    {
        if (pCasterObject)
            this->pCasterObject->CleanUpTraps();
        CleanUpOtherMobileObjects();
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A2FE0 XB1.2.1 ? PC1.2 0x006A2BA0 PC1.1 0x0068B2D0 PC1.0 0x0068B570 XB1.0 ?.
NonActorMagicCaster::NonActorMagicCaster(TESObjectREFR* apCasterObject) : BSExtraData(EXTRA_MAGICCASTER)
{
    this->pCasterObject = apCasterObject;
    pCurrentSpell = 0;
    pDesiredTarget = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A3060 XB1.2.1 0x82460310 PC1.2 0x006A2C20 PC1.1 0x0068B370 PC1.0 0x0068B5E0 XB1.0 ?.
void NonActorMagicCaster::CleanUpOtherMobileObjects()
{
    ReferenceProcessList* pRefItem = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
    if (pRefItem)
    {
        for (BSSimpleList<MobileObject*>* pmobList = pRefItem->GetHead(); pmobList; pmobList = pmobList->m_pkNext)
        {
            MobileObject* pmob = (MobileObject*)pmobList->m_item;
            Actor* pactor = pmob && pmob->IsActor() ? (Actor*)pmob : 0;
            MagicProjectile* pprojectile = pmob && pmob->IsProjectile() ? dynamic_cast<MagicProjectile*>(pmob) : 0;
            if (pactor)
                pactor->CheckDeletedCaster(this);
            else if (pprojectile)
                pprojectile->CheckDeletedCaster(this);
        }
    }
    pRefItem = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH);
    if (pRefItem)
    {
        for (BSSimpleList<MobileObject*>* pmobList = pRefItem->GetHead(); pmobList; pmobList = pmobList->m_pkNext)
        {
            MobileObject* pmob = (MobileObject*)pmobList->m_item;
            Actor* pactor = pmob && pmob->IsActor() ? (Actor*)pmob : 0;
            MagicProjectile* pprojectile = pmob && pmob->IsProjectile() ? dynamic_cast<MagicProjectile*>(pmob) : 0;
            if (pactor)
                pactor->CheckDeletedCaster(this);
            else if (pprojectile)
                pprojectile->CheckDeletedCaster(this);
        }
    }
    if (pPlayer)
        pPlayer->CheckDeletedCaster(this);
}


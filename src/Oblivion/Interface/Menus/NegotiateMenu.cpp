// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/NegotiateMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/NegotiateMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Types.h"
#include <mbstring.h>
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include "TESShared/Settings/Setting.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"

extern SettingT<GameSettingCollection> fBarterHaggleMax;

// GLOBAL PC1.2.1 0x00B3B410 XB1.2.1 0x82AF15A4 PC1.2 0x00B3B410 PC1.1 0x00AFC6C4 PC1.0 0x00AE30C4 XB1.0 ?. Name src: OR PDB
SInt32 ipercentage;

// FUNCTION PC1.2.1 0x005BD050 XB1.2.1 0x82334E90 PC1.2 0x005BCE60 PC1.1 0x005AE5D0 PC1.0 0x005AE8E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005BCE40 XB1.2.1 ? PC1.2 0x005BCC50 PC1.1 0x005AE1D0 PC1.0 0x005AE4E0 XB1.0 ?.
NegotiateMenu::NegotiateMenu()
{
    pNameText = 0;
    pBackground = 0;
    pScrollBar = 0;
    pScrollMarker = 0;
    pOkButton = 0;
    pCancelButton = 0;
    pBuyPercent = 0;
    pSellPercent = 0;
    pDispositionText = 0;
    inumber = 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BD080 XB1.2.1 0x82334EF8 PC1.2 0x005BCE90 PC1.1 0x005AE5F0 PC1.0 0x005AE900 XB1.0 ?.
bool NegotiateMenu::Create(SInt32& aiAmount, Actor* apActor, bool abbuy)
{
    char TempString[300];
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eNegotiateMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\negotiate_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return false;
    if (pmenu->GetClass() == 0x401)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        NegotiateMenu* pme = dynamic_cast<NegotiateMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("Negotiate Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pme->inumber = aiAmount;
        pme->bbuy = abbuy;
        ipercentage = aiAmount;
        SInt32 maxvalue = (SInt32)fBarterHaggleMax.uValue.f;
        pme->pActor = (Actor*)apActor;
        pme->pScrollMarker->Set(Tile::eUser9, -1e9f);
        pme->pScrollMarker->Set(Tile::eUser9, 0.0f);
        pme->pScrollBar->Set(Tile::eUser1, 0.0f);
        pme->pScrollBar->Set(Tile::eUser2, (float)maxvalue);
        pme->pScrollBar->Set(Tile::eUser4, 25.0f);
        pme->pScrollBar->Set(Tile::eUser5, (float)aiAmount);
        pme->pScrollBar->Set(Tile::eUser5, 0.0f);
        SInt32 ibuypercentage = (SInt32)(pPlayer->GetBuyValuePercentage(apActor) * 100.0f);
        SInt32 isellpercentage = (SInt32)(pPlayer->GetSellValuePercentage(apActor) * 100.0f);
        SInt32 haggle = pPlayer->ibuypercent;
        ibuypercentage -= haggle;
        isellpercentage += haggle;
        if (ibuypercentage < 100)
            ibuypercentage = 100;
        if (isellpercentage > 100)
            isellpercentage = 100;
        sprintf(TempString, "%s %i %s", pme->pBuyPercent->GetString(Tile::eUser1), ibuypercentage, pme->pBuyPercent->GetString(Tile::eUser2));
        pme->pBuyPercent->Set(Tile::eString, TempString);
        sprintf(TempString, "%s %i %s", pme->pSellPercent->GetString(Tile::eUser1), isellpercentage, pme->pSellPercent->GetString(Tile::eUser2));
        pme->pSellPercent->Set(Tile::eString, TempString);
        const char* cstring = SkillLevel::GetSkillLevelName(SkillLevel::GetSkillLevel(apActor->GetActorValue(ActorValue::MERCANTILE)));
        sprintf(TempString, "%s %s", pme->pMercantileSkill->GetString(Tile::eString), cstring);
        pme->pMercantileSkill->Set(Tile::eString, TempString);
        pme->pNameText->Set(Tile::eString, apActor->GetFullName());
        sprintf(TempString, "%s %i", pme->pDispositionText->GetString(Tile::eString), apActor->GetDisposition(pPlayer));
        pme->pDispositionText->Set(Tile::eString, TempString);
        pme->UpdatePercentages();
        pmenu->PrepForVisibility(0);
        return true;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BD440 XB1.2.1 0x823355D0 PC1.2 0x005BD250 PC1.1 0x005AE230 PC1.0 0x005AE540 XB1.0 ?.
void NegotiateMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eNegotiateMenu);
    if (tile)
    {
        NegotiateMenu* menu = (NegotiateMenu*)tile->GetMenu();
        if (menu)
        {
            tile->Set(0x1772, 2.0f);
            menu->StartFadeOut();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BCE80 XB1.2.1 0x82335660 PC1.2 0x005BCC90 PC1.1 0x005AE270 PC1.0 0x005AE580 XB1.0 ?.
void NegotiateMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pBackground = apTile;
    else if (aiID == 2)
        pNameText = apTile;
    else if (aiID == 3)
        pScrollBar = apTile;
    else if (aiID == 4)
        pScrollMarker = apTile;
    else if (aiID == 6)
        pOkButton = apTile;
    else if (aiID == 7)
        pCancelButton = apTile;
    else if (aiID == 9)
        pBuyPercent = apTile;
    else if (aiID == 10)
        pSellPercent = apTile;
    else if (aiID == 11)
        pMercantileSkill = apTile;
    else if (aiID == 12)
        pDispositionText = apTile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BD490 XB1.2.1 0x82335700 PC1.2 0x005BD2A0 PC1.1 0x005AE310 PC1.0 0x005AE620 XB1.0 ?.
void NegotiateMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 6)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        Tile* ptarget_menu = (Tile*)Tile::GetMenuByClass(Interface::eContainerMenu);
        SInt32 value = ipercentage;
        pPlayer->ibuypercent = value;
        ContainerMenu::SetActorHaggle(value);
        if (ptarget_menu)
            dynamic_cast<ContainerMenu*>(ptarget_menu->GetMenu())->UpdateList();
        else
        {
            ptarget_menu = (Tile*)Tile::GetMenuByClass(Interface::eSpellPurchaseMenu);
            SpellPurchaseMenu* pspell = dynamic_cast<SpellPurchaseMenu*>(ptarget_menu->GetMenu());
            pspell->UpdateSpellList();
        }
        Close();
    }
    else if (aiID == 7)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
        Close();
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005BD550 XB1.2.1 0x82335810 PC1.2 0x005BD360 PC1.1 0x005AE9C0 PC1.0 0x005AECD0 XB1.0 ?.
void NegotiateMenu::DoIdle()
{
    SInt32 inumb = (SInt32)pScrollBar->GetFloat(Tile::eUser7);
    if (ipercentage != inumb)
    {
        ipercentage = inumb;
        UpdatePercentages();
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005BCF20 XB1.2.1 0x82335898 PC1.2 0x005BCD30 PC1.1 0x005AE400 PC1.0 0x005AE710 XB1.0 ?.
void NegotiateMenu::UpdatePercentages()
{
    char TempString[300];
    ContainerMenu::SetActorHaggle(ipercentage);
    SInt32 ibuypercentage = (SInt32)(pPlayer->GetBuyValuePercentage((Actor*)pActor) * 100.0f);
    SInt32 isellpercentage = (SInt32)(pPlayer->GetSellValuePercentage((Actor*)pActor) * 100.0f);
    if (ipercentage)
    {
        ibuypercentage -= ipercentage;
        isellpercentage += ipercentage;
    }
    if (ibuypercentage < 100)
        ibuypercentage = 100;
    if (isellpercentage > 100)
        isellpercentage = 100;
    sprintf(TempString, "%s %i %s", pBuyPercent->GetString(Tile::eUser1), ibuypercentage, pBuyPercent->GetString(Tile::eUser2));
    pBuyPercent->Set(Tile::eString, TempString);
    sprintf(TempString, "%s %i %s", pSellPercent->GetString(Tile::eUser1), isellpercentage, pSellPercent->GetString(Tile::eUser2));
    pSellPercent->Set(Tile::eString, TempString);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NegotiateMenu::IsWellFormedMenu()
{
    return pNameText && pBackground && pScrollBar && pScrollMarker && pOkButton && pCancelButton;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x005C0A00 XB1.2.1 ? PC1.2 F0x005BD390 PC1.1 F0x005AE520 PC1.0 F0x005AE830 XB1.0 ?.
void NegotiateMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 4)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorX();
        double offset = (float)v - pScrollBar->GetRealX();
        float imarker = offset / pScrollMarker->GetFloat(Tile::eUser8);
        pScrollMarker->Set(Tile::eUser9, -1000000000.0f);
        pScrollMarker->Set(Tile::eUser9, (float)(int)imarker);
        pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C0A00 XB1.2.1 0x8233A620 PC1.2 0x005BD390 PC1.1 0x005AE520 PC1.0 0x005AE830 XB1.0 ?.
void QuantityMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 4)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorX();
        float imarker = ((float)v - pScrollBar->GetRealX()) / pScrollMarker->GetFloat(Tile::eUser8);
        this->pScrollMarker->Set(Tile::eUser9, -1000000000.0f);
        this->pScrollMarker->Set(Tile::eUser9, (float)(int)imarker);
        this->pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
}


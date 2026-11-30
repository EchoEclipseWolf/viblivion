// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/OptionsMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/AudioMenu.h"
#include "Oblivion/Interface/Menus/ControlsMenu.h"
#include "Oblivion/Interface/Menus/GameplayMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include "Types.h"
#ifdef XENON
#include "Oblivion/Interface/Menus/DownloadsMenu.h"
#include "Oblivion/Misc/XGamerProfile.h"
#endif

// FUNCTION PC1.2.1 0x005BD650 XB1.2.1 0x82335AB8 PC1.2 0x005BD520 PC1.1 0x005AEAD0 PC1.0 0x005AEDE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005BD580 XB1.2.1 ? PC1.2 0x005BD450 PC1.1 0x005AE9F0 PC1.0 0x005AED00 XB1.0 ?.
OptionsMenu::OptionsMenu()
{
    pDownloadsButton = 0;
    pControlsButton = 0;
    pAudioButton = 0;
    pVideoButton = 0;
    pGamePlayButton = 0;
    pReturnButton = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BD680 XB1.2.1 0x82335B20 PC1.2 0x005BD550 PC1.1 0x005AEAF0 PC1.0 0x005AEE00 XB1.0 ?.
bool OptionsMenu::Create()
{
    Tile* old = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
    if (old)
        delete old;
    InterfaceManager* mgr = InterfaceManager::Instance(false, true);
    float depth = Tile::GetMaximumDepth();
    Tile* tile = mgr->GetMenusRoot()->ReadFile("Data\\Menus\\Options\\options_menu.xml");
    Menu* base = tile->GetMenu();
    if (!base)
        return false;
    if (base->GetClass() == 0x3F7)
    {
        base->SetMenuTile(dynamic_cast<TileMenu*>(tile));
        OptionsMenu* menu = dynamic_cast<OptionsMenu*>(base);
        if (!menu->IsWellFormedMenu())
        {
            Warning("Options Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (tile->GetFloat(Tile::eStackingType) == 6006.0f || tile->GetFloat(Tile::eStackingType) == 102.0f)
            tile->Set(Tile::eDepth, depth);
        bool bFound = false;
        SInt32 i = 0;
        while (!bFound)
        {
            if (i >= 10 || mgr->GetEnterStack(i) == 0x3F7)
                break;
            if (mgr->GetEnterStack(i) == 0x3F5)
                bFound = true;
            ++i;
        }
        tile->Set(Tile::eUser0, (float)((bFound != 0) + 1));
        base->PrepForVisibility(0);
        return true;
    }
    if (base->GetMenuTile())
        delete base;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BD830 XB1.2.1 0x82335FB0 PC1.2 0x005BD700 PC1.1 - PC1.0 - XB1.0 ?.
void OptionsMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
        {
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BD5B0 XB1.2.1 0x82335E48 PC1.2 0x005BD480 PC1.1 0x005AEA40 PC1.0 0x005AED50 XB1.0 ?.
void OptionsMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 2)
        pReturnButton = apTile;
    else if (aiID == 5)
        pGamePlayButton = apTile;
    else if (aiID == 6)
        pVideoButton = apTile;
    else if (aiID == 7)
        pAudioButton = apTile;
    else if (aiID == 8)
        pControlsButton = apTile;
    else if (aiID == 9)
        pDownloadsButton = apTile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BD880 XB1.2.1 0x82335EA8 PC1.2 0x005BD750 PC1.1 0x005AECA0 PC1.0 0x005AEFB0 XB1.0 ?.
void OptionsMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 2)
    {
        Close();
        PauseMenu::Show();
#ifdef XENON
        XGamerProfile::Instance()->SaveSettings();
#endif
    }
    else if (aiID == 5)
    {
        Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
        if (tile)
        {
            Menu* menu = tile->GetMenu();
            if (menu)
                menu->StartFadeOut();
        }
        GameplayMenu::Create();
    }
    else if (aiID == 6)
    {
        Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
        if (tile)
        {
            Menu* menu = tile->GetMenu();
            if (menu)
                menu->StartFadeOut();
        }
        VideoMenu::Create();
    }
    else if (aiID == 7)
    {
        Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
        if (tile)
        {
            Menu* menu = tile->GetMenu();
            if (menu)
                menu->StartFadeOut();
        }
        AudioMenu::Create();
    }
    else if (aiID == 8)
    {
        Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
        if (tile)
        {
            Menu* menu = tile->GetMenu();
            if (menu)
                menu->StartFadeOut();
        }
        ControlsMenu::Create();
    }
#ifdef XENON // Xbox Live content downloads
    else if (aiID == 9)
    {
        Hide();
        DownloadsMenu::Create();
    }
#endif
}

// Saved volumes.
// Refreshes the HUD after a settings change.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BD610 XB1.2.1 0x82336000 PC1.2 0x005BD4E0 PC1.1 0x005AEAA0 PC1.0 0x005AEDB0 XB1.0 ?.
void OptionsMenu::Show()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
            menu->StartFadeIn();
    }
}


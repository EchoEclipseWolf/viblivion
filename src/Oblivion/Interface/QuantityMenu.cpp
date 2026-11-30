// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/QuantityMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Types.h"
#include <mbstring.h>
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"

// FUNCTION PC1.2.1 0x005C05A0 XB1.2.1 0x82339E40 PC1.2 0x005C04E0 PC1.1 0x005B1A70 PC1.0 0x005B1D90 XB1.0 ?.
// FUNCTION PC1.2.1 0x005C04F0 XB1.2.1 ? PC1.2 0x005C0430 PC1.1 0x005B16F0 PC1.0 0x005B1A10 XB1.0 ?.
QuantityMenu::QuantityMenu()
{
    pNameText = 0;
    pBackground = 0;
    pScrollBar = 0;
    pScrollMarker = 0;
    pOkButton = 0;
    pCancelButton = 0;
    fMouseDownX = 0.0f;
    pObjREFR = 0;
    inumber = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C07D0 XB1.2.1 0x8233A200 PC1.2 0x005C0710 PC1.1 0x005B1750 PC1.0 0x005B1A70 XB1.0 ?.
void QuantityMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eQuantityMenu);
    if (tile)
    {
        QuantityMenu* menu = (QuantityMenu*)tile->GetMenu();
        if (menu)
        {
            tile->Set(0x1772, 2.0f);
            menu->StartFadeOut();
            ContainerMenu::QuantityDone();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C0530 XB1.2.1 0x8233A2A8 PC1.2 0x005C0470 PC1.1 0x005B17A0 PC1.0 0x005B1AC0 XB1.0 ?.
void QuantityMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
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
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C09A0 XB1.2.1 0x8233A590 PC1.2 0x005C08E0 PC1.1 0x005B1970 PC1.0 0x005B1C90 XB1.0 ?.
void QuantityMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    if (aiID == 4)
    {
        int mid = pim->GetCursorX();
        fMouseDownX = (float)mid - pScrollMarker->GetRealX();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C0AC0 XB1.2.1 0x8233A778 PC1.2 0x005C0940 PC1.1 0x005B19C0 PC1.0 0x005B1CE0 XB1.0 ?.
bool QuantityMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::IsTopMenuID(Interface::eQuantityMenu))
    {
        if (aiButton == Interface::eButtonLB)
        {
            if (afValue >= 1.0)
            {
                InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
                pScrollMarker->Set(Tile::eUser9, -1000000000.0f);
                this->pScrollMarker->Set(Tile::eUser9, 0.0f);
                return true;
            }
        }
        else if (aiButton == Interface::eButtonRB && afValue >= 1.0)
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
            this->pScrollMarker->Set(Tile::eUser9, 1000000000.0f);
            this->pScrollMarker->Set(Tile::eUser9, 0.0f);
            return true;
        }
    }
    return false;
}

// Quantity chosen for the container and inventory menus. Names unknown.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C05D0 XB1.2.1 0x82339EA8 PC1.2 0x005C0510 PC1.1 0x005B1A90 PC1.0 0x005B1DB0 XB1.0 ?.
bool QuantityMenu::Create(SInt32& aiAmount, SInt32 aiId, Tile* apTarget, SInt32 aiMaxNumber, TESObjectREFR* apObjectREFR)
{
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eQuantityMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\quantity_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return false;
    if (pmenu->GetClass() == 0x3F8)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        QuantityMenu* pme = dynamic_cast<QuantityMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("Quantity Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pme->inumber = aiMaxNumber;
        pme->iId = aiId;
        pme->pTarget = apTarget;
        pme->iMaxNumber = aiMaxNumber;
        pme->pObjREFR = apObjectREFR;
        pme->pScrollBar->Set(Tile::eUser1, 1.0f);
        float max = (float)aiMaxNumber;
        pme->pScrollBar->Set(Tile::eUser2, max);
        SInt32 step = aiMaxNumber / 4;
        if (step <= 1)
            step = 1;
        pme->pScrollBar->Set(Tile::eUser4, (float)step);
        pme->pScrollBar->Set(Tile::eUser5, max);
        pme->pScrollBar->Set(Tile::eUser5, 0.0f);
        pmenu->PrepForVisibility(0);
        return true;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C0820 XB1.2.1 0x8233A308 PC1.2 0x005C0760 PC1.1 0x005B1800 PC1.0 0x005B1B20 XB1.0 ?.
void QuantityMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 6)
    {
        SInt32 inumb = (SInt32)pScrollBar->GetFloat(Tile::eUser7);
        UInt32 ilocID = iId;
        Tile* ptile = pTarget;
        Tile* ptarget_menu = (Tile*)Tile::GetMenuByClass(Interface::eContainerMenu);
        Close();
        if (pObjREFR)
        {
            SInt32 inumleft = this->pObjREFR->GetExtra()->GetCount() - inumb;
            pPlayer->AddReferenceItem(pObjREFR, inumb, 0, 0);
            if (inumleft > 0)
                pObjREFR->GetExtra()->SetCount(inumleft);
            else if (pObjREFR)
                delete pObjREFR;
            pObjREFR = 0;
        }
        else if (ptarget_menu)
        {
            ContainerMenu* pcontainer = dynamic_cast<ContainerMenu*>(ptarget_menu->GetMenu());
            ContainerMenu::iNumberItemschoose = inumb;
            pcontainer->DoClick(ilocID, ptile);
        }
        else
        {
            Tile* inventoryTile = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
            if (inventoryTile)
            {
                InventoryMenu* pinventory = dynamic_cast<InventoryMenu*>(inventoryTile->GetMenu());
                InventoryMenu::iNumberItemschoose = inumb;
                pinventory->DoClick(ilocID, ptile);
            }
        }
    }
    else if (aiID == 7)
    {
        Tile* inventoryTile = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
        if (inventoryTile && dynamic_cast<InventoryMenu*>(inventoryTile->GetMenu()))
            InventoryMenu::bDrop = false;
        Close();
    }
}

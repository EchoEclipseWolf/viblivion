// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/BookMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/TESObjectBOOK.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x00595C40 XB1.2.1 0x822F9E88 PC1.2 0x00595BA0 PC1.1 0x00588D50 PC1.0 0x00588F00 XB1.0 ?.
// FUNCTION PC1.2.1 0x00595BE0 XB1.2.1 ? PC1.2 0x00595B40 PC1.1 0x005889C0 PC1.0 0x00588B70 XB1.0 ?.
BookMenu::BookMenu()
{
    pScrollBar = 0;
    pScrollMarker = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00595C00 XB1.2.1 0x822FA150 PC1.2 0x00595B60 PC1.1 0x00588A00 PC1.0 0x00588BB0 XB1.0 ?.
void BookMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 0xB:
        pScrollBar = apTile;
        break;
    case 0xC:
        pScrollMarker = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00595C70 XB1.2.1 0x822FA170 PC1.2 0x00595BD0 PC1.1 0x00588A20 PC1.0 0x00588BD0 XB1.0 ?.
void BookMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0xC)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int mid = pim->GetCursorY();
        fScrollOffset = pScrollMarker->GetRealY() - mid;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00595CD0 XB1.2.1 0x822FA200 PC1.2 0x00595C30 PC1.1 0x00588A80 PC1.0 0x00588C30 XB1.0 ?.
void BookMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0xC)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorY();
        float imarker = ((fScrollOffset + v) - pScrollBar->GetRealY()) / pScrollMarker->GetFloat(Tile::eUser8);
        this->pScrollBar->Set(Tile::eUser5, -1000000000.0f);
        this->pScrollBar->Set(Tile::eUser5, (float)(int)imarker);
        this->pScrollBar->Set(Tile::eUser5, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00595FC0 XB1.2.1 0x822FA360 PC1.2 0x00595F20 PC1.1 0x00588D70 PC1.0 0x00588F20 XB1.0 ?.
void BookMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0x1F)
    {
        Close();
        return;
    }
    else if (aiID == 0x20)
    {
        pPlayer->PickUpObject(this->pBook, pBook->GetExtra()->GetCount(), 0);
        Close();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00595DA0 XB1.2.1 0x822FA3E8 PC1.2 0x00595D00 PC1.1 0x00588B40 PC1.0 0x00588CF0 XB1.0 ?.
void BookMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    if (this->pMenu->GetFloat(Tile::eUser0) == 1.0f)
    {
        SInt32 iold_y = (SInt32)pScrollBar->GetFloat(Tile::eUser7);
        SInt32 ipage = (SInt32)pim->GetMouseWheel() / 120;
        pScrollMarker->Set(Tile::eUser9, (float)-ipage);
        this->pScrollMarker->Set(Tile::eUser9, 0.0f);
        if (iold_y != this->pScrollBar->GetFloat(Tile::eUser7))
        {
            DoLeave(aiID, (Tile*)apTarget);
            InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
        }
    }
    else
    {
        SInt32 iold_y = (SInt32)this->pMenu->GetFloat(Tile::eUser9);
        if ((SInt32)pim->GetMouseWheel() > 0)
            this->pMenu->Set(Tile::eUser6, -2.0f);
        else
            this->pMenu->Set(Tile::eUser6, 2.0f);
        this->pMenu->Set(Tile::eUser6, 0.0f);
        if (this->pMenu->GetFloat(Tile::eUser9) != (float)iold_y)
        {
            SInt32 isound_type = (SInt32)this->pMenu->GetFloat(Tile::eUser8);
            if (isound_type)
            {
                InterfaceManager::Instance(false, true);
                InterfaceManager::PlayMenuSound(isound_type);
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00596020 XB1.2.1 0x822FA768 PC1.2 0x00595F80 PC1.1 0x00588DC0 PC1.0 0x00588F70 XB1.0 ?.
void BookMenu::UpdateBook(TESObjectBOOK* apTarget, TESObjectREFR* apRef)
{
    Tile* pTile = GetMenuTile();
    if (apTarget->GetScroll())
        pTile->Set(Tile::eUser0, 1.0f);
    else
        pTile->Set(Tile::eUser0, 2.0f);
    GetMenuTile()->Set(Tile::eUser2, apTarget->GetText());
    pBook = apRef;
    if (apRef && !(apTarget->Data.cFlags & 2))
        GetMenuTile()->Set(Tile::eUser3, 2.0f);
    else
        GetMenuTile()->Set(Tile::eUser3, 1.0f);
    BSStringT<char> xstr(apTarget->GetText());
    GetMenuTile()->Set(Tile::eUser6, -99999.0f);
    GetMenuTile()->Set(Tile::eUser6, 0.0f);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00595F30 XB1.2.1 0x822FA918 PC1.2 0x00595E90 PC1.1 0x00588CC0 PC1.0 0x00588E70 XB1.0 ?.
void BookMenu::Close()
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eBookMenu);
    if (ptile && ptile->GetMenu())
    {
        ptile->Set(0x1772, 2.0f);
        ptile->GetMenu()->StartFadeOut();
        if (pScroll->GetScroll())
            InterfaceManager::PlayMenuSound(MENU_SOUND_SCROLL_CLOSE);
        else
            InterfaceManager::PlayMenuSound(MENU_SOUND_BOOK_CLOSE);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00596150 XB1.2.1 0x822FA9C8 PC1.2 0x005960B0 PC1.1 0x00588ED0 PC1.0 0x00589080 XB1.0 ?.
void BookMenu::UseWorkbook()
{
    BSStringT<char> axWorkbookPath("Data\\Menus\\workbook.html");
    BSFile xinput(axWorkbookPath.m_data, NiFile::READ_ONLY, 0x2800, false);
    BSStringT<char> xdata;
    xinput.Open(false, false);
    if (!xinput.m_bGood)
    {
        Interface::PrintLine("ERROR: Opening workbook file: %s \n", axWorkbookPath);
        return;
    }
    xinput.Read(xdata, (UInt32)-1);
    GetMenuTile()->Set(Tile::eUser2, xdata.m_data);
    GetMenuTile()->Set(Tile::eUser6, -99999.0f);
    GetMenuTile()->Set(Tile::eUser6, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00595FA0 XB1.2.1 0x822FAB08 PC1.2 0x00595F00 PC1.1 0x00588D30 PC1.0 0x00588EE0 XB1.0 ?.
bool BookMenu::DoKey(SInt32 aikey)
{
    if (aikey == 0x20)
    {
        Close();
        return true;
    }
    return false;
}

// Opens the book menu on a book.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005962C0 XB1.2.1 0x822F9EF0 PC1.2 0x00596220 PC1.1 0x00589020 PC1.0 0x005891D0 XB1.0 ?.
Tile* BookMenu::Create(TESObjectBOOK* apBook, TESObjectREFR* apRef)
{
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eBookMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    if (!apBook)
        return 0;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\book_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    ((BookMenu*)pmenu)->pScroll = apBook;
    if (pmenu->GetClass() == 0x402)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        BookMenu* pme = dynamic_cast<BookMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("Book Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pme->UpdateBook(apBook, apRef);
        if (pme->pScroll->GetScroll())
            InterfaceManager::PlayMenuSound(MENU_SOUND_SCROLL_OPEN);
        else
            InterfaceManager::PlayMenuSound(MENU_SOUND_BOOK_OPEN);
        pmenu->PrepForVisibility(0);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

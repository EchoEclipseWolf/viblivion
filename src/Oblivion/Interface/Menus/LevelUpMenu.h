// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/LevelUpMenu.h).
#ifndef OBLIVION_LEVELUPMENU_H
#define OBLIVION_LEVELUPMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS LevelUpMenu. Name src: EXE
class LevelUpMenu : public Menu
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005ACB40 XB1.2.1 ? PC1.2 0x005ACA00 PC1.1 0x0059E750 PC1.0 0x0059E7A0 XB1.0 ?.
    static void MessageCantRaise();
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eButtonDone = 1,
        eList = 2,
        eListItem = 3,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AC5B0 XB1.2.1 0x8231BE98 PC1.2 0x005AC470 PC1.1 0x0059E6A0 PC1.0 0x0059E6F0 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0059E5B0 PC1.0 0x0059E600 XB1.0 ?.
    virtual ~LevelUpMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AC580 XB1.2.1 0x8231C3E0 PC1.2 0x005AC440 PC1.1 0x0059E5C0 PC1.0 0x0059E610 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005AC7B0 XB1.2.1 0x8231C3F0 PC1.2 0x005AC670 PC1.1 0x0059E7E0 PC1.0 0x0059E830 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AC630 XB1.2.1 0x8231C890 PC1.2 0x005AC4F0 PC1.1 0x0059E630 PC1.0 0x0059E680 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Applies the level up and closes the menu.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AC730 XB1.2.1 0x8231C310 PC1.2 0x005AC5F0 PC1.1 0x0059E770 PC1.0 0x0059E7C0 XB1.0 ?.
    static void Close();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AC5E0 XB1.2.1 0x8231C810 PC1.2 0x005AC4A0 PC1.1 0x0059E5E0 PC1.0 0x0059E630 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Collects the three selected attributes and applies them.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AC6A0 XB1.2.1 0x8231D090 PC1.2 0x005AC560 PC1.1 0x0059E6C0 PC1.0 0x0059E710 XB1.0 ?.
    void LevelUpGivenAttributesAndCloseMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AC990 XB1.2.1 0x8231C998 PC1.2 0x005AC850 PC1.1 0x0059E9C0 PC1.0 0x0059EA10 XB1.0 ?.
    void SetLevelUpText();
    // Fills the attribute list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005ACB60 XB1.2.1 0x8231CB80 PC1.2 0x005ACA20 PC1.1 0x0059EB70 PC1.0 0x0059EBC0 XB1.0 ?.
    void UpdateList();

    // FUNCTION PC1.2.1 0x005AC550 XB1.2.1 ? PC1.2 0x005AC410 PC1.1 0x0059E570 PC1.0 0x0059E5C0 XB1.0 ?.
    LevelUpMenu();

private:
    Tile* pList;                   // 28. Name src: OR PDB
    SInt32 iNumberCoins;                   // 2C. Name src: OR PDB
    float fScrollOffset;                    // 30. Name src: OR PDB
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005ACE20 XB1.2.1 0x8231BF00 PC1.2 0x005ACCE0 PC1.1 0x0059EE20 PC1.0 0x0059EE70 XB1.0 ?.
    static bool Create();
};

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool LevelUpMenu::IsWellFormedMenu()
{
    if (!pList)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AC5B0 XB1.2.1 0x8231BE98 PC1.2 0x005AC470 PC1.1 0x0059E6A0 PC1.0 0x0059E6F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005AC5A0 XB1.2.1 0x8231D1F8 PC1.2 0x005AC460 PC1.1 0x0059E5A0 PC1.0 0x0059E5F0 XB1.0 ?.
inline SInt32 LevelUpMenu::GetClass()
{
    return 0x403;
}

#endif

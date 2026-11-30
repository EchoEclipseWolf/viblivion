// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SkillsMenu.h).
#ifndef OBLIVION_SKILLSMENU_H
#define OBLIVION_SKILLSMENU_H

#include "Oblivion/Interface/Menu.h"
#include "TESShared/ActorValue.h"
#include "Types.h"

class ClassMenu;

// Type location src: OR PDB.
// CLASS SkillsMenu. Name src: EXE
class SkillsMenu : public Menu
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D56C0 XB1.2.1 0x82359FA0 PC1.2 0x005D5490 PC1.1 0x005C5E50 PC1.0 0x005C60A0 XB1.0 ?.
    static int SortFunc(ActorValue::Index auiFirst, ActorValue::Index auiSecond);
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0058A760 PC1.0 0x0058A940 XB1.0 ?.
    bool IsWellFormedMenu();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eSkillsList = 1,
        eSkillsListScroll = 2,
        eSkillsListMarker = 3,
        eDoneButton = 4,
        eBackButton = 5,
        eDoneBackXButton = 6,
        eContinueXButton = 7,
        eSkillItem = 99,
    };
    // FUNCTION PC1.2.1 0x005D5610 XB1.2.1 ? PC1.2 0x005D53E0 PC1.1 0x005C5E80 PC1.0 0x005C60D0 XB1.0 ?.
    SkillsMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D56B0 XB1.2.1 0x82359F98 PC1.2 0x005D5480 PC1.1 0x005C5EC0 PC1.0 0x005C6110 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5790 XB1.2.1 0x82358F28 PC1.2 0x005D5560 PC1.1 0x005C5FB0 PC1.0 0x005C6200 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005C5ED0 PC1.0 0x005C6120 XB1.0 ?.
    virtual ~SkillsMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5650 XB1.2.1 0x82358878 PC1.2 0x005D5420 PC1.1 0x005C5F50 PC1.0 0x005C61A0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5930 XB1.2.1 0x82359160 PC1.2 0x005D5700 PC1.1 0x005C6160 PC1.0 0x005C63B0 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D61D0 XB1.2.1 0x82358E70 PC1.2 0x005D5FA0 PC1.1 0x005C66B0 PC1.0 0x005C6840 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D6250 XB1.2.1 0x82358EE8 PC1.2 0x005D6020 PC1.1 0x005C6730 PC1.0 0x005C68C0 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);

    // Shows the details of a skill.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5B40 XB1.2.1 0x82359648 PC1.2 0x005D5910 PC1.1 0x005C62A0 PC1.0 0x005C64F0 XB1.0 ?.
    void UpdateDataDisplay(SInt32 aiValue);
    // Marks the list items the class already has chosen for the current step.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5D40 XB1.2.1 0x82359A70 PC1.2 0x005D5B10 PC1.1 0x005C64F0 PC1.0 0x005C6740 XB1.0 ?.
    void SelectCustomTiles();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D6270 XB1.2.1 0x82359470 PC1.2 0x005D6040 PC1.1 0x005C6B90 PC1.0 0x005C6D20 XB1.0 ?.
    Tile* AddItem(const char* apName, SInt32 aiValue);
    // Index of the selected skill.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5A00 XB1.2.1 0x823599E8 PC1.2 0x005D57D0 PC1.1 0x005C64A0 PC1.0 0x005C66F0 XB1.0 ?.
    SInt32 NumSelected();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5AB0 XB1.2.1 0x823592E8 PC1.2 0x005D5880 PC1.1 0x005C6750 PC1.0 0x005C68E0 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5E50 XB1.2.1 0x823588D8 PC1.2 0x005D5C20 PC1.1 0x005C67D0 PC1.0 0x005C6960 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5720 XB1.2.1 0x82358790 PC1.2 0x005D54F0 PC1.1 0x005C5EE0 PC1.0 0x005C6130 XB1.0 ?.
    static void Close();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D5A50 XB1.2.1 ? PC1.2 0x005D5820 PC1.1 0x005C6220 PC1.0 0x005C6470 XB1.0 ?.
    static void ConfirmBirthsign();

private:
    Tile* pSkillsList; // 28. Name src: OR PDB
    Tile* pSkillsListScroll; // 2C. Name src: OR PDB
    Tile* pSkillsListMarker; // 30. Name src: OR PDB
    Tile* pDoneButton; // 34. Name src: OR PDB
    Tile* pBackButton; // 38. Name src: OR PDB
    SInt32 iMode; // 3C class creation step. Name src: OR PDB
    SInt32 iValue; // 40 chosen value. Name src: OR PDB
    SInt32 iNumToSelect; // 44 number to choose. Name src: OR PDB
    Tile* pSelectedTile; // 48 chosen tile. Name src: OR PDB
    ClassMenu* pClassMenu; // 4C. Name src: OR PDB
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005D6390 XB1.2.1 0x82357F38 PC1.2 0x005D6160 PC1.1 0x005C6CC0 PC1.0 0x005C6E50 XB1.0 ?.
    static Tile* Create(SInt32 aiValue, SInt32 aiMode);
};

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0058A760 PC1.0 0x0058A940 XB1.0 ?.
inline bool SkillsMenu::IsWellFormedMenu()
{
    if (!pSkillsList || !pSkillsListScroll || !pSkillsListMarker || !pDoneButton || !pBackButton)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D56B0 XB1.2.1 0x82359F98 PC1.2 0x005D5480 PC1.1 0x005C5EC0 PC1.0 0x005C6110 XB1.0 ?.
inline SInt32 SkillsMenu::GetClass()
{
    return 0x408;
}

#endif

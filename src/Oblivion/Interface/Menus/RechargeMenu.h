// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/RechargeMenu.h).
#ifndef OBLIVION_RECHARGEMENU_H
#define OBLIVION_RECHARGEMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

class Actor;
class ItemChange;

// Type location src: OR PDB.
// CLASS RechargeMenu. Name src: EXE
class RechargeMenu : public Menu
{
    friend Tile* CreateRechargeMenu(Actor* actor);
public:
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0058A760 PC1.0 0x0058A940 XB1.0 ?.
    bool IsWellFormedMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005CE9B0 XB1.2.1 0x8234D7B0 PC1.2 0x005CE830 PC1.1 0x005BF2C0 PC1.0 0x005BF680 XB1.0 ?.
    static void Close();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eFocus = 1,
        eExitButton = 3,
        eVerticalScroll = 4,
        eScrollMarker = 5,
        eContentList = 6,
        eFirstItem = 51,
    };
    // FUNCTION PC1.2.1 0x005CE820 XB1.2.1 0x8234D1A0 PC1.2 0x005CE6A0 PC1.1 0x005BF760 PC1.0 0x005BFB20 XB1.0 ?.
    RechargeMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005CE810 XB1.2.1 0x8234F930 PC1.2 0x005CE690 PC1.1 0x005BF240 PC1.0 0x005BF600 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005CE6C0 XB1.2.1 0x825EDBD0 PC1.2 0x005CE540 PC1.1 0x005BF250 PC1.0 0x005BF610 XB1.0 ?.
    virtual ~RechargeMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005CE730 XB1.2.1 0x8234D8E0 PC1.2 0x005CE5B0 PC1.1 0x005BF390 PC1.0 0x005BF750 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005CEA80 XB1.2.1 0x8234E398 PC1.2 0x005CE900 PC1.1 0x005BF3F0 PC1.0 0x005BF7B0 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005CEB50 XB1.2.1 0x8234E960 PC1.2 F0x005D8AE0 PC1.1 F0x005C9250 PC1.0 F0x005C15A0 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005CF980 XB1.2.1 0x8234E978 PC1.2 0x005CF7E0 PC1.1 0x005C0410 PC1.0 0x005C07D0 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005CEB70 XB1.2.1 0x8234E9E0 PC1.2 0x005CE9D0 PC1.1 0x005BF510 PC1.0 0x005BF8D0 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);

private:
    // Shows the player's gold and the recharge cost.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005CEF60 XB1.2.1 0x8234F788 PC1.2 0x005CEDC0 PC1.1 0x005BFA90 PC1.0 0x005BFE50 XB1.0 ?.
    void SetGoldText(SInt32 aiCost);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005CFD90 XB1.2.1 0x8234ED48 PC1.2 0x005CFBF0 PC1.1 0x005C0810 PC1.0 0x005C0BD0 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005CF770 XB1.2.1 0x8234E5B0 PC1.2 0x005CF5D0 PC1.1 0x005C0230 PC1.0 0x005C05F0 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Rebuilds the item list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005CF030 XB1.2.1 0x8234D948 PC1.2 0x005CEE90 PC1.1 0x005BFB50 PC1.0 0x005BFF10 XB1.0 ?.
    void UpdateList(bool abClearFocus);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005CE790 XB1.2.1 ? PC1.2 0x005CE610 PC1.1 0x005BF4C0 PC1.0 0x005BF880 XB1.0 ?.
    Tile* GetTileByID(SInt32 id);
    // Renders one item of the list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005CEDF0 XB1.2.1 0x8234E1D8 PC1.2 0x005CEC50 PC1.1 0x005BF930 PC1.0 0x005BFCF0 XB1.0 ?.
    Tile* InsertItem(const char* apIcon, const char* apName, SInt32 aiY, SInt32 aiID);

    Tile* pFocus; // 28. Name src: OR PDB
    Tile* pExitButton; // 2C. Name src: OR PDB
    Tile* pVerticalScroll; // 30. Name src: OR PDB
    Tile* pScrollMarker; // 34. Name src: OR PDB
    Tile* pContentList; // 38. Name src: OR PDB
    Tile* pLastFocus; // 3C. Name src: OR PDB
    ItemChange* pHammerItem; // 40. Name src: OR PDB
    ItemChange* pSoulGem;   // 44. Name src: OR PDB
    Actor* pActor;   // 48. Name src: OR PDB
    SInt32 iSoul;  // 4C. Name src: OR PDB
    char cDelayFocusHide;   // 50. Name src: OR PDB
private:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005CE840 XB1.2.1 0x8234D220 PC1.2 0x005CE6C0 PC1.1 0x005BF780 PC1.0 0x005BFB40 XB1.0 ?.
    static Tile* Create();
public:
    // Name src: OR PDB
    static Tile* Create(Actor*);
private:
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005CF9B0 XB1.2.1 0x8234F4F8 PC1.2 0x005CF810 PC1.1 0x005C0440 PC1.0 0x005C0800 XB1.0 ?.
    static void RechargeAll();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005CFB50 XB1.2.1 0x8234D4B8 PC1.2 0x005CF9B0 PC1.1 0x005C05E0 PC1.0 0x005C09A0 XB1.0 ?.
    static Tile* Create(ItemChange* apItem);
};

Tile* CreateRechargeMenu(Actor* actor);

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0058A760 PC1.0 0x0058A940 XB1.0 ?.
inline bool RechargeMenu::IsWellFormedMenu()
{
    if (!pFocus || !pExitButton || !pVerticalScroll || !pScrollMarker || !pContentList)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005CE810 XB1.2.1 0x8234F930 PC1.2 0x005CE690 PC1.1 0x005BF240 PC1.0 0x005BF600 XB1.0 ?.
inline SInt32 RechargeMenu::GetClass()
{
    return 0x419;
}

#endif

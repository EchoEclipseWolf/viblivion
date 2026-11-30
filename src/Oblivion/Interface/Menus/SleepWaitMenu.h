// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SleepWaitMenu.h).
#ifndef OBLIVION_SLEEPWAITMENU_H
#define OBLIVION_SLEEPWAITMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS SleepWaitMenu. Name src: EXE
class SleepWaitMenu : public Menu
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eSleepScroll = 3,
        eSleepScrollMarker = 4,
        eRestButton = 5,
        eCancelButton = 6,
        eGameInfo1 = 8,
        eGameInfo2 = 9,
        eScrollDisableRect = 10,
        eScrollHighlight = 11,
    };
    // FUNCTION PC1.2.1 0x005D6D00 XB1.2.1 0x8235A030 PC1.2 0x005D6AD0 PC1.1 0x005C7600 PC1.0 0x005C7790 XB1.0 ?.
    SleepWaitMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D6950 XB1.2.1 0x8235B148 PC1.2 0x005D6720 PC1.1 0x005C7190 PC1.0 0x005C7320 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D6BC0 XB1.2.1 0x8235AF30 PC1.2 0x005D6990 PC1.1 0x005C7410 PC1.0 0x005C75A0 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // FUNCTION PC1.2.1 0x005D6960 XB1.2.1 0x8235A090 PC1.2 0x005D6730 PC1.1 0x005C7570 PC1.0 0x005C7700 XB1.0 ?.
    virtual ~SleepWaitMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D68D0 XB1.2.1 0x8235A7A8 PC1.2 0x005D66A0 PC1.1 0x005C7250 PC1.0 0x005C73E0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D6C90 XB1.2.1 0x8235B098 PC1.2 0x005D6A60 PC1.1 0x005C74D0 PC1.0 0x005C7660 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D6CD0 XB1.2.1 0x8235B0F0 PC1.2 0x005D6AA0 PC1.1 0x005C7520 PC1.0 0x005C76B0 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D6A80 XB1.2.1 0x8235A828 PC1.2 0x005D6850 PC1.1 0x005C72D0 PC1.0 0x005C7460 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D6A10 XB1.2.1 0x8235A6C8 PC1.2 0x005D67E0 PC1.1 0x005C71A0 PC1.0 0x005C7330 XB1.0 ?.
    static void Close();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D7090 XB1.2.1 0x8235AA48 PC1.2 0x005D6E60 PC1.1 0x005C7980 PC1.0 0x005C7B10 XB1.0 ?.
    static bool UpdateSleeping();

    // Whether the first six tiles are attached.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D68A0 XB1.2.1 ? PC1.2 0x005D6670 PC1.1 0x005C7220 PC1.0 0x005C73B0 XB1.0 ?.
    bool IsWellFormedMenu();

private:
    Tile* pScrollBar; // 28. Name src: OR PDB
    Tile* pScrollMarker; // 2C. Name src: OR PDB
    Tile* pRestButton; // 30. Name src: OR PDB
    Tile* pCancelButton; // 34. Name src: OR PDB
    Tile* pGameInfo1; // 38. Name src: OR PDB
    Tile* pGameInfo2; // 3C. Name src: OR PDB
    Tile* pScrollDisableRect; // 40. Name src: OR PDB
    Tile* pScrollHighlight;         // 44. Name src: OR PDB
    SInt32 iHourstosleep;           // 48. Name src: OR PDB
    bool bSleep;                    // 4C. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D6D20 XB1.2.1 0x8235A178 PC1.2 0x005D6AF0 PC1.1 0x005C7620 PC1.0 0x005C77B0 XB1.0 ?.
    static bool Create(bool abSleep);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D6950 XB1.2.1 0x8235B148 PC1.2 0x005D6720 PC1.1 0x005C7190 PC1.0 0x005C7320 XB1.0 ?.
inline SInt32 SleepWaitMenu::GetClass()
{
    return 0x3F4;
}

extern bool g_bShowLoadingAfterWait;

#endif

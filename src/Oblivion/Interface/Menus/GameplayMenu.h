// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/GameplayMenu.h).
#ifndef OBLIVION_GAMEPLAYMENU_H
#define OBLIVION_GAMEPLAYMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS GameplayMenu. Name src: EXE
class GameplayMenu : public Menu
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eDifficultyScrollBar = 1,
        eDifficultyScrollBarMarker = 2,
        eGeneralSubtitlesButton = 3,
        eDialogueSubtitlesButton = 4,
        eCrossHairButton = 5,
        eSaveRestButton = 6,
        eSaveWaitButton = 7,
        eSaveTravelButton = 8,
        eDefaultsButton = 9,
        eReturnButton = 10,
    };
    // FUNCTION PC1.2.1 0x005A3430 XB1.2.1 0x8230DFE0 PC1.2 0x005A32E0 PC1.1 0x00595CB0 PC1.0 0x00595EB0 XB1.0 ?.
    GameplayMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3540 XB1.2.1 0x8230E1C8 PC1.2 0x005A33F0 PC1.1 0x00595CD0 PC1.0 0x00595ED0 XB1.0 ?.
    static bool Create();
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3340 XB1.2.1 ? PC1.2 0x005A31F0 PC1.1 0x00595B60 PC1.0 0x00595D60 XB1.0 ?.
    bool IsWellFormedMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3420 XB1.2.1 0x8230ED20 PC1.2 0x005A32D0 PC1.1 0x00595A40 PC1.0 0x00595C40 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00595A50 PC1.0 0x00595C50 XB1.0 ?.
    virtual ~GameplayMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3380 XB1.2.1 0x8230E718 PC1.2 0x005A3230 PC1.1 0x00595BB0 PC1.0 0x00595DB0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3B90 XB1.2.1 0x8230EC50 PC1.2 0x005A3A40 PC1.1 0x00595C50 PC1.0 0x00595E50 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3BB0 XB1.2.1 0x8230EC98 PC1.2 0x005A3A60 PC1.1 0x00595C80 PC1.0 0x00595E80 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3460 XB1.2.1 0x8230E048 PC1.2 0x005A3310 PC1.1 0x00595A60 PC1.0 0x00595C60 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3860 XB1.2.1 0x8230E7B0 PC1.2 0x005A3710 PC1.1 0x00595F70 PC1.0 0x00596170 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
#ifdef XENON
    // Returns to the options menu when the save device changes.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8230ECE0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void DoIdle();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3810 XB1.2.1 0x8230E688 PC1.2 0x005A36C0 PC1.1 0x00595B20 PC1.0 0x00595D20 XB1.0 ?.
    static void Close();

private:
    Tile* pDifficultyScrollBar; // 28. Name src: OR PDB
    Tile* pDifficultyScrollBarMarker; // 2C. Name src: OR PDB
    Tile* pGeneralSubtitlesButton; // 30. Name src: OR PDB
    Tile* pDialogueSubtitlesButton; // 34. Name src: OR PDB
    Tile* pCrossHairButton; // 38. Name src: OR PDB
    Tile* pSaveRestButton; // 3C. Name src: OR PDB
    Tile* pSaveWaitButton; // 40. Name src: OR PDB
    Tile* pSaveTravelButton; // 44. Name src: OR PDB
    Tile* pReturnButton; // 48. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A3420 XB1.2.1 0x8230ED20 PC1.2 0x005A32D0 PC1.1 0x00595A40 PC1.0 0x00595C40 XB1.0 ?.
inline SInt32 GameplayMenu::GetClass()
{
    return 0x3FC;
}

#endif

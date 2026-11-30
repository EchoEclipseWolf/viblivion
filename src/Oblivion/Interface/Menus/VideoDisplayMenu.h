// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/VideoDisplayMenu.h).
#ifndef OBLIVION_VIDEODISPLAYMENU_H
#define OBLIVION_VIDEODISPLAYMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS VideoDisplayMenu. Name src: EXE
class VideoDisplayMenu : public Menu
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eNameText = 2,
        eReturnButton = 3,
        eFirstDisplayText = 4,
        eSecondDisplayText = 5,
        eThirdDisplayText = 6,
        eFourthDisplayText = 7,
        eFifthDisplayText = 8,
    };
    // FUNCTION PC1.2.1 0x005DDA20 XB1.2.1 0x8234F998 PC1.2 0x005DD810 PC1.1 0x005CF660 PC1.0 0x005CF7E0 XB1.0 ?.
    VideoDisplayMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DD990 XB1.2.1 ? PC1.2 0x005DD780 PC1.1 0x005CF510 PC1.0 0x005CF690 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDA10 XB1.2.1 ? PC1.2 0x005DD800 PC1.1 0x005CF4B0 PC1.0 0x005CF630 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005CF4C0 PC1.0 0x005CF640 XB1.0 ?.
    virtual ~VideoDisplayMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDB20 XB1.2.1 ? PC1.2 0x005DD910 PC1.1 0x005CF600 PC1.0 0x005CF780 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDB40 XB1.2.1 ? PC1.2 0x005DD930 PC1.1 0x005CF630 PC1.0 0x005CF7B0 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDB70 XB1.2.1 ? PC1.2 0x005DD960 PC1.1 0x005CF680 PC1.0 0x005CF800 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDA50 XB1.2.1 ? PC1.2 0x005DD840 PC1.1 0x005CF4D0 PC1.0 0x005CF650 XB1.0 ?.
    static void Close();
private:
    // Sets the display resolution.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDAA0 XB1.2.1 - PC1.2 0x005DD890 PC1.1 0x005CF590 PC1.0 0x005CF710 XB1.0 ?.
    void SetResolutionForRestart(SInt32 aiNewW, SInt32 aiNewH);

    Tile* pBackground; // 28. Name src: OR PDB
    Tile* pNameText; // 2C. Name src: OR PDB
    Tile* pReturnButton;      // 30. Name src: OR PDB
    Tile* pFirstDisplayText; // 34. Name src: OR PDB
    Tile* pSecondDisplayText; // 38. Name src: OR PDB
    Tile* pThirdDisplayText; // 3C. Name src: OR PDB
    Tile* pFourthDisplayText; // 40. Name src: OR PDB
    Tile* pFifthDisplayText; // 44. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDA10 XB1.2.1 ? PC1.2 0x005DD800 PC1.1 0x005CF4B0 PC1.0 0x005CF630 XB1.0 ?.
inline SInt32 VideoDisplayMenu::GetClass()
{
    return 0x3FB;
}

#endif

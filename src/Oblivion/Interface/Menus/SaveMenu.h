// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SaveMenu.h).
#ifndef OBLIVION_SAVEMENU_H
#define OBLIVION_SAVEMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "TESShared/BSString.h"
#include "Types.h"

class SaveGameFile;

// Type location src: OR PDB.
// CLASS SaveMenu. Name src: EXE
class SaveMenu : public Menu
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eExitButton = 1,
        eFocus = 2,
        eScrollBar = 3,
        eScrollMarker = 4,
        eSaveList = 5,
        eSavePicture = 6,
        eSaveText = 7,
        eNewSaveGame = 8,
        eSaveListPane = 9,
        eFirstSave = 101,
    };
    // FUNCTION PC1.2.1 0x005D3630 XB1.2.1 0x82354100 PC1.2 0x005D3400 PC1.1 0x005C4290 PC1.0 0x005C44E0 XB1.0 ?.
    SaveMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D2C60 XB1.2.1 0x82354C08 PC1.2 0x005ADF40 PC1.1 0x0059FF50 PC1.0 0x005C39F0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D3310 XB1.2.1 0x82355E90 PC1.2 0x005D30E0 PC1.1 0x005C3ED0 PC1.0 0x005C4120 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005D3320 XB1.2.1 ? PC1.2 0x005D30F0 PC1.1 0x005C3EE0 PC1.0 0x005C4130 XB1.0 ?.
    virtual ~SaveMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D2F90 XB1.2.1 0x823558A8 PC1.2 0x005D2D60 PC1.1 0x005C3830 PC1.0 0x005C3A80 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D3E10 XB1.2.1 0x82355198 PC1.2 0x005D3BE0 PC1.1 0x005C4710 PC1.0 0x005C4960 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Message box callback of the delete question.
    // Message box callback of the overwrite question.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D2CF0 XB1.2.1 0x82354B38 PC1.2 0x005D2AC0 PC1.1 0x005C3900 PC1.0 0x005C3B50 XB1.0 ?.
    static void Close();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D3D20 XB1.2.1 0x82354C90 PC1.2 0x005D3AF0 PC1.1 0x005C4620 PC1.0 0x005C4870 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D3470 XB1.2.1 0x82354DC0 PC1.2 0x005D3240 PC1.1 0x005C3CA0 PC1.0 0x005C3EF0 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005D2D80 XB1.2.1 0x82355298 PC1.2 0x005D2B50 PC1.1 0x005C3610 PC1.0 F0x005A00A0 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
#ifdef XENON
    // Rebuilds the list after a storage-device change. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82355148 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void DoIdle();
#endif
    // Shows the save with the given index.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D3060 XB1.2.1 0x82355A50 PC1.2 0x005D2E30 PC1.1 0x005C3990 PC1.0 0x005C3BE0 XB1.0 ?.
    void UpdatePictureText(SInt32 iNumb);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D3650 XB1.2.1 0x82355600 PC1.2 0x005D3420 PC1.1 0x005C3F40 PC1.0 0x005C4190 XB1.0 ?.
    void AddSaveGame(char* apName, SInt32 aiIndex, class BSFile* apFile, SInt32 saves);
    // Rebuilds the save list, optionally rescanning the disk.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D38C0 XB1.2.1 0x82355CE8 PC1.2 0x005D3690 PC1.1 0x005C41B0 PC1.0 0x005C4400 XB1.0 ?.
    void UpdateList(bool abRescan);

private:
    Tile* pExitButton; // 28. Name src: OR PDB
    Tile* pFocus; // 2C. Name src: OR PDB
    Tile* pLastFocus; // 30. Name src: OR PDB
    Tile* pScrollBar; // 34. Name src: OR PDB
    Tile* pScrollMarker;      // 38. Name src: OR PDB
    Tile* pSaveList; // 3C. Name src: OR PDB
    Tile* pSavePicture; // 40. Name src: OR PDB
    Tile* pSaveText; // 44. Name src: OR PDB
    Tile* pSaveListPane;      // 48. Name src: OR PDB
    BSSimpleList<SaveGameFile*>* pSaveFileList;       // 4C. Name src: OR PDB
    BSStringT<char> pSaveFocusName;    // 50. Name src: OR PDB
    Tile* pClickedTile;  // 58 tile of the save being deleted. Name src: OR PDB
    bool bBusy;     // 5C. Name src: OR PDB
public:
    UInt8 pad5D[3];     // 5D. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D39A0 XB1.2.1 0x82354188 PC1.2 0x005D3770 PC1.1 0x005C42B0 PC1.0 0x005C4500 XB1.0 ?.
    static Tile* Create();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D3390 XB1.2.1 0x823544A8 PC1.2 0x005D3160 PC1.1 0x005C3BC0 PC1.0 0x005C3E10 XB1.0 ?.
    static void ConfirmSaveOver();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D3B70 XB1.2.1 0x823547D0 PC1.2 0x005D3940 PC1.1 0x005C4480 PC1.0 0x005C46D0 XB1.0 ?.
    static void ConfirmDelete();
#ifdef XENON
    // Storage-request callbacks: rebuild the list once the player signed in / the device is picked.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82354058 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void OnSignedIn();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x823540A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void OnDeviceSelected();
#endif
};

// Saves into a new slot, reports success and returns to the pause menu. Name src: OR PDB
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D3230 XB1.2.1 0x82353E10 PC1.2 0x005D3000 PC1.1 0x005C3B70 PC1.0 0x005C3DC0 XB1.0 ?.
void SaveNewGame();

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D3310 XB1.2.1 0x82355E90 PC1.2 0x005D30E0 PC1.1 0x005C3ED0 PC1.0 0x005C4120 XB1.0 ?.
inline SInt32 SaveMenu::GetClass()
{
    return 0x40F;
}

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/PauseMenu.h).
#ifndef OBLIVION_PAUSEMENU_H
#define OBLIVION_PAUSEMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS PauseMenu. Name src: EXE
class PauseMenu : public Menu
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BDA90 XB1.2.1 0x823360C0 PC1.2 0x005BD960 PC1.1 0x005AF0E0 PC1.0 0x005AF400 XB1.0 ?.
    static bool Create();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005AEF00 PC1.0 0x005AF210 XB1.0 ?.
    bool IsWellFormedMenu();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eReturnButton = 3,
        eSaveButton = 4,
        eLoadButton = 5,
        eOptionsButton = 7,
        eQuitButton = 8,
#if defined(TES4_PTR64) && !defined(XENON)
        eModMenuButton = 9,
#endif
    };
    // FUNCTION PC1.2.1 0x005BDA60 XB1.2.1 0x82336058 PC1.2 0x005BD930 PC1.1 0x005AF0C0 PC1.0 0x005AF3E0 XB1.0 ?.
    PauseMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BDA50 XB1.2.1 0x82336910 PC1.2 0x005BD920 PC1.1 0x005AEDE0 PC1.0 0x005AF0F0 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005AEDF0 PC1.0 0x005AF100 XB1.0 ?.
    virtual ~PauseMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD990 XB1.2.1 0x82336558 PC1.2 0x005BD860 PC1.1 0x005AEF30 PC1.0 0x005AF240 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005BDE70 XB1.2.1 0x82336630 PC1.2 0x005BDD40 PC1.1 0x005AF300 PC1.0 0x005AF620 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD9F0 XB1.2.1 0x82336870 PC1.2 0x005BD8C0 PC1.1 0x005AF060 PC1.0 0x005AF380 XB1.0 ?.
    static void Hide();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BDA20 XB1.2.1 0x823368C0 PC1.2 0x005BD8F0 PC1.1 0x005AF090 PC1.0 0x005AF3B0 XB1.0 ?.
    static void Show();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BDFA0 XB1.2.1 0x823367D8 PC1.2 0x005BDE70 PC1.1 0x005AF020 PC1.0 0x005AF340 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005BDCD0 XB1.2.1 0x823364A0 PC1.2 0x005BDBA0 PC1.1 0x005AEE00 PC1.0 0x005AF110 XB1.0 ?.
    static void Close();
    // Message box callback.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005BDDE0 XB1.2.1 0x823365A8 PC1.2 0x005BDCB0 PC1.1 0x005AEF80 PC1.0 0x005AF290 XB1.0 ?.
    static void ClickButtonCancel();

private:
#if defined(TES4_PTR64) && !defined(XENON)
    void AddModMenuButton();
#endif
    Tile* pReturnButton;          // 28. Name src: OR PDB
    Tile* pSaveButton;          // 2C. Name src: OR PDB
    Tile* pLoadButton;          // 30. Name src: OR PDB
    Tile* pOptionsButton;          // 34. Name src: OR PDB
    Tile* pQuitButton;          // 38. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD9E0 XB1.2.1 ? PC1.2 0x005BD8B0 PC1.1 F0x005A7310 PC1.0 0x005AF330 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BDA50 XB1.2.1 0x82336910 PC1.2 0x005BD920 PC1.1 0x005AEDE0 PC1.0 0x005AF0F0 XB1.0 ?.
inline SInt32 PauseMenu::GetClass()
{
    return 0x3F5;
}

#endif

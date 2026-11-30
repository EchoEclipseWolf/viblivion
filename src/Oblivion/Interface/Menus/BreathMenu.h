// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/BreathMenu.h).
#ifndef OBLIVION_BREATHMENU_H
#define OBLIVION_BREATHMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS BreathMenu. Name src: EXE
class BreathMenu : public Menu
{
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00596550 XB1.2.1 0x822FAD40 PC1.2 0x005964B0 PC1.1 0x005891F0 PC1.0 0x005893A0 XB1.0 ?.
    static void SetPercentage(float afValue);
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00596470 XB1.2.1 ? PC1.2 0x005963D0 PC1.1 0x00589260 PC1.0 0x00589410 XB1.0 ?.
    static float GetPercentage();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eMain = 1,
        eProgress = 2,
    };
    // FUNCTION PC1.2.1 0x00596520 XB1.2.1 0x822FAB50 PC1.2 0x00596480 PC1.1 0x00589300 PC1.0 0x005894B0 XB1.0 ?.
    BreathMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00596510 XB1.2.1 0x822FAE20 PC1.2 0x00596470 PC1.1 0x005891A0 PC1.0 0x00589350 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005891B0 PC1.0 0x00589360 XB1.0 ?.
    virtual ~BreathMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00596440 XB1.2.1 0x822FAD20 PC1.2 0x005963A0 PC1.1 0x005891C0 PC1.0 0x00589370 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);

private:
    Tile* pMain;          // 28. Name src: OR PDB
    Tile* pProgress;          // 2C. Name src: OR PDB
    SInt32 iLastPercentage;           // 30. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005965C0 XB1.2.1 0x822FABB8 PC1.2 0x00596520 PC1.1 0x00589320 PC1.0 0x005894D0 XB1.0 ?.
    static Tile* Create();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005964E0 XB1.2.1 ? PC1.2 0x00596440 PC1.1 0x005892D0 PC1.0 0x00589480 XB1.0 ?.
    static void Show();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005964B0 XB1.2.1 ? PC1.2 0x00596410 PC1.1 0x005892A0 PC1.0 0x00589450 XB1.0 ?.
    static void Hide();
};

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool BreathMenu::IsWellFormedMenu()
{
    if (!pProgress)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00596510 XB1.2.1 0x822FAE20 PC1.2 0x00596470 PC1.1 0x005891A0 PC1.0 0x00589350 XB1.0 ?.
inline SInt32 BreathMenu::GetClass()
{
    return 0x415;
}

#endif

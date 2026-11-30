// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/LoadingMenu.h).
#ifndef OBLIVION_LOADINGMENU_H
#define OBLIVION_LOADINGMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"

class TESForm;
class TESLoadScreen;
class BSTimer;
class Setting;

// Type location src: OR PDB.
// CLASS LoadingMenu. Name src: EXE
class LoadingMenu : public Menu
{
public:
    // FUNCTION PC1.2.1 0x005AD0D0 XB1.2.1 0x8231D200 PC1.2 0x005ACF90 PC1.1 0x0059F170 PC1.0 0x0059F1C0 XB1.0 ?.
    LoadingMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AD370 XB1.2.1 0x8231E7A0 PC1.2 0x005AD230 PC1.1 0x0059F400 PC1.0 0x0059F440 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005ADBC0 XB1.2.1 0x8231D578 PC1.2 0x005ADA80 PC1.1 0x0059FAC0 PC1.0 0x0059FB10 XB1.0 ?.
    virtual ~LoadingMenu();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AD700 XB1.2.1 0x8231E728 PC1.2 0x005AD5C0 PC1.1 - PC1.0 - XB1.0 ?.
    void RebuildLoadingMenuLoadScreenList(TESForm* apForm);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005AD750 XB1.2.1 ? PC1.2 0x005AD610 PC1.1 0x0059F660 PC1.0 0x0059F6C0 XB1.0 ?.
    static void RebuildLoadScreenList(TESForm* apForm);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AD440 XB1.2.1 0x8231DF78 PC1.2 0x005AD300 PC1.1 0x0059F410 PC1.0 0x0059F450 XB1.0 ?.
    void PickLoadScreensForForm(TESForm* apLoadingForm);
    // Shows the load screen at the tile's index and advances the index.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AD780 XB1.2.1 0x8231DC98 PC1.2 0x005AD640 PC1.1 0x0059F6A0 PC1.0 0x0059F700 XB1.0 ?.
    void UpdateScreen(Tile* apTile);
    // Sets the share of the loading bar each section takes.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AD380 XB1.2.1 ? PC1.2 0x005AD240 PC1.1 0x0059F0D0 PC1.0 0x0059F120 XB1.0 ?.
    void SetSectionPercentages(float* afSectionPercentage);
    // Sets the progress of a loading bar section and refreshes the menu.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005ADEC0 XB1.2.1 0x8231DA40 PC1.2 0x005ADD80 PC1.1 0x0059FDA0 PC1.0 0x0059FDF0 XB1.0 ?.
    static void SetPercentage(Interface::enumLoadingSection aiSection, float afValue);

private:
    Interface::enumLoadingSection iLastSection;            // 28. Name src: OR PDB
    SInt32 iSections[4];            // 2C. Name src: OR PDB
    SInt32 iRealPercentage;         // 3C. Name src: OR PDB
    float fTimeOfNextSlide;         // 40. Name src: OR PDB
    TESForm* pLocation;             // 44. Name src: OR PDB
    TESLoadScreen* pFirstScreen;    // 48. Name src: OR PDB
    BSSimpleList<TESLoadScreen*> xRandomList; // 4C. Name src: OR PDB
    BSTimer* pTimer;                // 54. Name src: OR PDB
    SInt32 iFadingManually;         // 58. Name src: OR PDB
    SInt32 iFader;                  // 5C. Name src: OR PDB
    SInt32 iShownPercentage;                   // 60. Name src: OR PDB
    SInt32 iChasePercentage;                   // 64. Name src: OR PDB
    UInt32 iLastUpdateTime;                   // 68. Name src: OR PDB
    UInt32 iScreenTimerUpdate;                   // 6C. Name src: OR PDB
    bool bWaiting;                     // 70. Name src: OR PDB
    bool bBeforeFade;                     // 71. Name src: OR PDB

public:
    // GLOBAL PC1.2.1 0x00B3B3DC XB1.2.1 ? PC1.2 0x00B3B3DC PC1.1 0x00AFC34C PC1.0 0x00AE2D4C XB1.0 ?. Name src: inferred
    static float fSectionPercentage[4];
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005ADCF0 XB1.2.1 0x8231D658 PC1.2 0x005ADBB0 PC1.1 0x0059FBD0 PC1.0 0x0059FC20 XB1.0 ?.
    static Tile* Create(TESForm* apLocation);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005ADB40 XB1.2.1 0x8231E630 PC1.2 0x005ADA00 PC1.1 0x0059FA40 PC1.0 0x0059FAA0 XB1.0 ?.
    static void WaitForBar();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AD980 XB1.2.1 0x8231E2F8 PC1.2 0x005AD840 PC1.1 0x0059F880 PC1.0 0x0059F8E0 XB1.0 ?.
    static void ChaseBarUpdate(bool abForceScreenUpdate);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AD370 XB1.2.1 0x8231E7A0 PC1.2 0x005AD230 PC1.1 0x0059F400 PC1.0 0x0059F440 XB1.0 ?.
inline SInt32 LoadingMenu::GetClass()
{
    return 0x3EF;
}

// Whether the loading menu exists.
// Name src: inferred.
// FUNCTION PC1.2.1 0x005AD410 XB1.2.1 ? PC1.2 0x005AD2D0 PC1.1 0x0059F140 PC1.0 0x0059F190 XB1.0 ?.
bool IsLoadingMenuOpen();

#endif

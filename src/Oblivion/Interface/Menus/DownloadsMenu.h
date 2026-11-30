// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/DownloadsMenu.h).
#ifndef OBLIVION_DOWNLOADSMENU_H
#define OBLIVION_DOWNLOADSMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

#ifdef XENON
// Xbox Live content download menu (Data\Menus\Options\downloads_menu.xml). Name src: inferred
// Type location src: inferred.
// CLASS DownloadsMenu. Name src: EXE
class DownloadsMenu : public Menu
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    DownloadsMenu()
    {
        for (SInt32 i = 0; i < 5; i++)
            apTiles[i] = 0;
        bCheckForContent = true;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822E7A80 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void AttachTileByID(int aiID, Tile* apTile);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82308D10 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    // Polls the marketplace counts and lists the installed content packages one per frame.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82308968 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void DoIdle();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822E7AA0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual SInt32 GetClass();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool IsWellFormedMenu()
    {
        for (SInt32 i = 0; i < 5; i++)
            if (!apTiles[i])
                return false;
        return true;
    }
    // Adds the content package at iContentIndex to the list (once per display name); true after the last one.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82308DE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool AddNextContent();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x823085D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool Create();
    // Fades the menu out, dropping the content enumeration still being listed.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82308858 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void Close();
    // Message box callback for the restart prompt.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82308558 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void RestartCallback();

    Tile* apTiles[5];   // 28. Name src: inferred
    bool bCountsPending;    // 3C waiting for XContentGetMarketplaceCounts. Name src: inferred
    bool bListingContent;    // 3D adding the enumerated content packages. Name src: inferred
    SInt32 iContentIndex;  // 40. Name src: inferred
    UInt32 uiListStartTime;  // 44 GetTickCount when the listing started. Name src: inferred

    // Set when the menu opens and when content is installed; the next DoIdle requeries. Name src: inferred
    // GLOBAL PC1.2.1 - XB1.2.1 0x82A66B35 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool bCheckForContent;
    // Set when content is installed: leaving the menu asks to restart. Name src: inferred
    // GLOBAL PC1.2.1 - XB1.2.1 0x82AF156E PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool bNewContentInstalled;
};
#endif

#endif

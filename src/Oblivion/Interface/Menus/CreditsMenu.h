// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/CreditsMenu.h).
#ifndef OBLIVION_CREDITSMENU_H
#define OBLIVION_CREDITSMENU_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

class NiAVObject;
class NiNode;
template <class T> class BSStringT;

// Type location src: OR PDB.
// CLASS CreditsMenu. Name src: EXE
class CreditsMenu : public Menu
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eClickRect = 1,
    };
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // FUNCTION PC1.2.1 0x0059C960 XB1.2.1 ? PC1.2 0x0059C880 PC1.1 0x0058F2A0 PC1.0 0x0058F4A0 XB1.0 ?.
    CreditsMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059C950 XB1.2.1 0x82305210 PC1.2 0x0059C870 PC1.1 0x0058F310 PC1.0 0x0058F510 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x0059C890 XB1.2.1 0x82303DC0 PC1.2 0x0059C7B0 PC1.1 0x0058F320 PC1.0 0x0058F520 XB1.0 ?.
    virtual ~CreditsMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059C930 XB1.2.1 0x82304338 PC1.2 0x0059C850 PC1.1 0x0058F430 PC1.0 0x0058F630 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059CB30 XB1.2.1 0x82304450 PC1.2 0x0059CA50 PC1.1 0x0058F500 PC1.0 0x0058F700 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059CA70 XB1.2.1 0x82304348 PC1.2 0x0059C990 PC1.1 0x0058F450 PC1.0 0x0058F650 XB1.0 ?.
    virtual void DoIdle();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059C9F0 XB1.2.1 0x82304270 PC1.2 0x0059C910 PC1.1 0x0058F3B0 PC1.0 0x0058F5B0 XB1.0 ?.
    static void Close();
private:
    // Fills the credits text.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SkipLine();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0059CB70 XB1.2.1 0x82304CA0 PC1.2 0x0059CA90 PC1.1 0x0058F570 PC1.0 0x0058F770 XB1.0 ?.
    void GetString(BSStringT<char>* apString);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SkipKey();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0059D030 XB1.2.1 0x823044C8 PC1.2 0x0059CF50 PC1.1 0x0058FA70 PC1.0 0x0058FC70 XB1.0 ?.
    void InitCreditsRoot();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059CC00 XB1.2.1 0x82304D50 PC1.2 0x0059CB20 PC1.1 0x0058F600 PC1.0 0x0058F800 XB1.0 ?.
    NiNode* CreateImage(BSStringT<char>* apImageFilename, SInt32 aiWidth, SInt32 aiHeight, float afAlpha);

    Tile* pClickRect;                  // 28. Name src: OR PDB
    NiNode* pScrollRoot;       // 2C. Name src: OR PDB
    UInt32 iFileOffset;                   // 30 read position in the credits text. Name src: OR PDB
    UInt32 iFileSize;                  // 34 size of the credits text. Name src: OR PDB
    char* pFileData;                  // 38 credits text. Name src: OR PDB
    FONTS eFont;                    // 3C. Name src: OR PDB
    SInt32 iJustification;                   // 40. Name src: OR PDB
    SInt32 iX;                   // 44. Name src: OR PDB
    SInt32 iY;                   // 48. Name src: OR PDB
    NiColorA Color;                // 4C. Name src: OR PDB
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0059D680 XB1.2.1 0x82303E78 PC1.2 0x0059D5A0 PC1.1 0x005900C0 PC1.0 0x005902C0 XB1.0 ?.
    static bool Create();
};

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool CreditsMenu::IsWellFormedMenu()
{
    if (!pClickRect)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059C950 XB1.2.1 0x82305210 PC1.2 0x0059C870 PC1.1 0x0058F310 PC1.0 0x0058F510 XB1.0 ?.
inline SInt32 CreditsMenu::GetClass()
{
    return 0x417;
}

#endif

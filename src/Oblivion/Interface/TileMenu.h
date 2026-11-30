// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TileMenu.h).
#ifndef OBLIVION_TILEMENU_H
#define OBLIVION_TILEMENU_H

#include "OblivionVersion.h"
#include "Oblivion/Interface/TileRect.h"
#include "Types.h"

class Menu;

// Type location src: OR PDB.
// CLASS TileMenu. Name src: EXE
class TileMenu : public TileRect
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMenu(Menu* a);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00590110 XB1.2.1 0x822F0FB8 PC1.2 0x00590070 PC1.1 0x00583110 PC1.0 0x00583000 XB1.0 ?.
    virtual void Init(Tile* apParent, const char* apName, Tile* apReplacedChild);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005900D0 XB1.2.1 0x822F0FC8 PC1.2 0x00590030 PC1.1 0x005830D0 PC1.0 0x00582FC0 XB1.0 ?.
    virtual SInt32 GetType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005900E0 XB1.2.1 0x822F0FD0 PC1.2 0x00590040 PC1.1 0x005830E0 PC1.0 0x00582FD0 XB1.0 ?.
    virtual const char* GetTypeName();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00591C20 XB1.2.1 0x822F3058 PC1.2 0x00591B80 PC1.1 0x00584B70 PC1.0 0x00584D30 XB1.0 ?.
    virtual NiNode* MakeNode();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00591C50 XB1.2.1 0x822F30B8 PC1.2 0x00591BB0 PC1.1 0x00584BA0 PC1.0 0x00584D60 XB1.0 ?.
    virtual Tile* PostParse(SInt32 aiTrait, float afValue, const char* apString);
#if OBLIVION_VERSION >= OBLIVION_1_1_425  // 1.0 has no override
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00591B40 XB1.2.1 0x822F3268 PC1.2 0x00591AA0 PC1.1 0x00584AA0 PC1.0 - XB1.0 -.
    virtual void ForceTextureRelease();
#endif
    // FUNCTION PC1.2.1 0x00591B70 XB1.2.1 0x822F2F50 PC1.2 0x00591AD0 PC1.1 0x00584AD0 PC1.0 0x00584C90 XB1.0 ?.
    virtual ~TileMenu();
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.0 leaves pMenu uninitialised.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 INLINEE XB1.0 ?.
    TileMenu() {}
#else
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 - XB1.0 -.
    TileMenu() { pMenu = 0; }
#endif

    // Creates a tile of this type.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00590130 XB1.2.1 ? PC1.2 0x00590090 PC1.1 0x00583130 PC1.0 0x00583020 XB1.0 ?.
    static Tile* BuildTile(Tile* apParent);

private:
    Menu* pMenu;                    // 44. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Menu* GetMenu() { return pMenu; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005900D0 XB1.2.1 0x822F0FC8 PC1.2 0x00590030 PC1.1 0x005830D0 PC1.0 0x00582FC0 XB1.0 ?.
inline SInt32 TileMenu::GetType()
{
    return 0x389;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00590110 XB1.2.1 0x822F0FB8 PC1.2 0x00590070 PC1.1 0x00583110 PC1.0 0x00583000 XB1.0 ?.
inline void TileMenu::Init(Tile* apParent, const char* apName, Tile* apReplacedTile)
{
    pMenu = 0;
    Tile::Init(apParent, apName, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005900E0 XB1.2.1 0x822F0FD0 PC1.2 0x00590040 PC1.1 0x005830E0 PC1.0 0x00582FD0 XB1.0 ?.
inline const char* TileMenu::GetTypeName()
{
    return "MENU";
}

#endif

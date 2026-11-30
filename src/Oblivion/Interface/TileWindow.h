// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TileWindow.h).
#ifndef OBLIVION_TILEWINDOW_H
#define OBLIVION_TILEWINDOW_H

#include "Oblivion/Interface/Tile.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS TileWindow. Name src: EXE
class TileWindow : public Tile
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00590190 XB1.2.1 0x822F0F40 PC1.2 0x005900F0 PC1.1 0x00583190 PC1.0 0x00583270 XB1.0 ?.
    virtual SInt32 GetType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005901A0 XB1.2.1 0x822F0F48 PC1.2 0x00590100 PC1.1 0x005831A0 PC1.0 0x00583280 XB1.0 ?.
    virtual const char* GetTypeName();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00592A70 XB1.2.1 0x822F4940 PC1.2 0x005929D0 PC1.1 0x00585990 PC1.0 0x00585B40 XB1.0 ?.
    virtual NiNode* MakeNode();
    // FUNCTION PC1.2.1 0x005901B0 XB1.2.1 ? PC1.2 0x00590110 PC1.1 0x00583230 PC1.0 0x00583310 XB1.0 ?.
    virtual ~TileWindow();

    // Creates a tile of this type.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00590220 XB1.2.1 ? PC1.2 0x00590180 PC1.1 0x005831B0 PC1.0 0x00583290 XB1.0 ?.
    static Tile* BuildTile(Tile* apParent);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00590190 XB1.2.1 0x822F0F40 PC1.2 0x005900F0 PC1.1 0x00583190 PC1.0 0x00583270 XB1.0 ?.
inline SInt32 TileWindow::GetType()
{
    return 0x38B;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005901A0 XB1.2.1 0x822F0F48 PC1.2 0x00590100 PC1.1 0x005831A0 PC1.0 0x00583280 XB1.0 ?.
inline const char* TileWindow::GetTypeName()
{
    return "WIND";
}

#endif

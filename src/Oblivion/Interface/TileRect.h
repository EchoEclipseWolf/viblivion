// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TileRect.h).
#ifndef OBLIVION_TILERECT_H
#define OBLIVION_TILERECT_H

#include "Oblivion/Interface/Tile.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS TileRect. Name src: EXE
class TileRect : public Tile
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TileRect() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00581A10 XB1.2.1 0x822E1360 PC1.2 0x00581960 PC1.1 0x00573DE0 PC1.0 0x00573E30 XB1.0 ?.
    virtual SInt32 GetType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00581A20 XB1.2.1 0x822E1368 PC1.2 0x00581970 PC1.1 0x00573DF0 PC1.0 0x00573E40 XB1.0 ?.
    virtual const char* GetTypeName();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00591D40 XB1.2.1 0x822F32D0 PC1.2 0x00591CB0 PC1.1 0x00584C90 PC1.0 0x00584E50 XB1.0 ?.
    virtual void Init(Tile* apParent, const char* apName, Tile* apReplacedChild);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00591DC0 XB1.2.1 0x822F3380 PC1.2 0x00591D30 PC1.1 0x00584D00 PC1.0 0x00584EB0 XB1.0 ?.
    virtual NiNode* MakeNode();
    // FUNCTION PC1.2.1 0x005819A0 XB1.2.1 ? PC1.2 0x005818F0 PC1.1 0x00573E20 PC1.0 0x00573E70 XB1.0 ?.
    virtual ~TileRect();
    // Creates a tile of this type.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00590070 XB1.2.1 ? PC1.2 0x0058FFD0 PC1.1 0x00583070 PC1.0 0x00582F60 XB1.0 ?.
    static Tile* BuildTile(Tile* apParent);

private:
    bool bIsScissor;                // 40. Name src: OR PDB
public:
    UInt8 pad41[3];                 // 41. Name src: inferred
};

// FUNCTION PC1.2.1 0x005819A0 XB1.2.1 ? PC1.2 0x005818F0 PC1.1 0x00573E20 PC1.0 0x00573E70 XB1.0 ?.
inline TileRect::~TileRect()
{
    if (!bReleased)
        Release();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00581A20 XB1.2.1 0x822E1368 PC1.2 0x00581970 PC1.1 0x00573DF0 PC1.0 0x00573E40 XB1.0 ?.
inline const char* TileRect::GetTypeName()
{
    return "RECT";
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00581A10 XB1.2.1 0x822E1360 PC1.2 0x00581960 PC1.1 0x00573DE0 PC1.0 0x00573E30 XB1.0 ?.
inline SInt32 TileRect::GetType()
{
    return 0x385;
}

#endif

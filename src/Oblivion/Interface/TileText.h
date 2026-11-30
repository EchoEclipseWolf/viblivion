// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TileText.h).
#ifndef OBLIVION_TILETEXT_H
#define OBLIVION_TILETEXT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/Interface/Tile.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS TileText. Name src: EXE
class TileText : public Tile
{
    friend class Tile;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058FE30 XB1.2.1 0x822F1058 PC1.2 0x0058FD90 PC1.1 0x00582E40 PC1.0 0x00583110 XB1.0 ?.
    virtual SInt32 GetType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058FE40 XB1.2.1 0x822F1060 PC1.2 0x0058FDA0 PC1.1 0x00582E50 PC1.0 0x00583120 XB1.0 ?.
    virtual const char* GetTypeName();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00592390 XB1.2.1 0x822F3C58 PC1.2 0x00592300 PC1.1 0x005852D0 PC1.0 0x00585480 XB1.0 ?.
    virtual NiNode* MakeNode();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00592250 XB1.2.1 0x822F3B88 PC1.2 0x005921C0 PC1.1 0x005851B0 PC1.0 0x00585360 XB1.0 ?.
    virtual void Init(Tile* apParent, const char* apName, Tile* apReplacedChild);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005922E0 XB1.2.1 0x822F47B8 PC1.2 0x00592250 PC1.1 0x00585230 PC1.0 0x005853E0 XB1.0 ?.
    virtual Tile* PostParse(SInt32 aiTrait, float afValue, const char* axString);
    // FUNCTION PC1.2.1 0x0058FE50 XB1.2.1 ? PC1.2 0x0058FDB0 PC1.1 0x00582EE0 PC1.0 0x005831B0 XB1.0 ?.
    virtual ~TileText();
    // FUNCTION PC1.2.1 0x0058FD90 XB1.2.1 ? PC1.2 0x0058FCF0 PC1.1 0x00582DB0 PC1.0 0x00583080 XB1.0 ?.
    TileText(Tile* apParent);
    // Creates a tile of this type.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058FEC0 XB1.2.1 ? PC1.2 0x0058FE20 PC1.1 0x00582E60 PC1.0 0x00583130 XB1.0 ?.
    static Tile* BuildTile(Tile* apParent);

    float fTextWidth;                    // 40. Name src: OR PDB
private:
    NiPoint3 xOffset;                 // 44. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTextOffset(const NiPoint3& arOffset);
private:
    bool bIsHyper;                    // 50. Name src: OR PDB
public:
    UInt8 pad51[3];                 // 51. Name src: inferred
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058FE30 XB1.2.1 0x822F1058 PC1.2 0x0058FD90 PC1.1 0x00582E40 PC1.0 0x00583110 XB1.0 ?.
inline SInt32 TileText::GetType()
{
    return 0x387;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058FE40 XB1.2.1 0x822F1060 PC1.2 0x0058FDA0 PC1.1 0x00582E50 PC1.0 0x00583120 XB1.0 ?.
inline const char* TileText::GetTypeName()
{
    return "TEXT";
}

#endif

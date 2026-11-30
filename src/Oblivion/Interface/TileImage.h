// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TileImage.h).
#ifndef OBLIVION_TILEIMAGE_H
#define OBLIVION_TILEIMAGE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Oblivion/Interface/Tile.h"
#include "TESShared/BSString.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS TileImage. Name src: EXE
class TileImage : public Tile
{
    friend class Tile;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005818D0 XB1.2.1 0x822E11B0 PC1.2 0x00581820 PC1.1 0x00573D20 PC1.0 0x00573F80 XB1.0 ?.
    virtual SInt32 GetType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005818E0 XB1.2.1 0x822E11B8 PC1.2 0x00581830 PC1.1 0x00573D30 PC1.0 0x00573F90 XB1.0 ?.
    virtual const char* GetTypeName();
    // FUNCTION PC1.2.1 0x005818F0 XB1.2.1 ? PC1.2 0x00581840 PC1.1 0x00573D60 PC1.0 0x00573FC0 XB1.0 ?.
    virtual ~TileImage();
    // FUNCTION PC1.2.1 0x00581810 XB1.2.1 0x822E0DF8 PC1.2 0x00581760 PC1.1 0x00573C70 PC1.0 0x00573ED0 XB1.0 ?.
    TileImage();
    // Creates a tile of this type.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00590000 XB1.2.1 ? PC1.2 0x0058FF60 PC1.1 0x00583010 PC1.0 0x00583210 XB1.0 ?.
    static Tile* BuildTile(Tile* apParent);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00590F30 XB1.2.1 0x822F2E70 PC1.2 0x00590E90 PC1.1 0x005841C0 PC1.0 0x00584380 XB1.0 ?.
    virtual Tile* PostParse(SInt32 aiTrait, float afValue, const char* apString);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00590F80 XB1.2.1 0x822F1EB8 PC1.2 0x00590EE0 PC1.1 0x00584210 PC1.0 0x005843D0 XB1.0 ?.
    virtual void Init(Tile* apParent, const char* apName, Tile* apReplacedChild);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00591600 XB1.2.1 0x822F26F8 PC1.2 0x00591560 PC1.1 0x00584360 PC1.0 0x00584520 XB1.0 ?.
    virtual NiNode* MakeNode();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00591A80 XB1.2.1 0x822F2ED8 PC1.2 0x005919E0 PC1.1 0x005842B0 PC1.0 0x00584470 XB1.0 ?.
    void SetSourceTexture(NiPointer<NiTexture> apTexture);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetScale() { return fScale; }

private:
    float fScale;                   // 40 Name src: OR PDB. Name src: OR PDB
    NiPointer<NiTexture> spTexture; // 44. Name src: OR PDB
    bool bIsScissor;                // 48 Name src: OR PDB. Name src: OR PDB
public:
    UInt8 pad49[3];                 // 49. Name src: inferred
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00591030 XB1.2.1 0x822F1F98 PC1.2 0x00590F90 PC1.1 0x00583EE0 PC1.0 0x005840A0 XB1.0 ?.
    static void ConvertToActualFilename(const char* apPath, float& apScale, float afScale, char* apOut);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00591360 XB1.2.1 0x822F24D0 PC1.2 0x005912C0 PC1.1 0x00584840 PC1.0 0x00584A30 XB1.0 ?.
    static NiPointer<NiTexture> AddToTesTextures(const char* apPath, BSStringT<char> aName, float& apArg, float afScale, NiPointer<NiTexture> aspTexture);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005818D0 XB1.2.1 0x822E11B0 PC1.2 0x00581820 PC1.1 0x00573D20 PC1.0 0x00573F80 XB1.0 ?.
inline SInt32 TileImage::GetType()
{
    return 0x386;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005818E0 XB1.2.1 0x822E11B8 PC1.2 0x00581830 PC1.1 0x00573D30 PC1.0 0x00573F90 XB1.0 ?.
inline const char* TileImage::GetTypeName()
{
    return "IMGE";
}

#endif

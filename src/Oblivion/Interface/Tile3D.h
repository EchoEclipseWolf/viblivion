// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Tile3D.h).
#ifndef OBLIVION_TILE3D_H
#define OBLIVION_TILE3D_H

#include "OblivionVersion.h"
#include "Oblivion/Interface/Tile.h"
#include "TESShared/BSString.h"
#include "Types.h"

class NiExtraData;
class NiControllerManager;
class NiControllerSequence;

// Type location src: OR PDB.
// CLASS Tile3D. Name src: EXE
class Tile3D : public Tile
{
public:
    // Name src: OR PDB
    static Tile* BuildTile(Tile* apParent);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058FFC0 XB1.2.1 0x822F11E8 PC1.2 0x0058FF20 PC1.1 0x00582FB0 PC1.0 0x005833E0 XB1.0 ?.
    virtual SInt32 GetType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0058FFD0 XB1.2.1 0x822F11F0 PC1.2 0x0058FF30 PC1.1 0x00582FC0 PC1.0 0x005833F0 XB1.0 ?.
    virtual const char* GetTypeName();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005905F0 XB1.2.1 0x822F12E8 PC1.2 0x00590550 PC1.1 0x005835D0 PC1.0 0x00583790 XB1.0 ?.
    virtual void Init(Tile* apParent, const char* apName, Tile* apReplacedChild);
    // FUNCTION PC1.2.1 0x00590670 XB1.2.1 ? PC1.2 0x005905D0 PC1.1 0x00583840 PC1.0 0x00583A00 XB1.0 ?.
    virtual ~Tile3D();
    // FUNCTION PC1.2.1 0x0058FF50 XB1.2.1 0x822F1070 PC1.2 0x0058FEB0 PC1.1 0x00582F40 PC1.0 - XB1.0 ?.
    Tile3D();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00590720 XB1.2.1 0x822F1A80 PC1.2 0x00590680 PC1.1 0x00583BC0 PC1.0 0x00583D80 XB1.0 ?.
    virtual Tile* PostParse(SInt32 aiTrait, float afValue, const char* apString);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00590C20 XB1.2.1 0x822F1398 PC1.2 0x00590B80 PC1.1 0x00583BE0 PC1.0 0x00583DA0 XB1.0 ?.
    virtual NiNode* MakeNode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00590970 XB1.2.1 0x822F14F0 PC1.2 0x005908D0 PC1.1 0x005838E0 PC1.0 0x00583AA0 XB1.0 ?.
    void UpdateNIF();
private:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00590810 XB1.2.1 0x822F18E0 PC1.2 0x00590770 PC1.1 0x005836F0 PC1.0 0x005838B0 XB1.0 ?.
    void RemoveProperties(NiNode* pTarget);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00590740 XB1.2.1 0x822F1AC0 PC1.2 0x005906A0 PC1.1 0x00583640 PC1.0 0x00583800 XB1.0 ?.
    bool PlaySequence(const char* apSequenceName);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00590D20 XB1.2.1 0x822F1BE8 PC1.2 0x00590C80 PC1.1 0x00583CD0 PC1.0 0x00583E90 XB1.0 ?.
    bool UpdateSequence(float afValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsPlaying() { return pCurrentSequence != 0; }
private:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindManagerNode(NiNode* apNode);

    NiControllerManager* pAniManager;  // 40. Name src: OR PDB
    NiControllerSequence* pCurrentSequence;  // 44. Name src: OR PDB
    BSStringT<char> pCurrentName;                // 48. Name src: OR PDB
    BSStringT<char> pFilename;                // 50 model path. Name src: OR PDB
    float fTime;                    // 58. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiControllerSequence* GetCurrentSequence() { return pCurrentSequence; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTime() { return fTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTime(float aTime) { fTime = aTime; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00582FF0 PC1.0 0x00583420 XB1.0 ? Tile3D::BuildTile.
// In the header: Tile::BuildTile (Tile.cpp) expands it.
inline Tile* Tile3D::BuildTile(Tile* apParent)
{
    return new Tile3D;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058FFC0 XB1.2.1 0x822F11E8 PC1.2 0x0058FF20 PC1.1 0x00582FB0 PC1.0 0x005833E0 XB1.0 ?.
inline SInt32 Tile3D::GetType()
{
    return 0x388;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0058FFD0 XB1.2.1 0x822F11F0 PC1.2 0x0058FF30 PC1.1 0x00582FC0 PC1.0 0x005833F0 XB1.0 ?.
inline const char* Tile3D::GetTypeName()
{
    return "3DAN";
}

#endif

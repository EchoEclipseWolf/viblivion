// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/SeenData.h).
#ifndef GAME_SEENDATA_H
#define GAME_SEENDATA_H

#include "Types.h"

class NiNode;
class NiAVObject;
class NiPoint3;
class NiColorA;

// Size of one fog of war square.
// Number of fog of war squares.

// Position of a fog of war square.
// Creates a debug square.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047F1A0 XB1.2.1 0x821AA630 PC1.2 0x0047EFC0 PC1.1 0x00477AB0 PC1.0 0x00477BA0 XB1.0 ?.
NiAVObject* MakeRectangle(float afSize, NiColorA* apColor);

// Which parts of a cell the player has seen, for the local map fog of war:
// one bit per square of a 16x16 grid.
// Type location src: OR PDB.
// CLASS SeenData. Name src: EXE
class SeenData
{
protected:
    // GLOBAL PC1.2.1 0x00B03178 XB1.2.1 ? PC1.2 0x00B03178 PC1.1 0x00AC4DB8 PC1.0 0x00AAF7C4 XB1.0 ?. Name src: OR PDB
    static UInt32 iTotalBitCount;
    // GLOBAL PC1.2.1 0x00B03174 XB1.2.1 ? PC1.2 0x00B03174 PC1.1 0x00AC4DB4 PC1.0 0x00AAF7C0 XB1.0 ?. Name src: OR PDB
    static float fPosSize;
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00412250 XB1.2.1 0x8211E900 PC1.2 0x00412220 PC1.1 0x00411850 PC1.0 0x004119B0 XB1.0 ?.
    static void GetPosOffset(UInt32 auiIndex, NiPoint3& apPos);
    // FUNCTION PC1.2.1 0x00411EC0 XB1.2.1 ? PC1.2 0x00411E90 PC1.1 0x00411810 PC1.0 0x00411970 XB1.0 ?.
    SeenData();
    // FUNCTION PC1.2.1 0x00411EF0 XB1.2.1 ? PC1.2 0x00411EC0 PC1.1 0x00411840 PC1.0 0x004119A0 XB1.0 ?.
    virtual ~SeenData() {}                                  // 00
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00412500 XB1.2.1 0x8211EB70 PC1.2 0x004124D0 PC1.1 0x00411B20 PC1.0 0x00411C80 XB1.0 ?.
    virtual void DrawSeenData(NiNode* apDrawNode, const NiPoint3& aSeenStart, bool abDrawSeen); // 01
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00411F10 XB1.2.1 ? PC1.2 0x00411EE0 PC1.1 0x00411C50 PC1.0 0x00411DB0 XB1.0 ?.
    virtual UInt16 GetSaveSize(bool isHead);                 // 02
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00411F20 XB1.2.1 0x8211ECB8 PC1.2 0x00411EF0 PC1.1 0x00411C60 PC1.0 0x00411DC0 XB1.0 ?.
    virtual void SaveGame(bool abRecursing);                // 03
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00411F40 XB1.2.1 0x8211ECD0 PC1.2 0x00411F10 PC1.1 0x00411C80 PC1.0 0x00411DE0 XB1.0 ?.
    virtual void LoadGame(UInt16 acCount);                    // 04

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00411F00 XB1.2.1 ? PC1.2 0x00411ED0 PC1.1 0x004119D0 PC1.0 0x00411B30 XB1.0 ?.
    static float GetSeenPosSize();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00412220 XB1.2.1 ? PC1.2 0x004121F0 PC1.1 0x00411F60 PC1.0 0x004120C0 XB1.0 ?.
    bool IsSeenBitTrue(UInt32 aiX, UInt32 aiY);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsSeenBitTrue(UInt32 aiPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetSeenBit(UInt32 aiPos, bool abVal);
    // Name src: OR PDB
    bool SetSeenBit(UInt32, UInt32, bool);
    // Marks the squares near a position seen; whether enough squares are seen.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004126C0 XB1.2.1 0x8211E7D8 PC1.2 0x00412690 PC1.1 0x00411F90 PC1.0 0x004120F0 XB1.0 ?.
    bool UpdateSeenData(const NiPoint3& aCoord, const NiPoint3& aSeenStart);

protected:
    UInt32 pSeenBits[8];     // 04. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004123C0 XB1.2.1 ? PC1.2 0x00412390 PC1.1 0x004119E0 PC1.0 0x00411B40 XB1.0 ?.
    static void GetPosForCoord(const NiPoint3& aCoord, bool abInterior, SInt32& aiOutX, SInt32& aiOutY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004122F0 XB1.2.1 ? PC1.2 0x004122C0 PC1.1 0x00411900 PC1.0 0x00411A60 XB1.0 ?.
    static void ShiftCoordToSeenPos(NiPoint3& aCoord);
};

// Seen data of an interior cell; the interior is split into a chain of blocks.
// Type location src: OR PDB.
// CLASS IntSeenData. Name src: EXE
class IntSeenData : public SeenData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00411F60 XB1.2.1 ? PC1.2 0x00411F30 PC1.1 0x00411CA0 PC1.0 0x00411E00 XB1.0 ?.
    IntSeenData(char x, char y);
    // FUNCTION PC1.2.1 0x00411FA0 XB1.2.1 ? PC1.2 0x00411F70 PC1.1 0x00411CE0 PC1.0 0x00411E40 XB1.0 ?.
    virtual ~IntSeenData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00412640 XB1.2.1 0x8211EDA8 PC1.2 0x00412610 PC1.1 0x00411D30 PC1.0 0x00411E90 XB1.0 ?.
    virtual void DrawSeenData(NiNode* apDrawNode, const NiPoint3& aSeenStart, bool abDrawSeen); // 01
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00412000 XB1.2.1 0x8211EE58 PC1.2 0x00411FD0 PC1.1 0x00411DB0 PC1.0 0x00411F10 XB1.0 ?.
    virtual UInt16 GetSaveSize(bool isHead);                 // 02
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00412040 XB1.2.1 0x8211EEE8 PC1.2 0x00412010 PC1.1 0x00411DE0 PC1.0 0x00411F40 XB1.0 ?.
    virtual void SaveGame(bool abRecursing);                // 03
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004120D0 XB1.2.1 0x8211EFB0 PC1.2 0x004120A0 PC1.1 0x00411E70 PC1.0 0x00411FD0 XB1.0 ?.
    virtual void LoadGame(UInt16 aiCount);                      // 04

    char cSectionX;                // 24. Name src: OR PDB
    char cSectionY;                // 25. Name src: OR PDB
    UInt16 pad26;           // 26. Name src: inferred
    IntSeenData* pNextSection;      // 28. Name src: OR PDB
};

#endif

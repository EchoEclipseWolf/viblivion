// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESHair.h).
#ifndef TESSHARED_TESHAIR_H
#define TESSHARED_TESHAIR_H

#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESTexture.h"

class TESFile;
class TESNPC;

// Hair (HAIR).
// Type location src: OR PDB.
// CLASS TESHair. Name src: EXE
class TESHair : public TESForm, public TESFullName, public TESModel, public TESTexture
{
public:
    // FUNCTION PC1.2.1 0x005200F0 XB1.2.1 ? PC1.2 0x00520330 PC1.1 0x00514FA0 PC1.0 0x00515520 XB1.0 ?.
    TESHair();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051FDA0 XB1.2.1 0x8226FBC8 PC1.2 0x0051FFE0 PC1.1 0x00514C60 PC1.0 0x005151E0 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051FDF0 XB1.2.1 0x8226FDF8 PC1.2 0x00520030 PC1.1 0x00514DE0 PC1.0 0x00515360 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051FE30 XB1.2.1 0x8226FE58 PC1.2 0x00520070 PC1.1 0x00514E20 PC1.0 0x005153A0 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051FD90 XB1.2.1 0x8226FBB0 PC1.2 0x0051FFD0 PC1.1 0x00514C50 PC1.0 0x005151D0 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051FE80 XB1.2.1 ? PC1.2 0x005200C0 PC1.1 0x00514E70 PC1.0 0x005153F0 XB1.0 ?.
    bool IsPlayable();
    // FUNCTION PC1.2.1 0x00520030 XB1.2.1 ? PC1.2 0x00520270 PC1.1 0x00514EF0 PC1.0 0x00515470 XB1.0 ?.
    virtual ~TESHair();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051FEA0 XB1.2.1 0x8226FC48 PC1.2 0x005200E0 PC1.1 0x00514CB0 PC1.0 0x00515230 XB1.0 ?.
    virtual bool Load(TESFile* file);

    // True when the race of the NPC offers this hair and the hair allows the NPC's sex.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051FFD0 XB1.2.1 ? PC1.2 0x00520210 PC1.1 0x00514E90 PC1.0 0x00515410 XB1.0 ?.
    bool CanBeHairForNPC(TESNPC* apNPC);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CanBeMale();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CanBeFemale();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051FE90 XB1.2.1 ? PC1.2 0x005200D0 PC1.1 0x00514E80 PC1.0 0x00515400 XB1.0 ?.
    bool IsFixedColor();

protected:
    char cFlags;                // 48. Name src: OR PDB
public:
    UInt8 pad49[3];                 // 49. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0051ED30 XB1.2.1 ? PC1.2 F0x004EEEC0 PC1.1 F0x004A6FE0 PC1.0 F0x004A7150 XB1.0 ?.
    virtual void ClearData();
};

#endif

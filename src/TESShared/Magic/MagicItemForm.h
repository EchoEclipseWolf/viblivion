// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/MagicItemForm.h).
#ifndef TESSHARED_MAGICITEMFORM_H
#define TESSHARED_MAGICITEMFORM_H

#include "TESShared/Magic/MagicItem.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObject.h"

class TESFile;

// Magic item that only exists as a form (spells, enchantments).
// Type location src: OR PDB.
// CLASS MagicItemForm. Name src: EXE
class MagicItemForm : public TESForm, public MagicItem
{
public:
    // FUNCTION PC1.2.1 0x00418E90 XB1.2.1 ? PC1.2 0x00418D50 PC1.1 0x00417C90 PC1.0 0x00417EC0 XB1.0 ?.
    MagicItemForm();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B1B0 XB1.2.1 0x8212F4A0 PC1.2 0x0041AF70 PC1.1 0x00419DD0 PC1.0 0x00419F20 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B280 XB1.2.1 0x8212F8D0 PC1.2 0x0041B040 PC1.1 0x00419E90 PC1.0 0x00419FE0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B210 XB1.2.1 0x8212F820 PC1.2 0x0041AFD0 PC1.1 0x00419E20 PC1.0 0x00419F70 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B2D0 XB1.2.1 0x8212F5C0 PC1.2 0x0041B090 PC1.1 0x00419EE0 PC1.0 0x0041A030 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsMagicItem() { return true; }
#ifdef XENON
    // Name src: FNV PDB
    virtual void Endian() = 0;
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004129B0 XB1.2.1 ? PC1.2 F0x00412970 PC1.1 F0x00412340 PC1.0 F0x004124F0 XB1.0 ?.
    virtual void SetAltered(bool abValue) { TESForm::SetAltered(abValue); }
};

#endif

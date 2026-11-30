// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/NiFormArray.h).
#ifndef GAMEBRYO_NIFORMARRAY_H
#define GAMEBRYO_NIFORMARRAY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"

class TESForm;

// Out-of-line copies defined in their owner TUs.
template <> void NiTLargeArray<TESForm*>::SetAt(UInt32 index, TESForm* const& element);
template <> TESForm* NiTLargeArray<TESForm*>::RemoveAt(UInt32 index);

// Type location src: OR PDB.
// CLASS NiFormArray. Name src: EXE
class NiFormArray : public NiTLargeArray<TESForm*>
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFormArray() : NiTLargeArray<TESForm*>(0, 1) {}
    // Name & args src: EXE.
    // FUNCTION PC1.2.1 F0x00446D20 XB1.2.1 ? PC1.2 F0x00446F40 PC1.1 0x00515700 PC1.0 0x00515C70 XB1.0 ?.
    virtual ~NiFormArray() {}

    // Index of a form, -1 when it is not in the array.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00494E90 XB1.2.1 ? PC1.2 0x00494CB0 PC1.1 0x0048D780 PC1.0 0x0048DAA0 XB1.0 ?.
    UInt32 GetIndexForForm(TESForm* apForm);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00494ED0 XB1.2.1 ? PC1.2 0x00494CF0 PC1.1 0x0048D7C0 PC1.0 0x0048DAE0 XB1.0 ?.
    TESForm* GetFormAt(UInt32 aiIndex);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052F3C0 XB1.2.1 0x821C50B8 PC1.2 0x00494D10 PC1.1 0x00523F30 PC1.0 0x0048DB00 XB1.0 ?.
    void InsertFormAt(UInt32 aiIndex, TESForm* apForm);
};

#endif

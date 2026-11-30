// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESMagicTargetForm.h).
#ifndef TESSHARED_TESMAGICTARGETFORM_H
#define TESSHARED_TESMAGICTARGETFORM_H

// Marker base of forms whose references can be targeted by spells.
// Type location src: FNV PDB.
// CLASS TESMagicTargetForm. Name src: OR PDB
class TESMagicTargetForm
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <class Form>
    static bool CanBeMagicTarget(Form* apForm) { return dynamic_cast<TESMagicTargetForm*>(apForm) != 0; }
};

// Marker base of forms whose references can cast spells.
// Type location src: inferred.
// CLASS TESMagicCasterForm. Name src: OR PDB
class TESMagicCasterForm
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <class Form>
    static bool CanBeMagicCaster(Form* apForm) { return dynamic_cast<TESMagicCasterForm*>(apForm) != 0; }
};

#endif

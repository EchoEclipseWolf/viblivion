// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSigilStone.h).
#ifndef TESSHARED_TESSIGILSTONE_H
#define TESSHARED_TESSIGILSTONE_H

#include "TESShared/Magic/MagicItem.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"

class TESFile;

class TESForm;

// Sigil stone (SGST).
// Type location src: OR PDB.
// CLASS TESSigilStone. Name src: EXE
class TESSigilStone : public TESObjectMISC, public TESUsesForm, public EffectItemList
{
public:
    // FUNCTION PC1.2.1 0x004BB8A0 XB1.2.1 0x821EF670 PC1.2 0x004BB5D0 PC1.1 0x004B28D0 PC1.0 0x004B2A10 XB1.0 ?.
    TESSigilStone();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BB850 XB1.2.1 0x821EFB88 PC1.2 0x004BB580 PC1.1 0x004B2880 PC1.0 0x004B29C0 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BB7B0 XB1.2.1 0x821EFA70 PC1.2 0x004BB4E0 PC1.1 0x004B27E0 PC1.0 0x004B2920 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BB810 XB1.2.1 0x821EFB28 PC1.2 0x004BB540 PC1.1 0x004B2840 PC1.0 0x004B2980 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BB790 XB1.2.1 0x821EF810 PC1.2 0x004BB4C0 PC1.1 0x004B27C0 PC1.0 0x004B2900 XB1.0 ?.
    virtual void ClearData();
    // FUNCTION PC1.2.1 0x004BB960 XB1.2.1 ? PC1.2 0x004BB690 PC1.1 0x004B2980 PC1.0 0x004B2AC0 XB1.0 ?.
    virtual ~TESSigilStone();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BBA30 XB1.2.1 0x821EF848 PC1.2 0x004BB760 PC1.1 0x004B2A30 PC1.0 0x004B2B70 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BB780 XB1.2.1 ? PC1.2 F0x004AFD90 PC1.1 F0x004B27B0 PC1.0 F0x004A8350 XB1.0 ?.
    virtual void InitializeData();
};

#endif

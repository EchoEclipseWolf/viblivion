// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESKey.h).
#ifndef TESSHARED_TESKEY_H
#define TESSHARED_TESKEY_H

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

// Key (KEYM).
// Type location src: OR PDB.
// CLASS TESKey. Name src: EXE
class TESKey : public TESObjectMISC
{
public:
    // FUNCTION PC1.2.1 0x004AF4E0 XB1.2.1 ? PC1.2 0x004AF230 PC1.1 0x004A75C0 PC1.0 0x004A7740 XB1.0 ?.
    TESKey();
    // FUNCTION PC1.2.1 0x004AF420 XB1.2.1 0x821ECC88 PC1.2 0x004AF180 PC1.1 0x004A7640 PC1.0 0x004A77C0 XB1.0 ?.
    virtual ~TESKey();
};

#endif

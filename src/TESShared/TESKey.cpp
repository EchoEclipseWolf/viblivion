// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESKey.cpp).
#include <malloc.h>
#include "TESShared/TESFile.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESScript.h"

// FUNCTION PC1.2.1 0x004AF420 XB1.2.1 0x821ECC88 PC1.2 0x004AF180 PC1.1 0x004A7640 PC1.0 0x004A77C0 XB1.0 ?.
TESKey::~TESKey()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004AF4E0 XB1.2.1 ? PC1.2 0x004AF230 PC1.1 0x004A75C0 PC1.0 0x004A7740 XB1.0 ?.
TESKey::TESKey()
{
    SetFormType(KEYM_ID);
    SetInitialized(1);
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectCLOT.h).
#ifndef TESSHARED_TESOBJECTCLOT_H
#define TESSHARED_TESOBJECTCLOT_H

#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"

class TESForm;

class TESFile;

// Clothing (CLOT).
class TESObjectCLOT : public TESBoundObject,
      public TESFullName,
      public TESScriptableForm,
      public TESEnchantableForm,
      public TESValueForm,
      public TESWeightForm,
      public TESBipedModelForm
{
public:
    TESObjectCLOT();
    virtual void InitItem();
    virtual void Save();
    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual bool Load(TESFile* file);
    virtual void InitializeData();
    virtual ~TESObjectCLOT();
    virtual UInt16 GetSaveSize(UInt32 mask);
    virtual void SaveGame(UInt32 mask);
    virtual void LoadGame(UInt32 mask, UInt32 unk);
};

#endif

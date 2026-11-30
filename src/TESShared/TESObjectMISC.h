// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectMISC.h).
#ifndef TESSHARED_TESOBJECTMISC_H
#define TESSHARED_TESOBJECTMISC_H

#include "TESShared/Magic/MagicItem.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"

// Miscellaneous item (MISC).
class TESObjectMISC : public TESBoundObject,
      public TESFullName,
      public TESModel,
      public TESIcon,
      public TESScriptableForm,
      public TESValueForm,
      public TESWeightForm
{
public:
    TESObjectMISC();
    virtual void Save();
    virtual bool Compare(TESForm* form);
    virtual void Copy(TESForm* apCopy);
    virtual void InitItem();
    virtual UInt16 GetSaveSize(UInt32 mask);
    virtual void SaveGame(UInt32 mask);
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    virtual ~TESObjectMISC();
    virtual bool Load(TESFile* apFile);
};

#endif

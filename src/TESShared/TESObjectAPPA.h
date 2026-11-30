// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectAPPA.h).
#ifndef TESSHARED_TESOBJECTAPPA_H
#define TESSHARED_TESOBJECTAPPA_H

#include "TESShared/TESFullName.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"

// DATA type of an apparatus.
// Type location src: inferred.
// CLASS OBJ_APPA. Name src: OR PDB
struct OBJ_APPA
{
    UInt8 eType;                    // 00. Name src: OR PDB
};

// Alchemical apparatus (APPA). Names follow xOBSE.
class TESObjectAPPA : public TESBoundObject,
      public TESFullName,
      public TESModel,
      public TESIcon,
      public TESScriptableForm,
      public TESValueForm,
      public TESWeightForm,
      public TESQualityForm
{
public:
    TESObjectAPPA();
    virtual void Save();
    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual void InitializeData();
    virtual ~TESObjectAPPA();
    virtual bool Load(TESFile* file);

private:
    OBJ_APPA data;                    // 78. Name src: OR PDB
public:
    virtual UInt16 GetSaveSize(UInt32 mask);
    virtual void SaveGame(UInt32 mask);
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    virtual void InitItem();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    OBJ_APPA* GetData() { return &data; }
};

#endif

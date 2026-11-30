// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESClass.h).
#ifndef TESSHARED_TESCLASS_H
#define TESSHARED_TESCLASS_H

#include "TESShared/ActorValue.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESSkillDef.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESTexture.h"

// DATA subrecord.
// Type location src: FNV PDB.
// CLASS CLASS_DATA. Name src: OR PDB
struct CLASS_DATA
{
    ActorValue::Index ePrimaryAttribute;   // 00. Name src: OR PDB
    ActorValue::Index eSecondaryAttribute; // 04. Name src: OR PDB
    SPECIALIZATION eSpecialization;        // 08. Name src: OR PDB
    ActorValue::Index eMajorSkills[7];     // 0C. Name src: OR PDB
    char cClassFlags;                      // 28. Name src: OR PDB
    UInt8 pad29[3];                        // 29. Name src: inferred
    SInt32 iServiceFlags;                  // 2C. Name src: OR PDB
    UInt8 cTrainingSkill;                  // 30. Name src: OR PDB
    UInt8 cTrainingLevel;                  // 31. Name src: OR PDB
    UInt8 pad32[2];             // 32. Name src: inferred
};

// Character class (CLAS). Names follow xOBSE.
// Type location src: OR PDB.
// CLASS TESClass. Name src: EXE
class TESClass : public TESForm,
      public TESFullName,
      public TESDescription,
      public TESTexture
{
    friend class TESNPC;
public:
    TESClass();
    void SetPrimaryAttribute(ActorValue::Index aeAttribute);
    void SetSecondaryAttribute(ActorValue::Index aeAttribute);

    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual void Save();
    virtual void InitializeData();
    virtual bool Load(TESFile* file);
    // Whether the attributes and skills are all different.
    bool CheckData();
    bool IsMajorSkill(ActorValue::Index avCode);
    // Sets major skill slot aiIndex if aiSkill is a valid skill code.
    void SetMajorSkill(SInt32 aiIndex, ActorValue::Index aeSkill);
    // Actor value of major skill slot aiIndex.
    ActorValue::Index GetMajorSkill(SInt32 aiIndex);
    ActorValue::Index GetTrainingSkill();
    // Returns data.eSpecialization. Shared with other one-field getters.
    SPECIALIZATION GetSpecialization();
    // Returns data.ePrimaryAttribute / [1]. Folded one-field getters. Names unknown.
    ActorValue::Index GetPrimaryAttribute();
    ActorValue::Index GetSecondaryAttribute();
    // Returns data.cTrainingLevel. Folded one-field getter.
    UInt8 GetTrainingSkillLevel();
    // Sets or clears class flag bit 0.
    void SetPlayable(bool set);
    // Sets data.eSpecialization. Folded with BSPlayerDistanceCheckController::SetCallback.
    void SetSpecialization(SPECIALIZATION aiSpecialization);
    // Save size of the class name and description.
    UInt16 GetSaveSize();
    // Saves the class name and description.
    void SaveGame();
    // Loads the class name and description.
    void LoadGame();
    // Returns class flag bit 1.
    bool IsGuard();
    // Returns class flag bit 0 (playable).
    bool IsPlayable();
    virtual ~TESClass();

private:
    CLASS_DATA data;                 // 38 DATA. Name src: OR PDB

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CLASS_DATA* GetData() { return &data; }
};

// GLOBAL PC1.2.1 0x00B37D00 XB1.2.1 0x82A72CCC PC1.2 0x00B37D00 PC1.1 0x00AF6DB0 PC1.0 0x00ADE188 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iClassCharactergenClass;

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectWEAP.h).
#ifndef TESSHARED_TESOBJECTWEAP_H
#define TESSHARED_TESOBJECTWEAP_H

#include "TESShared/ActorValue.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"

// DATA subrecord.
// Type location src: FNV PDB.
// CLASS OBJ_WEAP. Name src: OR PDB
struct OBJ_WEAP
{
    char eType;                 // 00 WEAPON_TYPE. Name src: OR PDB
    UInt8 pad01[3];             // 01. Name src: inferred
    float fSpeed;               // 04. Name src: OR PDB
    float fReach;               // 08. Name src: OR PDB
    UInt8 cFlags;               // 0C bit 0 ignores normal weapon resistance. Name src: OR PDB
    UInt8 pad0D[3];             // 0D. Name src: inferred
};

// Weapon (WEAP). Names follow xOBSE.
class TESObjectWEAP : public TESBoundObject,
      public TESFullName,
      public TESModel,
      public TESIcon,
      public TESScriptableForm,
      public TESEnchantableForm,
      public TESValueForm,
      public TESWeightForm,
      public TESHealthForm,
      public TESAttackDamageForm
{
public:
    TESObjectWEAP();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetIgnoreResist() { return (data.cFlags & 1) != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    WEAPON_TYPE GetWeaponType() { return (WEAPON_TYPE)data.eType; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsTwoHandedWeapon()
    {
        SInt8 eType = (SInt8)GetWeaponType();
        return eType == 1 || (eType > 2 && eType <= 5);
    }

    virtual void InitializeData();
    virtual void Save();
    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual bool Load(TESFile* file);
    virtual void InitItem();
    virtual UInt16 GetSaveSize(UInt32 mask);
    virtual void SaveGame(UInt32 mask);
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    virtual MagicSystem::CastingType GetCastingType();
    ActorValue::Index GetWeaponSkill();
    virtual ~TESObjectWEAP();

private:
    OBJ_WEAP data;                // 90 DATA. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    OBJ_WEAP* GetData() { return &data; }
};

extern UInt32 weaponToAnimGroupWeapon[6];

#endif

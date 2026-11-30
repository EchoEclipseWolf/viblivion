// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSoulGem.h).
#ifndef TESSHARED_TESSOULGEM_H
#define TESSHARED_TESSOULGEM_H

#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/ExtraDataList.h"

class TESFile;

class TESForm;

// Soul gem (SLGM). Names follow xOBSE.
// Type location src: OR PDB.
// CLASS TESSoulGem. Name src: EXE
class TESSoulGem : public TESObjectMISC
{
protected:
    // GLOBAL PC1.2.1 0x00B35B3C XB1.2.1 ? PC1.2 0x00B35B3C PC1.1 0x00AF2DE0 PC1.0 0x00ADAD38 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sSoulLevelNamePetty;
    // GLOBAL PC1.2.1 0x00B35B4C XB1.2.1 ? PC1.2 0x00B35B4C PC1.1 0x00AF2DC0 PC1.0 0x00ADAD50 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sSoulLevelNameLesser;
    // GLOBAL PC1.2.1 0x00B35B6C XB1.2.1 ? PC1.2 0x00B35B6C PC1.1 0x00AF2D6C PC1.0 0x00ADAD68 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sSoulLevelNameGreater;
    // GLOBAL PC1.2.1 0x00B35B7C XB1.2.1 ? PC1.2 0x00B35B7C PC1.1 0x00AF2D7C PC1.0 0x00ADAD60 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sSoulLevelNameGrand;
    // GLOBAL PC1.2.1 0x00B35B5C XB1.2.1 ? PC1.2 0x00B35B5C PC1.1 0x00AF2D9C PC1.0 0x00ADAD58 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sSoulLevelNameCommon;
    // GLOBAL PC1.2.1 0x00B35B44 XB1.2.1 ? PC1.2 0x00B35B44 PC1.1 0x00AF2DB0 PC1.0 0x00ADAD40 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> iSoulLevelValuePetty;
    // GLOBAL PC1.2.1 0x00B35B54 XB1.2.1 ? PC1.2 0x00B35B54 PC1.1 0x00AF2DD8 PC1.0 0x00ADAD48 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> iSoulLevelValueLesser;
    // GLOBAL PC1.2.1 0x00B35B74 XB1.2.1 ? PC1.2 0x00B35B74 PC1.1 0x00AF2DC8 PC1.0 0x00ADAD30 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> iSoulLevelValueGreater;
    // GLOBAL PC1.2.1 0x00B35B84 XB1.2.1 ? PC1.2 0x00B35B84 PC1.1 0x00AF2DA4 PC1.0 0x00ADAD28 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> iSoulLevelValueGrand;
    // GLOBAL PC1.2.1 0x00B35B64 XB1.2.1 ? PC1.2 0x00B35B64 PC1.1 0x00AF2DF4 PC1.0 0x00ADAD70 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> iSoulLevelValueCommon;
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC020 XB1.2.1 ? PC1.2 0x004BBD50 PC1.1 0x004B2F40 PC1.0 0x004B3080 XB1.0 ?.
    static const char* GetSoulLevelName(SOUL_LEVEL aeVal);
    // FUNCTION PC1.2.1 0x004BBD10 XB1.2.1 0x821EFC28 PC1.2 0x004BBA40 PC1.1 0x004B2FF0 PC1.0 0x004B3130 XB1.0 ?.
    TESSoulGem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BBC80 XB1.2.1 0x821EFFE8 PC1.2 0x004BB9B0 PC1.1 0x004B2E30 PC1.0 0x004B2F70 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BBF90 XB1.2.1 0x821F00C0 PC1.2 0x004BBCC0 PC1.1 0x004B2EB0 PC1.0 0x004B2FF0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BBFD0 XB1.2.1 0x821F0128 PC1.2 0x004BBD00 PC1.1 0x004B2EF0 PC1.0 0x004B3030 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BBC70 XB1.2.1 0x821EFD80 PC1.2 0x004BB9A0 PC1.1 0x004B2C60 PC1.0 0x004B2DA0 XB1.0 ?.
    virtual void InitializeData();
    // FUNCTION PC1.2.1 0x004BBBE0 XB1.2.1 0x821EFC28 PC1.2 0x004BB910 PC1.1 0x004B2BE0 PC1.0 0x004B2D20 XB1.0 ?.
    virtual ~TESSoulGem();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BBDC0 XB1.2.1 0x821EFD90 PC1.2 0x004BBAF0 PC1.1 0x004B2C70 PC1.0 0x004B2DB0 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SOUL_LEVEL GetSoulCapacity() { return (SOUL_LEVEL)cSoulCapacity; }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SOUL_LEVEL GetSoul() { return (SOUL_LEVEL)cCurrentSoul; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSoul(SOUL_LEVEL aeSoul) { this->cCurrentSoul = aeSoul; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSoulCapacity(SOUL_LEVEL aeCapacity);

protected:
    UInt8 cCurrentSoul;                     // 70. Name src: OR PDB
    UInt8 cSoulCapacity;                 // 71. Name src: OR PDB
public:
    UInt8 pad72[2];                 // 72. Name src: inferred
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC070 XB1.2.1 0x821F01D0 PC1.2 0x004BBDA0 PC1.1 0x004B2F90 PC1.0 0x004B30D0 XB1.0 ?.
    static SInt32 GetSoulLevelValue(SOUL_LEVEL aeVal);
};

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESFlora.h).
#ifndef TESSHARED_TESFLORA_H
#define TESSHARED_TESFLORA_H

#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESProduceForm.h"

class TESObjectREFR;

class TESFile;

class TESForm;

// Plant that can be harvested (FLOR). The produce component comes first.
// Type location src: OR PDB.
// CLASS TESFlora. Name src: EXE
class TESFlora : public TESProduceForm, public TESObjectACTI
{
public:
    // GLOBAL PC1.2.1 0x00B35828 XB1.2.1 ? PC1.2 0x00B35828 PC1.1 0x00AF1F98 PC1.0 0x00ADA360 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sFloraFailureMessage;
    // GLOBAL PC1.2.1 0x00B35820 XB1.2.1 ? PC1.2 0x00B35820 PC1.1 0x00AF1FB0 PC1.0 0x00ADA378 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sFloraSuccessMessage;
    // FUNCTION PC1.2.1 0x004ADFC0 XB1.2.1 ? PC1.2 0x004ADCD0 PC1.1 0x004A6080 PC1.0 0x004A61F0 XB1.0 ?.
    TESFlora();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004ADEF0 XB1.2.1 0x821DDD48 PC1.2 0x004ADC00 PC1.1 0x004A6310 PC1.0 0x004A6480 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004ADF30 XB1.2.1 0x821DDE20 PC1.2 0x004ADC40 PC1.1 0x004A6350 PC1.0 0x004A64C0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004ADF60 XB1.2.1 0x821DDE88 PC1.2 0x004ADC70 PC1.1 0x004A6380 PC1.0 0x004A64F0 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE070 XB1.2.1 0x821DDA68 PC1.2 0x004ADD80 PC1.1 0x004A6170 PC1.0 0x004A62E0 XB1.0 ?.
    virtual void InitItem();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE0A0 XB1.2.1 0x821DDB40 PC1.2 0x004ADDB0 PC1.1 0x004A61A0 PC1.0 0x004A6310 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004AE220 XB1.2.1 0x821DDF10 PC1.2 0x004ADF30 PC1.1 0x004A6400 PC1.0 0x004A6570 XB1.0 ?.
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                          bool abIdFlag, TESBoundObject* apObjectToGet, SInt32 aiCount);
    // FUNCTION PC1.2.1 0x004ADE70 XB1.2.1 0x821DD9D8 PC1.2 0x004ADB80 PC1.1 0x004A6100 PC1.0 0x004A6270 XB1.0 ?.
    virtual ~TESFlora();
};

#endif

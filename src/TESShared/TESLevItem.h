// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLevItem.h).
#ifndef TESSHARED_TESLEVITEM_H
#define TESSHARED_TESLEVITEM_H

#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESObject.h"

// Leveled item list (LVLI).
// Type location src: OR PDB.
// CLASS TESLevItem. Name src: EXE
class TESLevItem : public TESBoundObject, public TESLeveledList
{
public:
    // GLOBAL PC1.2.1 0x00B35AB8 XB1.2.1 0x82A70FDC PC1.2 0x00B35AB8 PC1.1 0x00AF2400 PC1.0 0x00ADA6E0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> iLevItemLevelDifferenceMax;
    // FUNCTION PC1.2.1 0x004B00B0 XB1.2.1 ? PC1.2 0x004AFE10 PC1.1 0x004A8350 PC1.0 0x004A8570 XB1.0 ?.
    TESLevItem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B0300 XB1.2.1 0x821E0810 PC1.2 0x004B0010 PC1.1 0x004A8340 PC1.0 0x004A8560 XB1.0 ?.
    virtual SInt32 GetMaxLevelDifference();
    
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B0070 XB1.2.1 0x821E0738 PC1.2 0x004AFDD0 PC1.1 0x004A8300 PC1.0 0x004A84F0 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B0040 XB1.2.1 0x821E06D0 PC1.2 0x004AFDA0 PC1.1 0x004A82D0 PC1.0 0x004A84C0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B0140 XB1.2.1 0x821E08C8 PC1.2 0x004B01B0 PC1.1 0x004A84C0 PC1.0 0x004A86E0 XB1.0 ?.
    virtual void Save();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B02D0 XB1.2.1 0x821E07C0 PC1.2 0x004B0310 PC1.1 0x004A8680 PC1.0 0x004A8530 XB1.0 ?.
    virtual void InitItem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BB780 XB1.2.1 ? PC1.2 0x004AFD90 PC1.1 0x004B27B0 PC1.0 0x004A8350 XB1.0 ?.
    virtual void InitializeData();
    // FUNCTION PC1.2.1 0x004AFFC0 XB1.2.1 ? PC1.2 0x004AFD10 PC1.1 0x004A8100 PC1.0 0x004A82E0 XB1.0 ?.
    virtual ~TESLevItem();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B0160 XB1.2.1 0x821E0488 PC1.2 0x004AFEA0 PC1.1 0x004A8170 PC1.0 0x004A8360 XB1.0 ?.
    virtual bool Load(TESFile* file);
};

#endif

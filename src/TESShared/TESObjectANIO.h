// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectANIO.h).
#ifndef TESSHARED_TESOBJECTANIO_H
#define TESSHARED_TESOBJECTANIO_H

#include "TESShared/TESForm.h"
#include "TESShared/TESModel.h"

class TESIdleForm;

// Animated object (ANIO).
// Type location src: OR PDB.
// CLASS TESObjectANIO. Name src: EXE
class TESObjectANIO : public TESForm, public TESModel
{
public:
    bool GetUsesIdle(TESIdleForm* apIdle);
    // FUNCTION PC1.2.1 0x004B4290 XB1.2.1 ? PC1.2 0x004B3FD0 PC1.1 0x004AB830 PC1.0 0x004ABA20 XB1.0 ?.
    TESObjectANIO();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B44A0 XB1.2.1 0x821E5C50 PC1.2 0x004B41E0 PC1.1 0x004AB9F0 PC1.0 0x004ABBE0 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B41F0 XB1.2.1 0x821E5CC8 PC1.2 0x004B3F30 PC1.1 0x004ABA40 PC1.0 0x004ABC30 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B4230 XB1.2.1 0x821E5D28 PC1.2 0x004B3F70 PC1.1 0x004ABA80 PC1.0 0x004ABC70 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B4320 XB1.2.1 0x821E59F8 PC1.2 0x004B4060 PC1.1 0x004ABB00 PC1.0 0x004ABCF0 XB1.0 ?.
    virtual void InitItem();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B43A0 XB1.2.1 0x821E5AD8 PC1.2 0x004B40E0 PC1.1 0x004AB900 PC1.0 0x004ABAF0 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // FUNCTION PC1.2.1 0x004B4170 XB1.2.1 ? PC1.2 0x004B3EB0 PC1.1 0x004AB890 PC1.0 0x004ABA80 XB1.0 ?.
    virtual ~TESObjectANIO();

private:
    TESIdleForm* pIdleAnim;          // 30. Name src: OR PDB
};

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectSTAT.h).
#ifndef TESSHARED_TESOBJECTSTAT_H
#define TESSHARED_TESOBJECTSTAT_H

#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"

// Static (STAT).
// Type location src: OR PDB.
// CLASS TESObjectSTAT. Name src: EXE
class TESObjectSTAT : public TESBoundObject, public TESModel
{
public:
    // FUNCTION PC1.2.1 0x004B9AA0 XB1.2.1 0x821ED140 PC1.2 0x004B97F0 PC1.1 0x004B0CC0 PC1.0 0x004B0E60 XB1.0 ?.
    TESObjectSTAT();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9A20 XB1.2.1 0x821ED440 PC1.2 0x004B9770 PC1.1 0x004B0E80 PC1.0 0x004B1020 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9A50 XB1.2.1 0x821ED4A8 PC1.2 0x004B97A0 PC1.1 0x004B0EB0 PC1.0 0x004B1050 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Reads the DMTL subrecord.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B3460 XB1.2.1 0x821E42E0 PC1.2 0x004B31E0 PC1.1 - PC1.0 - XB1.0 ?.
    void LoadDistantModelTextureList(TESFile* file);

    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9B30 XB1.2.1 0x821ED250 PC1.2 0x004B9880 PC1.1 0x004B0D90 PC1.0 0x004B0F30 XB1.0 ?.
    virtual bool Load(TESFile* file);
    
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B99F0 XB1.2.1 0x821ED3A8 PC1.2 0x004B9740 PC1.1 0x004B0E50 PC1.0 0x004B0FF0 XB1.0 ?.
    virtual void Save();
    // FUNCTION PC1.2.1 0x004B9970 XB1.2.1 ? PC1.2 0x004B96C0 PC1.1 0x004B0D20 PC1.0 0x004B0EC0 XB1.0 ?.
    virtual ~TESObjectSTAT();
};

#endif

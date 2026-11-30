// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESEyes.h).
#ifndef TESSHARED_TESEYES_H
#define TESSHARED_TESEYES_H

#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESTexture.h"

// Eyes (EYES).
// Type location src: OR PDB.
// CLASS TESEyes. Name src: EXE
class TESEyes : public TESForm, public TESFullName, public TESTexture
{
public:
    // FUNCTION PC1.2.1 0x0051EFD0 XB1.2.1 0x8226E518 PC1.2 0x0051F220 PC1.1 0x00513E50 PC1.0 0x005143D0 XB1.0 ?.
    TESEyes();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051EE90 XB1.2.1 0x8226E818 PC1.2 0x0051F0E0 PC1.1 0x00513D20 PC1.0 0x005142A0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051EEE0 XB1.2.1 0x8226E8A0 PC1.2 0x0051F130 PC1.1 0x00513D70 PC1.0 0x005142F0 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051ED40 XB1.2.1 0x8226E650 PC1.2 0x0051EF90 PC1.1 0x00513BD0 PC1.0 0x00514150 XB1.0 ?.
    virtual void Save();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051ED20 XB1.2.1 0x8226E640 PC1.2 0x0051EF80 PC1.1 0x00513BC0 PC1.0 0x00514140 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051ED80 XB1.2.1 ? PC1.2 0x0051EFD0 PC1.1 0x00513D10 PC1.0 0x00514290 XB1.0 ?.
    bool IsPlayable();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPlayable(bool abPlayable);
    // FUNCTION PC1.2.1 0x0051EF30 XB1.2.1 ? PC1.2 0x0051F180 PC1.1 0x00513DC0 PC1.0 0x00514340 XB1.0 ?.
    virtual ~TESEyes();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051ED90 XB1.2.1 0x8226E6B0 PC1.2 0x0051EFE0 PC1.1 0x00513C10 PC1.0 0x00514190 XB1.0 ?.
    virtual bool Load(TESFile* file);

protected:
    char cFlags;                 // 30. Name src: OR PDB
public:
    UInt8 pad31[3];                 // 31. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051ED30 XB1.2.1 ? PC1.2 F0x004EEEC0 PC1.1 F0x004A6FE0 PC1.0 F0x004A7150 XB1.0 ?.
    virtual void ClearData();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESEyes::SetPlayable(bool abPlayable)
{
    if (abPlayable)
        cFlags |= 1;
    else
        this->cFlags &= ~1;
}

extern TESEyes* pReanimateEyes;

#endif

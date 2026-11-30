// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSoundFile.h).
#ifndef TESSHARED_TESSOUNDFILE_H
#define TESSHARED_TESSOUNDFILE_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSString.h"

// Type location src: OR PDB.
// CLASS TESSoundFile. Name src: EXE
class TESSoundFile : public BaseFormComponent
{
    friend class AudioManager;
public:
    // Writes the FNAM subrecord.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F100 XB1.2.1 ? PC1.2 0x0046F000 PC1.1 0x00468690 PC1.0 0x00468770 XB1.0 ?.
    void Save();
    
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x005A6A20 XB1.2.1 ? PC1.2 F0x005A68F0 PC1.1 F0x00429B60 PC1.0 F0x0050D630 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F170 XB1.2.1 0x82197D18 PC1.2 0x0046F070 PC1.1 0x004686F0 PC1.0 0x004687D0 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F1B0 XB1.2.1 0x82197D90 PC1.2 0x0046F0B0 PC1.1 0x00468730 PC1.0 0x00468810 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0046E080 XB1.2.1 ? PC1.2 F0x0046DF70 PC1.1 F0x004677A0 PC1.0 F0x00467420 XB1.0 ?.
    virtual void SetSoundFile(const char* apSoundFile);           // 04

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetSoundFile() { return cSoundFile.m_data ? cSoundFile.m_data : ""; }
    // Name src: OR PDB
    static const char* GetSoundFile(TESForm*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSoundFileLength();
    // Name src: OR PDB
    static UInt32 GetSoundFileLength(TESForm*);

protected:
    BSStringT<char> cSoundFile; // 04. Name src: OR PDB
};

#endif

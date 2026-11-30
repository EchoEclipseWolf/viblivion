// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAnimation.h).
#ifndef TESSHARED_TESANIMATION_H
#define TESSHARED_TESANIMATION_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSSimpleList.h"

class TESFile;

// Component holding the names of extra animation files (KFFZ subrecord).
// Type location src: OR PDB.
// CLASS TESAnimation. Name src: EXE
class TESAnimation : public BaseFormComponent
{
public:
    // FUNCTION PC1.2.1 0x00468720 XB1.2.1 ? PC1.2 0x004685D0 PC1.1 0x00462330 PC1.0 0x00462370 XB1.0 ?.
    TESAnimation();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00468740 XB1.2.1 0x8218F540 PC1.2 0x004685F0 PC1.1 0x00462350 PC1.0 0x00462390 XB1.0 ?.
    virtual void ClearDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00468950 XB1.2.1 0x8218F6A8 PC1.2 0x00468800 PC1.1 0x00462560 PC1.0 0x004625A0 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00468790 XB1.2.1 0x8218F748 PC1.2 0x00468640 PC1.1 0x004623A0 PC1.0 0x004623E0 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);

    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00468810 XB1.2.1 ? PC1.2 0x004686C0 PC1.1 0x00462420 PC1.0 0x00462460 XB1.0 ?.
    bool IsKFFileInList(const char* apFileName);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00468860 XB1.2.1 0x8218F810 PC1.2 0x00468710 PC1.1 0x00462470 PC1.0 0x004624B0 XB1.0 ?.
    void AddKFFile(const char* apFilename);
    // Whether any animation is listed.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004688B0 XB1.2.1 ? PC1.2 0x00468760 PC1.1 0x004624C0 PC1.0 0x00462500 XB1.0 ?.
    bool HasKFFiles();
    // Returns the KF file list.
    BSSimpleList<const char*>* GetKFFiles();
    // Reads a KFFZ subrecord.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004688D0 XB1.2.1 0x8218F5D8 PC1.2 0x00468780 PC1.1 0x004624E0 PC1.0 0x00462520 XB1.0 ?.
    void LoadAnimationChunk(TESAnimation* animation, TESFile* file);

protected:
    BSSimpleList<const char*> kfFilenames;     // 04. Name src: OR PDB
};

#endif

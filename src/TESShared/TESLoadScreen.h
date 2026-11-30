// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLoadScreen.h).
#ifndef TESSHARED_TESLOADSCREEN_H
#define TESSHARED_TESLOADSCREEN_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"

// Loading screen (LSCR).
// Where a load screen is shown (LNAM).
// Type location src: FNV PDB.
// CLASS LOAD_FORM_DATA. Name src: OR PDB
struct LOAD_FORM_DATA
{
    UInt32 iFormID;                  // 00 form ID until DoPostFixup. Name src: OR PDB
    UInt32 iWorldID;                // 04 form ID until DoPostFixup. Name src: OR PDB
    UInt32 iCellKey;                // 08 grid Y (low) and X (high). Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS TESLoadScreen. Name src: EXE
class TESLoadScreen : public TESForm, public TESTexture, public TESDescription
{
public:
    // FUNCTION PC1.2.1 0x004F9A40 XB1.2.1 ? PC1.2 0x004F9AD0 PC1.1 0x004EF7D0 PC1.0 0x004EFCB0 XB1.0 ?.
    TESLoadScreen();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9AE0 XB1.2.1 0x8223FDA8 PC1.2 0x004F9B70 PC1.1 0x004EF4D0 PC1.0 0x004EF9B0 XB1.0 ?.
    virtual void ClearData();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9890 XB1.2.1 0x82240020 PC1.2 0x004F9920 PC1.1 0x004EF330 PC1.0 0x004EF810 XB1.0 ?.
    virtual void InitItem();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F99C0 XB1.2.1 0x822403A8 PC1.2 0x004F9A50 PC1.1 0x004EF470 PC1.0 0x004EF950 XB1.0 ?.
    void ClearLoadFormList();
    // Whether the screen has no locations (shown anywhere).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9A20 XB1.2.1 ? PC1.2 0x004F9AB0 PC1.1 0x004EF4B0 PC1.0 0x004EF990 XB1.0 ?.
    bool IsDefaultLoadScreen();
    // Whether one of the locations matches a cell, reference or worldspace.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9BB0 XB1.2.1 0x82240460 PC1.2 0x004F9C40 PC1.1 0x004EF690 PC1.0 0x004EFB70 XB1.0 ?.
    bool CanDisplayForForm(TESForm* apLoadingForm);
    // Folder of the loading screen textures.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F96F0 XB1.2.1 ? PC1.2 0x004F9780 PC1.1 0x004EF320 PC1.0 0x004EF7E0 XB1.0 ?.
    char* GetDefaultPath();
    
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F96E0 XB1.2.1 0x8223FDE0 PC1.2 0x004F9770 PC1.1 0x004EF310 PC1.0 0x004EF7D0 XB1.0 ?.
    virtual void Save();                                  // 09
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9AF0 XB1.2.1 0x822400F0 PC1.2 0x004F9B80 PC1.1 0x004EF620 PC1.0 0x004EFB00 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);                     // 2D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9900 XB1.2.1 0x82240228 PC1.2 0x004F9990 PC1.1 0x004EF3A0 PC1.0 0x004EF880 XB1.0 ?.
    virtual bool Compare(TESForm* form);                    // 2E
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9700 XB1.2.1 0x8223FE18 PC1.2 0x004F9790 PC1.1 0x004EF4E0 PC1.0 0x004EF9C0 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F99B0 XB1.2.1 0x82240390 PC1.2 0x004F9A40 PC1.1 0x004EF460 PC1.0 0x004EF940 XB1.0 ?.
    virtual const char* GetDescription(TESForm* owner, CHUNK_ID chunkID);
    // FUNCTION PC1.2.1 0x004F9CF0 XB1.2.1 ? PC1.2 0x004F9D80 PC1.1 0x004EF860 PC1.0 0x004EFD40 XB1.0 ?.
    virtual ~TESLoadScreen();

protected:
    BSSimpleList<LOAD_FORM_DATA*> LoadFormList; // 2C LNAM. Name src: OR PDB
    BSStringT<char> cDescText;                // 34. Name src: OR PDB
};

#endif

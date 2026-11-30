// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESModelList.h).
#ifndef TESSHARED_TESMODELLIST_H
#define TESSHARED_TESMODELLIST_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESModel.h"

class TESFile;
class TESForm;

class TESModelList;

// Texture data of every model, in the order of the model list.
// Type location src: OR PDB.
// CLASS TESTextureListArray. Name src: OR PDB
class TESTextureListArray
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESTextureListArray() : iTextureListCount(0), pTextureLists(0) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046DE10 XB1.2.1 0x82196B30 PC1.2 0x0046DD00 PC1.1 - PC1.0 - XB1.0 -.
    void ClearData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESTextureList* GetAt(UInt32 auiIndex) { return auiIndex < this->iTextureListCount ? this->pTextureLists[auiIndex] : 0; }
    // Reads a NIFT subrecord.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046DE60 XB1.2.1 0x82196BD8 PC1.2 0x0046DD50 PC1.1 - PC1.0 - XB1.0 -.
    void Load(TESModelList* apModelList, TESFile* apFile);

protected:
    UInt32 iTextureListCount;               // 00. Name src: OR PDB
    TESTextureList** pTextureLists;      // 04. Name src: OR PDB
};

// Component holding a list of model file names (NIFZ) and their texture data
// (NIFT). Used by creatures.
// Type location src: OR PDB.
// CLASS TESModelList. Name src: EXE
class TESModelList : public BaseFormComponent
{
public:
    // FUNCTION PC1.2.1 0x0046DBC0 XB1.2.1 ? PC1.2 0x0046DAB0 PC1.1 0x00467480 PC1.0 0x00467500 XB1.0 ?.
    TESModelList();

    // Reads a NIFZ or NIFT subrecord.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046DFE0 XB1.2.1 0x821967C8 PC1.2 0x0046DED0 PC1.1 0x00467680 PC1.0 0x00467700 XB1.0 ?.
    void LoadModelListChunk(TESModelList* apModelList, TESFile* apFile);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046DF80 XB1.2.1 0x821965D0 PC1.2 0x0046DE70 PC1.1 F0x00462350 PC1.0 F0x00462390 XB1.0 ?.
    virtual void ClearDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046DDC0 XB1.2.1 0x821968C8 PC1.2 0x0046DCB0 PC1.1 0x00467700 PC1.0 0x00467780 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046DCA0 XB1.2.1 0x82196968 PC1.2 0x0046DB90 PC1.1 0x00467560 PC1.0 0x004675E0 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* apCompareFC);

    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0046DD20 XB1.2.1 ? PC1.2 0x0046DC10 PC1.1 0x004675E0 PC1.0 0x00467660 XB1.0 ?.
    bool IsNIFFileInList(const char* apFileName);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046DD70 XB1.2.1 0x82196A30 PC1.2 0x0046DC60 PC1.1 0x00467630 PC1.0 0x004676B0 XB1.0 ?.
    void AddNIFFile(const char* apFilename);
    // Returns the NIF file list.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<const char*>* GetNIFFiles();
    // Writes the model list and texture hash subrecords.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046DBE0 XB1.2.1 0x82196678 PC1.2 0x0046DAD0 PC1.1 0x004674A0 PC1.0 0x00467520 XB1.0 ?.
    void TESModelList::Save(CHUNK_ID aeModelListID
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        , CHUNK_ID aeTextureListID
#endif
        );

protected:
    BSSimpleList<const char*> nifFilenames;         // 04. Name src: OR PDB
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // NIFT texture lists are new in 1.2
    TESTextureListArray TextureListArray;       // 0C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    TESTextureListArray* GetTextureListArray();
#endif
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<const char*>* GetNIFFileList() { return &nifFilenames; }
};

#endif

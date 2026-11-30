// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSStream.h).
#ifndef GAMEBRYO_BSSTREAM_H
#define GAMEBRYO_BSSTREAM_H

#include "BSShared/BSReference.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"

class BSNodeReferences;
class NiObjectNET;

class NiObject;

// Type location src: OR PDB.
// CLASS BSStream. Name src: EXE
class BSStream : public NiStream
{
    friend class BSNodeReferences;
    friend class BSReference;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum OBJECTREFFLAGS
    {
        ORF_ADDING = 128,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum OBJECT_REF_LEVELS
    {
        ORL_BASIC = 0,
        ORL_CHILDREN = 1,
        ORL_CHILDNODES = 3,
        ORL_PROPERTIES = 4,
        ORL_EFFECTS = 8,
        ORL_TEXTURES = 16,
        ORL_LEVELMASK = 31,
        ORL_ALL = 31,
    };
    // FUNCTION PC1.2.1 0x004363C0 XB1.2.1 0x82159F40 PC1.2 0x00436150 PC1.1 - PC1.0 - XB1.0 ?.
    BSStream() { pObjectRefMap = 0; }
    // FUNCTION PC1.2.1 0x00436420 XB1.2.1 0x82159E00 PC1.2 0x004361B0 PC1.1 0x00432A70 PC1.0 0x00432B20 XB1.0 ?.
    virtual ~BSStream();

    // Registers the Bethesda block loaders.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006F98F0 XB1.2.1 0x825A4318 PC1.2 0x007B2580 PC1.1 0x00705E70 PC1.0 0x00706100 XB1.0 ?.
    static void InitLoaders();

    // Drops every loaded object and resets the link bookkeeping.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006F9E60 XB1.2.1 0x825A45E8 PC1.2 0x007B2AF0 PC1.1 0x00706420 PC1.0 0x007066B0 XB1.0 ?.
    void FreeAllObjects();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void KillObjectRefMap();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiObjectNET* GetObjectReference(const char* apName);

    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006F99F0 XB1.2.1 0x825A43E8 PC1.2 0x007B2680 PC1.1 0x00705F90 PC1.0 0x00706220 XB1.0 ?.
    virtual bool Save(const char* fileName);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006F9E90 XB1.2.1 0x825A4DE0 PC1.2 0x007B2B20 PC1.1 0x007066F0 PC1.0 0x007068E0 XB1.0 ?.
    virtual bool RegisterSaveObject(NiObject* apObject);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006F9A30 XB1.2.1 0x825A4468 PC1.2 0x007B26C0 PC1.1 0x00705FD0 PC1.0 0x00706260 XB1.0 ?.
    virtual void SetTexture(char* path, NiTexture* texture);
protected:
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006F9B20 XB1.2.1 0x825A47D0 PC1.2 0x007B27B0 PC1.1 0x007060C0 PC1.0 0x00706350 XB1.0 ?.
    virtual bool LoadStream();
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006F9D90 XB1.2.1 0x825A4AA0 PC1.2 0x007B2A20 PC1.1 0x00706330 PC1.0 0x007065C0 XB1.0 ?.
    virtual bool SaveStream();
public:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    virtual bool Load(const char* apFileName, NiFile* apFile);
#else
    // 1.0/1.1 only override NiStream::Load(const char*): no caller-supplied stream.
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00705F00 PC1.0 0x00706190 XB1.0 ?.
    virtual bool Load(const char* apFileName);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    // Qualified: the 1.0 callers (stream.Load(name)) call BSStream::Load directly, not through the vtable slot.
    bool Load(const char* apFileName, NiFile* apFile) { return BSStream::Load(apFileName); }
#endif

protected:
    NiTStringMap<NiObjectNET*>* pObjectRefMap;     // 488 Name src: OR PDB. Name src: OR PDB
    NiPointer<BSNodeReferences> spNodeReferences; // 48C. Name src: OR PDB
};

template <> bool NiTMapBase<DFALL<NiObjectNET*>, const char*, NiObjectNET*>::GetAt(
    const char* key, NiObjectNET*& value) const;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSStream::KillObjectRefMap()
{
    delete pObjectRefMap;
    pObjectRefMap = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiObjectNET* BSStream::GetObjectReference(const char* apString)
{
    NiObjectNET* pkFound = 0;
    if (pObjectRefMap && apString)
        pObjectRefMap->GetAt(apString, pkFound);
    return pkFound;
}

// FUNCTION PC1.2.1 0x00436420 XB1.2.1 0x82159E00 PC1.2 0x004361B0 PC1.1 0x00432A70 PC1.0 0x00432B20 XB1.0 ?.
inline BSStream::~BSStream()
{
    KillObjectRefMap();
}

#endif

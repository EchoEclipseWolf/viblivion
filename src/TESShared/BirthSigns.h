// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BirthSigns.h).
#ifndef TESSHARED_BIRTHSIGN_H
#define TESSHARED_BIRTHSIGN_H

#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESTexture.h"

// Birthsign (BSGN).
// Type location src: OR PDB.
class BirthSign : public TESForm,
      public TESFullName,
      public TESTexture,
      public TESDescription,
      public TESSpellList
{
public:
    BirthSign();
    virtual void Save();
    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* apCompare);
    virtual void InitItem();
    virtual bool Load(TESFile* apFile);
    virtual ~BirthSign();
    virtual bool SaveEdit(TESFile* file);
};

#endif

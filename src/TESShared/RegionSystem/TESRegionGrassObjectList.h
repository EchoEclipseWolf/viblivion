// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionGrassObjectList.h).
#ifndef TESSHARED_TESREGIONGRASSOBJECTLIST_H
#define TESSHARED_TESREGIONGRASSOBJECTLIST_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"

class TESRegionGrassObject;

// Type location src: OR PDB.
// CLASS TESRegionGrassObjectList. Name src: EXE
class TESRegionGrassObjectList : public BSSimpleList<TESRegionGrassObject*>
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6010 XB1.2.1 0x821D52C8 PC1.2 0x004A5E50 PC1.1 0x0049E970 PC1.0 0x0049EA90 XB1.0 ?.
    void Clear();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6070 XB1.2.1 0x821D5378 PC1.2 0x004A5EB0 PC1.1 0x0049E9C0 PC1.0 0x0049EAE0 XB1.0 ?.
    TESRegionGrassObject* Find(UInt32 aiFind, SInt32 aiParentFind);
    // Copies the objects into a list (a new one when none is given) and returns it.
    // Objects are cloned when the destination owns them.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6120 XB1.2.1 0x821D5448 PC1.2 0x004A5F60 PC1.1 0x0049EA70 PC1.0 0x0049EB90 XB1.0 ?.
    TESRegionGrassObjectList* Copy(TESRegionGrassObjectList* dest);
    // Blends in another list by priority.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A61E0 XB1.2.1 0x821D5560 PC1.2 0x004A6020 PC1.1 0x0049EB30 PC1.0 0x0049EC50 XB1.0 ?.
    void MergeLists(float afPriority, TESRegionGrassObjectList* apOtherList, float afOtherPriority);
    // Appends an object and bumps the count.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5FF0 XB1.2.1 0x821D5208 PC1.2 0x004A5E30 PC1.1 0x0049E950 PC1.0 0x0049EA70 XB1.0 ?.
    void AddTailSimple(TESRegionGrassObject* apObject);
    // Appends an object unless already present.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A60E0 XB1.2.1 0x821D5190 PC1.2 0x004A5F20 PC1.1 0x0049EA30 PC1.0 0x0049EB50 XB1.0 ?.
    bool Add(TESRegionGrassObject* object);

    // Returns iCount.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 ? PC1.2 F0x00810390 PC1.1 F0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
    UInt32 GetCount();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5FD0 XB1.2.1 ? PC1.2 0x004A5E10 PC1.1 0x0049E930 PC1.0 0x0049EA50 XB1.0 ?.
    TESRegionGrassObjectList(bool arg);
    // FUNCTION PC1.2.1 0x004A62A0 XB1.2.1 0x821D5128 PC1.2 0x004A60E0 PC1.1 0x0049EC00 PC1.0 0x0049ED20 XB1.0 ?.
    virtual ~TESRegionGrassObjectList() { Clear(); }

protected:
    bool bOwnsTESRegionGrassObjectMemory;                                  // 0C. Name src: OR PDB
public:
    UInt8 pad0D[3];                               // 0D. Name src: inferred
protected:
    UInt32 iCount;                                 // 10. Name src: OR PDB
private:
    // Name src: OR PDB
    TESRegionGrassObjectList(const TESRegionGrassObjectList&);
    void operator=(const TESRegionGrassObjectList&);
};

#endif

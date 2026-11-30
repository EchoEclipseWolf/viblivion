// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/ReferenceProcessList.h).
#ifndef OBLIVION_AI_REFERENCEPROCESSLIST_H
#define OBLIVION_AI_REFERENCEPROCESSLIST_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Package.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS ReferenceProcessList. Name src: OR PDB
class ReferenceProcessList
{
public:
    // Returns the first node. Shares its code with other trivial getters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
    BSSimpleList<MobileObject*>* GetHead();

    // Adds an actor to the list, at the head of a list node or after the anchor.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067B260 XB1.2.1 0x8242FE60 PC1.2 0x0067AC40 PC1.1 0x00665260 PC1.0 0x00665370 XB1.0 ?.
    void AddReference(MobileObject* apActor, bool abAfter, bool abInsert, MobileObject* apInsertActor);
    // Removes an actor from the list, searching from a node or the head.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067B320 XB1.2.1 0x8242FF20 PC1.2 0x0067AD00 PC1.1 0x00665320 PC1.0 0x00665430 XB1.0 ?.
    bool RemoveReference(MobileObject* apActor, BSSimpleList<MobileObject*>* apStartSearch);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067B430 XB1.2.1 0x82430300 PC1.2 0x0067AE10 PC1.1 0x00665440 PC1.0 0x00665550 XB1.0 ?.
    void SortProcessList();

    // FUNCTION PC1.2.1 0x0067B240 XB1.2.1 ? PC1.2 0x0067AC20 PC1.1 0x00665230 PC1.0 0x00665340 XB1.0 ?.
    ReferenceProcessList();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~ReferenceProcessList();

private:
    BSSimpleList<MobileObject*> MobList;   // 00. Name src: OR PDB
    BSSimpleList<MobileObject*>* pTail;    // 08. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<MobileObject*>* GetMobList() { return &MobList; }
};

#endif // OBLIVION_AI_REFERENCEPROCESSLIST_H

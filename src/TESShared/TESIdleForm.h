// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESIdleForm.h).
#ifndef TESSHARED_TESIDLEFORM_H
#define TESSHARED_TESIDLEFORM_H

#include "TESShared/NiFormArray.h"
#include "TESShared/BSTCaseInsensitiveStringMap.h"
#include "BSShared/BSTPersistentList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/BSString.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESModelAnim.h"
#include "TESShared/Animation.h"

// DATA subrecord of an idle: the parent and previous idle form IDs.
// Type location src: FNV PDB.
// CLASS IDLE_PARENT_IDS. Name src: OR PDB
struct IDLE_PARENT_IDS
{
    UInt32 iparentID;               // 00. Name src: OR PDB
    UInt32 iprevID;                 // 04. Name src: OR PDB
};

class TESIdleForm;
class Actor;
class TESObject;
template <class T> class BSStringT;

// Top-level idles of an animation group directory.
// Type location src: inferred.
// CLASS IDLE_ANIM_ROOT. Name src: OR PDB
struct IDLE_ANIM_ROOT
{
    NiFormArray IdleArray;        // 00. Name src: OR PDB
    BSStringT<char> IdleDir;              // 18. Name src: OR PDB
    BSSimpleList<const char*>* pKFFileList;  // 20. Name src: OR PDB
};

#include "TESShared/TESIdleManager.h"

// GLOBAL PC1.2.1 0x00B362C0 XB1.2.1 0x82AF14D8 PC1.2 0x00B362C0 PC1.1 0x00AF4678 PC1.0 0x00ADBC78 XB1.0 ?. Name src: OR PDB
extern TESIdleManager* pIdleManager;

// Idle animation (IDLE).
// Type location src: OR PDB.
// CLASS TESIdleForm. Name src: EXE
class TESIdleForm : public TESForm, public TESModelAnim
{
public:
    TESIdleForm();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005201E0 XB1.2.1 0x82270170 PC1.2 0x00520410 PC1.1 0x00515090 PC1.0 0x00515600 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00520620 XB1.2.1 0x822701B0 PC1.2 0x00520850 PC1.1 0x005154B0 PC1.0 0x00515A20 XB1.0 ?.
    virtual void ClearData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00520490 XB1.2.1 0x822709B8 PC1.2 0x005206C0 PC1.1 0x00515210 PC1.0 0x00515780 XB1.0 ?.
    virtual void InitItem();
    virtual bool SavesBefore(TESForm* apForm);
    // Returns whether an idle is this idle or one of its children.
    bool ContainsChild(TESIdleForm* apChild);
    TESIdleForm* GetIdleToPlay(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef);
    bool CheckIdleFile();
    ANIM_GROUP_SECTION GetIdleAnimGroupSection();
    bool GetAllowNoFile();
    UInt32 GetChildCount();
    TESIdleForm* GetChildByIndex(UInt32 aiIndex);
    void RemoveChildAtIndex(UInt32 index);
    void InsertChildAtIndex(UInt32 index, TESIdleForm* idle);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetIndexForChild(TESIdleForm* apChild);
    // Name src: OR PDB
    void RemoveChild(TESIdleForm* apChild);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESCondition* GetConditions() { return &Conditions; }
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00520970 XB1.2.1 0x82270420 PC1.2 0x00520BA0 PC1.1 0x00515820 PC1.0 0x00515D90 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00520330 XB1.2.1 0x822702F0 PC1.2 0x00520560 PC1.1 0x005150B0 PC1.0 0x00515620 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00520380 XB1.2.1 0x82270370 PC1.2 0x005205B0 PC1.1 0x00515100 PC1.0 0x00515670 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005203E0 XB1.2.1 0x822708D0 PC1.2 0x00520610 PC1.1 0x00515160 PC1.0 0x005156D0 XB1.0 ?.
    virtual void Save();
    virtual ~TESIdleForm();

protected:
    TESCondition Conditions;        // 30. Name src: OR PDB
    UInt8 cAnimData;         // 38 ANAM. Name src: OR PDB
public:
    UInt8 pad39[3];                 // 39. Name src: inferred
protected:
    NiFormArray* pChildIdles;        // 3C. Name src: OR PDB
    TESIdleForm* pParentIdle;            // 40. Name src: OR PDB
    TESIdleForm* pPrevIdle;          // 44. Name src: OR PDB
};

#endif

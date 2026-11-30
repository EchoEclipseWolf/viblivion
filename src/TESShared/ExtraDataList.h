// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ExtraDataList.h).

#ifndef GAME_EXTRADATALIST_H
#define GAME_EXTRADATALIST_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <string.h>
#include "Types.h"
#include "TESShared/TESObjectDef.h"
#include "TESShared/TESCalendarDef.h"

// Enum src: OR PDB
// Type location src: inferred.
enum OBJECT_ACTION
{
    OBJECT_ACTION_USE_DEFAULT = 1,
    OBJECT_ACTION_ACTIVATE = 2,
    OBJECT_ACTION_OPEN_DOOR = 4,
    OBJECT_ACTION_OPEN_BY_DEFAULT = 8,
};

// Enum src: OR PDB
// Type location src: inferred.
enum EXTRA_DATA_TYPE
{
    EXTRA_NONE = 0,
    EXTRA__OLD_CELLCOORD = 1,
    EXTRA_HAVOK = 2,
    EXTRA_CELL3D = 3,
    EXTRA_WATERHEIGHT = 4,
    EXTRA_WATERTYPE = 5,
    EXTRA__OLD_LAND = 6,
    EXTRA__OLD_PATHGRID = 7,
    EXTRA_REGIONLIST = 8,
    EXTRA_SEENDATA = 9,
    EXTRA_EDITOR_ID = 10,
    EXTRA_CELLMUSICTYPE = 11,
    EXTRA_CLIMATE = 12,
    EXTRA_CELL_MID_LOW_PROCESS = 13,
    EXTRA__OLD_CELLLIGHTING = 14,
    EXTRA_CELL_CANOPYSHADOW_MASK = 15,
    EXTRA_CELLDETACHTIME = 16,
    EXTRA_PERSISTENT_CELL = 17,
    EXTRA_SCRIPT = 18,
    EXTRA_ACTION = 19,
    EXTRA_STARTINGPOSITION = 20,
    EXTRA_ANIM = 21,
    EXTRA_BIPED = 22,
    EXTRA_USEDMARKERS = 23,
    EXTRA_DISTANTDATA = 24,
    EXTRA_RAGDOLLDATA = 25,
    EXTRA_CONTAINER_CHANGES = 26,
    EXTRA_WORN = 27,
    EXTRA_WORN_LEFT = 28,
    EXTRA__OLD_EDITORLOC = 29,
    EXTRA_PACKAGESTARTLOC = 30,
    EXTRA_PACKAGE = 31,
    EXTRA_TRESPASS_PACKAGE = 32,
    EXTRA_RUN_ONCE_PACKAGES = 33,
    EXTRA_REFERENCE_POINTER = 34,
    EXTRA_FOLLOWER = 35,
    EXTRA_LEVCREA_MOD = 36,
    EXTRA_GHOST = 37,
    EXTRA_ORIGINAL_REFERENCE = 38,
    EXTRA_OWNERSHIP = 39,
    EXTRA_GLOBAL = 40,
    EXTRA_RANK = 41,
    EXTRA_COUNT = 42,
    EXTRA_HEALTH = 43,
    EXTRA_USES = 44,
    EXTRA_TIMELEFT = 45,
    EXTRA_CHARGE = 46,
    EXTRA_SOUL = 47,
    EXTRA_LIGHT = 48,
    EXTRA_LOCK = 49,
    EXTRA_TELEPORT = 50,
    EXTRA_MAPMARKER = 51,
    EXTRA_ANIM_SAVE = 52,
    EXTRA_LEVELEDCREATURE = 53,
    EXTRA_LEVELITEM = 54,
    EXTRA_SCALE = 55,
    EXTRA_SEED = 56,
    EXTRA_MAGICCASTER = 57,
    EXTRA_MAGICTARGET = 58,
    EXTRA_MASTERFILECELL = 59,
    EXTRA_BARTER_GOLD_UNUSED = 60,
    EXTRA_CRIMEGOLD = 61,
    EXTRA_OBLIVIONENTRY = 62,
    EXTRA_ENABLESTATEPARENT = 63,
    EXTRA_ENABLESTATECHILDREN = 64,
    EXTRA_ITEMDROPPER = 65,
    EXTRA_DROPPEDITEMLIST = 66,
    EXTRA_TELEPORTMARKER = 67,
    EXTRA_MERCHANTCONTAINER = 68,
    EXTRA_TEMPLATEACTORBASE = 69,
    EXTRA_PERSUASIONPERCENTAGE = 70,
    EXTRA_CANNOTWEAR = 71,
    EXTRA_POISON = 72,
    EXTRA_MAGIC_LIGHT = 73,
    EXTRA_LASTFINISHEDSEQUENCE = 74,
    EXTRA_SAVEDMOVEMENTDATA = 75,
    EXTRA_NORTHROTATION = 76,
    EXTRA_XTARGET = 77,
    EXTRA_FRIEND_HIT_LIST = 78,
    EXTRA_HEAD_TRACK_TARGET = 79,
    EXTRA_BOUND_ARMOR = 80,
    EXTRA_REFRACTION_PROPERTY = 81,
    EXTRA_INVESTMENT_GOLD = 82,
    EXTRA_STARTINGWORLDORCELL = 83,
    EXTRA_SCRIPT_MODIFIER_NOTUSED = 84,
    EXTRA_QUICK_KEY = 85,
    EXTRA_EDITOR_REF3D_DATA = 86,
    EXTRA_EDITOR_REFMOVE_DATA = 87,
    EXTRA_TRAVELHORSE = 88,
    EXTRA_INFO_GENERAL_TOPIC = 89,
    EXTRA_NO_RUMORS = 90,
    EXTRA_SOUND = 91,
    EXTRA_HAGGLE_AMOUNT = 92,
    EXTRA_ALTAR_BP_VARIANT = 93,
    EXTRA_ALTAR_ACTOR_GUID = 94,
    EXTRA_ALTAR_CELL_NAME = 95,
    EXTRA_ALTARDATA = 96,
    EXTRA_ALTAR_THREATLEVEL = 97,
    EXTRA_ALTAR_BIGWORLD_LEVELEDREGION = 98,
    EXTRA_DATATYPECOUNT = 99,
};

// Enum src: OR PDB
// Type location src: inferred.
enum CELL_MUSIC_TYPE
{
    CMT_DEFAULT = 0,
    CMT_PUBLIC = 1,
    CMT_DUNGEON = 2,
    CMT_COUNT = 3,
};

class NiTexture;
class bhkWorld;
class BSExtraData;
class ExtraLock;
class ExtraAction;
class ExtraLeveledItem;
class ExtraOblivionEntry;
struct WORLD_LOCATION;
class ExtraFollower;
class Animation;
class TESFile;
class TESForm;
class TESGlobal;
class NiNode;
class TESObjectREFR;
struct REFR_LOCK;
class MenuTopic;
class Actor;
class DoorTeleportData;
class SeenData;
class ExtraTeleport;
class ExtraStartingPosition;
class TESClimate;
class TESWaterForm;
class AlchemyItem;
class NiNode;
class NiPoint3;
class RagDollData;

// List of extra data attached to a reference or an inventory entry.
class Script;
class ScriptLocals;
template <class T> class BSSimpleList;
class TESObjectCELL;
class TESWorldSpace;
class MapMarkerData;
// Type location src: OR PDB.
// CLASS BaseExtraList. Name src: EXE
class BaseExtraList
{
protected:
    // GLOBAL PC1.2.1 0x00B33800 XB1.2.1 ? PC1.2 0x00B33800 PC1.1 0x00AEB900 PC1.0 0x00AD5B00 XB1.0 ?. Name src: OR PDB
    static BSCriticalSection ExtraCritSection;
    // Bumped whenever a list is reset, invalidating the cache of every thread.
    static UInt32 iDirty;
    // Per-thread cache of the extra data of the list looked up last.
    static __declspec(thread) BaseExtraList* pLastExtraList;
    static __declspec(thread) UInt32 iThreadDirty;
    static __declspec(thread) BSExtraData* ppLastExtraData[0x5D];
public:
    // Inlined into ExtraDataList::ExtraDataList.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BaseExtraList()
    {
        pHead = 0;
        memset(iFlags, 0, sizeof(iFlags));
    }
    // FUNCTION PC1.2.1 0x00422F00 XB1.2.1 ? PC1.2 0x00422D10 PC1.1 0x0041FC20 PC1.0 0x0041FD90 XB1.0 ?.
    virtual ~BaseExtraList();

    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E210 XB1.2.1 0x821328B0 PC1.2 0x0041E030 PC1.1 0x0041CBA0 PC1.0 0x0041CD10 XB1.0 ?.
    BSExtraData* GetExtraData(UInt8 type);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsExtraListEmpty() { return !this->pHead; }
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0041E2D0 XB1.2.1 ? PC1.2 0x0041E0F0 PC1.1 0x0041CC80 PC1.0 0x0041CDF0 XB1.0 ?.
    BSExtraData* GetPrevExtraData(UInt8 type);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E0A0 XB1.2.1 0x821324B8 PC1.2 0x0041DEC0 PC1.1 0x0041CA30 PC1.0 0x0041CBA0 XB1.0 ?.
    void AddExtra(BSExtraData* apExtra);
protected:
    // Extra types looked up often enough to be kept at the head of the list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsHighUseExtra(EXTRA_DATA_TYPE aeType);
public:
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E160 XB1.2.1 0x821327B0 PC1.2 0x0041DF80 PC1.1 0x0041CAF0 PC1.0 0x0041CC60 XB1.0 ?.
    void RemoveExtra(UInt8 acType);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00422E20 XB1.2.1 0x82132630 PC1.2 0x00422C30 PC1.1 0x0041FB40 PC1.0 0x0041FCB0 XB1.0 ?.
    void RemoveExtra(BSExtraData* data, bool free);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041DFF0 XB1.2.1 0x82132378 PC1.2 0x0041DE10 PC1.1 0x0041C980 PC1.0 0x0041CAF0 XB1.0 ?.
    void RemoveAll(bool free);

    // Number of compared entries.
    // Name src: EXE. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E060 XB1.2.1 0x821323F8 PC1.2 0x0041DE80 PC1.1 0x0041C9F0 PC1.0 0x0041CB60 XB1.0 ?.
    UInt32 ItemsInList();

protected:
    // Per-thread cache of the last extra data looked up per type. Name src: OR PDB
    // (inlinees ExtraDataList.cpp:139/157/170/204/229); the PC copies take the list as an argument.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ClearLastExtra(BaseExtraList* apList, EXTRA_DATA_TYPE aeType);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0041DE50 XB1.2.1 0x821322F8 PC1.2 0x0041DC70 PC1.1 0x0041C8D0 PC1.0 0x0041CA40 XB1.0 ?.
    static void ClearLastExtraAll(BaseExtraList* list);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041DEA0 XB1.2.1 ? PC1.2 0x0041DCC0 PC1.1 0x0041C930 PC1.0 0x0041CAA0 XB1.0 ?.
    static void CheckDirty();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static BSExtraData* GetLastExtra(BaseExtraList* apList, EXTRA_DATA_TYPE aeType);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0041DF90 XB1.2.1 ? PC1.2 0x0041DDB0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetLastExtra(BaseExtraList* list, BSExtraData* data);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool HasExtra(UInt8 acType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHasExtra(UInt8 acType, bool abVal);

    BSExtraData* pHead;          // 04. Name src: OR PDB
    union
    {
        UInt8 iFlags[0x0C];    // 08. Name src: OR PDB
        struct
        {
            UInt8 : 8; UInt8 : 8; UInt8 : 8;
            UInt8 : 3; UInt8 bWorn : 1; UInt8 bWornLeft : 1; UInt8 : 3;             // 0x1B, 0x1C. Name src: inferred
            UInt8 : 5; UInt8 bGhost : 1; UInt8 : 2;                                 // 0x25. Name src: inferred
            UInt8 : 8;
            UInt8 : 5; UInt8 bCannotWear : 1; UInt8 : 2;                            // 0x35. Name src: inferred
            UInt8 : 8; UInt8 : 8; UInt8 : 8;
            UInt8 bBoundArmor : 1; UInt8 : 7;                                       // 0x50. Name src: inferred
        };
    };
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSExtraData* GetHead() { return pHead; }
};

class InventoryChanges;

// Light of a reference (data of ExtraLight).
struct REFR_LIGHT;

class TESPackage;
class TrespassPackage;
class TESRegionList;

class ExtraRefractionProperty;

class TESGameSoundHandle;

// Type location src: OR PDB.
// CLASS ExtraDataList. Name src: EXE
class ExtraDataList : public BaseExtraList
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041DF00 XB1.2.1 ? PC1.2 0x0041DD20 PC1.1 0x0041D320 PC1.0 0x0041D490 XB1.0 ?.
    bool GetGhost();
    // Whether extra data 0x35 is present.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041DF60 XB1.2.1 ? PC1.2 0x0041DD80 PC1.1 0x0041EFA0 PC1.0 0x0041F110 XB1.0 ?.
    bool GetCanNotWear();
    // Whether extra data 0x36 is present.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041DEF0 XB1.2.1 ? PC1.2 0x0041DD10 PC1.1 0x0041D1F0 PC1.0 0x0041D360 XB1.0 ?.
    bool HasLeveledItem();
    // Whether extra data 0x50 is present.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041DF50 XB1.2.1 ? PC1.2 0x0041DD70 PC1.1 0x0041DBF0 PC1.0 0x0041DD60 XB1.0 ?.
    bool GetBoundArmor();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420EB0 XB1.2.1 ? PC1.2 0x00420CD0 PC1.1 0x0041F440 PC1.0 0x0041F5B0 XB1.0 ?.
    void RemoveFriendHit(TESObjectREFR* apFriend);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E620 XB1.2.1 ? PC1.2 0x0041E440 PC1.1 0x0041CFB0 PC1.0 0x0041D120 XB1.0 ?.
    class ExtraAnimSave* GetAnimSave();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E790 XB1.2.1 ? PC1.2 0x0041E5B0 PC1.1 0x0041D120 PC1.0 0x0041D290 XB1.0 ?.
    TESObjectREFR* GetOriginalReference();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E7D0 XB1.2.1 ? PC1.2 0x0041E5F0 PC1.1 0x0041D160 PC1.0 0x0041D2D0 XB1.0 ?.
    TESGlobal* GetGlobal();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E850 XB1.2.1 ? PC1.2 0x0041E670 PC1.1 0x0041D1E0 PC1.0 0x0041D350 XB1.0 ?.
    ExtraLeveledItem* GetLeveledItem();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F070 XB1.2.1 ? PC1.2 0x0041EE90 PC1.1 0x0041D920 PC1.0 0x0041DA90 XB1.0 ?.
    TESObjectREFR* GetHeadTrackTargetExtra();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F5A0 XB1.2.1 ? PC1.2 0x0041F3C0 PC1.1 0x0041DE00 PC1.0 0x0041DF70 XB1.0 ?.
    void RemoveAnimSave();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F610 XB1.2.1 ? PC1.2 0x0041F430 PC1.1 0x0041DE70 PC1.0 0x0041DFE0 XB1.0 ?.
    void RemoveHealth();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F640 XB1.2.1 ? PC1.2 0x0041F460 PC1.1 0x0041DEA0 PC1.0 0x0041E010 XB1.0 ?.
    void RemoveCharge();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F690 XB1.2.1 ? PC1.2 0x0041F4B0 PC1.1 0x0041DEF0 PC1.0 0x0041E060 XB1.0 ?.
    void RemoveScale();
    // Removes the ExtraLight (0x30) entry.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F5B0 XB1.2.1 ? PC1.2 0x0041F3D0 PC1.1 0x0041DE10 PC1.0 0x0041DF80 XB1.0 ?.
    void RemoveLightPtr();
    // Owner form ID / owner of ExtraOwnership. Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E7B0 XB1.2.1 ? PC1.2 0x0041E5D0 PC1.1 0x0041D140 PC1.0 0x0041D2B0 XB1.0 ?.
    TESForm* GetOwner();
    // Rank required by a faction owner, -1 when none.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E7F0 XB1.2.1 ? PC1.2 0x0041E610 PC1.1 0x0041D180 PC1.0 0x0041D2F0 XB1.0 ?.
    SInt32 GetRank();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F600 XB1.2.1 ? PC1.2 0x0041F420 PC1.1 0x0041DE60 PC1.0 0x0041DFD0 XB1.0 ?.
    void RemoveOwnership();
    // Returns the reference of the ExtraReferencePointer (0x22) entry.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FB00 XB1.2.1 ? PC1.2 0x0041F920 PC1.1 0x0041E1F0 PC1.0 0x0041E360 XB1.0 ?.
    TESObjectREFR* GetReferencePointer();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FA40 XB1.2.1 0x82137930 PC1.2 0x0041F860 PC1.1 0x0041E140 PC1.0 0x0041E2B0 XB1.0 ?.
    void SetReferencePointer(TESObjectREFR* ref);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00423660 XB1.2.1 0x82135D28 PC1.2 0x00423470 PC1.1 0x00420400 PC1.0 0x00420570 XB1.0 ?.
    void SetOwnership(TESForm* form);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420E90 XB1.2.1 ? PC1.2 0x00420CB0 PC1.1 0x0041F420 PC1.0 0x0041F590 XB1.0 ?.
    void IncrementFriendHitTimer(TESObjectREFR* actor);
    // Names unknown.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004237E0 XB1.2.1 0x82135EA8 PC1.2 0x004235F0 PC1.1 0x00420560 PC1.0 0x004206D0 XB1.0 ?.
    void SetRank(SInt32 rank);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00423720 XB1.2.1 0x82135DE8 PC1.2 0x00423530 PC1.1 0x004204B0 PC1.0 0x00420620 XB1.0 ?.
    void SetGlobal(TESGlobal* global);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420C60 XB1.2.1 0x82139338 PC1.2 0x00420A80 PC1.1 0x0041F210 PC1.0 0x0041F380 XB1.0 ?.
    void SetNorthRotation(float value);
    // Returns the 0x3E extra data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00420190 XB1.2.1 ? PC1.2 0x0041FFB0 PC1.1 0x0041E7A0 PC1.0 0x0041E910 XB1.0 ?.
    ExtraOblivionEntry* GetOblivionEntry();
    // Water height from the 0x04 extra data.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F870 XB1.2.1 ? PC1.2 0x0041F690 PC1.1 0x0041E0E0 PC1.0 0x0041E250 XB1.0 ?.
    float GetWaterHeight();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F9E0 XB1.2.1 ? PC1.2 0x0041F800 PC1.1 0x0041E130 PC1.0 0x0041E2A0 XB1.0 ?.
    TESClimate* GetClimate();
    // Returns the value of the 0x4B extra data.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004211C0 XB1.2.1 ? PC1.2 0x00420FE0 PC1.1 0x0041F720 PC1.0 0x0041F890 XB1.0 ?.
    void* GetSavedAttachedAnimation();
    // Removes the 0x4B extra data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004212E0 XB1.2.1 ? PC1.2 0x00421100 PC1.1 0x0041F830 PC1.0 0x0041F9A0 XB1.0 ?.
    void RemoveSavedMovementData();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00424A70 XB1.2.1 0x82138920 PC1.2 0x00424880 PC1.1 0x004242E0 PC1.0 0x004243E0 XB1.0 ?.
    void AddEnableStateChild(TESObjectREFR* apChild);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004245E0 XB1.2.1 0x82137848 PC1.2 0x004243F0 PC1.1 0x00427620 PC1.0 0x00427710 XB1.0 ?.
    void SetEditorID(const char* apEditorID);
    // Returns the name of the ExtraEditorID (0x0A) entry.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FA30 XB1.2.1 ? PC1.2 0x0041F850 PC1.1 0x00421310 PC1.0 0x00421480 XB1.0 ?.
    const char* GetEditorID();
    // Whether an extra data of the type is present.
    // Sets bits of the 0x13 entry flags, adding or removing the entry.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00423DF0 XB1.2.1 0x821370C8 PC1.2 0x00423C00 PC1.1 0x00420B00 PC1.0 0x00420C70 XB1.0 ?.
    void SetAction(OBJECT_ACTION bits);
    // Adds the 0x13 entry.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041EB90 XB1.2.1 0x82135C88 PC1.2 0x0041E9B0 PC1.1 0x0041D4C0 PC1.0 0x0041D630 XB1.0 ?.
    ExtraAction* SetActionPtr();
    // Stores the 0x13 entry flags, removing the entry when only the default bit remains.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags13(UInt32 flags);
    UInt32 Flags13();
    // Clears bits of the 0x13 entry flags.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00423E50 XB1.2.1 ? PC1.2 0x00423C60 PC1.1 0x00420B60 PC1.0 0x00420CD0 XB1.0 ?.
    void ClearAction(OBJECT_ACTION bits);
    // Returns the object held by the 0x19 entry.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FFA0 XB1.2.1 ? PC1.2 0x0041FDC0 PC1.1 0x0041E670 PC1.0 0x0041E7E0 XB1.0 ?.
    RagDollData* GetRagDollData();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004212C0 XB1.2.1 ? PC1.2 0x004210E0 PC1.1 0x0041F810 PC1.0 0x0041F980 XB1.0 ?.
    void* GetSavedHavokData();
    // Adds or updates the canopy shadow mask and returns its locked rect.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00424440 XB1.2.1 0x82137668 PC1.2 0x00424250 PC1.1 0x00421210 PC1.0 0x00421380 XB1.0 ?.
    void SetCanopyShadowMask(SInt32 aeState, class NiRenderedTexture* apTex, struct _D3DLOCKED_RECT*& apOutRect);
    // Whether the extra data differs from another list.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E550 XB1.2.1 0x82133DC8 PC1.2 0x0041E370 PC1.1 0x0041CEF0 PC1.0 0x0041D060 XB1.0 ?.
    bool CompareList(ExtraDataList* other);
    // Whether an entry is copied with the list and takes part in list comparisons.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0041E340 XB1.2.1 0x821333F0 PC1.2 0x0041E160 PC1.1 0x0041CCF0 PC1.0 0x0041CE60 XB1.0 ?.
    bool IsCopyableExtra(BSExtraData* apData);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F7F0 XB1.2.1 ? PC1.2 0x0041F610 PC1.1 0x0041E060 PC1.0 0x0041E1D0 XB1.0 ?.
    TESForm* GetStartingWorldOrCell();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420E00 XB1.2.1 0x821395C8 PC1.2 0x00420C20 PC1.1 0x0041F3A0 PC1.0 0x0041F510 XB1.0 ?.
    void AddFriendHit(TESObjectREFR* apFriend);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00420ED0 XB1.2.1 0x821396C8 PC1.2 0x00420CF0 PC1.1 0x0041F460 PC1.0 0x0041F5D0 XB1.0 ?.
    SInt32 GetFriendHitCount(TESObjectREFR* actor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004204A0 XB1.2.1 ? PC1.2 0x004202C0 PC1.1 0x0041EAD0 PC1.0 0x0041EC40 XB1.0 ?.
    void RemoveDroppedItemList();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420F20 XB1.2.1 ? PC1.2 0x00420D40 PC1.1 0x0041F4B0 PC1.0 0x0041F620 XB1.0 ?.
    void SetPersuasionPercentageExtra(float afamount, float aftime, char aiday, CALENDAR_MONTH aimonth);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00425970 XB1.2.1 ? PC1.2 0x00425780 PC1.1 0x00426210 PC1.0 0x00426300 XB1.0 ?.
    MenuTopic* GetInfoGeneralTopic(TESObjectREFR* apSpeaker);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00424870 XB1.2.1 0x821383D8 PC1.2 0x00424680 PC1.1 0x004214C0 PC1.0 0x00421630 XB1.0 ?.
    void SetRagDollData(TESObjectREFR* apRef);
    // Removes extra data of type 0x1E.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F6E0 XB1.2.1 ? PC1.2 0x0041F500 PC1.1 0x0041DF30 PC1.0 0x0041E0A0 XB1.0 ?.
    void RemovePackageStartLocation();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E960 XB1.2.1 ? PC1.2 0x0041E780 PC1.1 0x0041D300 PC1.0 0x0041D470 XB1.0 ?.
    TESGameSoundHandle* GetSound();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F810 XB1.2.1 ? PC1.2 0x0041F630 PC1.1 0x0041E080 PC1.0 0x0041E1F0 XB1.0 ?.
    UInt32 GetActionFlag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00422C40 XB1.2.1 0x8213E788 PC1.2 0x00422A60 PC1.1 0x0041F9B0 PC1.0 0x0041FB20 XB1.0 ?.
    char GetQuickKey();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00422DC0 XB1.2.1 0x8213E930 PC1.2 0x00422BE0 PC1.1 0x0041FB10 PC1.0 0x0041FC80 XB1.0 ?.
    float GetHaggleAmount();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420C40 XB1.2.1 0x8220E828 PC1.2 0x00420A60 PC1.1 0x0041F1F0 PC1.0 0x0041F360 XB1.0 ?.
    float GetNorthRotation();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004234B0 XB1.2.1 ? PC1.2 0x004232C0 PC1.1 0x004201C0 PC1.0 0x00420330 XB1.0 ?.
    void RemoveOriginalReferenceExtra();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004246B0 XB1.2.1 ? PC1.2 0x004244C0 PC1.1 0x00421320 PC1.0 0x00421490 XB1.0 ?.
    void RemoveReferencePointer();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00424790 XB1.2.1 ? PC1.2 0x004245A0 PC1.1 0x004213F0 PC1.0 0x00421560 XB1.0 ?.
    void RemoveLevelItemExtra();
    // Reads the leveled-creature level modifier (extra 0x24).
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420760 XB1.2.1 ? PC1.2 0x00420580 PC1.1 0x0041ED60 PC1.0 0x0041EED0 XB1.0 ?.
    SInt32 GetLevCreaModifier();
    // Returns the follower list entry (0x23).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00420EF0 XB1.2.1 ? PC1.2 0x00420D10 PC1.1 0x0041F480 PC1.0 0x0041F5F0 XB1.0 ?.
    ExtraFollower* GetFollowerExtra();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00420F00 XB1.2.1 ? PC1.2 0x00420D20 PC1.1 0x0041F490 PC1.0 0x0041F600 XB1.0 ?.
    void RemoveFollowerExtra();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F860 XB1.2.1 0x82137128 PC1.2 0x0041F680 PC1.1 0x0041E0D0 PC1.0 0x0041E240 XB1.0 ?.
    TESObjectREFR* GetActionRef();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F9F0 XB1.2.1 0x82137770 PC1.2 0x0041F810 PC1.1 0x004212D0 PC1.0 0x00421440 XB1.0 ?.
    SInt32 GetCanopyShadowMask(class NiRenderedTexture*& apOutTex, struct _D3DLOCKED_RECT*& apOutRect);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E990 XB1.2.1 ? PC1.2 0x0041E7B0 PC1.1 0x0041D380 PC1.0 0x0041D4F0 XB1.0 ?.
    UInt8 GetSeedIndex();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F620 XB1.2.1 ? PC1.2 0x0041F440 PC1.1 0x0041DE80 PC1.0 0x0041DFF0 XB1.0 ?.
    void RemoveCount();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F660 XB1.2.1 ? PC1.2 0x0041F480 PC1.1 0x0041DEC0 PC1.0 0x0041E030 XB1.0 ?.
    void RemovePoison();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00422C60 XB1.2.1 ? PC1.2 0x00422A80 PC1.1 0x0041F9D0 PC1.0 0x0041FB40 XB1.0 ?.
    void RemoveQuickKey();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F5C0 XB1.2.1 ? PC1.2 0x0041F3E0 PC1.1 0x0041DE20 PC1.0 0x0041DF90 XB1.0 ?.
    void RemoveSpellEffectLightPtr();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F630 XB1.2.1 ? PC1.2 0x0041F450 PC1.1 0x0041DE90 PC1.0 0x0041E000 XB1.0 ?.
    void RemoveTimeLeft();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00428CC0 XB1.2.1 ? PC1.2 0x00428AD0 PC1.1 0x004274E0 PC1.0 0x004275D0 XB1.0 ?.
    class ExtraLight* SetLightPtr(REFR_LIGHT* apLight);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00424D00 XB1.2.1 0x82139750 PC1.2 0x00424B10 PC1.1 0x004217F0 PC1.0 0x00421960 XB1.0 ?.
    void RemoveFollower(Actor* actor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00423BD0 XB1.2.1 0x82136BA0 PC1.2 0x004239E0 PC1.1 0x00420900 PC1.0 0x00420A70 XB1.0 ?.
    void SetSeedIndex(UInt8 aiSeed);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00424770 XB1.2.1 ? PC1.2 0x00424580 PC1.1 0x004213D0 PC1.0 0x00421540 XB1.0 ?.
    void RemoveCrimeGoldExtra();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveExtraRunOncePackageList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveFriendHitsExtra();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420FD0 XB1.2.1 ? PC1.2 0x00420DF0 PC1.1 0x0041F550 PC1.0 0x0041F6C0 XB1.0 ?.
    char* GetLastFinishedSequence();
    // Water form of ExtraCellWaterType.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004204C0 XB1.2.1 ? PC1.2 0x004202E0 PC1.1 0x0041EAF0 PC1.0 0x0041EC60 XB1.0 ?.
    TESWaterForm* GetWaterType();
    // Simple getters of extra data fields. Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E6D0 XB1.2.1 ? PC1.2 0x0041E4F0 PC1.1 0x0041D060 PC1.0 0x0041D1D0 XB1.0 ?.
    MapMarkerData* GetMapMarkerData();
    // Reads one extra data subrecord of a form.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004259E0 XB1.2.1 0x82134590 PC1.2 0x004257F0 PC1.1 0x004235B0 PC1.0 0x004236B0 XB1.0 ?.
    void Load(TESFile* apFile, TESForm* apOwner);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00422F10 XB1.2.1 0x82133ED0 PC1.2 0x00422D20 PC1.1 0x0041FC30 PC1.0 0x0041FDA0 XB1.0 ?.
    void Save();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E830 XB1.2.1 ? PC1.2 0x0041E650 PC1.1 0x0041D1C0 PC1.0 0x0041D330 XB1.0 ?.
    UInt8 GetUses();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E8E0 XB1.2.1 ? PC1.2 0x0041E700 PC1.1 0x0041D280 PC1.0 0x0041D3F0 XB1.0 ?.
    AlchemyItem* GetPoison();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E940 XB1.2.1 ? PC1.2 0x0041E760 PC1.1 0x0041D2E0 PC1.0 0x0041D450 XB1.0 ?.
    float GetScale();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E810 XB1.2.1 0x82135780 PC1.2 0x0041E630 PC1.1 0x0041D1A0 PC1.0 0x0041D310 XB1.0 ?.
    float GetHealth();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E8A0 XB1.2.1 ? PC1.2 0x0041E6C0 PC1.1 0x0041D240 PC1.0 0x0041D3B0 XB1.0 ?.
    float GetCharge();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E8C0 XB1.2.1 ? PC1.2 0x0041E6E0 PC1.1 0x0041D260 PC1.0 0x0041D3D0 XB1.0 ?.
    SOUL_LEVEL GetSoul();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FF60 XB1.2.1 ? PC1.2 0x0041FD80 PC1.1 0x0041E630 PC1.0 0x0041E7A0 XB1.0 ?.
    SInt32 GetExtraLevelItemIndex();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420D20 XB1.2.1 ? PC1.2 0x00420B40 PC1.1 0x0041F2D0 PC1.0 0x0041F440 XB1.0 ?.
    TESObjectREFR* GetXTarget();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E9B0 XB1.2.1 ? PC1.2 0x0041E7D0 PC1.1 0x0041D3A0 PC1.0 0x0041D510 XB1.0 ?.
    WORLD_LOCATION* GetPackageStartLocation();
    // Setters of linked references.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004205C0 XB1.2.1 0x82138D20 PC1.2 0x004203E0 PC1.1 0x0041EBE0 PC1.0 0x0041ED50 XB1.0 ?.
    void SetRandomTeleportMarker(TESObjectREFR* apMarker);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004206A0 XB1.2.1 0x82138DE0 PC1.2 0x004204C0 PC1.1 0x0041ECB0 PC1.0 0x0041EE20 XB1.0 ?.
    void SetMerchantContainer(TESObjectREFR* apRef);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420280 XB1.2.1 0x82138860 PC1.2 0x004200A0 PC1.1 0x0041E8B0 PC1.0 0x0041EA20 XB1.0 ?.
    void SetEnableStateParent(TESObjectREFR* apParent);
    // FUNCTION PC1.2.1 0x00422EE0 XB1.2.1 ? PC1.2 0x00422CF0 PC1.1 0x0041FC00 PC1.0 0x0041FD70 XB1.0 ?.
    ExtraDataList();
    // Removes the entries that take part in comparisons, deleting them when asked.
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E3D0 XB1.2.1 0x82133578 PC1.2 0x0041E1F0 PC1.1 0x0041CD80 PC1.0 0x0041CEF0 XB1.0 ?.
    void RemoveAllCopyableExtra(bool free);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E4D0 XB1.2.1 0x82133D10 PC1.2 0x0041E2F0 PC1.1 0x0041CE70 PC1.0 0x0041CFE0 XB1.0 ?.
    bool CompareListForContainer(ExtraDataList* other);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E860 XB1.2.1 ? PC1.2 0x0041E680 PC1.1 0x0041D200 PC1.0 0x0041D370 XB1.0 ?.
    SInt16 GetCount();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004238A0 XB1.2.1 0x821360A8 PC1.2 0x004236B0 PC1.1 0x00420620 PC1.0 0x00420790 XB1.0 ?.
    void SetCount(SInt16 count);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FF80 XB1.2.1 ? PC1.2 0x0041FDA0 PC1.1 0x0041E650 PC1.0 0x0041E7C0 XB1.0 ?.
    TESObjectCELL* GetPersistentCell();
    // Sets the cell of the 0x11 entry, adding or removing it.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004247B0 XB1.2.1 0x82138318 PC1.2 0x004245C0 PC1.1 0x00421410 PC1.0 0x00421580 XB1.0 ?.
    void SetPersistentCell(TESObjectCELL* cell);
    // Region list of ExtraCellRegionList.
    // Music type override.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F9C0 XB1.2.1 ? PC1.2 0x0041F7E0 PC1.1 0x0041E110 PC1.0 0x0041E280 XB1.0 ?.
    CELL_MUSIC_TYPE GetMusicType();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F9B0 XB1.2.1 ? PC1.2 0x0041F7D0 PC1.1 0x0041E100 PC1.0 0x0041E270 XB1.0 ?.
    TESRegionList* GetRegionList();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004241E0 XB1.2.1 0x821373F0 PC1.2 0x00423FF0 PC1.1 0x00420FF0 PC1.0 0x00421160 XB1.0 ?.
    void SetRegionList(TESRegionList* apList);
    // Returns the Havok world of the 0x02 entry.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00424180 XB1.2.1 0x821FF3F8 PC1.2 0x00423F90 PC1.1 0x00420E80 PC1.0 0x00420FF0 XB1.0 ?.
    bhkWorld* GetBHKWorld();
    // Sets the Havok world of the 0x02 entry, or removes the entry when null.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004240C0 XB1.2.1 0x82137338 PC1.2 0x00423ED0 PC1.1 0x00420DC0 PC1.0 0x00420F30 XB1.0 ?.
    void SetBHKWorld(bhkWorld* apWorld);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F890 XB1.2.1 ? PC1.2 0x0041F6B0 PC1.1 0x00420EE0 PC1.0 0x00421050 XB1.0 ?.
    void SetCellMopp(class CellMopp* apMopp);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F950 XB1.2.1 ? PC1.2 0x0041F770 PC1.1 0x00420F90 PC1.0 0x00421100 XB1.0 ?.
    class CellMopp* GetCellMopp();
    // Parent of ExtraEnableStateParent.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004203C0 XB1.2.1 0x821389F8 PC1.2 0x004201E0 PC1.1 0x0041E9F0 PC1.0 0x0041EB60 XB1.0 ?.
    TESObjectREFR* GetItemDropper();
    // Removes a child from ExtraEnableStateChildren.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00424C00 XB1.2.1 0x82138BD8 PC1.2 0x00424A10 PC1.1 0x004217A0 PC1.0 0x00421910 XB1.0 ?.
    void RemoveDroppedItem(TESObjectREFR* child);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00424B10 XB1.2.1 ? PC1.2 0x00424920 PC1.1 0x00421750 PC1.0 0x004218C0 XB1.0 ?.
    void RemoveEnableStateChild(TESObjectREFR* ref);
    // Sets the horse reference entry.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420860 XB1.2.1 0x82138F60 PC1.2 0x00420680 PC1.1 0x0041EE50 PC1.0 0x0041EFC0 XB1.0 ?.
    void SetTravelHorse(TESObjectREFR* apRef);
    // Script and event list of ExtraScript. Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E900 XB1.2.1 ? PC1.2 0x0041E720 PC1.1 0x0041D2A0 PC1.0 0x0041D410 XB1.0 ?.
    Script* GetScript();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveGhost();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveInvestmentGold();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemovePersuasionPercentageExtra();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveScript();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E920 XB1.2.1 ? PC1.2 0x0041E740 PC1.1 0x0041D2C0 PC1.0 0x0041D430 XB1.0 ?.
    ScriptLocals* GetScriptLocals();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F090 XB1.2.1 0x821364C0 PC1.2 0x0041EEB0 PC1.1 0x0041D940 PC1.0 0x0041DAB0 XB1.0 ?.
    void SetScript(Script* script);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F130 XB1.2.1 ? PC1.2 0x0041EF50 PC1.1 0x0041D9D0 PC1.0 0x0041DB40 XB1.0 ?.
    void SetScriptLocals(ScriptLocals* scriptLocals);
    // Stores package data in the list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004268B0 XB1.2.1 0x82137A20 PC1.2 0x004266C0 PC1.1 0x00424110 PC1.0 0x00424210 XB1.0 ?.
    void SetPackageExtra(TESPackage* package, SInt32 index, TESObjectREFR* target, bool complete, bool activate);
    // Read the package data stored by SetPackageExtra.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FB20 XB1.2.1 ? PC1.2 0x0041F940 PC1.1 0x0041E210 PC1.0 0x0041E380 XB1.0 ?.
    TESPackage* GetPackageExtra();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FC70 XB1.2.1 ? PC1.2 0x0041FA90 PC1.1 0x0041E350 PC1.0 0x0041E4C0 XB1.0 ?.
    TrespassPackage* GetTrespassPackage();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FB40 XB1.2.1 ? PC1.2 0x0041F960 PC1.1 0x0041E230 PC1.0 0x0041E3A0 XB1.0 ?.
    SInt32 GetPackageExtraIndex();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FB60 XB1.2.1 ? PC1.2 0x0041F980 PC1.1 0x0041E250 PC1.0 0x0041E3C0 XB1.0 ?.
    TESObjectREFR* GetPackageExtraTarget();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FB80 XB1.2.1 ? PC1.2 0x0041F9A0 PC1.1 0x0041E270 PC1.0 0x0041E3E0 XB1.0 ?.
    bool GetPackageExtraComplete();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FBA0 XB1.2.1 ? PC1.2 0x0041F9C0 PC1.1 0x0041E290 PC1.0 0x0041E400 XB1.0 ?.
    bool GetPackageExtraActivate();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004246D0 XB1.2.1 ? PC1.2 0x004244E0 PC1.1 0x00421340 PC1.0 0x004214B0 XB1.0 ?.
    void RemovePackageExtra();
    // Copies the extra data of another list.
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00428920 XB1.2.1 0x82133388 PC1.2 0x00428730 PC1.1 0x00426BF0 PC1.0 0x00426CE0 XB1.0 ?.
    void CopyList(ExtraDataList* other);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004282A0 XB1.2.1 0x82132A80 PC1.2 0x004280B0 PC1.1 0x00426260 PC1.0 0x00426350 XB1.0 ?.
    void AddExtraCopy(BSExtraData* apCopy);
    // Sets the type 0x13 byte.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00423DA0 XB1.2.1 0x82137040 PC1.2 0x00423BB0 PC1.1 0x00420AB0 PC1.0 0x00420C20 XB1.0 ?.
    void SetActionFlag(OBJECT_ACTION aeType);
    // Sets the type 0x55 byte.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00422BA0 XB1.2.1 0x8213E6E0 PC1.2 0x004229C0 PC1.1 0x0041F920 PC1.0 0x0041FA90 XB1.0 ?.
    void SetQuickKey(char value);
    // Adds the type 0x50 flag.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F2F0 XB1.2.1 0x82136970 PC1.2 0x0041F110 PC1.1 0x0041DB80 PC1.0 0x0041DCF0 XB1.0 ?.
    void AddBoundArmor();
    // Sets the type 0x36 second value.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FF40 XB1.2.1 ? PC1.2 0x0041FD60 PC1.1 0x0041E610 PC1.0 0x0041E780 XB1.0 ?.
    void SetLevelItemExtraFlag(bool bflag);
    // Sets the charge (0x2E).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041EE90 XB1.2.1 0x82136220 PC1.2 0x0041ECB0 PC1.1 0x0041D770 PC1.0 0x0041D8E0 XB1.0 ?.
    void SetCharge(float charge);
    // Sets the soul (0x2F).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041EF30 XB1.2.1 0x821362C0 PC1.2 0x0041ED50 PC1.1 0x0041D800 PC1.0 0x0041D970 XB1.0 ?.
    void SetSoul(SOUL_LEVEL soul);
    // Sets the type 0x37 float.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00423A30 XB1.2.1 0x82136560 PC1.2 0x00423840 PC1.1 0x00420790 PC1.0 0x00420900 XB1.0 ?.
    void SetScale(float afScale);
    // Sets the lock data (0x31).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041EAF0 XB1.2.1 0x82135A00 PC1.2 0x0041E910 PC1.1 0x0041D420 PC1.0 0x0041D590 XB1.0 ?.
    ExtraLock* SetLockPtr(REFR_LOCK* lock);
    // Sets the map marker data (0x33).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00423590 XB1.2.1 0x82135B98 PC1.2 0x004233A0 PC1.1 0x00420340 PC1.0 0x004204B0 XB1.0 ?.
    class ExtraMapMarker* SetMapMarkerPtr(MapMarkerData* apMapData);
    // Sets the package start location (0x1E).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F4C0 XB1.2.1 0x82136C70 PC1.2 0x0041F2E0 PC1.1 0x0041DD30 PC1.0 0x0041DEA0 XB1.0 ?.
    void SetPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apIntCell, const NiPoint3& aPt, float afzrotation);
    // Sets the type 0x18 data.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420100 XB1.2.1 0x82138660 PC1.2 0x0041FF20 PC1.1 0x0041E710 PC1.0 0x0041E880 XB1.0 ?.
    void SetDistantDataNormal(const NiPoint3& aNormal);
    // Adds an item to the type 0x23 list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00424C50 XB1.2.1 0x821394C8 PC1.2 0x00424A60 PC1.1 0x00424420 PC1.0 0x00424520 XB1.0 ?.
    void AddFollower(Actor* apActor);
    // Sets the poison (0x48).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041EFD0 XB1.2.1 0x82136360 PC1.2 0x0041EDF0 PC1.1 0x0041D890 PC1.0 0x0041DA00 XB1.0 ?.
    void SetPoison(AlchemyItem* poison);
    // Sets or removes the sound (0x5B).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00423B10 XB1.2.1 0x82136628 PC1.2 0x00423920 PC1.1 0x00420850 PC1.0 0x004209C0 XB1.0 ?.
    void SetSound(TESGameSoundHandle* afSound);
    // Replaces the animation data (0x15), deleting the old one.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E9C0 XB1.2.1 0x82135A00 PC1.2 0x0041E7E0 PC1.1 0x004201E0 PC1.0 0x00420350 XB1.0 ?.
    class ExtraAnim* SetAnimPtr(Animation* apAnim);
    // Resets the attached animation buffer of the saved movement data (0x4B).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004212F0 XB1.2.1 0x82139E48 PC1.2 0x00421110 PC1.1 0x0041F840 PC1.0 0x0041F9B0 XB1.0 ?.
    void ClearSavedMovementDataAttachedAnimation();
    // Sets the cell water type (0x05).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004204E0 XB1.2.1 0x82138C60 PC1.2 0x00420300 PC1.1 0x0041EB10 PC1.0 0x0041EC80 XB1.0 ?.
    void SetWaterType(TESWaterForm* apWater);
    // Sets the type 0x0B byte.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004242C0 XB1.2.1 0x821374D8 PC1.2 0x004240D0 PC1.1 0x004210B0 PC1.0 0x00421220 XB1.0 ?.
    void SetMusicType(CELL_MUSIC_TYPE aeType);
    // Sets the type 0x20 data.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FBC0 XB1.2.1 0x82137B68 PC1.2 0x0041F9E0 PC1.1 0x0041E2B0 PC1.0 0x0041E420 XB1.0 ?.
    void SetTrespassPackageExtra(TrespassPackage* apPack);
    // Adds an entry to the type 0x21 list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FFC0 XB1.2.1 0x821385C8 PC1.2 0x0041FDE0 PC1.1 0x0041E690 PC1.0 0x0041E800 XB1.0 ?.
    void SetRunOnceExtraPackage(TESPackage* apPack, char acDay);
    // Whether a package is in the type 0x21 list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004200C0 XB1.2.1 ? PC1.2 0x0041FEE0 PC1.1 0x00421710 PC1.0 0x00421880 XB1.0 ?.
    bool IsInRunOnceDayPackageList(TESPackage* apPackage);
    // Sets the type 0x26 data.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E710 XB1.2.1 0x821356E8 PC1.2 0x0041E530 PC1.1 0x0041D0A0 PC1.0 0x0041D210 XB1.0 ?.
    void SetOriginalReferenceExtra(TESObjectREFR* apRef);
    // Sets the enable state parent flags.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00420380 XB1.2.1 ? PC1.2 0x004201A0 PC1.1 0x0041E9B0 PC1.0 0x0041EB20 XB1.0 ?.
    void SetEnableStateParentFlags(UInt8 acFlags);
    // Sets the XMarker target (0x4D).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420D40 XB1.2.1 0x82139408 PC1.2 0x00420B60 PC1.1 0x0041F2F0 PC1.0 0x0041F460 XB1.0 ?.
    void SetXTarget(TESObjectREFR* apTarget);
    // Sets the type 0x24 data.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420780 XB1.2.1 0x82138EA0 PC1.2 0x004205A0 PC1.1 0x0041ED80 PC1.0 0x0041EEF0 XB1.0 ?.
    void SetLevCreaModifier(SInt32 aiVal);
    // Adds the type 0x47 flag.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F370 XB1.2.1 0x82136A08 PC1.2 0x0041F190 PC1.1 0x0041DC00 PC1.0 0x0041DD70 XB1.0 ?.
    void SetCanNotWear(bool value);
    // Removes the type 0x47 flag.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F6D0 XB1.2.1 ? PC1.2 0x0041F4F0 PC1.1 0x0041DF20 PC1.0 0x0041E090 XB1.0 ?.
    void RemoveCannotWearExtra();
    // Clears the value of the type 0x12 entry.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F670 XB1.2.1 ? PC1.2 0x0041F490 PC1.1 0x0041DED0 PC1.0 0x0041E040 XB1.0 ?.
    void ClearScriptLocals();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F650 XB1.2.1 ? PC1.2 0x0041F470 PC1.1 0x0041DEB0 PC1.0 0x0041E020 XB1.0 ?.
    void RemoveSoul();
    // Returns the light data of the ExtraLight (0x30) entry.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E650 XB1.2.1 ? PC1.2 0x0041E470 PC1.1 0x0041CFE0 PC1.0 0x0041D150 XB1.0 ?.
    REFR_LIGHT* GetLight();
    // Returns the data of the ExtraContainerChanges (0x1A) entry.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E6F0 XB1.2.1 ? PC1.2 0x0041E510 PC1.1 0x0041D080 PC1.0 0x0041D1F0 XB1.0 ?.
    InventoryChanges* GetContainerChanges();
    // Tests bit 7 of the flags at 0x10.
    // Tests action flags of the ExtraAction entry (1 when there is none). Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F830 XB1.2.1 0x82136FE8 PC1.2 0x0041F650 PC1.1 0x0041E0A0 PC1.0 0x0041E210 XB1.0 ?.
    bool GetAction(OBJECT_ACTION aeAction);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041DF40 XB1.2.1 ? PC1.2 0x0041DD60 PC1.1 0x0041D360 PC1.0 0x0041D4D0 XB1.0 ?.
    bool GetLeveledCreature();
    // Returns the 0x51 entry.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00420FC0 XB1.2.1 ? PC1.2 0x00420DE0 PC1.1 0x0041F540 PC1.0 0x0041F6B0 XB1.0 ?.
    ExtraRefractionProperty* GetRefractionPropertyExtra();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00421340 XB1.2.1 0x82139ED8 PC1.2 0x00421160 PC1.1 0x00421B30 PC1.0 0x00421CA0 XB1.0 ?.
    UInt16 GetSaveSize(UInt32 aiFlags, TESObjectREFR* apRef);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00421A00 XB1.2.1 0x8213A870 PC1.2 0x00421820 PC1.1 0x00422110 PC1.0 0x00422270 XB1.0 ?.
    void SaveGame(UInt32 aiFlags, TESObjectREFR* apRef);
    // Reads the extra data saved by SaveGame. Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00425900 XB1.2.1 ? PC1.2 0x00425710 PC1.1 0x004234B0 PC1.0 0x00423600 XB1.0 ?.
    void RemoveAllSaveableData(UInt32 mask, TESObjectREFR* ref);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00426A90 XB1.2.1 0x8213BBF8 PC1.2 0x004268A0 PC1.1 0x004244C0 PC1.0 0x004245C0 XB1.0 ?.
    void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags, TESObjectREFR* apRef);
    // Setters used by LoadGame. Names unknown.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F420 XB1.2.1 0x82136AF8 PC1.2 0x0041F240 PC1.1 0x0041DCA0 PC1.0 0x0041DE10 XB1.0 ?.
    void SetInvestmentGold(UInt32 value);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E980 XB1.2.1 ? PC1.2 0x0041E7A0 PC1.1 0x0041D370 PC1.0 0x0041D4E0 XB1.0 ?.
    SInt32 GetInvestmentGold();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420920 XB1.2.1 0x82139020 PC1.2 0x00420740 PC1.1 0x0041EF00 PC1.0 0x0041F070 XB1.0 ?.
    void SetNoRumors(bool abVal);
    // Removes the no-rumors extra data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004209C0 XB1.2.1 ? PC1.2 0x004207E0 PC1.1 0x0041EF90 PC1.0 0x0041F100 XB1.0 ?.
    void ClearRumorsExtra();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004209D0 XB1.2.1 0x821390C0 PC1.2 0x004207F0 PC1.1 0x0041EFB0 PC1.0 0x0041F120 XB1.0 ?.
    void SetLeveledCreature(bool value);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00421000 XB1.2.1 0x82139970 PC1.2 0x00420E20 PC1.1 0x0041F580 PC1.0 0x0041F6F0 XB1.0 ?.
    void SetSavedAnimation(void* data);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004210E0 XB1.2.1 0x82139A50 PC1.2 0x00420F00 PC1.1 0x0041F650 PC1.0 0x0041F7C0 XB1.0 ?.
    void SetSavedAttachedAnimation(void* apBuffer);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004211E0 XB1.2.1 0x82139B30 PC1.2 0x00421000 PC1.1 0x0041F740 PC1.0 0x0041F8B0 XB1.0 ?.
    void SetSavedHavokData(void* apBuffer);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00422C70 XB1.2.1 0x8213E7E0 PC1.2 0x00422A90 PC1.1 0x0041F9E0 PC1.0 0x0041FB50 XB1.0 ?.
    void SetInfoGeneralTopic(MenuTopic* data);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00422D20 XB1.2.1 0x8213E888 PC1.2 0x00422B40 PC1.1 0x0041FA80 PC1.0 0x0041FBF0 XB1.0 ?.
    void SetHaggleAmount(float value);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool LoadLeveledRegionListChunk(TESFile* apFile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveStartingWorldOrCell();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00423C90 XB1.2.1 0x82136ED8 PC1.2 0x00423AA0 PC1.1 0x004209B0 PC1.0 0x00420B20 XB1.0 ?.
    void SetStartingWorldOrCell(TESForm* form);
    // Stores the worldspace, or the interior cell, a reference is saved in.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00423D30 XB1.2.1 0x82136F78 PC1.2 0x00423B40 PC1.1 0x00420A50 PC1.0 0x00420BC0 XB1.0 ?.
    void SetStartingWorldOrCellForRef(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00424B60 XB1.2.1 0x82138B00 PC1.2 0x00424970 PC1.1 0x00424380 PC1.0 0x00424480 XB1.0 ?.
    void AddDroppedItem(TESObjectREFR* apItem);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00420FF0 XB1.2.1 ? PC1.2 0x00420E10 PC1.1 0x0041F570 PC1.0 0x0041F6E0 XB1.0 ?.
    void RemoveLastFinishedSequence();
    // Sets the open/close state of a door.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00424DE0 XB1.2.1 0x82139888 PC1.2 0x00424BF0 PC1.1 0x004218D0 PC1.0 0x00421A40 XB1.0 ?.
    void SetLastFinishedSequence(const char* state);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E880 XB1.2.1 ? PC1.2 0x0041E6A0 PC1.1 0x0041D220 PC1.0 0x0041D390 XB1.0 ?.
    float GetTimeLeft();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041EDF0 XB1.2.1 0x82136180 PC1.2 0x0041EC10 PC1.1 0x0041D6E0 PC1.0 0x0041D850 XB1.0 ?.
    void SetTimeLeft(float time);
    // Sets the uses count, adding an ExtraUses (0x2C) when missing.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041ED50 XB1.2.1 0x82136008 PC1.2 0x0041EB70 PC1.1 0x0041D650 PC1.0 0x0041D7C0 XB1.0 ?.
    void SetUses(UInt8 uses);
    // Sets the container changes (0x1A); null is ignored.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041EC10 XB1.2.1 ? PC1.2 0x0041EA30 PC1.1 0x0041D530 PC1.0 0x0041D6A0 XB1.0 ?.
    void SetContainerChanges(InventoryChanges* changes);
    // Sets the health, adding an ExtraHealth (0x2B) when missing.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041ECB0 XB1.2.1 0x82135F68 PC1.2 0x0041EAD0 PC1.1 0x0041D5C0 PC1.0 0x0041D730 XB1.0 ?.
    void SetHealth(float health);
    // Adds or removes the ExtraGhost (0x25) entry.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F150 XB1.2.1 0x821366E8 PC1.2 0x0041EF70 PC1.1 0x0041D9F0 PC1.0 0x0041DB60 XB1.0 ?.
    void SetGhost(bool ghost);
    // Sets the leveled item source (0x36).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FE90 XB1.2.1 0x82138270 PC1.2 0x0041FCB0 PC1.1 0x0041E570 PC1.0 0x0041E6E0 XB1.0 ?.
    void SetLevelItemExtra(SInt32 aiIndex);
    // Copies the entries a container stack keeps.
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00428A60 XB1.2.1 0x821338F0 PC1.2 0x00428870 PC1.1 0x00426D30 PC1.0 0x00426E20 XB1.0 ?.
    void DuplicateExtraListForContainer(ExtraDataList* other);
    // True when the list holds a type-0x27 extra and otherwise only container-default types.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FCB0 XB1.2.1 0x82137DD8 PC1.2 0x0041FAD0 PC1.1 0x0041E390 PC1.0 0x0041E500 XB1.0 ?.
    bool HasOnlyOwnershipNonDefault();
    // Sets the cell 3D root, removing the extra when cleared.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00423F00 XB1.2.1 0x82137188 PC1.2 0x00423D10 PC1.1 0x00420C20 PC1.0 0x00420D90 XB1.0 ?.
    void SetCell3D(NiNode* node);
    // True when every extra is a container-default type; allowType1B also accepts type 0x1B.
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FD70 XB1.2.1 0x82137F90 PC1.2 0x0041FB90 PC1.1 0x0041E450 PC1.0 0x0041E5C0 XB1.0 ?.
    bool IsExtraDefaultforContainer(bool allowType1B);
    // Copies the container-relevant extras of another list, moving them out of it unless keep.
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00428970 XB1.2.1 0x821336F0 PC1.2 0x00428780 PC1.1 0x00426C40 PC1.0 0x00426D30 XB1.0 ?.
    void CopyListForContainer(ExtraDataList* other, bool keep);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00428B10 XB1.2.1 0x82133A80 PC1.2 0x00428920 PC1.1 0x00426DE0 PC1.0 0x00426ED0 XB1.0 ?.
    void CopyListForReference(ExtraDataList* other, bool move);
    // Sets the cell climate extra, removing it when null.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00424380 XB1.2.1 0x821375A0 PC1.2 0x00424190 PC1.1 0x00421160 PC1.0 0x004212D0 XB1.0 ?.
    void SetClimate(TESClimate* climate);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041DF10 XB1.2.1 0x821357C8 PC1.2 0x0041DD30 PC1.1 0x0041D330 PC1.0 0x0041D4A0 XB1.0 ?.
    bool GetWorn(bool left);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F6A0 XB1.2.1 ? PC1.2 0x0041F4C0 PC1.1 0x0041DF00 PC1.0 0x0041E070 XB1.0 ?.
    void RemoveWorn(bool left);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F200 XB1.2.1 0x821367D8 PC1.2 0x0041F020 PC1.1 0x0041DA90 PC1.0 0x0041DC00 XB1.0 ?.
    void SetWorn(bool worn, bool left);
    // Updates the 0x3D entry.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004269E0 XB1.2.1 0x82137CE0 PC1.2 0x004267F0 PC1.1 0x00424230 PC1.0 0x00424330 XB1.0 ?.
    void AddtoCrimeGold(float value);
    // Returns the data of the 0x49 entry.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E670 XB1.2.1 ? PC1.2 0x0041E490 PC1.1 0x0041D000 PC1.0 0x0041D170 XB1.0 ?.
    REFR_LIGHT* GetSpellEffectLight();
    // Sets the light data of the 0x49 entry, adding the entry if needed.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004267B0 XB1.2.1 0x82135930 PC1.2 0x004265C0 PC1.1 0x00424040 PC1.0 0x00424140 XB1.0 ?.
    class ExtraLight* SetSpellEffectLightPtr(REFR_LIGHT* apLight);
    // Data of extra types 0x10 and 0x09. Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420A70 XB1.2.1 ? PC1.2 0x00420890 PC1.1 0x0041F040 PC1.0 0x0041F1B0 XB1.0 ?.
    UInt32 GetDetachTime();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420B50 XB1.2.1 ? PC1.2 0x00420970 PC1.1 0x0041F110 PC1.0 0x0041F280 XB1.0 ?.
    SeenData* GetSeenData();
    // Returns the starting rotation / position of a reference, from its
    // ExtraStartingPosition. Names unknown.
    // ExtraStartingPosition, created from the reference if missing.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0041EA70 XB1.2.1 0x82135860 PC1.2 0x0041E890 PC1.1 0x0041D3B0 PC1.0 0x0041D520 XB1.0 ?.
    ExtraStartingPosition* SetStartingPositionPtr(TESObjectREFR* ref);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F6F0 XB1.2.1 ? PC1.2 0x0041F510 PC1.1 0x0041DF40 PC1.0 0x0041E0B0 XB1.0 ?.
    NiPoint3 GetStartingAngle(TESObjectREFR* ref);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F730 XB1.2.1 ? PC1.2 0x0041F550 PC1.1 0x0041DF80 PC1.0 0x0041E0F0 XB1.0 ?.
    NiPoint3 GetStartingLocation(TESObjectREFR* ref);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E630 XB1.2.1 ? PC1.2 0x0041E450 PC1.1 0x0041CFC0 PC1.0 0x0041D130 XB1.0 ?.
    Animation* GetAnimation();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F590 XB1.2.1 ? PC1.2 0x0041F3B0 PC1.1 0x0041DDF0 PC1.0 0x0041DF60 XB1.0 ?.
    void RemoveAnimPtr();
    // Returns the float of the 0x3D entry, 0 without one.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041FC90 XB1.2.1 ? PC1.2 0x0041FAB0 PC1.1 0x0041E370 PC1.0 0x0041E4E0 XB1.0 ?.
    float GetCrimeGold();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004246F0 XB1.2.1 0x82137C20 PC1.2 0x00424500 PC1.1 0x00421360 PC1.0 0x004214D0 XB1.0 ?.
    void RemoveTrespassPackage();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00425650 XB1.2.1 0x8213E300 PC1.2 0x00425460 PC1.1 0x00423200 PC1.0 0x00423350 XB1.0 ?.
    void Revert(UInt32 mask, TESObjectREFR* ref);
    // Remove the extra data cleared by a save mask. Names unknown.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420B70 XB1.2.1 0x82139260 PC1.2 0x00420990 PC1.1 0x0041F130 PC1.0 0x0041F2A0 XB1.0 ?.
    void SetSeenData(SeenData* seen);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420A90 XB1.2.1 0x821391A0 PC1.2 0x004208B0 PC1.1 0x0041F060 PC1.0 0x0041F1D0 XB1.0 ?.
    void SetDetachTime(UInt32 time);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420260 XB1.2.1 ? PC1.2 0x00420080 PC1.1 0x0041E890 PC1.0 0x0041EA00 XB1.0 ?.
    TESObjectREFR* GetEnableStateParent();
    // Linked references held by extra data types 0x43, 0x4A and 0x4E. Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004205A0 XB1.2.1 ? PC1.2 0x004203C0 PC1.1 0x0041EBC0 PC1.0 0x0041ED30 XB1.0 ?.
    TESObjectREFR* GetRandomTeleportMarker();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00422D10 XB1.2.1 ? PC1.2 0x00422B30 PC1.1 0x0041FA70 PC1.0 0x0041FBE0 XB1.0 ?.
    void RemoveInfoGeneral();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420050 XB1.2.1 ? PC1.2 0x0041FE70 PC1.1 0x004216A0 PC1.0 0x00421810 XB1.0 ?.
    void CheckRemoveRunOnceDayPackage(char acday);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420680 XB1.2.1 ? PC1.2 0x004204A0 PC1.1 0x0041EC90 PC1.0 0x0041EE00 XB1.0 ?.
    TESObjectREFR* GetMerchantContainer();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420840 XB1.2.1 ? PC1.2 0x00420660 PC1.1 0x0041EE30 PC1.0 0x0041EFA0 XB1.0 ?.
    TESObjectREFR* GetTravelHorse();
    // Returns the ExtraTeleport data.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E6B0 XB1.2.1 ? PC1.2 0x0041E4D0 PC1.1 0x0041D040 PC1.0 0x0041D1B0 XB1.0 ?.
    DoorTeleportData* GetTeleport();
    // Sets the ExtraTeleport data.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004234D0 XB1.2.1 0x82135AB0 PC1.2 0x004232E0 PC1.1 0x00420290 PC1.0 0x00420400 XB1.0 ?.
    ExtraTeleport* SetTeleportPtr(DoorTeleportData* data);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00424E60 XB1.2.1 0x82139C10 PC1.2 0x00424C70 PC1.1 0x00421950 PC1.0 0x00421AC0 XB1.0 ?.
    void RestoreSavedAnimationData(TESObjectREFR* ref);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00424F90 XB1.2.1 0x82139D70 PC1.2 0x00424DA0 PC1.1 0x00421A80 PC1.0 0x00421BF0 XB1.0 ?.
    void RestoreSavedHavokData(TESObjectREFR* ref);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041E690 XB1.2.1 ? PC1.2 0x0041E4B0 PC1.1 0x0041D020 PC1.0 0x0041D190 XB1.0 ?.
    REFR_LOCK* GetLock();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F5D0 XB1.2.1 ? PC1.2 0x0041F3F0 PC1.1 0x0041DE30 PC1.0 0x0041DFA0 XB1.0 ?.
    void RemoveLockPtr();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F5E0 XB1.2.1 ? PC1.2 0x0041F400 PC1.1 0x0041DE40 PC1.0 0x0041DFB0 XB1.0 ?.
    void RemoveTeleportPtr();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00422B10 XB1.2.1 0x8213E208 PC1.2 0x00422930 PC1.1 0x0041F890 PC1.0 0x0041FA00 XB1.0 ?.
    void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, TESObjectREFR* apRef);
    // References whose enable state follows this one.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004203A0 XB1.2.1 ? PC1.2 0x004201C0 PC1.1 0x0041E9D0 PC1.0 0x0041EB40 XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* GetEnableStateChildren();
    // Whether the enable state is the opposite of the parent.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420340 XB1.2.1 ? PC1.2 0x00420160 PC1.1 0x0041E960 PC1.0 0x0041EAD0 XB1.0 ?.
    bool IsEnableStateInverse();
    // The original passes the flag as a one-byte struct by value.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420360 XB1.2.1 ? PC1.2 0x00420180 PC1.1 0x0041E980 PC1.0 0x0041EAF0 XB1.0 ?.
    void SetEnableStateInverse(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F5F0 XB1.2.1 ? PC1.2 0x0041F410 PC1.1 0x0041DE50 PC1.0 0x0041DFC0 XB1.0 ?.
    void RemoveContainerChanges();
    // References dropped from the container (extra data 0x42).
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00420480 XB1.2.1 ? PC1.2 0x004202A0 PC1.1 0x0041EAB0 PC1.0 0x0041EC20 XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* GetDroppedItemList();
    // Sets the container a reference was dropped from (extra data 0x41).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004203E0 XB1.2.1 0x82138A50 PC1.2 0x00420200 PC1.1 0x0041EA10 PC1.0 0x0041EB80 XB1.0 ?.
    void SetItemDropper(TESObjectREFR* ref);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00425040 XB1.2.1 0x8213D960 PC1.2 0x00424E50 PC1.1 0x00425C10 PC1.0 0x00425D00 XB1.0 ?.
    void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, TESObjectREFR* apRef, TESForm* apBaseObject);
    // Sets the transparency extra data.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00424D30 XB1.2.1 0x821397A0 PC1.2 0x00424B40 PC1.1 0x00421820 PC1.0 0x00421990 XB1.0 ?.
    void SetRefractionPropertyExtra(bool on, float alpha);
    // Store a reference's starting position and rotation. Names unknown.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F7B0 XB1.2.1 0x82136E60 PC1.2 0x0041F5D0 PC1.1 0x0041E010 PC1.0 0x0041E180 XB1.0 ?.
    NiPoint3 SetStartingLocation(TESObjectREFR* ref, NiPoint3 pos);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041F770 XB1.2.1 0x82136DE8 PC1.2 0x0041F590 PC1.1 0x0041DFC0 PC1.0 0x0041E130 XB1.0 ?.
    NiPoint3 SetStartingAngle(TESObjectREFR* ref, NiPoint3 rot);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00423970 XB1.2.1 0x82136400 PC1.2 0x00423780 PC1.1 0x004206E0 PC1.0 0x00420850 XB1.0 ?.
    void SetHeadTrackTargetExtra(TESObjectREFR* apRef);
    // Removes and frees the extra data of a cell that is not kept while it is
    // unloaded.
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0041E450 XB1.2.1 0x82133620 PC1.2 0x0041E270 PC1.1 0x0041CDF0 PC1.0 0x0041CF60 XB1.0 ?.
    void RemoveNonPersistentCellData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00423FF0 XB1.2.1 0x82137268 PC1.2 0x00423E00 PC1.1 0x00420D00 PC1.0 0x00420E70 XB1.0 ?.
    void SetWaterHeight(float afWaterHeight);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004201A0 XB1.2.1 0x82138738 PC1.2 0x0041FFC0 PC1.1 0x0041E7B0 PC1.0 0x0041E920 XB1.0 ?.
    void SetOblivionEntry(TESObjectREFR* apActor, TESObjectREFR* apGate);
    // Resolves the form IDs held by the extra data after loading.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00426270 XB1.2.1 0x82135260 PC1.2 0x00426080 PC1.1 0x00426F90 PC1.0 0x00427080 XB1.0 ?.
    void InitItem(TESForm* apOwner);
    // Sets the reference of the 0x13 entry, adding or removing the entry.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00423EB0 XB1.2.1 ? PC1.2 0x00423CC0 PC1.1 0x00420BD0 PC1.0 0x00420D40 XB1.0 ?.
    void SetActionRef(TESObjectREFR* apRefIn);
    // Sets the object held by the 0x19 entry.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00424970 XB1.2.1 0x821384D0 PC1.2 0x00424780 PC1.1 0x004215B0 PC1.0 0x00421720 XB1.0 ?.
    void SetRagDollDataFromCopy(RagDollData* apRagData);
};

#endif

#ifndef GAMEBRYO_BSEXTRADATA_H
#define GAMEBRYO_BSEXTRADATA_H

// Type location src: OR PDB.
// CLASS BSExtraData. Name src: EXE
class BSExtraData
{
    friend class BaseExtraList;
    friend class ExtraDataList;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSExtraData() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSExtraData(UInt8 type) : cEtype(type), pNext(0) {}
    // FUNCTION PC1.2.1 0x0041D7E0 XB1.2.1 ? PC1.2 0x0041D600 PC1.1 0x00429200 PC1.0 0x00427CB0 XB1.0 ?.
    virtual ~BSExtraData() {}
    // Returns true when no peer is supplied or the extra-data type differs.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041DF70 XB1.2.1 0x821322C8 PC1.2 0x0041DD90 PC1.1 0x0041C8B0 PC1.0 0x0041CA20 XB1.0 ?.
    virtual bool Compare(BSExtraData* apCompare);

protected:
    UInt8 cEtype;                     // 04. Name src: OR PDB
public:
    UInt8 pad05[3];  // Name src: inferred
protected:
    BSExtraData* pNext;                  // 08. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSExtraData* GetNext() { return this->pNext; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetExtraType() { return cEtype; }
};

#include "TESShared/BSString.h"

// Type location src: FNV PDB.
// CLASS ExtraEditorID. Name src: EXE
class ExtraEditorID : public BSExtraData
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00424510 XB1.2.1 ? PC1.2 0x00424320 PC1.1 0x004275B0 PC1.0 0x004276A0 XB1.0 ?.
    ExtraEditorID(const char* apEditorID);

    BSStringT<char> cEditorID; // 0C. Name src: OR PDB
};

#endif

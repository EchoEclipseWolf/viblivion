// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TeleportData.h).
#ifndef GAME_DOORTELEPORTDATA_H
#define GAME_DOORTELEPORTDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Types.h"

class TESObjectREFR;
class TESForm;
class TESFile;
class TESObjectCELL;
class TESWorldSpace;

// Destination of a load door, held by ExtraTeleport.
// Type location src: OR PDB.
// CLASS DoorTeleportData. Name src: OR PDB
class DoorTeleportData
{
public:
    // Resolves the saved door form ID to the reference.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B550 XB1.2.1 ? PC1.2 0x0042B360 PC1.1 0x0042A080 PC1.0 0x0042A180 XB1.0 ?.
    void InitLoadGame();
    // Reads the data from the save game.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B500 XB1.2.1 ? PC1.2 0x0042B310 PC1.1 0x0042A030 PC1.0 0x0042A130 XB1.0 ?.
    void LoadGame();
    // FUNCTION PC1.2.1 0x0042B590 XB1.2.1 ? PC1.2 0x0042B3A0 PC1.1 0x00429BA0 PC1.0 0x00429C90 XB1.0 ?.
    DoorTeleportData();
    // FUNCTION PC1.2.1 0x007C88A0 XB1.2.1 ? PC1.2 0x00532A10 PC1.1 0x005174E0 PC1.0 0x0071AF20 XB1.0 ?.
    ~DoorTeleportData();
    // Registers the linked load door.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B580 XB1.2.1 ? PC1.2 0x0042B390 PC1.1 0x0042A0B0 PC1.0 0x0042A1B0 XB1.0 ?.
    void FinishInitLoadGame();
    // Whether the destinations differ.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042BA10 XB1.2.1 ? PC1.2 0x0042B820 PC1.1 - PC1.0 - XB1.0 ?.
    bool Compare(DoorTeleportData* apCompare);
    // Writes the XTEL subrecord.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B9A0 XB1.2.1 ? PC1.2 0x0042B7B0 PC1.1 0x0042A120 PC1.0 0x0042A270 XB1.0 ?.
    void Save();
    // Reads the XTEL subrecord.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B670 XB1.2.1 0x82141258 PC1.2 0x0042B480 PC1.1 0x00429CB0 PC1.0 0x00429DB0 XB1.0 ?.
    void Load(TESFile* file);
    // Copies another teleport.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B4B0 XB1.2.1 ? PC1.2 0x0042B2C0 PC1.1 0x00429F90 PC1.0 0x0042A090 XB1.0 ?.
    void Copy(DoorTeleportData* other);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B4F0 XB1.2.1 ? PC1.2 0x0042B300 PC1.1 0x00429FD0 PC1.0 0x0042A0D0 XB1.0 ?.
    UInt16 GetSaveSize();
    // Writes the teleport data to the save game.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B950 XB1.2.1 ? PC1.2 0x0042B760 PC1.1 0x00429FE0 PC1.0 0x0042A0E0 XB1.0 ?.
    void SaveGame();
    // Resolves the linked door after loading.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B700 XB1.2.1 0x82141330 PC1.2 0x0042B510 PC1.1 0x00429D40 PC1.0 0x00429E40 XB1.0 ?.
    bool InitItem(TESForm* apOwner);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B410 XB1.2.1 ? PC1.2 F0x0042B220 PC1.1 F0x007FF180 PC1.0 0x006756B0 XB1.0 ?.
    TESObjectREFR* GetLinkedDoor();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B650 XB1.2.1 ? PC1.2 0x0042B460 PC1.1 0x0042A1E0 PC1.0 0x0042A330 XB1.0 ?.
    void GetTeleportCellMapName(BSStringT<char>& aOutMapName);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B420 XB1.2.1 ? PC1.2 0x0042B230 PC1.1 0x00429C10 PC1.0 F0x0084B4B0 XB1.0 ?.
    void SetLinkedDoor(TESObjectREFR* door);
    // Linked door's parent cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B460 XB1.2.1 ? PC1.2 0x0042B270 PC1.1 0x00429C60 PC1.0 0x00429D60 XB1.0 ?.
    TESObjectCELL* GetTeleportCell();
    // Linked door's worldspace.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B470 XB1.2.1 0x82141198 PC1.2 0x0042B280 PC1.1 0x00429C70 PC1.0 0x00429D70 XB1.0 ?.
    TESWorldSpace* GetTeleportWorldSpace();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B5F0 XB1.2.1 0x821410B8 PC1.2 0x0042B400 PC1.1 0x0042A0C0 PC1.0 0x0042A210 XB1.0 ?.
    void SetConnectedCellsPublic(TESObjectREFR* apDoorRef, bool abIsPublic);
    // Shared with other position getters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006899C0 XB1.2.1 ? PC1.2 0x0046DAA0 PC1.1 0x00429C20 PC1.0 0x00429D00 XB1.0 ?.
    const NiPoint3& GetTeleportPosition();
    // Shared with other position setters.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CA00 XB1.2.1 ? PC1.2 0x0068C3D0 PC1.1 F0x00675F70 PC1.0 0x00429D20 XB1.0 ?.
    void SetTeleportPosition(const NiPoint3& pos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B430 XB1.2.1 ? PC1.2 0x0042B240 PC1.1 0x00429C30 PC1.0 0x00429D10 XB1.0 ?.
    const NiPoint3& GetTeleportRotation();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B440 XB1.2.1 ? PC1.2 0x0042B250 PC1.1 0x00429C40 PC1.0 0x00429D40 XB1.0 ?.
    void SetTeleportRotation(const NiPoint3& rot);

private:
    TESObjectREFR* pLinkedDoor;      // 00. Name src: OR PDB
    NiPoint3 position;                // 04. Name src: OR PDB
    NiPoint3 rotation;                   // 10. Name src: OR PDB
};

#endif

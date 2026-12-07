// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TeleportData.cpp).
#include <float.h>
#include "TESShared/MessageHandler.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042B5F0 XB1.2.1 0x821410B8 PC1.2 0x0042B400 PC1.1 0x0042A0C0 PC1.0 0x0042A210 XB1.0 ?.
void DoorTeleportData::SetConnectedCellsPublic(TESObjectREFR* apDoorRef, bool abIsPublic)
{
    if (!apDoorRef)
        return;
    if (pLinkedDoor)
    {
        TESObjectCELL* pcell = this->pLinkedDoor->GetParentCell();
        if (pcell && pcell->GetOwner())
            pcell->SetTempPublic(abIsPublic);
    }
    TESObjectCELL* pcell = apDoorRef->GetParentCell();
    if (pcell && pcell->GetOwner())
        pcell->SetTempPublic(abIsPublic);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042B650 XB1.2.1 ? PC1.2 0x0042B460 PC1.1 0x0042A1E0 PC1.0 0x0042A330 XB1.0 ?.
void DoorTeleportData::GetTeleportCellMapName(BSStringT<char>& aOutMapName)
{
    if (pLinkedDoor)
        this->pLinkedDoor->GetMapNameForLocation(aOutMapName);
    else
        aOutMapName.Set("", 0);
}

// XTEL subrecord.
// Type location src: FNV PDB.
// CLASS FILE_TELEPORT_DATA. Name src: OR PDB
struct FILE_TELEPORT_DATA
{
    UInt32 iLinkedDoorID;           // 00. Name src: OR PDB
    NiPoint3 position;              // 04. Name src: OR PDB
    NiPoint3 rotation;              // 10. Name src: OR PDB
};

// Folded with other functions that clear their first field.
// FUNCTION PC1.2.1 0x007C88A0 XB1.2.1 ? PC1.2 0x00532A10 PC1.1 0x005174E0 PC1.0 0x0071AF20 XB1.0 ?.
DoorTeleportData::~DoorTeleportData()
{
    pLinkedDoor = 0;
}

// FUNCTION PC1.2.1 0x0042B590 XB1.2.1 ? PC1.2 0x0042B3A0 PC1.1 0x00429BA0 PC1.0 0x00429C90 XB1.0 ?.
DoorTeleportData::DoorTeleportData() : pLinkedDoor(0)
{
    // Unset position and rotation.
    NiPoint3 unsetPos(3.4028135e+38f, 3.4028135e+38f, 3.4028135e+38f);
    position = unsetPos;
    NiPoint3 unsetRot(3.4028135e+38f, 3.4028135e+38f, 3.4028135e+38f);
    this->rotation = unsetRot;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068CA00 XB1.2.1 ? PC1.2 0x0068C3D0 PC1.1 F0x00675F70 PC1.0 0x00429D20 XB1.0 ?.
void DoorTeleportData::SetTeleportPosition(const NiPoint3& aTeleportPos)
{
    this->position = aTeleportPos;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042B440 XB1.2.1 ? PC1.2 0x0042B250 PC1.1 0x00429C40 PC1.0 0x00429D40 XB1.0 ?.
void DoorTeleportData::SetTeleportRotation(const NiPoint3& aTeleportRot)
{
    this->rotation = aTeleportRot;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006899C0 XB1.2.1 ? PC1.2 0x0046DAA0 PC1.1 0x00429C20 PC1.0 0x00429D00 XB1.0 ?.
const NiPoint3& DoorTeleportData::GetTeleportPosition()
{
    return this->position;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042B460 XB1.2.1 ? PC1.2 0x0042B270 PC1.1 0x00429C60 PC1.0 0x00429D60 XB1.0 ?.
TESObjectCELL* DoorTeleportData::GetTeleportCell()
{
    if (pLinkedDoor)
        return this->pLinkedDoor->GetParentCell();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042B470 XB1.2.1 0x82141198 PC1.2 0x0042B280 PC1.1 0x00429C70 PC1.0 0x00429D70 XB1.0 ?.
TESWorldSpace* DoorTeleportData::GetTeleportWorldSpace()
{
    TESWorldSpace* pWorld = 0;
    if (pLinkedDoor)
    {
        TESObjectCELL* pcell = this->pLinkedDoor->GetParentCell();
        if (pcell)
            pWorld = pcell->GetWorldSpace();
        else if (pcell = pLinkedDoor->GetSaveParentCell())
            pWorld = pcell->GetWorldSpace();
    }
    return pWorld;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042B9A0 XB1.2.1 ? PC1.2 0x0042B7B0 PC1.1 0x0042A120 PC1.0 0x0042A270 XB1.0 ?.
void DoorTeleportData::Save()
{
    if (pLinkedDoor)
    {
        FILE_TELEPORT_DATA data;
        memset(&data, 0, sizeof(data));
        data.iLinkedDoorID = this->pLinkedDoor->GetFormIDForSave();
        data.position = position;
        data.rotation = rotation;
        TESForm::AddChunk(XTEL_ID, &data, sizeof(data));
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042B670 XB1.2.1 0x82141258 PC1.2 0x0042B480 PC1.1 0x00429CB0 PC1.0 0x00429DB0 XB1.0 ?.
void DoorTeleportData::Load(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == 'LETX')
    {
        FILE_TELEPORT_DATA data;
        memset(&data, 0, sizeof(data));
        apFile->GetChunkData(&data, sizeof(data));
        pLinkedDoor = (TESObjectREFR*)(uintptr_t)data.iLinkedDoorID;
        position = data.position;
        rotation = data.rotation;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042B700 XB1.2.1 0x82141330 PC1.2 0x0042B510 PC1.1 0x00429D40 PC1.0 0x00429E40 XB1.0 ?.
bool DoorTeleportData::InitItem(TESForm* apOwner)
{
    UInt32 tempID = (UInt32)(uintptr_t)pLinkedDoor;
    TESForm::AddCompileIndex(tempID, apOwner->GetFile(-1));
    this->pLinkedDoor = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(tempID));
    if (!pLinkedDoor)
    {
        Warning("Could not find linked door (%08X) in teleport data init.", tempID);
        return false;
    }
    if (pLinkedDoor->GetObjectReference()->GetFormType() != DOOR_ID)
    {
        Warning("Linked door (%08X) in teleport data points to invalid object (%s %s(%08X)).", tempID,
            formEnumString[pLinkedDoor->GetObjectReference()->GetFormType()].pFormString, pLinkedDoor->GetObjectReference()->GetFormEditorID(),
            pLinkedDoor->GetObjectReference()->GetFormID());
        pLinkedDoor = 0;
        return false;
    }
    if (!_finite(position.x) || !_finite(position.y) || !_finite(position.z) || _isnan(position.x) || _isnan(position.y) || _isnan(position.z))
    {
        Warning("Corrupt location found in teleport data, setting to (0, 0, 0).");
        position = NiPoint3::ZERO;
    }
    if (!_finite(rotation.x) || !_finite(rotation.y) || !_finite(rotation.z) || _isnan(rotation.x) || _isnan(rotation.y) || _isnan(rotation.z))
    {
        Warning("Corrupt angle found in teleport data, setting to (0, 0, 0).");
        this->rotation = NiPoint3::ZERO;
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042B4B0 XB1.2.1 ? PC1.2 0x0042B2C0 PC1.1 0x00429F90 PC1.0 0x0042A090 XB1.0 ?.
void DoorTeleportData::Copy(DoorTeleportData* apCopy)
{
    pLinkedDoor = apCopy->pLinkedDoor;
    position = apCopy->position;
    rotation = apCopy->rotation;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042BA10 XB1.2.1 ? PC1.2 0x0042B820 PC1.1 - PC1.0 - XB1.0 ?.
bool DoorTeleportData::Compare(DoorTeleportData* apCompare)
{
    if (pLinkedDoor != apCompare->pLinkedDoor)
        return true;
    if (position != apCompare->position)
        return true;
    return rotation != apCompare->rotation ? true : false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042B950 XB1.2.1 ? PC1.2 0x0042B760 PC1.1 0x00429FE0 PC1.0 0x0042A0E0 XB1.0 ?.
void DoorTeleportData::SaveGame()
{
    pSaveLoadGame->SaveGameData(&position, 0xC);
    pSaveLoadGame->SaveGameData(&rotation, 0xC);
    UInt32 ilinkedDoorID = 0;
    if (pLinkedDoor)
        ilinkedDoorID = this->pLinkedDoor->GetFormID();
    pSaveLoadGame->SaveNumericID(&ilinkedDoorID, 4);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042B500 XB1.2.1 ? PC1.2 0x0042B310 PC1.1 0x0042A030 PC1.0 0x0042A130 XB1.0 ?.
void DoorTeleportData::LoadGame()
{
    UInt32 ilinkedDoorID;
    pSaveLoadGame->LoadGameData(&position, 0xC);
    pSaveLoadGame->LoadGameData(&rotation, 0xC);
    pSaveLoadGame->LoadNumericID(&ilinkedDoorID, 4);
    pLinkedDoor = (TESObjectREFR*)(uintptr_t)ilinkedDoorID;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042B550 XB1.2.1 ? PC1.2 0x0042B360 PC1.1 0x0042A080 PC1.0 0x0042A180 XB1.0 ?.
void DoorTeleportData::InitLoadGame()
{
    UInt32 ilinkedDoorID = (UInt32)(uintptr_t)pLinkedDoor;
    if (ilinkedDoorID)
        this->pLinkedDoor = (TESObjectREFR*)dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(ilinkedDoorID));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042B580 XB1.2.1 ? PC1.2 0x0042B390 PC1.1 0x0042A0B0 PC1.0 0x0042A1B0 XB1.0 ?.
void DoorTeleportData::FinishInitLoadGame()
{
    if (pLinkedDoor)
        AStarWorld::AddDoorToMap(this->pLinkedDoor);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042B410 XB1.2.1 ? PC1.2 F0x0042B220 PC1.1 F0x007FF180 PC1.0 0x006756B0 XB1.0 ?.
TESObjectREFR* DoorTeleportData::GetLinkedDoor()
{
    return pLinkedDoor;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042B420 XB1.2.1 ? PC1.2 0x0042B230 PC1.1 0x00429C10 PC1.0 F0x0084B4B0 XB1.0 ?.
void DoorTeleportData::SetLinkedDoor(TESObjectREFR* apDoorRef)
{
    pLinkedDoor = apDoorRef;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042B430 XB1.2.1 ? PC1.2 0x0042B240 PC1.1 0x00429C30 PC1.0 0x00429D10 XB1.0 ?.
const NiPoint3& DoorTeleportData::GetTeleportRotation()
{
    return rotation;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042B4F0 XB1.2.1 ? PC1.2 0x0042B300 PC1.1 0x00429FD0 PC1.0 0x0042A0D0 XB1.0 ?.
UInt16 DoorTeleportData::GetSaveSize()
{
    return 0x1C;
}

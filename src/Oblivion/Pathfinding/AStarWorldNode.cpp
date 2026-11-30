// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/AStarWorldNode.cpp).
#include "BSShared/BSAssert.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectREFR.h"
class AStarWorldNode;

class AStarWorldNode;
template <class T0, class T1> class NiTListBase;
template <class T0, class T1> class NiTPointerListBase;
template <class T0> class DFALL;

// FUNCTION PC1.2.1 0x0067F160 XB1.2.1 0x82436468 PC1.2 0x0067EAF0 PC1.1 0x00668E00 PC1.0 0x00668F70 XB1.0 ?.

// FUNCTION PC1.2.1 0x00680030 XB1.2.1 0x824364C0 PC1.2 0x005897F0 PC1.1 0x00669CC0 PC1.0 0x00669970 XB1.0 ?.

template class NiTPointerMap<TESForm *, NiTPointerMap<TESForm *, BSSimpleList<AStarWorldNode * > * > * >;

// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x006AA320 XB1.2.1 0x825F3688 PC1.2 0x004FB570 PC1.1 - PC1.0 - XB1.0 ?.
void NiTList<AStarWorldNode * >::AddHead(AStarWorldNode* const& rpItem)
{
    AStarWorldListNode* pNode = (AStarWorldListNode*)NewNode();
    pNode->pItem = rpItem;
    pNode->pPrev = 0;
    pNode->pNext = (AStarWorldListNode*)m_pkHead;
    if (m_pkHead)
        ((AStarWorldListNode*)m_pkHead)->pPrev = pNode;
    else
        m_pkTail = pNode;
    m_uiCount++;
    m_pkHead = pNode;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00680BB0 XB1.2.1 0x82436CC8 PC1.2 0x00680540 PC1.1 0x0066A830 PC1.0 0x0066AB40 XB1.0 ?.
void AStarWorldNodeList::AddNode(AStarWorldNode* apNode)
{
    if (!apNode)
        return;
    if (m_uiCount == 0)
    {
        AddHead(apNode);
        return;
    }
    float faddnodegoal = *(float*)apNode->GetAStarData();
    for (AStarWorldListNode* pnode = (AStarWorldListNode*)m_pkHead; pnode; pnode = pnode->pNext)
    {
        AStarWorldNode* it = pnode->pItem;
        if (!it || *(float*)it->GetAStarData() >= faddnodegoal)
        {
            InsertBefore(pnode, apNode);
            return;
        }
    }
    AddTail(apNode);
}

// FUNCTION PC1.2.1 0x00680340 XB1.2.1 ? PC1.2 0x0067FCD0 PC1.1 0x00669F80 PC1.0 0x0066A170 XB1.0 ?.
AStarWorldNode::~AStarWorldNode()
{
    if (sDataIndex < iAllDataSize)
    {
        pAllDataArray[sDataIndex].cAstarFlags &= ~4;
        if (sDataIndex < iNextDataIndex)
            iNextDataIndex = sDataIndex;
    }
}

// GLOBAL PC1.2.1 0x00B3BF00 XB1.2.1 ? PC1.2 0x00B3BF00 PC1.1 0x00AFE848 PC1.0 0x00AE500C XB1.0 ?. Name src: OR PDB
AStarWorldData* AStarWorldNode::pAllDataArray;

// GLOBAL PC1.2.1 0x00B3BF04 XB1.2.1 ? PC1.2 0x00B3BF04 PC1.1 0x00AFE84C PC1.0 0x00AE5010 XB1.0 ?. Name src: OR PDB
UInt16 AStarWorldNode::iAllDataSize;

// GLOBAL PC1.2.1 0x00B3BF08 XB1.2.1 ? PC1.2 0x00B3BF08 PC1.1 0x00AFE850 PC1.0 0x00AE5014 XB1.0 ?. Name src: OR PDB
UInt16 AStarWorldNode::iNextDataIndex;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006803A0 XB1.2.1 0x824365A8 PC1.2 0x0067FD30 PC1.1 0x00669FF0 PC1.0 0x0066A1D0 XB1.0 ?.
bool AStarWorldNode::GetCoordForSpace(TESForm* apSpace, NiPoint3& aOutCoord)
{
    bool bResult = false;
    if (apSpace)
    {
        TESObjectREFR* pDoor = 0;
        if (pSpace1 == apSpace)
            pDoor = pDoor1;
        else if (pSpace2 == apSpace)
            pDoor = pDoor2;
        if (pDoor)
        {
            aOutCoord = pDoor->GetLocationOnReference();
            bResult = true;
        }
    }
    return bResult;
}

// GLOBAL PC1.2.1 0x00B3A430 XB1.2.1 ? PC1.2 0x00B3A430 PC1.1 0x00AFA220 PC1.0 0x00AE1000 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathImpassableDoorPenalty;
// GLOBAL PC1.2.1 0x00B3A438 XB1.2.1 ? PC1.2 0x00B3A438 PC1.1 0x00AFA2A4 PC1.0 0x00AE0FC8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathMustLockpickPenalty;
// GLOBAL PC1.2.1 0x00B3A440 XB1.2.1 ? PC1.2 0x00B3A440 PC1.1 0x00AFA2F0 PC1.0 0x00AE1028 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPathMinimalUseDoorPenalty;

// Door penalty of the node for an actor.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006807F0 XB1.2.1 0x824366B0 PC1.2 0x00680180 PC1.1 0x0066A0E0 PC1.0 0x0066A2C0 XB1.0 ?.
float AStarWorldNode::GetActorConnectionPenalty(Actor* apActor)
{
    float fPenalty = 0.0f;
    if (!AStarWorld::GetIgnoringLocks() && apActor && pDoor1)
    {
        if (!TESObjectDOOR::CanActorIgnoreLock(pDoor1, apActor, false, true))
        {
            bool bLocked = false;
            if (!TESObjectDOOR::CanActorOpenDoor(pDoor1, apActor, bLocked))
                fPenalty = *fPathImpassableDoorPenalty.GetFloatPtr();
            else if (bLocked)
                fPenalty = *fPathMustLockpickPenalty.GetFloatPtr() + 0.0;
        }
    }
    if (!AStarWorld::GetIgnoreMinimalUse() && apActor && pDoor1 && pDoor2)
    {
        if (apActor == pPlayer || !apActor->IsInCombat(true))
        {
            TESObjectDOOR* pFirst = 0;
            if (pDoor1->GetObjectReference()->GetFormType() == DOOR_ID)
                pFirst = (TESObjectDOOR*)pDoor1->GetObjectReference();
            TESObjectDOOR* pSecond = 0;
            if (pDoor2->GetObjectReference()->GetFormType() == DOOR_ID)
                pSecond = (TESObjectDOOR*)pDoor2->GetObjectReference();
            if (pFirst->IsMinimalUse() || pSecond->IsMinimalUse())
                fPenalty += fPathMinimalUseDoorPenalty.uValue.f;
        }
    }
    return fPenalty;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006803F0 XB1.2.1 ? PC1.2 0x0067FD80 PC1.1 0x0066A040 PC1.0 0x0066A220 XB1.0 ?.
TESForm* AStarWorldNode::GetTeleportSpace(TESForm* apSpace)
{
    TESForm* pretform = 0;
    if (apSpace == pSpace1)
        pretform = pSpace2;
    else if (apSpace == pSpace2)
        pretform = pSpace1;
    return pretform;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680760 XB1.2.1 ? PC1.2 0x006800F0 PC1.1 0x0066A6F0 PC1.0 0x0066A9C0 XB1.0 ?.
TESForm* AStarWorldNode::GetParentConnectionSpace()
{
    return (TESForm*)GetAStarData()->pParentConnectionSpace;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680410 XB1.2.1 ? PC1.2 0x0067FDA0 PC1.1 0x0066A060 PC1.0 0x0066A240 XB1.0 ?.
bool AStarWorldNode::HasDoor(TESObjectREFR* apDoor)
{
    if (apDoor == pDoor1 || apDoor == pDoor2)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680790 XB1.2.1 ? PC1.2 0x00680120 PC1.1 0x0066A080 PC1.0 0x0066A260 XB1.0 ?.
bool AStarWorldNode::ValidFromSpace(TESForm* apSpace)
{
    bool bretval = false;
    if (apSpace)
    {
        TESForm* pDoor = (TESForm*)GetDoorForSpace(apSpace);
        if (pDoor && (!pDoor->GetDisabled() || AStarWorld::GetAllowDisabledDoors()) && !pDoor->GetDelete())
            bretval = true;
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680430 XB1.2.1 ? PC1.2 0x0067FDC0 PC1.1 0x0066A210 PC1.0 0x0066A3F0 XB1.0 ?.
AStarWorldNode* AStarWorldNode::GetParentNode()
{
    return (AStarWorldNode*)GetAStarData()->pParentNode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680460 XB1.2.1 ? PC1.2 0x0067FDF0 PC1.1 0x0066A240 PC1.0 0x0066A430 XB1.0 ?.
void AStarWorldNode::SetParentNode(AStarWorldNode* apParent, TESForm* apSpace)
{
    GetAStarData()->pParentNode = (AStarWorldNode*)apParent;
    GetAStarData()->pParentConnectionSpace = (TESForm*)apSpace;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00680380 XB1.2.1 ? PC1.2 0x0067FD10 PC1.1 0x00669FD0 PC1.0 0x0066A1B0 XB1.0 ?.
TESObjectREFR* AStarWorldNode::GetDoorForValidSpace(TESForm* apSpace)
{
    TESObjectREFR* pResult = 0;
    if (apSpace)
    {
        if (pSpace1 == apSpace)
            return pDoor1;
        if (pSpace2 == apSpace)
            pResult = pDoor2;
    }
    return pResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006804B0 XB1.2.1 ? PC1.2 0x0067FE40 PC1.1 0x0066A2A0 PC1.0 0x0066A4C0 XB1.0 ?.
float AStarWorldNode::GetGoal()
{
    return GetAStarData()->fGoal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680930 XB1.2.1 0x824368B0 PC1.2 0x006802C0 PC1.1 0x0066A2D0 PC1.0 0x0066A500 XB1.0 ?.
void AStarWorldNode::SetGoal(float afVal)
{
    if (!_finite(afVal) || !_finite(afVal) || !_finite(afVal)
        || _isnan(afVal) || _isnan(afVal) || _isnan(afVal))
    {
        Warning("Corrupt goal, setting to 0.");
        afVal = 0.0f;
    }
    GetAStarData()->fGoal = afVal;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 ? PC1.2 F0x00810390 PC1.1 0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
TESForm* AStarWorldNode::GetSpace2Folded()
{
    return pSpace2;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
TESForm* AStarWorldNode::GetSpace1Folded()
{
    return pSpace1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006804D0 XB1.2.1 ? PC1.2 0x0067FE60 PC1.1 0x0066A3A0 PC1.0 0x0066A5F0 XB1.0 ?.
bool AStarWorldNode::IsClosed()
{
    return ((SInt8)GetAStarData()->cAstarFlags & 2) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680500 XB1.2.1 ? PC1.2 0x0067FE90 PC1.1 0x0066A3D0 PC1.0 0x0066A630 XB1.0 ?.
void AStarWorldNode::SetClosed(bool abVal)
{
    if (abVal)
        GetAStarData()->cAstarFlags |= 2;
    else
        GetAStarData()->cAstarFlags &= ~2;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680550 XB1.2.1 ? PC1.2 0x0067FEE0 PC1.1 0x0066A420 PC1.0 0x0066A6B0 XB1.0 ?.
bool AStarWorldNode::IsOpen()
{
    return GetAStarData()->cAstarFlags & (UInt8)1 ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00680B40 XB1.2.1 0x82436E90 PC1.2 0x006804D0 PC1.1 0x0066A7C0 PC1.0 0x0066AAB0 XB1.0 ?.
AStarWorldNode* AStarWorldNodeList::PopBestGoal(float afGoal)
{
    if (!m_uiCount)
        return 0;
    AStarWorldNode* pbestnode = ((AStarWorldListNode*)m_pkHead)->pItem;
    if (*(float*)pbestnode->GetAStarData() < afGoal)
    {
        AStarWorldListNode* pHead = (AStarWorldListNode*)m_pkHead;
        m_pkHead = pHead->pNext;
        if (m_pkHead)
            ((AStarWorldListNode*)m_pkHead)->pPrev = 0;
        else
            m_pkTail = 0;
        DeleteNode(pHead);
        m_uiCount--;
        return pbestnode;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680C60 XB1.2.1 ? PC1.2 0x006805F0 PC1.1 0x0066A8D0 PC1.0 0x0066AC20 XB1.0 ?.
void AStarWorldNodeList::UpdateNodePosition(AStarWorldNode* apNode)
{
    if (apNode)
    {
        AStarWorldNode* pNode = apNode;
        Remove(apNode);
        AddNode(pNode);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680570 XB1.2.1 ? PC1.2 0x0067FF00 PC1.1 0x0066A450 PC1.0 0x0066A6F0 XB1.0 ?.
void AStarWorldNode::SetOpen(bool abVal)
{
    if (abVal)
        GetAStarData()->cAstarFlags |= 1;
    else
        GetAStarData()->cAstarFlags &= ~1;
}

// Creates the node of a door that teleports to a linked door.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680A00 XB1.2.1 0x82436978 PC1.2 0x00680390 PC1.1 0x0066A720 PC1.0 0x0066AA00 XB1.0 ?.
AStarWorldNode* AStarWorldNode::CreateNodeForTeleportDoor(TESObjectREFR* apDoor)
{
    AStarWorldNode* pretnode = 0;
    if (apDoor && !apDoor->GetDelete())
    {
        DoorTeleportData* ptel = apDoor->GetTeleport();
        if (ptel && ptel->GetLinkedDoor())
        {
            UInt16 sIndex = AStarWorldNode::UseNextDataArrayItem();
            if (sIndex < 0xFFFF)
            {
                pretnode = new AStarWorldNode;
                pretnode->pDoor1 = apDoor;
                pretnode->pDoor2 = ptel->GetLinkedDoor();
                pretnode->pSpace1 = (TESForm*)pretnode->pDoor1->GetSpace();
                pretnode->pSpace2 = (TESForm*)pretnode->pDoor2->GetSpace();
                pretnode->sDataIndex = sIndex;
            }
            else
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\Oblivion\\pathfinding\\AStarWorldNode.cpp", 357);
        }
    }
    return pretnode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00680AA0 XB1.2.1 0x82436A58 PC1.2 0x00680430 PC1.1 0x0066A4A0 PC1.0 0x0066A770 XB1.0 ?.
float AStarWorldNode::CalcCost(TESForm* apSpace, const NiPoint3& aCoord, AStarWorldNode* apNode, Actor* apActor, bool abUseConnectionPenalty)
{
    float fval = 3.4028234663852886e+38f;
    if (apSpace && apNode)
    {
        NiPoint3 endcoord;
        if (apNode->GetCoordForSpace(apSpace, endcoord))
        {
            if (aCoord.x != 3.402823466e+38f)
            {
                NiPoint3 kDiff;
                kDiff.x = aCoord.x - endcoord.x;
                kDiff.y = aCoord.y - endcoord.y;
                kDiff.z = aCoord.z - endcoord.z;
                fval = kDiff.Length();
            }
            else
                fval = 0.0f;
            if (abUseConnectionPenalty)
                fval += apNode->GetActorConnectionPenalty(apActor);
        }
    }
    return fval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006805C0 XB1.2.1 ? PC1.2 0x0067FF50 PC1.1 0x0066A540 PC1.0 0x0066A810 XB1.0 ?.
void AStarWorldNode::InitAllData()
{
    if (pAllDataArray && iAllDataSize)
        memset(pAllDataArray, 0, iAllDataSize * sizeof(AStarWorldData));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006805F0 XB1.2.1 ? PC1.2 0x0067FF80 PC1.1 0x0066A570 PC1.0 0x0066A840 XB1.0 ?.
void AStarWorldNode::ReleaseAllData()
{
    if (pAllDataArray)
    {
        delete pAllDataArray;
        pAllDataArray = 0;
        iAllDataSize = 0;
        iNextDataIndex = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00680620 XB1.2.1 0x82436B38 PC1.2 0x0067FFB0 PC1.1 0x0066A5A0 PC1.0 0x0066A870 XB1.0 ?.
void AStarWorldNode::ResizeAllDataArray(UInt16 asNewSize)
{
    if (asNewSize > iAllDataSize)
    {
        AStarWorldData* poldarray = pAllDataArray;
        UInt16 ioldsize = iAllDataSize;
        pAllDataArray = new AStarWorldData[asNewSize];
        iAllDataSize = asNewSize;
        if (pAllDataArray && asNewSize)
            memset(pAllDataArray, 0, asNewSize * sizeof(AStarWorldData));
        if (poldarray)
        {
            if ((UInt16)ioldsize)
                memcpy(pAllDataArray, poldarray, (UInt16)ioldsize * sizeof(AStarWorldData));
            delete poldarray;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006806B0 XB1.2.1 0x82436BE8 PC1.2 0x00680040 PC1.1 0x0066A640 PC1.0 0x0066A910 XB1.0 ?.
UInt16 AStarWorldNode::UseNextDataArrayItem()
{
    UInt16 index = iNextDataIndex;
    if ((UInt16)index < 0xFFFF)
    {
        if (!pAllDataArray)
            ResizeAllDataArray(500);
        pAllDataArray[(UInt16)index].cAstarFlags |= 4;
        SInt32 size = iAllDataSize;
        for (SInt32 i = (UInt16)index + 1; i < size; i++)
        {
            if (!(pAllDataArray[i].cAstarFlags & 4))
            {
                iNextDataIndex = i;
                break;
            }
        }
        if (iNextDataIndex == (UInt16)index)
        {
            SInt32 newSize = size + 100;
            if (newSize > 0xFFFF)
                newSize = 0xFFFF;
            ResizeAllDataArray(newSize);
            iNextDataIndex = size;
        }
    }
    return (UInt16)index;
}

// Implicit destructor (jmp to base dtor); referenced from EH unwind funclets.
// FUNCTION PC1.2.1 0x00680020 XB1.2.1 ? PC1.2 0x0067F9D0 PC1.1 F0x00669C70 PC1.0 F0x00669860 XB1.0 ? AStarWorldNodeList::~AStarWorldNodeList.

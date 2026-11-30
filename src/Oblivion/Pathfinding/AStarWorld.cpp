// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/AStarWorld.cpp).
#include "OblivionVersion.h"
#include "BSShared/BSAssert.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectREFR.h"
#include <intrin.h>
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/Actor.h"
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkdynamics/world/hkWorld.h>
#include <math.h>
#include <stdio.h>
#include "TESShared/Animation.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include <xmmintrin.h>
class Actor;
// Load door list built for the map.

// Set while the door list below is collected.
// GLOBAL PC1.2.1 0x00B3BE00 XB1.2.1 0x82AF1664 PC1.2 0x00B3BE00 PC1.1 0x00AFE700 PC1.0 0x00AE4F00 XB1.0 ?. Name src: OR PDB
NiTPointerMap<TESForm*, NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>*>* AStarWorld::pSpaceMap;
// Collected entries for load doors.
// GLOBAL PC1.2.1 0x00B3BE18 XB1.2.1 0x82AF35B0 PC1.2 0x00B3BE18 PC1.1 0x00AFE718 PC1.0 0x00A312E0 XB1.0 ?. Name src: OR PDB
BSSimpleList<AStarWorldNode*> AStarWorld::NodeList;

// Node with the best total cost found so far.
// GLOBAL PC1.2.1 0x00B3BE04 XB1.2.1 ? PC1.2 0x00B3BE04 PC1.1 0x00AFE704 PC1.0 0x00AE4F04 XB1.0 ?. Name src: OR PDB
AStarWorldNode* AStarWorld::pBestNode;
// Actor the search is run for.
// GLOBAL PC1.2.1 0x00B3BE08 XB1.2.1 ? PC1.2 0x00B3BE08 PC1.1 0x00AFE708 PC1.0 0x00AE4F08 XB1.0 ?. Name src: OR PDB
Actor* AStarWorld::pActor;
// Space the search starts in.
// GLOBAL PC1.2.1 0x00B3BE0C XB1.2.1 ? PC1.2 0x00B3BE0C PC1.1 0x00AFE70C PC1.0 0x00AE4F0C XB1.0 ?. Name src: OR PDB
TESForm* AStarWorld::pStartSpace;
// Space the search ends in.
// GLOBAL PC1.2.1 0x00B3BE10 XB1.2.1 ? PC1.2 0x00B3BE10 PC1.1 0x00AFE710 PC1.0 0x00AE4F10 XB1.0 ?. Name src: OR PDB
TESForm* AStarWorld::pEndSpace;

// GLOBAL PC1.2.1 0x00B3BE14 XB1.2.1 ? PC1.2 0x00B3BE14 PC1.1 0x00AFE714 PC1.0 0x00AE4F14 XB1.0 ?. Name src: OR PDB
bool AStarWorld::bIgnoreLocks;

// GLOBAL PC1.2.1 0x00B3BE15 XB1.2.1 ? PC1.2 0x00B3BE15 PC1.1 0x00AFE715 PC1.0 0x00AE4F15 XB1.0 ?. Name src: OR PDB
bool AStarWorld::bIgnoreMinimalUse;

// GLOBAL PC1.2.1 0x00B3BE16 XB1.2.1 ? PC1.2 0x00B3BE16 PC1.1 0x00AFE716 PC1.0 0x00AE4F16 XB1.0 ?. Name src: OR PDB
bool AStarWorld::bAllowDisabledDoors;
// Start of the search.
// INIT PC1.2.1 0x009FE650 XB1.2.1 ? PC1.2 0x009FE370 PC1.1 0x009D2190 PC1.0 0x009C1BA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3BE20 XB1.2.1 ? PC1.2 0x00B3BE20 PC1.1 0x00AFE82C PC1.0 0x00AE5000 XB1.0 ?. Name src: OR PDB
NiPoint3 AStarWorld::StartCoord = NiPoint3::ZERO;
// End of the search.
// INIT PC1.2.1 0x009FE680 XB1.2.1 ? PC1.2 0x009FE3A0 PC1.1 0x009D21C0 PC1.0 0x009C1BD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3BE2C XB1.2.1 ? PC1.2 0x00B3BE2C PC1.1 0x00AFE800 PC1.0 0x00AE4F18 XB1.0 ?. Name src: OR PDB
NiPoint3 AStarWorld::EndCoord = NiPoint3::ZERO;
// Best total cost found so far.
// GLOBAL PC1.2.1 0x00B1545C XB1.2.1 ? PC1.2 0x00B1545C PC1.1 0x00AD5B8C PC1.0 0x00AC059C XB1.0 ?. Name src: OR PDB
float AStarWorld::fBestVal = FLT_MAX;

// Whether a load door has a node linking it to the space behind it.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067F5D0 XB1.2.1 0x82435380 PC1.2 0x0067EF60 PC1.1 0x00669270 PC1.0 0x006693F0 XB1.0 ?.
bool AStarWorld::IsDoorInMap(TESObjectREFR* ref)
{
    bool bResult = false;
    if (ref)
    {
        DoorTeleportData* pTeleport = ref->GetTeleport();
        if (pTeleport && pTeleport->GetLinkedDoor())
        {
            TESForm* pSpace = (TESForm*)ref->GetSpace();
            if (pSpace)
            {
                NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>* pSpaceMap = 0;
                if (AStarWorld::pSpaceMap->GetAt(pSpace, pSpaceMap))
                {
                    if (pSpaceMap)
                    {
                        TESForm* pOtherSpace = (TESForm*)pTeleport->GetLinkedDoor()->GetSpace();
                        if (pOtherSpace)
                        {
                            BSSimpleList<AStarWorldNode*>* pList = 0;
                            if (pSpaceMap->GetAt(pOtherSpace, pList))
                            {
                                for (BSSimpleList<AStarWorldNode*>* pIter = pList; pIter; pIter = pIter->m_pkNext)
                                {
                                    if (pIter->IsEmpty())
                                        break;
                                    if (pIter->m_item->HasDoor(ref))
                                    {
                                        bResult = true;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bResult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00680090 XB1.2.1 0x82434C60 PC1.2 0x0067FA20 PC1.1 0x00669CE0 PC1.0 0x00669E60 XB1.0 ?.
void AStarWorld::AddDoorToMap(TESObjectREFR* apDoor)
{
    if (!AStarWorld::pSpaceMap)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\Oblivion\\pathfinding\\AStarWorld.cpp", 170);
        return;
    }
    if (apDoor)
    {
        TESBoundObject* pbaseobj = (TESBoundObject*)apDoor->GetObjectReference();
        if (pbaseobj->GetFormType() == DOOR_ID && pbaseobj != pJailMarker)
        {
            DoorTeleportData* ptel = apDoor->GetTeleport();
            if (ptel && ptel->GetLinkedDoor() && !AStarWorld::IsDoorInMap(apDoor))
            {
                AStarWorldNode* pnode = (AStarWorldNode*)AStarWorldNode::CreateNodeForTeleportDoor(apDoor);
                if (pnode)
                {
                    AStarWorld::AddNodeToMap(pnode);
                    AStarWorld::NodeList.AddHead(pnode);
                }
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067F690 XB1.2.1 0x824357D8 PC1.2 0x0067F020 PC1.1 0x00669330 PC1.0 0x006694B0 XB1.0 ?.
void AStarWorld::EvaluateNodesForStartSpace(AStarWorldNodeList* apOutList)
{
    if (!apOutList)
        return;
    NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>* psubmap = 0;
    if (!AStarWorld::pSpaceMap->GetAt(AStarWorld::pStartSpace, psubmap) || !psubmap)
        return;
    void* iter = psubmap->GetFirstPos();
    if (!iter)
        return;
    do
    {
        TESForm* pKey;
        BSSimpleList<AStarWorldNode*>* pnodelist = 0;
        psubmap->GetNext(iter, pKey, pnodelist);
        for (BSSimpleList<AStarWorldNode*>* pNode = pnodelist; pNode; pNode = pNode->m_pkNext)
        {
            if (pNode->IsEmpty())
                break;
            AStarWorldNode* pnode = pNode->m_item;
            if (pnode->ValidFromSpace(AStarWorld::pStartSpace))
            {
                pnode->SetGoal(AStarWorldNode::CalcCost(AStarWorld::pStartSpace, AStarWorld::StartCoord, pnode, AStarWorld::pActor, true));
                pnode->SetParentNode(0, AStarWorld::pStartSpace);
                pnode->SetOpen(true);
                if (pnode->GetGoal() < AStarWorld::fBestVal)
                    apOutList->AddNode(pnode);
                if (pnode->GetTeleportSpace(AStarWorld::pStartSpace) == AStarWorld::pEndSpace)
                {
                    float fval = pnode->GetGoal() + AStarWorldNode::CalcCost(AStarWorld::pEndSpace, AStarWorld::EndCoord, pnode, AStarWorld::pActor, false);
                    if (!AStarWorld::pBestNode || fval < AStarWorld::fBestVal)
                    {
                        AStarWorld::fBestVal = fval;
                        AStarWorld::pBestNode = pnode;
                    }
                }
            }
        }
    } while (iter);
}

// FUNCTION PC1.2.1 0x0067FA90 XB1.2.1 ? PC1.2 0x0067F420 PC1.1 0x00669700 PC1.0 0x006698D0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,TESForm *,BSSimpleList<AStarWorldNode *> *>;

// FUNCTION PC1.2.1 0x0067FAE0 XB1.2.1 0x82436400 PC1.2 0x0067F470 PC1.1 0x00669760 PC1.0 0x00669930 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, TESForm *, BSSimpleList<AStarWorldNode * > * >;

// FUNCTION PC1.2.1 0x0067FA70 XB1.2.1 ? PC1.2 0x0067F400 PC1.1 0x006696E0 PC1.0 0x006698B0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,TESForm *,NiTPointerMap<TESForm *,BSSimpleList<AStarWorldNode *> *> *>;

// FUNCTION PC1.2.1 0x0067FAB0 XB1.2.1 0x82436398 PC1.2 0x0067F440 PC1.1 0x00669720 PC1.0 0x006698F0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, TESForm *, NiTPointerMap<TESForm *, BSSimpleList<AStarWorldNode * > * > * >;

// FUNCTION PC1.2.1 0x0067FC10 XB1.2.1 ? PC1.2 0x0067F5C0 PC1.1 0x006698F0 PC1.0 0x00669AE0 XB1.0 ?.
template <>
NiTPointerMap<TESForm *, BSSimpleList<AStarWorldNode * > *>::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x0067FC80 XB1.2.1 ? PC1.2 0x0067F630 PC1.1 0x00669860 PC1.0 0x00669A50 XB1.0 ?.
template NiTPointerMap<TESForm *, NiTPointerMap<TESForm *, BSSimpleList<AStarWorldNode * > * > * >::~NiTPointerMap();

// FUNCTION PC1.2.1 0x00680050 XB1.2.1 0x82435F88 PC1.2 F0x00450C80 PC1.1 0x00669840 PC1.0 0x00669A30 XB1.0 ?.
// FUNCTION PC1.2.1 0x0067FB70 XB1.2.1 ? PC1.2 0x0067F520 PC1.1 0x006697A0 PC1.0 0x00669990 XB1.0 ?.
template class NiTPointerMap<TESForm *, NiTPointerMap<TESForm *, BSSimpleList<AStarWorldNode * > * > * >;

// FUNCTION PC1.2.1 0x00680070 XB1.2.1 0x82436000 PC1.2 F0x0045A810 PC1.1 0x006698D0 PC1.0 0x00669AC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0067FBC0 XB1.2.1 0x82435EF8 PC1.2 0x0067F570 PC1.1 0x006697F0 PC1.0 0x006699E0 XB1.0 ?.
template class NiTPointerMap<TESForm *, BSSimpleList<AStarWorldNode * > * >;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067FCF0 XB1.2.1 0x82434848 PC1.2 0x0067F6A0 PC1.1 0x00669960 PC1.0 0x00669B50 XB1.0 ?.
void AStarWorld::Initialize()
{
    if (!AStarWorld::pSpaceMap)
        AStarWorld::pSpaceMap = new NiTPointerMap<TESForm*, NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>*>(0xBF);
}

// Guards the load door map.
// INIT PC1.2.1 0x009FE6B0 XB1.2.1 ? PC1.2 0x009FE3D0 PC1.1 0x009D21F0 PC1.0 0x009C1C00 XB1.0 ?.
// DEST PC1.2.1 0x00A25DC0 XB1.2.1 ? PC1.2 0x00A25AE0 PC1.1 0x009FA070 PC1.0 0x009E89F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3BE80 XB1.2.1 0x82AF3600 PC1.2 0x00B3BE80 PC1.1 0x00AFE780 PC1.0 0x00AE4F80 XB1.0 ?. Name src: OR PDB
BSCriticalSection AStarWorld::LowPathCritSection;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067F180 XB1.2.1 0x824348F0 PC1.2 0x0067EB10 PC1.1 0x00668E20 PC1.0 0x00668F90 XB1.0 ?.
void AStarWorld::Release()
{
    if (!AStarWorld::pSpaceMap)
        return;
    AStarWorldNode::ReleaseAllData();
    while (!AStarWorld::NodeList.IsEmpty())
    {
        delete AStarWorld::NodeList.m_item;
        AStarWorld::NodeList.RemoveHead();
    }
    typedef NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*> InnerMap;
    void* pos = ((NiTPointerMap<TESForm*, InnerMap*>*)AStarWorld::pSpaceMap)->GetFirstPos();
    while (pos)
    {
        TESForm* pKey;
        InnerMap* pInner = 0;
        AStarWorld::pSpaceMap->GetNext(pos, pKey, pInner);
        if (pInner)
        {
            void* innerPos = pInner->GetFirstPos();
            while (innerPos)
            {
                TESForm* pInnerKey;
                BSSimpleList<AStarWorldNode*>* pList;
                pInner->GetNext(innerPos, pInnerKey, pList);
                if (pList)
                {
                    pList->RemoveAll();
                    delete pList;
                }
            }
            pInner->RemoveAll();
            delete pInner;
        }
    }
    ((NiTPointerMap<TESForm*, InnerMap*>*)AStarWorld::pSpaceMap)->RemoveAll();
    delete AStarWorld::pSpaceMap;
    AStarWorld::pSpaceMap = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067FD70 XB1.2.1 0x82434D28 PC1.2 0x0067F720 PC1.1 0x006699D0 PC1.0 0x00669BC0 XB1.0 ?.
void AStarWorld::AddNodeToMap(AStarWorldNode* apNode)
{
    AStarWorld::LowPathCritSection.Enter("na");
    if (apNode)
    {
        NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>* psubmap = 0;
        TESForm* pspace1 = apNode->GetSpace1Folded();
        TESForm* pspace2 = apNode->GetSpace2Folded();
        NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>* pMap;
        if (AStarWorld::pSpaceMap->GetAt(pspace1, psubmap) && (pMap = psubmap) != 0)
        {
            BSSimpleList<AStarWorldNode*>* pnodelist = 0;
            if (pMap->GetAt(pspace2, pnodelist) && pnodelist)
            {
                pnodelist->AddHead(apNode);
            }
            else
            {
                BSSimpleList<AStarWorldNode*>* pnodelist = new BSSimpleList<AStarWorldNode*>;
                pnodelist->AddHead(apNode);
                pMap->SetAt(pspace2, pnodelist);
            }
        }
        else
        {
            NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>* pMap;
            if (pspace1->GetFormType() == WRLD_ID)
                pMap = new NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>(0xBF);
            else
                pMap = new NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>(0x25);
            AStarWorld::pSpaceMap->SetAt(pspace1, pMap);
            BSSimpleList<AStarWorldNode*>* pnodelist = new BSSimpleList<AStarWorldNode*>;
            pnodelist->AddHead(apNode);
            (pMap)->SetAt(pspace2, pnodelist);
        }
        if (pspace1 != pspace2)
        {
            psubmap = 0;
            if (AStarWorld::pSpaceMap->GetAt(pspace2, psubmap) && (pMap = psubmap) != 0)
            {
                BSSimpleList<AStarWorldNode*>* pnodelist = 0;
                if (pMap->GetAt(pspace1, pnodelist) && pnodelist)
                    pnodelist->AddHead(apNode);
                else
                {
                    BSSimpleList<AStarWorldNode*>* pnodelist = new BSSimpleList<AStarWorldNode*>;
                    pnodelist->AddHead(apNode);
                    pMap->SetAt(pspace1, pnodelist);
                }
            }
            else
            {
                NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>* pMap;
                if (pspace2->GetFormType() == WRLD_ID)
                    pMap = new NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>(0xBF);
                else
                    pMap = new NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>(0x25);
                AStarWorld::pSpaceMap->SetAt(pspace2, pMap);
                BSSimpleList<AStarWorldNode*>* pnodelist = new BSSimpleList<AStarWorldNode*>;
                pnodelist->AddHead(apNode);
                (pMap)->SetAt(pspace1, pnodelist);
            }
        }
    }
    AStarWorld::LowPathCritSection.Leave();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067F340 XB1.2.1 0x82434FB0 PC1.2 0x0067ECD0 PC1.1 0x00668FE0 PC1.0 0x00669150 XB1.0 ?.
void AStarWorld::RemoveDoorFromMap(TESObjectREFR* apDoor)
{
    if (!AStarWorld::pSpaceMap)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\Oblivion\\pathfinding\\AStarWorld.cpp", 315);
        return;
    }
    AStarWorld::LowPathCritSection.Enter("na");
    if (apDoor)
    {
        DoorTeleportData* ptel = apDoor->GetTeleport();
        if (ptel && ptel->GetLinkedDoor())
        {
            TESForm* pdoorspace = (TESForm*)apDoor->GetSpace();
            TESForm* ptelspace = (TESForm*)ptel->GetLinkedDoor()->GetSpace();
            if (pdoorspace && ptelspace)
            {
                NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>* psubmap = 0;
                if (AStarWorld::pSpaceMap->GetAt(pdoorspace, psubmap) && psubmap)
                {
                    BSSimpleList<AStarWorldNode*>* pnodeliststart = 0;
                    if (psubmap->GetAt(ptelspace, pnodeliststart) && pnodeliststart)
                    {
                        BSSimpleList<AStarWorldNode*>* plist = pnodeliststart;
                        BSSimpleList<AStarWorldNode*>* plastlist = 0;
                        do
                        {
                            if (plist->IsEmpty())
                            {
                                plist = 0;
                                break;
                            }
                            if (plist->m_item->HasDoor(apDoor))
                                break;
                            plastlist = plist;
                            plist = plist->m_pkNext;
                        } while (plist);
                        if (!plist)
                        {
                            BS_ASSERT_FAIL("C:\\Projects\\tes4\\Oblivion\\pathfinding\\AStarWorld.cpp", 448);
                        }
                        else
                        {
                            AStarWorldNode* pdoornode = plist->m_item;
                            if (plastlist)
                                plastlist->Remove(pdoornode);
                            else
                                plist->RemoveHead();
                            if (pnodeliststart->IsEmpty())
                            {
                                delete pnodeliststart;
                                psubmap->RemoveAt(ptelspace);
                                if (!psubmap->GetCount())
                                {
                                    delete psubmap;
                                    psubmap = 0;
                                    AStarWorld::pSpaceMap->RemoveAt(pdoorspace);
                                }
                            }
                            if (pdoornode)
                            {
                                BSSimpleList<AStarWorldNode*>* pnodeliststart = 0;
                                psubmap = 0;
                                if (AStarWorld::pSpaceMap->GetAt(ptelspace, psubmap) && psubmap)
                                {
                                    if (psubmap->GetAt(pdoorspace, pnodeliststart) && pnodeliststart)
                                    {
                                        plist = pnodeliststart;
                                        plastlist = 0;
                                        do
                                        {
                                            if (plist->IsEmpty())
                                            {
                                                plist = 0;
                                                break;
                                            }
                                            if (plist->m_item == pdoornode)
                                                break;
                                            plastlist = plist;
                                            plist = plist->m_pkNext;
                                        } while (plist);
                                        if (plist)
                                        {
                                            if (plastlist)
                                                plastlist->Remove(pdoornode);
                                            else
                                                plist->RemoveHead();
                                            if (pnodeliststart->IsEmpty())
                                            {
                                                delete pnodeliststart;
                                                psubmap->RemoveAt(pdoorspace);
                                                if (!psubmap->GetCount())
                                                {
                                                    delete psubmap;
                                                    AStarWorld::pSpaceMap->RemoveAt(ptelspace);
                                                }
                                            }
                                            AStarWorld::NodeList.Remove(pdoornode);
                                            delete pdoornode;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    AStarWorld::LowPathCritSection.Leave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void AStarWorld::InitAStarData(TESForm* apStartSpace, const NiPoint3& aStartCoord, TESForm* apEndSpace, const NiPoint3& aEndCoord, Actor* apActor)
{
    fBestVal = FLT_MAX;
    pActor = apActor;
    pBestNode = 0;
    pStartSpace = apStartSpace;
    pEndSpace = apEndSpace;
    StartCoord = aStartCoord;
    EndCoord = aEndCoord;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00680110 XB1.2.1 0x824354C8 PC1.2 0x0067FAA0 PC1.1 0x00669D60 PC1.0 0x00669EF0 XB1.0 ?.
bool AStarWorld::BuildFullPath(TESForm* apStartSpace, const NiPoint3& aStartCoord, TESForm* apEndSpace, const NiPoint3& aEndCoord, BSSimpleList<TESObjectREFR*>* apOutList, Actor* apActor)
{
    if (!AStarWorld::pSpaceMap)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\Oblivion\\pathfinding\\AStarWorld.cpp", 601);
        return false;
    }
    bool bsuccess = false;
    if (apStartSpace && apEndSpace && apOutList && apActor)
    {
        apOutList->RemoveAll();
        if (apStartSpace == apEndSpace)
            return true;
        AStarWorld::LowPathCritSection.Enter("na");
        AStarWorldNode::InitAllData();
        AStarWorldNodeList pointlist;
        InitAStarData(apStartSpace, aStartCoord, apEndSpace, aEndCoord, apActor);
        EvaluateNodesForStartSpace(&pointlist);
        AStarWorldNode* pnode = pointlist.PopBestGoal(AStarWorld::fBestVal);
        while (pnode)
        {
#if OBLIVION_VERSION < OBLIVION_1_1_425
            TESForm* ptelspace = pnode->GetParentConnectionSpace();
            BS_ASSERT_LINE(ptelspace, "C:\\Projects\\tes4\\Oblivion\\pathfinding\\AStarWorld.cpp", 641);
            TESForm* pspace = pnode->GetTeleportSpace(ptelspace);
#else
            TESForm* pspace = pnode->GetTeleportSpace(pnode->GetParentConnectionSpace());
#endif
            if (pspace != AStarWorld::pEndSpace)
                EvaluateNodesForSpace(pspace, pnode, &pointlist);
            pnode->SetClosed(true);
            pnode = pointlist.PopBestGoal(AStarWorld::fBestVal);
        }
        AStarWorldNode* pcurrentnode = AStarWorld::pBestNode;
        if (pcurrentnode)
        {
            bsuccess = true;
            do
            {
                TESForm* pcurrentspace = pcurrentnode->GetParentConnectionSpace();
                if (!pcurrentspace)
                {
                    BS_ASSERT_LINE(!pcurrentnode->GetParentNode(), "C:\\Projects\\tes4\\Oblivion\\pathfinding\\AStarWorld.cpp", 669);
                    pcurrentspace = apStartSpace;
                }
#if OBLIVION_VERSION < OBLIVION_1_1_425
                TESObjectREFR* pdoor = pcurrentnode->GetDoorForValidSpace(pcurrentspace);
                BS_ASSERT_LINE(pdoor, "C:\\Projects\\tes4\\Oblivion\\pathfinding\\AStarWorld.cpp", 675);
                apOutList->AddHead(pdoor);
#else
                apOutList->AddHead(pcurrentnode->GetDoorForValidSpace(pcurrentspace));
#endif
                pcurrentnode = pcurrentnode->GetParentNode();
                if (!pcurrentnode)
                    break;
                if (pcurrentnode == pcurrentnode->GetParentNode())
                {
                    Warning("Loop found in low path. Failing.");
                    apOutList->RemoveAll();
                    bsuccess = false;
                    break;
                }
            } while (true);
        }
        AStarWorld::LowPathCritSection.Leave();
    }
    return bsuccess;
}


class Actor;

// Opens the neighbours of a node reached through a teleport.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067F830 XB1.2.1 0x82435B08 PC1.2 0x0067F1C0 PC1.1 0x006694C0 PC1.0 0x00669640 XB1.0 ?.
void AStarWorld::EvaluateNodesForSpace(TESForm* apSpace, AStarWorldNode* apParentNode, AStarWorldNodeList* apOutList)
{
    if (!apSpace || !apOutList || !apParentNode)
        return;
    NiPoint3 telcoord;
    if (apParentNode->GetCoordForSpace(apSpace, telcoord))
    {
        NiTPointerMap<TESForm*, BSSimpleList<AStarWorldNode*>*>* psubmap = 0;
        if (!AStarWorld::pSpaceMap->GetAt(apSpace, psubmap) || !psubmap)
            return;
        void* iter = psubmap->GetFirstPos();
        if (!iter)
            return;
        do
        {
            TESForm* pKey;
            BSSimpleList<AStarWorldNode*>* pnodelist = 0;
            psubmap->GetNext(iter, pKey, pnodelist);
            for (; pnodelist; pnodelist = pnodelist->m_pkNext)
            {
                if (pnodelist->IsEmpty())
                    break;
                AStarWorldNode* pchild = pnodelist->m_item;
                if (!pchild->ValidFromSpace(apSpace))
                    continue;
                float fnewgoal = (float)(AStarWorldNode::CalcCost(apSpace, telcoord, pchild, AStarWorld::pActor, true)
                    + apParentNode->GetGoal());
                bool bnodeseen = false;
                if (pchild->IsOpen() || pchild->IsClosed())
                {
                    bnodeseen = true;
                    if (fnewgoal >= pchild->GetGoal())
                        continue;
                }
                pchild->SetGoal(fnewgoal);
                pchild->SetParentNode(apParentNode, apSpace);
                if (!pchild->IsOpen() && pchild->GetGoal() < AStarWorld::fBestVal)
                {
                    pchild->SetOpen(true);
                    apOutList->AddNode(pchild);
                }
                else if (bnodeseen)
                    apOutList->UpdateNodePosition(pchild);
                if (pchild->GetTeleportSpace(apSpace) == AStarWorld::pEndSpace)
                {
                    float fval = (float)(pchild->GetGoal()
                        + AStarWorldNode::CalcCost(AStarWorld::pEndSpace, AStarWorld::EndCoord, pchild, AStarWorld::pActor, false));
                    if (!AStarWorld::pBestNode || fval < AStarWorld::fBestVal)
                    {
                        AStarWorld::fBestVal = fval;
                        AStarWorld::pBestNode = pchild;
                    }
                }
            }
        } while (iter);
    }
    else
        Warning("Failed to find coord for space.");
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067F0A0 XB1.2.1 ? PC1.2 0x0067EA80 PC1.1 0x00668D90 PC1.0 0x00668EE0 XB1.0 ?.
bool AStarWorld::GetIgnoringLocks()
{
    return AStarWorld::bIgnoreLocks;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067F0B0 XB1.2.1 ? PC1.2 0x0067EA90 PC1.1 0x00668DA0 PC1.0 0x00668EF0 XB1.0 ?.
void AStarWorld::SetIgnoringLocks(bool abVal)
{
    AStarWorld::bIgnoreLocks = abVal;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067F0C0 XB1.2.1 ? PC1.2 0x0067EAA0 PC1.1 0x00668DB0 PC1.0 0x00668F00 XB1.0 ?.
bool AStarWorld::GetIgnoreMinimalUse()
{
    return AStarWorld::bIgnoreMinimalUse;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067F0D0 XB1.2.1 ? PC1.2 0x0067EAB0 PC1.1 0x00668DC0 PC1.0 0x00668F10 XB1.0 ?.
void AStarWorld::SetIgnoreMinimalUse(bool abVal)
{
    AStarWorld::bIgnoreMinimalUse = abVal;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067F0E0 XB1.2.1 ? PC1.2 0x0067EAC0 PC1.1 0x00668DD0 PC1.0 0x00668F20 XB1.0 ?.
bool AStarWorld::GetAllowDisabledDoors()
{
    return AStarWorld::bAllowDisabledDoors;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067F0F0 XB1.2.1 ? PC1.2 0x0067EAD0 PC1.1 0x00668DE0 PC1.0 0x00668F30 XB1.0 ?.
void AStarWorld::SetAllowDisabledDoors(bool abVal)
{
    AStarWorld::bAllowDisabledDoors = abVal;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00668DF0 PC1.0 ? XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0067F130 XB1.2.1 0x822290F8 PC1.2 0x00452AE0 PC1.1 0x00415D30 PC1.0 0x0042F720 XB1.0 ?.
void NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>::SetValue(NiTMapItem<const NiObject*, unsigned int>* item, const NiObject* key, UInt32 value)
{
    item->m_key = key;
    item->m_val = value;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0067F130 XB1.2.1 ? PC1.2 F0x00452AE0 PC1.1 F0x00415D30 PC1.0 F0x0042F720 XB1.0 ?.
void NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>::SetValue(NiTMapItem<NiObject*, NiObject*>* pkItem, NiObject* key, NiObject* val)
{
    pkItem->m_key = key;
    pkItem->m_val = val;
}

// Out-of-line copy of RemoveHead.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067F100 XB1.2.1 ? PC1.2 0x00628BD0 PC1.1 0x00452980 PC1.0 0x00603490 XB1.0 ?.
template void BSSimpleList<void*>::RemoveHead();

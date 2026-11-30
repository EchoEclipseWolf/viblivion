// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/AStarNode.cpp).
#include <intrin.h>
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "BSShared/BSAssert.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/WaypointNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "TESShared/TES.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESWorldSpace.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkConvert.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkdynamics/world/hkWorld.h>
#include <math.h>
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include <stdio.h>
#include "TESShared/Animation.h"
#include "TESShared/GridCell.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESWaterForm.h"
#include <xmmintrin.h>

extern SettingT<GameSettingCollection> fPathSpaceExitPenalty;
extern SettingT<GameSettingCollection> fPathWaterExitPenalty;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool AStarNode::IsSpaceNode()
{
    return (cAstarFlags >> 6) & 1;
}


class AStarNode;
template <class T0, class T1> class NiTListBase;
template <class T0, class T1> class NiTPointerListBase;
template <class T0> class DFALL;

// FUNCTION PC1.2.1 0x0067D740 XB1.2.1 0x82434548 PC1.2 0x0067D120 PC1.1 0x00667E80 PC1.0 0x00667FA0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0067E140 XB1.2.1 0x82433B30 PC1.2 0x0067DB20 PC1.1 0x006683F0 PC1.0 0x00668510 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067EDA0 XB1.2.1 ? PC1.2 0x0067E780 PC1.1 0x00668B00 PC1.0 0x00668C50 XB1.0 ?.
void AStarNode::ClearAStarData()
{
    fFitness = 0.0f;
    fGoal = 0.0f;
    fHeuristic = 0.0f;
    pParentNode = 0;
    cAstarFlags &= 0x68;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067EC50 XB1.2.1 ? PC1.2 0x0067E630 PC1.1 0x006689D0 PC1.0 0x00668B00 XB1.0 ?.
void AStarNode::SetFitness()
{
    fFitness = fHeuristic + fGoal;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067EC60 XB1.2.1 ? PC1.2 0x0067E640 PC1.1 0x006689E0 PC1.0 0x00668B10 XB1.0 ?.
float AStarNode::GetGoal()
{
    return fGoal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067EC70 XB1.2.1 ? PC1.2 0x0067E650 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
void AStarNode::SetGoal(float afVal)
{
    fGoal = afVal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067EC80 XB1.2.1 ? PC1.2 0x0067E660 PC1.1 F0x00461E50 PC1.0 F0x00668B30 XB1.0 ?.
void AStarNode::SetHeuristic(float afVal)
{
    fHeuristic = afVal;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067EC90 XB1.2.1 ? PC1.2 0x0067E670 PC1.1 0x006689F0 PC1.0 0x00668B40 XB1.0 ?.
bool AStarNode::IsClosed()
{
    return ((SInt8)cAstarFlags & (1 << 1)) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067ECF0 XB1.2.1 ? PC1.2 0x0067E6D0 PC1.1 0x00668A50 PC1.0 0x00668BA0 XB1.0 ?.
bool AStarNode::IsWadeNode()
{
    return ((SInt8)cAstarFlags & (1 << 3)) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067ED00 XB1.2.1 ? PC1.2 0x0067E6E0 PC1.1 0x00668A60 PC1.0 0x00668BB0 XB1.0 ?.
void AStarNode::SetWadeNode(bool abVal)
{
    if (abVal)
        cAstarFlags |= 0x08;
    else
        cAstarFlags &= ~0x08;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067ED20 XB1.2.1 ? PC1.2 0x0067E700 PC1.1 0x00668A80 PC1.0 0x00668BD0 XB1.0 ?.
bool AStarNode::IsSwimNode()
{
    return ((SInt8)cAstarFlags & (1 << 4)) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067ED30 XB1.2.1 ? PC1.2 0x0067E710 PC1.1 0x00668A90 PC1.0 0x00668BE0 XB1.0 ?.
void AStarNode::SetSwimNode(bool abVal)
{
    if (abVal)
        cAstarFlags |= 0x10;
    else
        cAstarFlags &= ~0x10;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067ED50 XB1.2.1 ? PC1.2 0x0067E730 PC1.1 0x00668AB0 PC1.0 0x00668C00 XB1.0 ?.
void AStarNode::SetSpaceNode(bool abVal)
{
    if (abVal)
        cAstarFlags |= 0x40;
    else
        cAstarFlags &= ~0x40;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067ED70 XB1.2.1 ? PC1.2 0x0067E750 PC1.1 0x00668AD0 PC1.0 0x00668C20 XB1.0 ?.
bool AStarNode::IsDisabled()
{
    return ((SInt8)cAstarFlags & (1 << 5)) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067ED80 XB1.2.1 ? PC1.2 0x0067E760 PC1.1 0x00668AE0 PC1.0 0x00668C30 XB1.0 ?.
void AStarNode::SetDisabled(bool abVal)
{
    if (abVal)
        cAstarFlags |= 0x20;
    else
        cAstarFlags &= ~0x20;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067EC40 XB1.2.1 ? PC1.2 0x0067E620 PC1.1 0x006689C0 PC1.0 0x00668AF0 XB1.0 ?.
float AStarNode::GetFitness()
{
    return fFitness;
}




// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067F030 XB1.2.1 0x824347B0 PC1.2 0x0067EA10 PC1.1 0x00668D20 PC1.0 0x00668E70 XB1.0 ?.
AStarNode* AStarNodeList::PopBestFitness()
{
    float fbestfit = 3.402823466e+38f;
    Node* foundpos = 0;
    Node* pRemovePos = foundpos;
    AStarNode* pbestnode = 0;
    Node* it = (Node*)m_pkHead;
    if (it)
    {
        do
        {
            AStarNode* pnode = it->m_element;
            if (pnode && pnode->fFitness < fbestfit)
            {
                pbestnode = pnode;
                fbestfit = pnode->fFitness;
                foundpos = it;
            }
            it = it->m_pkNext;
        } while (it);
        pRemovePos = foundpos;
        if (pbestnode && foundpos)
            RemovePos(pRemovePos);
    }
    return pbestnode;
}

// Shares its code with NonActorMagicCaster::SetCurrentSpell.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A2FC0 XB1.2.1 ? PC1.2 F0x009008D0 PC1.1 F0x0068B350 PC1.0 F0x00668AE0 XB1.0 ?.
void AStarNode::SetParentNode(AStarNode* apParent)
{
    pParentNode = apParent;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: EXE.
// FUNCTION PC1.2.1 F0x0067E0E0 XB1.2.1 F0x824345A0 PC1.2 F0x0067DAC0 PC1.1 0x006683A0 PC1.0 0x006684C0 XB1.0 ?.
NiTList<AStarNode*>::~NiTList()
{
}
#endif

// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x0067EFE0 XB1.2.1 0x82434728 PC1.2 0x0067E9C0 PC1.1 0x00668CD0 PC1.0 0x00668E20 XB1.0 ?.
void NiTList<AStarNode*>::AddHead(AStarNode* apElement)
{
    if (!apElement)
        return;
    Node* pNode = (Node*)NewNode();
    pNode->m_element = apElement;
    pNode->m_pkPrev = 0;
    pNode->m_pkNext = (Node*)m_pkHead;
    if (m_pkHead)
        ((Node*)m_pkHead)->m_pkPrev = pNode;
    else
        m_pkTail = pNode;
    m_pkHead = pNode;
    ++m_uiCount;
}

// FUNCTION PC1.2.1 0x0067EDC0 XB1.2.1 ? PC1.2 0x0067E7A0 PC1.1 0x00668CB0 PC1.0 0x00668E00 XB1.0 ?.
AStarNode::AStarNode()
{
    fFitness = 0.0f;
    fGoal = 0.0f;
    fHeuristic = 0.0f;
    pParentNode = 0;
    cAstarFlags = 0;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
AStarNode::~AStarNode()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
AStarNode* AStarNode::GetParentNode()
{
    return pParentNode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067EDE0 XB1.2.1 0x82434628 PC1.2 0x0067E7C0 PC1.1 0x00668B20 PC1.0 0x00668C70 XB1.0 ?.
float AStarNode::CalcCost(TESPathGridPoint* apStartPoint, TESPathGridPoint* apDestPoint, Actor* apActor)
{
    float fh = 3.402823466e+38f;
    if (apStartPoint && apDestPoint && apActor)
    {
        float fpenalty = apActor->CalcPointDesirability(apDestPoint);
        UInt32 uiFrom = (SInt8)apStartPoint->cAstarFlags;
        UInt32 uiTo = (SInt8)apDestPoint->cAstarFlags;
        bool bToWater = (uiTo >> 3) & 1;
        bool bFromWater = (uiFrom >> 3) & 1;
        if (bToWater != bFromWater)
            fpenalty += fPathWaterExitPenalty.uValue.f;
        bool bToSpace = (uiTo >> 6) & 1;
        bool bFromSpace = (uiFrom >> 6) & 1;
        if (bToSpace != bFromSpace)
            fpenalty += fPathSpaceExitPenalty.uValue.f;
        if (fpenalty > 0.0f)
        {
            const NiPoint3* pTo = &apDestPoint->GetCoord();
            const NiPoint3* pFrom = &apStartPoint->GetCoord();
            NiPoint3 kDelta;
            kDelta.x = pFrom->x - pTo->x;
            kDelta.y = pFrom->y - pTo->y;
            kDelta.z = pFrom->z - pTo->z;
            fh = kDelta.Length() + fpenalty;
        }
        else
            fh = 0.0f;
    }
    return fh;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067EF50 XB1.2.1 ? PC1.2 0x0067E8A0 PC1.1 0x00668BF0 PC1.0 0x00668DA0 XB1.0 ?.
float AStarNode::CalcHeuristicRoad(TESConnectedPoint* apPoint, TESConnectedPoint* apDestPoint)
{
    float fh = 3.402823466e+38f;
    if (apPoint && apDestPoint)
    {
        NiPoint3 kDelta = apPoint->GetCoord() - apDestPoint->GetCoord();
        fh = kDelta.Length();
    }
    return fh;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067EEC0 XB1.2.1 ? PC1.2 0x0067E930 PC1.1 0x00668C50 PC1.0 0x00668D40 XB1.0 ?.
float AStarNode::CalcHeuristic(TESPathGridPoint* apPoint, TESPathGridPoint* apDestPoint)
{
    float fh = 3.402823466e+38f;
    if (apPoint && apDestPoint)
    {
        NiPoint3 kDelta = apPoint->GetCoord() - apDestPoint->GetCoord();
        fh = kDelta.Length() * 2.0f;
    }
    return fh;
}

// Implicit destructor (jmp to base dtor); referenced from EH unwind funclets.
// FUNCTION PC1.2.1 0x0067E600 XB1.2.1 ? PC1.2 0x0067DFE0 PC1.1 F0x006683A0 PC1.0 F0x006684C0 XB1.0 ? AStarNodeList::~AStarNodeList.

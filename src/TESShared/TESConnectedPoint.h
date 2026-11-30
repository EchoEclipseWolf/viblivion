// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESConnectedPoint.h).
#ifndef TESSHARED_TESCONNECTEDPOINT_H
#define TESSHARED_TESCONNECTEDPOINT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESRoad.h"

class NiPoint3;

// Point of a road. Only the members used so far are declared.
// Type location src: OR PDB.
// CLASS TESConnectedPoint. Name src: OR PDB
class TESConnectedPoint : public AStarNode
{
public:
    // FUNCTION PC1.2.1 0x004BEF70 XB1.2.1 ? PC1.2 0x004BEEB0 PC1.1 0x004B5C30 PC1.0 0x004B5D50 XB1.0 ?.
    TESConnectedPoint();
    // FUNCTION PC1.2.1 0x004BEFA0 XB1.2.1 ? PC1.2 0x004BEEE0 PC1.1 0x004B5C70 PC1.0 0x004B5D90 XB1.0 ?.
    ~TESConnectedPoint();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BEF40 XB1.2.1 ? PC1.2 0x004E7C30 PC1.1 0x004B5C10 PC1.0 0x004DDE10 XB1.0 ?.
    const NiPoint3& GetCoord();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BEF50 XB1.2.1 ? PC1.2 0x004E7C40 PC1.1 0x004DDBF0 PC1.0 0x005104C0 XB1.0 ?.
    void SetCoord(const NiPoint3& arCoord);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BEFE0 XB1.2.1 0x821F3320 PC1.2 0x004BEF20 PC1.1 0x004B5C90 PC1.0 0x004B5DB0 XB1.0 ?.
    void AddConnection(TESConnectedPoint* point);

protected:
    NiPoint3 PointCoord;                               // 14 NiPoint3. Name src: OR PDB
    BSSimpleList<TESConnectedPoint*> ConnectList; // 20. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E7DE0 XB1.2.1 ? PC1.2 0x006D06E0 PC1.1 0x004B5C20 PC1.0 0x004DDE20 XB1.0 ?.
    BSSimpleList<TESConnectedPoint*>* GetConnections();
};

// Finds the point of a list nearest to a position and writes its distance.

#endif

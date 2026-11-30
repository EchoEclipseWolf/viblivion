// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESRoad.h).
#ifndef TESSHARED_TESROAD_H
#define TESSHARED_TESROAD_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESForm.h"

class TESConnectedPoint;

class TESWorldSpace;
class NiPoint3;

template <> NiTPointerMap<unsigned int, BSSimpleList<TESConnectedPoint*>*>::~NiTPointerMap();

// Road (ROAD) of a worldspace.
// Type location src: OR PDB.
// CLASS TESRoad. Name src: EXE
class TESRoad : public TESForm
{
    friend class TESDataHandler;
    friend class TESWorldSpace;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8DB0 XB1.2.1 ? PC1.2 0x004E8D10 PC1.1 0x004DEBB0 PC1.0 0x004DEDD0 XB1.0 ?.
    TESConnectedPoint* FindClosestRoadPointInList(const NiPoint3& aCoord, BSSimpleList<TESConnectedPoint*>* apList, float& afOutDist);
    // Road points of the cell at cell coordinates.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8222AC30 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESConnectedPoint*>* GetCellPointList(SInt32 aiX, SInt32 aiY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8740 XB1.2.1 0x82229D58 PC1.2 0x004E85B0 PC1.1 0x004DE4E0 PC1.0 0x004DE700 XB1.0 ?.
    virtual TESForm* CreateDuplicateForm(bool autoEditorID, NiTPointerMap<TESForm*, TESForm*>* cloneMap);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8BF0 XB1.2.1 0x8222ABC0 PC1.2 0x004E8B50 PC1.1 0x004DE710 PC1.0 0x004DE930 XB1.0 ?.
    virtual void SetAltered(bool abAltered);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8AF0 XB1.2.1 0x8222AA48 PC1.2 0x004E8A50 PC1.1 0x004DE600 PC1.0 0x004DE820 XB1.0 ?.
    virtual bool SavesBefore(FORM* apGroupFORM);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E89F0 XB1.2.1 0x8222A888 PC1.2 0x004E8950 PC1.1 0x004DE510 PC1.0 0x004DE730 XB1.0 ?.
    virtual bool SavesBefore(TESForm* form);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8B30 XB1.2.1 0x8222AAA0 PC1.2 0x004E8A90 PC1.1 0x004DE640 PC1.0 0x004DE860 XB1.0 ?.
    virtual bool BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8BA0 XB1.2.1 0x8222AB58 PC1.2 0x004E8B00 PC1.1 0x004DE6B0 PC1.0 0x004DE8D0 XB1.0 ?.
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8C20 XB1.2.1 0x8222ADB0 PC1.2 0x004E8B80 PC1.1 0x004DEA10 PC1.0 0x004DEC30 XB1.0 ?.
    void ClearAllRoadPoints();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8D00 XB1.2.1 0x8222AF20 PC1.2 0x004E8C60 PC1.1 0x004DEB10 PC1.0 0x004DED30 XB1.0 ?.
    TESConnectedPoint* GetRoadPointByCoord(const NiPoint3& aCoord);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E9060 XB1.2.1 0x8222ACC8 PC1.2 0x004E8FC0 PC1.1 0x004DEDC0 PC1.0 0x004DEFE0 XB1.0 ?.
    void AddRoadPoint(TESConnectedPoint* apPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E9A50 XB1.2.1 0x82229DB0 PC1.2 0x004E99B0 PC1.1 0x004DF7F0 PC1.0 0x004DFA10 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E9CA0 XB1.2.1 0x8222A128 PC1.2 0x004E9C00 PC1.1 0x004DFA40 PC1.0 0x004DFC60 XB1.0 ?.
    virtual bool Load(TESFile* file);
    
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E9050 XB1.2.1 0x82229D50 PC1.2 0x004E8FB0 PC1.1 0x004DEDB0 PC1.0 0x004DEFD0 XB1.0 ?.
    virtual void ClearData();                               // 06
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E87C0 XB1.2.1 0x8222A500 PC1.2 0x004E8720 PC1.1 0x004DE740 PC1.0 0x004DE960 XB1.0 ?.
    virtual void Save();                                  // 09
    // FUNCTION PC1.2.1 0x004E99E0 XB1.2.1 ? PC1.2 0x004E9940 PC1.1 0x004DF790 PC1.0 0x004DF9B0 XB1.0 ?.
    virtual ~TESRoad();
    // FUNCTION PC1.2.1 0x004E8FA0 XB1.2.1 0x82229C40 PC1.2 0x004E8F00 PC1.1 0x004DF6F0 PC1.0 0x004DF910 XB1.0 ?.
    TESRoad();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E9150 XB1.2.1 0x8222B050 PC1.2 0x004E90B0 PC1.1 0x004DEEC0 PC1.0 0x004DF0E0 XB1.0 ?.
    TESConnectedPoint* FindClosestRoadPoint(const NiPoint3& aCoord);
    // Clears the search state of the road points.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E8E80 XB1.2.1 0x8222B7F8 PC1.2 0x004E8DE0 PC1.1 0x004DEC40 PC1.0 0x004DEE60 XB1.0 ?.
    void ClearAStarData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E94C0 XB1.2.1 0x8222B348 PC1.2 0x004E9420 PC1.1 0x004DF250 PC1.0 0x004DF470 XB1.0 ?.
    bool BuildRoadPath(const NiPoint3& aStartCoord, const NiPoint3& aDestCoord, class WaypointList* apOutList);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E97F0 XB1.2.1 0x8222B5F0 PC1.2 0x004E9750 PC1.1 0x004DF500 PC1.0 0x004DF720 XB1.0 ?.
    bool InsertRoadPathInPathLowTargets(BSSimpleList<class PathLowTarget*>* apList, class PathLowTarget* apInsertAfter,
                                        const NiPoint3& aStartCoord, const NiPoint3& aDestCoord);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESWorldSpace* GetWorldSpace() { return pParentWorld; }

protected:
    UInt32 iPointCount;                   // 18. Name src: OR PDB
    NiTPointerMap<unsigned int, BSSimpleList<TESConnectedPoint*>*> PointMap;    // 1C. Name src: OR PDB
    TESWorldSpace* pParentWorld;      // 2C. Name src: OR PDB
};

#endif

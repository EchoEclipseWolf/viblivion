// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionPoint.h).
#ifndef TESSHARED_REGIONSYSTEM_TESREGIONPOINT_H
#define TESSHARED_REGIONSYSTEM_TESREGIONPOINT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/RegionSystem/TESRegionGrassObjectList.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"
#include "TESShared/RegionSystem/TESRegionDataDef.h"
#include "TESShared/TESWeatherList.h"

// A 2D point of a region.
// Type location src: OR PDB.
// CLASS TESRegionPoint. Name src: OR PDB
class TESRegionPoint
{
    friend class TESRegionGrassObject;
    friend class TESRegionList;
    friend class TESRegionPointList;
public:
    // FUNCTION PC1.2.1 0x004A6920 XB1.2.1 ? PC1.2 0x004A6760 PC1.1 0x0055C6E0 PC1.0 0x0055CD30 XB1.0 ?.
    TESRegionPoint();
    // Takes the x and y of a 3D position.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6950 XB1.2.1 ? PC1.2 0x004A6790 PC1.1 F0x0049F250 PC1.0 F0x0049F370 XB1.0 ?.
    TESRegionPoint(const NiPoint3& pos);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6970 XB1.2.1 ? PC1.2 0x004A67B0 PC1.1 0x00708960 PC1.0 0x00708B40 XB1.0 ?.
    TESRegionPoint(float x, float y);
    // FUNCTION PC1.2.1 0x004A6930 XB1.2.1 ? PC1.2 0x004A6770 PC1.1 0x0049F250 PC1.0 0x0049F370 XB1.0 ?.
    TESRegionPoint(const TESRegionPoint& arOther);
    // Copies the point into another one, or into a new one when none is given.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6A20 XB1.2.1 0x821D5EA0 PC1.2 0x004A6860 PC1.1 0x0049F2F0 PC1.0 0x0049F410 XB1.0 ?.
    TESRegionPoint* Copy(TESRegionPoint* apOut);

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6AA0 XB1.2.1 ? PC1.2 0x004A68E0 PC1.1 0x0049F370 PC1.0 0x0049F490 XB1.0 ?.
    static float XIntercept(TESRegionPoint* apVertex1, TESRegionPoint* apVertex2, float afTestY);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6AF0 XB1.2.1 ? PC1.2 0x004A6930 PC1.1 0x0049F3B0 PC1.0 0x0049F4D0 XB1.0 ?.
    static bool LineSegmentsIntersect(TESRegionPoint* apP1, TESRegionPoint* apP2, TESRegionPoint* apR1, TESRegionPoint* apR2);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6A60 XB1.2.1 ? PC1.2 0x004A68A0 PC1.1 0x0049F340 PC1.0 0x0049F460 XB1.0 ?.
    float GetDistanceSquared(const TESRegionPoint* apOther) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6D20 XB1.2.1 ? PC1.2 0x004A6B60 PC1.1 0x0049F5F0 PC1.0 0x0049F710 XB1.0 ?.
    float GetDistance(const TESRegionPoint* apOther) const;
    bool operator==(const TESRegionPoint& arOther) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetX() const { return Point.x; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetY() const { return Point.y; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetX(float afX) { Point.x = afX; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetY(float afY) { Point.y = afY; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2 GetAsNiPoint2() const
    {
        NiPoint2 kPoint;
        kPoint.x = Point.x;
        kPoint.y = Point.y;
        return kPoint;
    }

private:
    NiPoint2 Point;                   // 00. Name src: OR PDB
};

#endif // TESSHARED_REGIONSYSTEM_TESREGIONPOINT_H

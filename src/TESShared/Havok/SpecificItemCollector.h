// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/SpecificItemCollector.h).
#ifndef TESSHARED_SPECIFICITEMCOLLECTOR_H
#define TESSHARED_SPECIFICITEMCOLLECTOR_H

#include "BSHavok/bhkCollisionFilter.h"
#include "Havok/sdk/include/physics/hkcollide/agent/hkCdBody.h"
#include "Havok/sdk/include/physics/hkcollide/agent/hkCollidable.h"
#include "Havok/sdk/include/physics/hkcollide/collector/raycollector/hkClosestRayHitCollector.h"
#include "Types.h"
class MobileObject;

// Type location src: OR PDB.
// CLASS SpecificItemCollector. Name src: EXE
class SpecificItemCollector : public hkClosestRayHitCollector
{
protected:
    // Layer mask added to the pick layer. Name src: OR PDB
    static const UInt32 iColFlags = 0xA277F;
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005359E0 XB1.2.1 ? PC1.2 F0x00535990 PC1.1 F0x0052A460 PC1.0 F0x0052A9B0 XB1.0 ?.
    SpecificItemCollector(COL_LAYER aePick, MobileObject* apMob);
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Init(COL_LAYER aePick, CFilter& arFilter);
public:
    // Only keeps hits on the wanted collision layer and system group. Name src: Havok
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005359A0 XB1.2.1 0x82289E28 PC1.2 0x005358B0 PC1.1 0x0052A380 PC1.0 0x0052A8D0 XB1.0 ?.
    virtual void addRayHit(const hkCdBody& arBody, const hkShapeRayCastOutput& arHitInfo);

protected:
    CFilter iFilter;                // 40. Name src: OR PDB
};

#endif

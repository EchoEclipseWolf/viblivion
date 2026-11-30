// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/SpecificItemCollector.cpp).
#include "BSHavok/bhkCollisionFilter.h"
#include "Oblivion/AI/MobileObject.h"
#include "TESShared/Havok/SpecificItemCollector.h"


// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void SpecificItemCollector::Init(COL_LAYER aePick, CFilter& arFilter)
{
    iFilter = arFilter;
    SInt32 idx = aePick;
    if (idx < 0x18)
        idx = 0x1C;
    bhkCollisionFilter::SetCollisionFlags((COL_LAYER)idx, (1 << arFilter.GetLayer()) | iColFlags);
}

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x005359E0 XB1.2.1 ? PC1.2 F0x00535990 PC1.1 0x0052A460 PC1.0 0x0052A9B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00535A00 XB1.2.1 0x82289D90 PC1.2 0x005358F0 PC1.1 0x0052A3C0 PC1.0 0x0052A910 XB1.0 ?.
SpecificItemCollector::SpecificItemCollector(COL_LAYER aePick, MobileObject* apMob) : iFilter(0)
{
    if (apMob)
    {
        CFilter ifltr = apMob->GetCollisionFilter();
        Init(aePick, ifltr);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005359A0 XB1.2.1 0x82289E28 PC1.2 0x005358B0 PC1.1 0x0052A380 PC1.0 0x0052A8D0 XB1.0 ?.
void SpecificItemCollector::addRayHit(const hkCdBody& arBody, const hkShapeRayCastOutput& arHitInfo)
{
    UInt32 info = arBody.getRootCollidable()->getCollisionFilterInfo();
    if (iFilter.GetLayer() != CFilter(info).GetLayer() || CFilter(info).GetGroup() == iFilter.GetGroup())
        hkClosestRayHitCollector::addRayHit(arBody, arHitInfo);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkCollisionFilter::SetCollisionFlags(COL_LAYER aeLayer, UInt32 auiFlags)
{
    iLayerFlagA[aeLayer] = auiFlags;
}

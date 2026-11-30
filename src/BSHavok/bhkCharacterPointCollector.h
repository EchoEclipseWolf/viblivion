// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterPointCollector.h).
#ifndef BSHAVOK_BHKCHARACTERPOINTCOLLECTOR_H
#define BSHAVOK_BHKCHARACTERPOINTCOLLECTOR_H

#include <hkbase/htl/hkArray.h>
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkCharacterPointCollector. Name src: EXE
class bhkCharacterPointCollector : public hkAllCdPointCollector
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum bhkCollisionObjectState
    {
        COLLISION_OBJECT_NEW = 0,
        COLLISION_OBJECT_REMOVED = 1,
        COLLISION_OBJECT_UNTOUCHED = 2,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ContactFeatureType
    {
        CONTACTFEATURE_INVALID = 0,
        CONTACTFEATURE_FACE = 1,
        CONTACTFEATURE_NONFACE = 2,
        CONTACTFEATURE_MAX_ID = 3,
    };
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008CEA50 XB1.2.1 0x827AA518 PC1.2 0x00726D20 PC1.1 0x007A2980 PC1.0 0x007A28D0 XB1.0 ?.
    bhkCharacterPointCollector(bhkCharacterPointCollector* apStartCollector);
    // FUNCTION PC1.2.1 0x008CEAC0 XB1.2.1 0x827E4850 PC1.2 0x00726D90 PC1.1 0x007A2A00 PC1.0 0x007A2950 XB1.0 ?.
    ~bhkCharacterPointCollector();
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* p) { hkMemory::getInstance().deallocateChunk(p, 8, (HK_MEMORY_CLASS)0x1C); }
    // Records a touching point: tracks the entity, keeps the hit and flags triangle hits facing the character.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008CED20 XB1.2.1 0x827E4AC0 PC1.2 0x00726FF0 PC1.1 0x007A2C50 PC1.0 0x007A2BA0 XB1.0 ?.
    virtual void addCdPoint(const hkCdPoint& event);
    // Whether the first point lies in front of the second contact plane.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE690 XB1.2.1 ? PC1.2 0x00726960 PC1.1 0x007A2590 PC1.0 0x007A2520 XB1.0 ?.
    hkBool causesRejection(hkRootCdPoint& arA, hkRootCdPoint& arB);
    // Drops hits that lie behind another hit plane, also against the owner's hits.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE770 XB1.2.1 0x827E4378 PC1.2 0x00726A40 PC1.1 0x007A26C0 PC1.0 0x007A2610 XB1.0 ?.
    void filterOutEdgeHits();
    // Resets the collected hits for the next step.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE8F0 XB1.2.1 0x827E4618 PC1.2 0x00726BC0 PC1.1 0x007A2820 PC1.0 0x007A2770 XB1.0 ?.
    void handleCollisions();
    // Releases the entities and empties the lists.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008CE720 XB1.2.1 0x827E4318 PC1.2 0x007269F0 PC1.1 0x007A2630 PC1.0 0x007A25C0 XB1.0 ?.
    virtual void reset();

    // 0x1C8-byte object; members unresolved, padded for enclosing layouts (bhkCharacterProxy keeps one
    // at +0x10).
    bhkCharacterPointCollector* m_startCollector;                         // 1A0 (hkAllCdPointCollector ends at 0x1A0). Name src: OR PDB
protected:
    hkArray<class hkWorldObject*> m_collidingObjects;// 1A4 released by the destructor. Name src: OR PDB
    hkArray<bhkCollisionObjectState> m_collisionStates;     // 1B0. Name src: OR PDB
    hkArray<hkRootCdPoint> m_collisionPoints; // 1BC. Name src: OR PDB
};

#endif

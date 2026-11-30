// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/TESArrowTargetListener.h).
#ifndef TESSHARED_TESARROWTARGETLISTENER_H
#define TESSHARED_TESARROWTARGETLISTENER_H

#include "BSHavok/bhkWorld.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"

class bhkRigidBody;
class NiAVObject;

// A body that arrows stuck into, with the arrows' mass and count.
// Type location src: inferred.
// CLASS ArrowTargetGroup. Name src: OR PDB
struct ArrowTargetGroup
{
    bhkRigidBody* pBody;            // 00. Name src: OR PDB
    NiAVObject* pObject;            // 04. Name src: OR PDB
    float fTotalMass;               // 08. Name src: OR PDB
    SInt32 iArrowCount;             // 0C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS TESArrowTargetListener. Name src: EXE
class TESArrowTargetListener : public bhkArrowTargetListener
{
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00535B10 XB1.2.1 0x82289F30 PC1.2 0x00535A20 PC1.1 0x0052A4F0 PC1.0 0x0052AA40 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity* apEntity);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x00535B10 XB1.2.1 ? PC1.2 F0x00535A20 PC1.1 F0x0052A4F0 PC1.0 F0x0052AA40 XB1.0 ?.
    virtual void entityDeletedCallback(hkEntity* apEntity);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Update(float __formal)
    {
    }
    // FUNCTION PC1.2.1 F0x004CD260 XB1.2.1 ? PC1.2 F0x004CD2B0 PC1.1 F0x004C1DF0 PC1.0 F0x004C1C10 XB1.0 ?.
    virtual ~TESArrowTargetListener();
    // FUNCTION PC1.2.1 0x005360F0 XB1.2.1 0x82289ED0 PC1.2 0x00535FE0 PC1.1 0x0052AB40 PC1.0 0x0052B090 XB1.0 ?.
    TESArrowTargetListener();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00535BE0 XB1.2.1 0x8228A078 PC1.2 0x00535AF0 PC1.1 0x0052A5C0 PC1.0 0x0052AB10 XB1.0 ?.
    static void AddArrowTarget(hkVector4& aArrowCenterOfMassWorld, NiAVObject* apTargetObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00535DD0 XB1.2.1 0x8228A328 PC1.2 0x00535CE0 PC1.1 0x0052A7A0 PC1.0 0x0052ACF0 XB1.0 ?.
    static void RemoveArrowTarget(hkVector4& aArrowCenterOfMassWorld, NiAVObject* apTargetObject);
protected:
    // GLOBAL PC1.2.1 0x00B36594 XB1.2.1 ? PC1.2 0x00B36594 PC1.1 0x00AF4F2C PC1.0 0x00ADC2C4 XB1.0 ?. Name src: OR PDB
    static BSSimpleList<ArrowTargetGroup*> TargetList;
};

#endif

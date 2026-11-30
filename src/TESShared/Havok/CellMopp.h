// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/CellMopp.h).
#ifndef TESSHARED_CELLMOPP_H
#define TESSHARED_CELLMOPP_H

#include "BSHavok/bhkRigidBody.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS CellMopp. Name src: EXE
class CellMopp : public NiRefObject
{
public:
    // FUNCTION PC1.2.1 0x00533420 XB1.2.1 ? PC1.2 0x005332E0 PC1.1 0x00527F50 PC1.0 0x00528440 XB1.0 ?.
    virtual ~CellMopp();
    // FUNCTION PC1.2.1 0x00533380 XB1.2.1 ? PC1.2 0x00533240 PC1.1 0x00527E70 PC1.0 0x00528360 XB1.0 ?.
    CellMopp();
    // Deactivates the bodies when they are in a world.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00532EF0 XB1.2.1 0x822870B0 PC1.2 0x00532D10 PC1.1 0x00527EE0 PC1.0 0x005283D0 XB1.0 ?.
    void Remove();
    // Deactivates and drops the bodies.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00533400 XB1.2.1 0x82287048 PC1.2 0x005332C0 PC1.1 0x00527F30 PC1.0 0x00528420 XB1.0 ?.
    void Kill();
    // Builds the land collision from the quad geometries.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005334F0 XB1.2.1 0x82287188 PC1.2 0x005333B0 PC1.1 0x00528010 PC1.0 0x00528540 XB1.0 ?.
    bool Create(class NiTriStrips** apGeometry, UInt32 auiCount);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00532F50 XB1.2.1 0x82287448 PC1.2 0x00532D70 PC1.1 0x00527760 PC1.0 0x00527C50 XB1.0 ?.
    bool Make(class bhkWorld* apWorld, const NiPoint3& arPosition, const class NiQuaternion& arRotation);

    // Whether the land bodies were built.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QCreated() { return spRigidBodyA.GetEffectiveSize() != 0; }
    // World the land bodies are in. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82287120 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class bhkWorld* GetParent();

protected:
    NiTArray<NiPointer<bhkRigidBody> > spRigidBodyA;   // 08. Name src: OR PDB

public:
    // Live instance count.
    // GLOBAL PC1.2.1 0x00B36588 XB1.2.1 ? PC1.2 0x00B36588 PC1.1 0x00AF4D38 PC1.0 0x00ADC288 XB1.0 ?. Name src: OR PDB
    static SInt32 iCMCount;
};

#endif

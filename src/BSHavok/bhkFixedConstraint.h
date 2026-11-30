// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkFixedConstraint.h).
#ifndef BSHAVOK_BHKFIXEDCONSTRAINT_H
#define BSHAVOK_BHKFIXEDCONSTRAINT_H

#include "BSHavok/bhkGenericConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

struct hkFixedConstraintCinfo;
class hkTransform;

// Type location src: OR PDB.
// CLASS bhkFixedConstraint. Name src: EXE
class bhkFixedConstraint : public bhkGenericConstraint
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008904B0 XB1.2.1 ? PC1.2 F0x007FDAF0 PC1.1 F0x00719210 PC1.0 F0x0071A4C0 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x1c; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C1D70 XB1.2.1 0x827D4238 PC1.2 0x0071A090 PC1.1 0x00793040 PC1.0 0x00793280 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C2020 XB1.2.1 0x827D4438 PC1.2 0x0071A2D0 PC1.1 0x007932A0 PC1.0 0x007934E0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C24C0 XB1.2.1 0x827D4810 PC1.2 0x0071A770 PC1.1 0x007936E0 PC1.0 0x00793920 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkFixedConstraint() { ++iCount; }
    // FUNCTION PC1.2.1 0x008C1D80 XB1.2.1 0x827D4248 PC1.2 0x0071A0A0 PC1.1 0x00793050 PC1.0 0x00793290 XB1.0 ?.
    bhkFixedConstraint(hkFixedConstraintCinfo* arInfo);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C20C0 XB1.2.1 0x827D44B0 PC1.2 0x0071A370 PC1.1 0x00793330 PC1.0 0x00793570 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008C1FB0 XB1.2.1 ? PC1.2 0x0071A260 PC1.1 0x00793240 PC1.0 0x00793480 XB1.0 ?.
    virtual ~bhkFixedConstraint();

    // Builds a fixed constraint standing in for another constraint.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C22F0 XB1.2.1 0x827D4640 PC1.2 0x0071A5A0 PC1.1 0x00793520 PC1.0 0x00793760 XB1.0 ?.
    static bhkConstraint* FixConstraint(bhkConstraint* apConstraint, float afStrength);

    // GLOBAL PC1.2.1 0x00BA80D0 XB1.2.1 ? PC1.2 0x00B9CAD0 PC1.1 0x00B656FC PC1.0 0x00B4BA84 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Type location src: OR PDB.
// CLASS hkFixedConstraintCinfo. Name src: EXE
struct hkFixedConstraintCinfo : public hkGenericConstraintCinfo
{
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1E90 XB1.2.1 0x827D43C0 PC1.2 0x0071A1B0 PC1.1 0x00793140 PC1.0 0x00793380 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Locks the constraint pivots and bases to the bodies' current relative placement in a frame.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C21D0 XB1.2.1 0x827D4560 PC1.2 0x0071A480 PC1.1 0x00793430 PC1.0 0x00793670 XB1.0 ?.
    void Fix(const hkTransform& arFrame);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1F30 XB1.2.1 ? PC1.2 F0x0076A050 PC1.1 0x007931D0 PC1.0 0x00793410 XB1.0 ?.
    virtual UInt32 CreateData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1F10 XB1.2.1 ? PC1.2 0x0071A230 PC1.1 0x007931B0 PC1.0 0x007933F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1F20 XB1.2.1 ? PC1.2 0x0071A240 PC1.1 0x007931C0 PC1.0 0x00793400 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1FA0 XB1.2.1 ? PC1.2 0x0071A250 PC1.1 0x00793230 PC1.0 0x00793470 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);

    SInt32 RefPivotIndex;                       // 14. Name src: OR PDB
    SInt32 RefAngularBasisIndex;                       // 18. Name src: OR PDB
public:
	void SetTransformInRef(const hkTransform&);
};

// FUNCTION PC1.2.1 0x008C1D80 XB1.2.1 0x827D4248 PC1.2 0x0071A0A0 PC1.1 0x00793050 PC1.0 0x00793290 XB1.0 ?.
inline bhkFixedConstraint::bhkFixedConstraint(hkFixedConstraintCinfo* arInfo)
{
    Init(static_cast<hkSerializableCinfo*>(arInfo));
    ++iCount;
}

#endif

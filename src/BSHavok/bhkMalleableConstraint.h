// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkMalleableConstraint.h).
#ifndef BSHAVOK_BHKMALLEABLECONSTRAINT_H
#define BSHAVOK_BHKMALLEABLECONSTRAINT_H

#include "BSHavok/bhkConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/constraint/malleable/hkMalleableConstraintData.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS ahkMalleableConstraintData. Name src: EXE
class ahkMalleableConstraintData : public hkMalleableConstraintData
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ahkMalleableConstraintData(hkConstraintData* apData) BHK_CINFO_NOTHROW : hkMalleableConstraintData(apData) {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetChild(hkConstraintData* apData);
    // Implicit destructor; 1.0/1.1 emit it out of line as a tail jump to ~hkMalleableConstraintData.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x007903B0 PC1.0 0x00790640 XB1.0 ?.
};

struct hkMalleableConstraintCinfo;
// Type location src: OR PDB.
// CLASS bhkMalleableConstraint. Name src: EXE
class bhkMalleableConstraint : public bhkConstraint
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C16C0 XB1.2.1 ? PC1.2 F0x007199D0 PC1.1 F0x0052E3F0 PC1.0 F0x0052E980 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x14; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BED80 XB1.2.1 ? PC1.2 0x007170D0 PC1.1 0x00790020 PC1.0 0x007902B0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BEFC0 XB1.2.1 0x827D0C48 PC1.2 0x007172C0 PC1.1 0x00790200 PC1.0 0x00790490 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF490 XB1.2.1 0x827D1090 PC1.2 0x00717760 PC1.1 0x007907E0 PC1.0 0x00790A70 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMalleableConstraintCinfo* QCinfoPtr() { bool bCreated; return (hkMalleableConstraintCinfo*)CreateCinfo(bCreated); }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkMalleableConstraint() { ++iCount; }
    // FUNCTION PC1.2.1 0x008C1E10 XB1.2.1 0x827D4330 PC1.2 0x0071A130 PC1.1 0x007930D0 PC1.0 0x00793310 XB1.0 ?.
    bhkMalleableConstraint(struct hkMalleableConstraintCinfo* arInfo);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF050 XB1.2.1 0x827D0C90 PC1.2 0x00717350 PC1.1 0x00790280 PC1.0 0x00790510 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF130 XB1.2.1 0x827D1140 PC1.2 F0x00717B50 PC1.1 0x00790350 PC1.0 0x007905E0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BFAA0 XB1.2.1 0x827D1A68 PC1.2 F0x00717DF0 PC1.1 0x007905D0 PC1.0 0x00790860 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // FUNCTION PC1.2.1 0x008BEF50 XB1.2.1 ? PC1.2 0x00717250 PC1.1 0x007901A0 PC1.0 0x00790430 XB1.0 ?.
    virtual ~bhkMalleableConstraint();

    // GLOBAL PC1.2.1 0x00BA8088 XB1.2.1 ? PC1.2 0x00B9CA88 PC1.1 0x00B656B4 PC1.0 0x00B4BA3C XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Type location src: OR PDB.
// CLASS hkMalleableConstraintCinfo. Name src: EXE
struct hkMalleableConstraintCinfo : public hkConstraintCinfo
{
    // FUNCTION PC1.2.1 0x008BF360 XB1.2.1 ? PC1.2 0x00717630 PC1.1 0x007905B0 PC1.0 0x00790840 XB1.0 ?.
    hkMalleableConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BEDE0 XB1.2.1 ? PC1.2 0x00717130 PC1.1 0x00790030 PC1.0 0x007902C0 XB1.0 ?.
    void SetDamping(float afDamping);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008BEE00 XB1.2.1 ? PC1.2 0x00717150 PC1.1 0x00790050 PC1.0 0x007902E0 XB1.0 ?.
    void SetStrength(float afStrength);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BEE20 XB1.2.1 0x827D0AA8 PC1.2 0x00717170 PC1.1 0x00790070 PC1.0 0x00790300 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BEEC0 XB1.2.1 0x827D0BA8 PC1.2 0x00717210 PC1.1 0x00790110 PC1.0 0x007903A0 XB1.0 ?.
    virtual UInt32 CreateData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BEF00 XB1.2.1 ? PC1.2 0x00717920 PC1.1 0x00790150 PC1.0 0x007903E0 XB1.0 ?.
    void SetWrappedConstraintData(hkConstraintData* apData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF230 XB1.2.1 0x827D0D28 PC1.2 0x00717500 PC1.1 0x00790490 PC1.0 0x007906D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF2F0 XB1.2.1 0x827D0DF0 PC1.2 0x007175C0 PC1.1 0x00790540 PC1.0 0x00790780 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF1B0 XB1.2.1 0x827D0E70 PC1.2 0x00717480 PC1.1 0x00790440 PC1.0 0x007907F0 XB1.0 ?.
    virtual void LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF380 XB1.2.1 0x827D0F28 PC1.2 0x00717650 PC1.1 0x007906D0 PC1.0 0x00790960 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDamping();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTau();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTau(float afTau);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConstraintData* GetWrappedConstraintData()
    {
        const hkMalleableConstraintData* pkData = static_cast<const hkMalleableConstraintData*>(pData);
        return pkData ? const_cast<hkConstraintData*>(pkData->getWrappedConstraintData()) : 0;
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007903C0 PC1.0 0x00790650 XB1.0 ?.
    void SetWrappedConstraint(hkConstraintCinfo* apInfo)
    {
        if (apInfo)
        {
            SetWrappedConstraintData((hkConstraintData*)apInfo->pData);
            SetEntities(apInfo->pEntityA, apInfo->pEntityB);
        }
    }
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ahkMalleableConstraintData::SetChild(hkConstraintData* apData)
{
    if (apData && apData->m_memSizeAndFlags != 0)
        ++apData->m_referenceCount;
    if (m_constraintData)
        m_constraintData->removeReference();
    m_constraintData = apData;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float hkMalleableConstraintCinfo::GetDamping()
{
    return pData ? static_cast<hkMalleableConstraintData*>(pData)->m_damping : 0.0f;
}

// FUNCTION PC1.2.1 0x008C1E10 XB1.2.1 0x827D4330 PC1.2 0x0071A130 PC1.1 0x007930D0 PC1.0 0x00793310 XB1.0 ?.
inline bhkMalleableConstraint::bhkMalleableConstraint(hkMalleableConstraintCinfo* arInfo)
{
    Init(static_cast<hkSerializableCinfo*>(arInfo));
    ++iCount;
}

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBreakableConstraint.h).
#ifndef BSHAVOK_BHKBREAKABLECONSTRAINT_H
#define BSHAVOK_BHKBREAKABLECONSTRAINT_H

#include "BSHavok/bhkConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/constraint/breakable/hkBreakableConstraintData.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS ahkBreakableConstraintData. Name src: EXE
class ahkBreakableConstraintData : public hkBreakableConstraintData
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ahkBreakableConstraintData(hkConstraintData* apData, hkWorld* apWorld) : hkBreakableConstraintData(apData, apWorld)
    {
        m_listener = 0;
        m_solverResultLimit = 10.0f;
        m_isBroken = false;
        m_removeWhenBroken = false;
        m_breakNonRemovedInstances = false;
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetChild(hkConstraintData* apData);
    // Implicit destructor; 1.0/1.1 emit it out of line as a tail jump to ~hkBreakableConstraintData.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00790BF0 PC1.0 0x00790E80 XB1.0 ?.
};

struct hkBreakableConstraintCinfo;
// Type location src: OR PDB.
// CLASS bhkBreakableConstraint. Name src: EXE
class bhkBreakableConstraint : public bhkConstraint
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
    virtual void KillCinfo(bool abDelete);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C16C0 XB1.2.1 ? PC1.2 F0x007199D0 PC1.1 F0x0052E3F0 PC1.0 F0x0052E980 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x14; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BF520 XB1.2.1 ? PC1.2 0x007177F0 PC1.1 0x007908A0 PC1.0 0x00790B30 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BF6C0 XB1.2.1 0x827D1470 PC1.2 0x007179E0 PC1.1 0x00790A70 PC1.0 0x00790D00 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BFD10 XB1.2.1 0x827D1B50 PC1.2 0x00718060 PC1.1 0x00791060 PC1.0 0x007912F0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBreakableConstraintCinfo* QCinfoPtr() { bool bCreated; return (hkBreakableConstraintCinfo*)CreateCinfo(bCreated); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x827D11B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bhkBreakableConstraint() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF750 XB1.2.1 0x827D14B8 PC1.2 0x00717A70 PC1.1 0x00790AF0 PC1.0 0x00790D80 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BF130 XB1.2.1 ? PC1.2 0x00717B50 PC1.1 F0x00790350 PC1.0 F0x007905E0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BFAA0 XB1.2.1 ? PC1.2 0x00717DF0 PC1.1 F0x007905D0 PC1.0 F0x00790860 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // FUNCTION PC1.2.1 0x008BF650 XB1.2.1 ? PC1.2 0x00717970 PC1.1 0x00790A10 PC1.0 0x00790CA0 XB1.0 ?.
    virtual ~bhkBreakableConstraint();

    // GLOBAL PC1.2.1 0x00BA8094 XB1.2.1 ? PC1.2 0x00B9CA94 PC1.1 0x00B656C0 PC1.0 0x00B4BA48 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Type location src: OR PDB.
// CLASS hkBreakableConstraintCinfo. Name src: EXE
struct hkBreakableConstraintCinfo : public hkConstraintCinfo
{
    // FUNCTION PC1.2.1 0x008BFA80 XB1.2.1 ? PC1.2 0x00717DD0 PC1.1 0x00790DD0 PC1.0 0x00791060 XB1.0 ?.
    hkBreakableConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF530 XB1.2.1 0x827D12A0 PC1.2 0x00717800 PC1.1 0x007908F0 PC1.0 0x00790B80 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF5F0 XB1.2.1 0x827D13C8 PC1.2 0x007178C0 PC1.1 0x007909B0 PC1.0 0x00790C40 XB1.0 ?.
    virtual UInt32 CreateData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF910 XB1.2.1 0x827D16E0 PC1.2 0x00717C60 PC1.1 0x00790C80 PC1.0 0x00790EB0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF9F0 XB1.2.1 0x827D17D0 PC1.2 0x00717D40 PC1.1 0x00790D50 PC1.0 0x00790F80 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BF880 XB1.2.1 0x827D1620 PC1.2 0x00717BD0 PC1.1 0x00790C20 PC1.0 0x00791000 XB1.0 ?.
    virtual void LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BFBA0 XB1.2.1 0x827D1878 PC1.2 0x00717EF0 PC1.1 0x00790EF0 PC1.0 0x00791180 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ahkBreakableConstraintData* GetBreakableData() const { return static_cast<ahkBreakableConstraintData*>(pData); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetThreshold();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRemoveWhenBroken();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetIsBroken();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetThreshold(float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRemoveWhenBroken(bool abTF);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConstraintData* GetWrappedConstraintData() { return pData ? GetBreakableData()->getWrappedConstraintData() : 0; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWrappedConstraintData(hkConstraintData* apData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 F0x007903C0 PC1.0 F0x00790650 XB1.0 ?.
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
inline void ahkBreakableConstraintData::SetChild(hkConstraintData* apData)
{
    if (apData && apData->m_memSizeAndFlags != 0)
        ++apData->m_referenceCount;
    if (m_constraintData)
        m_constraintData->removeReference();
    m_constraintData = apData;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkBreakableConstraintCinfo::SetWrappedConstraintData(hkConstraintData* apData)
{
    if (pData)
        GetBreakableData()->SetChild(apData);
}

#endif

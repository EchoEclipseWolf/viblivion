// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenKeyframe.h).

#ifndef GAMEBRYO_BSFACEGENKEYFRAME_H
#define GAMEBRYO_BSFACEGENKEYFRAME_H

#include "Types.h"

class BSFaceGenKeyframe;
template <class T> class NiTPointerList;

// Abstract scalar-key interface used by the FaceGen expression system.
// Type location src: OR PDB.
// CLASS BSFaceGenKeyframe. Name src: EXE
class BSFaceGenKeyframe
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSFaceGenKeyframe(BS_FACEGEN_MORPH_TYPE aeType) : eType(aeType), fTime(0.0f) {}
    // The copy keeps nothing itself; derived copies call SetType/SetTime.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSFaceGenKeyframe(const BSFaceGenKeyframe&)
        : eType(BS_FG_MORPH_NONE), fTime(0.0f) {}
    virtual ~BSFaceGenKeyframe();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
    virtual BS_FACEGEN_MORPH_TYPE GetType() const { return this->eType; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E560 XB1.2.1 0x822A3378 PC1.2 0x0054E6A0 PC1.1 0x00541E60 PC1.0 0x00542530 XB1.0 ?.
    virtual bool SetType(BS_FACEGEN_MORPH_TYPE aeType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E970 XB1.2.1 0x822A4838 PC1.2 0x0054EAB0 PC1.1 0x00541E40 PC1.0 0x00542510 XB1.0 ?.
    virtual float GetTime() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E580 XB1.2.1 0x822A33A0 PC1.2 0x0054E6C0 PC1.1 0x00541E80 PC1.0 0x00542550 XB1.0 ?.
    virtual bool SetTime(float afTime);
    virtual bool AddToList(NiTPointerList<BSFaceGenKeyframe*>* apList) const = 0;
    virtual bool MergeMorphDataFrom(BSFaceGenKeyframe* source, float factor,
        bool includeZero, bool includeInvalid) = 0;
    virtual bool MergeMorphDataFrom(BSFaceGenKeyframe* first,
        BSFaceGenKeyframe* second, float factor) = 0;
    virtual bool ClearData(bool mode) = 0;
    virtual BSFaceGenKeyframe* CreateCopy() = 0;
    virtual void CopyFrom(BSFaceGenKeyframe* source) = 0;
    virtual bool Compare(BSFaceGenKeyframe* other) = 0;
    virtual float GetStrength() = 0;
    virtual bool IsEmpty() const = 0;
    virtual void SetToZero() = 0;
    virtual bool UpdateToTarget(float seconds,
        BSFaceGenKeyframe* destination) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsMultiple() { return false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsExclusive() { return false; }

protected:
    BS_FACEGEN_MORPH_TYPE eType; // 04. Name src: OR PDB
    float fTime;  // 08. Name src: OR PDB
};

#endif

#ifndef GAMEBRYO_BSFACEGENKEYFRAMEMULTIPLE_H
#define GAMEBRYO_BSFACEGENKEYFRAMEMULTIPLE_H

// Type location src: OR PDB.
// CLASS BSFaceGenKeyframeMultiple. Name src: EXE
class BSFaceGenKeyframeMultiple : public BSFaceGenKeyframe
{
    friend class BSFaceGenAnimationData;
public:
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0054EAA0 XB1.2.1 0x822A34A0 PC1.2 0x0054EBE0 PC1.1 0x00542600 PC1.0 0x00542CD0 XB1.0 ?.
    BSFaceGenKeyframeMultiple(const BSFaceGenKeyframeMultiple& other);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E550 XB1.2.1 ? PC1.2 0x0054E690 PC1.1 0x00541E50 PC1.0 0x00542520 XB1.0 ?.
    BSFaceGenKeyframeMultiple(BS_FACEGEN_MORPH_TYPE aeType, UInt32 aiNumQuantities);
    BSFaceGenKeyframeMultiple& operator=(const BSFaceGenKeyframeMultiple& other);
    // FUNCTION PC1.2.1 0x0054EBA0 XB1.2.1 0x822A35B8 PC1.2 0x0054ECE0 PC1.1 0x005426D0 PC1.0 0x00542DA0 XB1.0 ?.
    virtual ~BSFaceGenKeyframeMultiple();

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0054F350 XB1.2.1 0x822A3608 PC1.2 0x0054F490 PC1.1 0x00542AA0 PC1.0 0x00543170 XB1.0 ?.
    virtual bool AddToList(NiTPointerList<BSFaceGenKeyframe*>* apList) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054EC30 XB1.2.1 0x822A3710 PC1.2 0x0054ED70 PC1.1 0x00541EB0 PC1.0 0x00542580 XB1.0 ?.
    virtual bool MergeMorphDataFrom(BSFaceGenKeyframe* source, float factor,
        bool includeZero, bool includeInvalid);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054EE30 XB1.2.1 0x822A39E8 PC1.2 0x0054EF70 PC1.1 0x00542750 PC1.0 0x00542E20 XB1.0 ?.
    virtual bool MergeMorphDataFrom(BSFaceGenKeyframe* apSource1,
        BSFaceGenKeyframe* apSource2, float afBlend);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E5B0 XB1.2.1 0x822A3DE8 PC1.2 0x0054E6F0 PC1.1 0x00542090 PC1.0 0x00542760 XB1.0 ?.
    virtual bool ClearData(bool abForceZero);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054F100 XB1.2.1 0x822A3EE0 PC1.2 0x0054F240 PC1.1 0x00542A20 PC1.0 0x005430F0 XB1.0 ?.
    virtual BSFaceGenKeyframe* CreateCopy();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E630 XB1.2.1 0x822A3F48 PC1.2 0x0054E770 PC1.1 0x00542100 PC1.0 0x005427D0 XB1.0 ?.
    virtual void CopyFrom(BSFaceGenKeyframe* apFrom);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E6C0 XB1.2.1 0x822A4060 PC1.2 0x0054E800 PC1.1 0x00542180 PC1.0 0x00542850 XB1.0 ?.
    virtual bool Compare(BSFaceGenKeyframe* apOther);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E770 XB1.2.1 0x822A41A8 PC1.2 0x0054E8B0 PC1.1 0x00542210 PC1.0 0x005428E0 XB1.0 ?.
    virtual float GetStrength();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E7C0 XB1.2.1 0x822A4238 PC1.2 0x0054E900 PC1.1 0x00542260 PC1.0 0x00542930 XB1.0 ?.
    virtual bool IsEmpty() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E800 XB1.2.1 0x822A42D0 PC1.2 0x0054E940 PC1.1 0x005422B0 PC1.0 0x00542980 XB1.0 ?.
    virtual void SetToZero();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054F170 XB1.2.1 0x822A4300 PC1.2 0x0054F2B0 PC1.1 0x005422D0 PC1.0 0x005429A0 XB1.0 ?.
    virtual bool UpdateToTarget(float seconds,
        BSFaceGenKeyframe* destination);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsMultiple() { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsExclusive() { return false; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054EA70 XB1.2.1 0x822A4810 PC1.2 0x0054EBB0 PC1.1 0x005425E0 PC1.0 0x00542CB0 XB1.0 ?.
    virtual float GetQuantity(UInt32 aiWhichMorph) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054A3E0 XB1.2.1 0x822A2470 PC1.2 0x0054A4A0 PC1.1 0x0053CED0 PC1.0 0x0053D550 XB1.0 ?.
    virtual bool SetQuantity(UInt32 aiWhichMorph, float afQuantity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 ? PC1.2 F0x00810390 PC1.1 F0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
    virtual UInt32 GetNumQuantities() const { return iNumQuantities; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E820 XB1.2.1 0x822A4590 PC1.2 0x0054E960 PC1.1 0x00542430 PC1.0 0x00542B00 XB1.0 ?.
    virtual bool IsValidQuantity(UInt32 aiWhichMorph) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E860 XB1.2.1 0x822A45D8 PC1.2 0x0054E9A0 PC1.1 0x00542470 PC1.0 0x00542B40 XB1.0 ?.
    virtual void ResetQuantityArray(UInt32 aiNumQuantities, bool abForceZero);

protected:
    float* pQuantities;       // 0C. Name src: OR PDB
    UInt32 iNumQuantities;   // 10. Name src: OR PDB
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054EA70 XB1.2.1 0x822A4810 PC1.2 0x0054EBB0 PC1.1 0x005425E0 PC1.0 0x00542CB0 XB1.0 ?.
inline float BSFaceGenKeyframeMultiple::GetQuantity(UInt32 aiWhichMorph) const
{
    return aiWhichMorph < iNumQuantities ? pQuantities[aiWhichMorph] : 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054A3E0 XB1.2.1 0x822A2470 PC1.2 0x0054A4A0 PC1.1 0x0053CED0 PC1.0 0x0053D550 XB1.0 ?.
inline bool BSFaceGenKeyframeMultiple::SetQuantity(UInt32 aiWhichMorph, float afQuantity)
{
    if (aiWhichMorph >= iNumQuantities || pQuantities[aiWhichMorph] == afQuantity)
        return false;
    this->pQuantities[aiWhichMorph] = afQuantity;
    return true;
}

#endif

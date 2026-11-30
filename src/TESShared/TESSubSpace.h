// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSubSpace.h).
#ifndef TESSHARED_TESSUBSPACE_H
#define TESSHARED_TESSUBSPACE_H

#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"

class TESObjectREFR;

class TESFile;

class TESForm;

// Subspace (SBSP): a box that clips the landscape.
// Type location src: OR PDB.
// CLASS TESSubSpace. Name src: EXE
class TESSubSpace : public TESBoundObject
{
public:
    // FUNCTION PC1.2.1 0x004BCA00 XB1.2.1 ? PC1.2 0x004BC740 PC1.1 0x004B36C0 PC1.0 0x004B3800 XB1.0 ?.
    TESSubSpace();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC530 XB1.2.1 0x821F02E0 PC1.2 0x004BC270 PC1.1 0x004B33C0 PC1.0 0x004B3500 XB1.0 ?.
    virtual void InitializeData();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC1E0 XB1.2.1 0x821F04F0 PC1.2 0x004BBF20 PC1.1 0x004B30E0 PC1.0 0x004B3220 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC240 XB1.2.1 0x821F0590 PC1.2 0x004BBF80 PC1.1 0x004B3520 PC1.0 0x004B3660 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // FUNCTION PC1.2.1 0x004BC0C0 XB1.2.1 ? PC1.2 0x004BBDF0 PC1.1 0x004B3090 PC1.0 0x004B31D0 XB1.0 ?.
    virtual ~TESSubSpace();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC570 XB1.2.1 0x821F0308 PC1.2 0x004BC2B0 PC1.1 0x004B33F0 PC1.0 0x004B3530 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC710 XB1.2.1 0x821F0610 PC1.2 0x004BC450 PC1.1 0x004B3570 PC1.0 0x004B36B0 XB1.0 ?.
    virtual bool Compare(TESForm* form);                    // 2E
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC120 XB1.2.1 0x821F08D8 PC1.2 0x004BBE60 PC1.1 0x004B3190 PC1.0 0x004B32D0 XB1.0 ?.
    virtual NiAVObject* Clone3D(TESObjectREFR* apRequester);

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC4A0 XB1.2.1 0x821F0C88 PC1.2 0x004BC1E0 PC1.1 0x004B3630 PC1.0 0x004B3770 XB1.0 ?.
    static TESObjectREFR* GetSubSpaceForPoint(const NiPoint3& apPos, BSSimpleList<TESObjectREFR*>* apList);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC2E0 XB1.2.1 0x821F0AA0 PC1.2 0x004BC020 PC1.1 0x004B3220 PC1.0 0x004B3360 XB1.0 ?.
    static bool IsPointInSubSpace(const class NiPoint3& apPos, TESObjectREFR* apRef);

    // Size as a vector. Needs NiPoint3 to be defined by the includer.
    // Name src: OR PDB
    template <class Point>
    Point GetDimensions();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDimensions(UInt16 ausX, UInt16 ausY, UInt16 ausZ);

    // Half of the size as a vector.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC290 XB1.2.1 ? PC1.2 0x004BBFD0 PC1.1 0x004B3140 PC1.0 0x004B3280 XB1.0 ?.
    class NiPoint3 GetHalfDimensions();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A9730 XB1.2.1 ? PC1.2 0x004BBE50 PC1.1 F0x004A1FB0 PC1.0 F0x004A20F0 XB1.0 ?.
    float GetRadius();

protected:
    UInt16 sXDim;                   // 24. Name src: OR PDB
    UInt16 sYDim;                   // 26. Name src: OR PDB
    UInt16 sZDim;                   // 28. Name src: OR PDB
public:
    UInt16 pad2A;                   // 2A. Name src: inferred
protected:
    float fRadius;                    // 2C. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void UnClone3D(TESObjectREFR* apRequester);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC7D0 XB1.2.1 0x821F0750 PC1.2 0x004BC510 PC1.1 0x004B3730 PC1.0 0x004B3870 XB1.0 ?.
    static NiAVObject* Create3DForReference(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BC920 XB1.2.1 0x821F0968 PC1.2 0x004BC660 PC1.1 0x004B3890 PC1.0 0x004B39D0 XB1.0 ?.
    static void CreateTemp3DForRefList(BSSimpleList<TESObjectREFR*>* apRefList);
};

#endif

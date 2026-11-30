// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h).
#ifndef GAMEBRYO_NIBLENDFLOATINTERPOLATOR_H
#define GAMEBRYO_NIBLENDFLOATINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

class NiStream;

class NiCloningProcess;

class NiObject;

class NiObjectNET;

class NiInterpolator;

// Type location src: OR PDB.
// CLASS NiBlendFloatInterpolator. Name src: EXE
class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D24E0 XB1.2.1 0x82677538 PC1.2 0x0096D1E0 PC1.1 0x0075E8C0 PC1.0 0x0075E910 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBlendFloatInterpolator() : NiBlendInterpolator(),
        m_fFloatValue(INVALID_FLOAT) {}
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2480 XB1.2.1 0x826774F0 PC1.2 0x0096D180 PC1.1 0x0075E870 PC1.0 0x0075E8C0 XB1.0 ?.
    NiBlendFloatInterpolator(bool bManagerControlled,
        float fWeightThreshold, UInt8 ucArraySize) ;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D24C0 XB1.2.1 0x82677608 PC1.2 0x0096D1C0 PC1.1 0x0075E8A0 PC1.0 0x0075E8F0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D27A0 XB1.2.1 0x82677618 PC1.2 0x0096D4A0 PC1.1 0x0075EB70 PC1.0 0x0075EC10 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2830 XB1.2.1 0x82677948 PC1.2 0x0096D530 PC1.1 0x0075EBF0 PC1.0 0x0075EC90 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2870 XB1.2.1 0x826779A8 PC1.2 0x0096D570 PC1.1 0x0075EC30 PC1.0 0x0075ECD0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2550 XB1.2.1 0x826775A8 PC1.2 0x0096D250 PC1.1 0x0075E920 PC1.0 0x0075E990 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D28B0 XB1.2.1 0x82677A08 PC1.2 0x0096D5B0 PC1.1 0x0075EC70 PC1.0 0x0075ED10 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2740 XB1.2.1 0x826778C8 PC1.2 0x0096D440 PC1.1 0x0075EB10 PC1.0 0x0075EBB0 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D24D0 XB1.2.1 0x8265C130 PC1.2 0x0096D1D0 PC1.1 0x0075E8B0 PC1.0 0x0075E900 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(
        NiInterpolator* pkInterpolator) const;
public:
    // FUNCTION PC1.2.1 F0x006CCF50 XB1.2.1 ? PC1.2 F0x00967CA0 PC1.1 F0x007262D0 PC1.0 0x0075E9E0 XB1.0 ?.
    virtual ~NiBlendFloatInterpolator();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 F0x009857C0 PC1.1 F0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    float m_fFloatValue;                // 30. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBlendFloatInterpolator* dest, NiCloningProcess& cloning);

    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D2580 XB1.2.1 0x82677688 PC1.2 0x0096D280 PC1.1 0x0075E950 PC1.0 0x0075E9F0 XB1.0 ?.
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, float& fValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D2600 XB1.2.1 0x82677738 PC1.2 0x0096D300 PC1.1 0x0075E9D0 PC1.0 0x0075EA70 XB1.0 ?.
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, float& fValue);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsFloatValueSupported() const;
};

#endif

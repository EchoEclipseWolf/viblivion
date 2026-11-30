// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendBoolInterpolator.h).
#ifndef GAMEBRYO_NIBLENDBOOLINTERPOLATOR_H
#define GAMEBRYO_NIBLENDBOOLINTERPOLATOR_H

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
// CLASS NiBlendBoolInterpolator. Name src: EXE
class NiBlendBoolInterpolator : public NiBlendInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB4C0 XB1.2.1 0x82678C60 PC1.2 0x0096F730 PC1.1 0x0078B140 PC1.0 0x0078B3C0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBlendBoolInterpolator() : m_bBoolValue(INVALID_BOOL) {}
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB460 XB1.2.1 0x82678C18 PC1.2 0x0096F6D0 PC1.1 0x0078B0F0 PC1.0 0x0078B370 XB1.0 ?.
    NiBlendBoolInterpolator(bool bManagerControlled,
        float fWeightThreshold, UInt8 ucArraySize);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EB4A0 XB1.2.1 0x82678D30 PC1.2 0x0096F710 PC1.1 0x0078B120 PC1.0 0x0078B3A0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB7B0 XB1.2.1 0x82678D40 PC1.2 0x0096FA10 PC1.1 0x0078B420 PC1.0 0x0078B680 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB840 XB1.2.1 0x826790A0 PC1.2 0x0096FAA0 PC1.1 0x0078B4A0 PC1.0 0x0078B700 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB880 XB1.2.1 0x82679100 PC1.2 0x0096FAE0 PC1.1 0x0078B4E0 PC1.0 0x0078B740 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006EB8C0 XB1.2.1 0x82679160 PC1.2 0x0096FB20 PC1.1 0x0078B520 PC1.0 0x0078B780 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB750 XB1.2.1 0x82679020 PC1.2 0x0096F9B0 PC1.1 0x0078B3C0 PC1.0 0x0078B620 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB540 XB1.2.1 0x82678CD0 PC1.2 0x0096F7A0 PC1.1 0x0078B1A0 PC1.0 0x0078B420 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB4B0 XB1.2.1 0x8265BE08 PC1.2 0x0096F720 PC1.1 0x0078B130 PC1.0 0x0078B3B0 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(
        NiInterpolator* pkInterpolator) const;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 F0x009857C0 PC1.1 F0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    UInt8 m_bBoolValue;                 // 30. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBlendBoolInterpolator* dest, NiCloningProcess& cloning);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB570 XB1.2.1 0x82678DB0 PC1.2 0x0096F7D0 PC1.1 0x0078B1F0 PC1.0 0x0078B450 XB1.0 ?.
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB5E0 XB1.2.1 0x82678E68 PC1.2 0x0096F840 PC1.1 0x0078B260 PC1.0 0x0078B4C0 XB1.0 ?.
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsBoolValueSupported() const;
};

#endif

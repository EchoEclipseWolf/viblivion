// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h).
#ifndef GAMEBRYO_NIBLENDTRANSFORMINTERPOLATOR_H
#define GAMEBRYO_NIBLENDTRANSFORMINTERPOLATOR_H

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

class NiQuatTransform;

class NiInterpolator;

// Type location src: OR PDB.
// CLASS NiBlendTransformInterpolator. Name src: EXE
class NiBlendTransformInterpolator : public NiBlendInterpolator
{
public:
    // GLOBAL PC1.2.1 0x00B3CBD0 XB1.2.1 ? PC1.2 0x00BA77D8 PC1.1 0x00B62600 PC1.0 0x00B48998 XB1.0 ?. Name src: OR PDB
    static bool bsAlwaysBlend;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CBCE0 XB1.2.1 0x8266FDF8 PC1.2 0x00966A30 PC1.1 0x00723A30 PC1.0 0x00723CB0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CBCB0 XB1.2.1 ? PC1.2 0x00966A00 PC1.1 0x00723A00 PC1.0 0x00723C80 XB1.0 ?.
    NiBlendTransformInterpolator();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CBC60 XB1.2.1 0x8266FD78 PC1.2 0x009669B0 PC1.1 0x007239C0 PC1.0 0x00723C40 XB1.0 ?.
    NiBlendTransformInterpolator(bool bManagerControlled,
        float fWeightThreshold, UInt8 ucArraySize);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CBC90 XB1.2.1 ? PC1.2 0x009669E0 PC1.1 0x007239F0 PC1.0 0x00723C70 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CC400 XB1.2.1 0x8266FF28 PC1.2 0x00967150 PC1.1 0x00724150 PC1.0 0x007243B0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CBD40 XB1.2.1 0x8266FF90 PC1.2 0x00966A90 PC1.1 0x00723A80 PC1.0 0x00723D00 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CBDD0 XB1.2.1 0x8266FE68 PC1.2 0x00966B20 PC1.1 0x00723B20 PC1.0 0x00723D90 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CBDC0 XB1.2.1 ? PC1.2 0x00966B10 PC1.1 0x00723B10 PC1.0 0x00723D80 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006CC490 XB1.2.1 0x82670740 PC1.2 0x009671E0 PC1.1 0x007241E0 PC1.0 0x00724440 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CC3A0 XB1.2.1 0x826706C0 PC1.2 0x009670F0 PC1.1 0x007240F0 PC1.0 0x00724350 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget,
        NiQuatTransform& kValue);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CBCD0 XB1.2.1 ? PC1.2 0x00966A20 PC1.1 0x00723A20 PC1.0 0x00723CA0 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 F0x009857C0 PC1.1 0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBlendTransformInterpolator* dest,
        NiCloningProcess& cloning);
public:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CC480 XB1.2.1 ? PC1.2 0x009671D0 PC1.1 0x007241D0 PC1.0 0x00724430 XB1.0 ?.
    void CreateCloneInPlace(NiBlendTransformInterpolator* pkClone, NiCloningProcess& kCloning);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x006CBDF0 XB1.2.1 0x82670038 PC1.2 0x00966B40 PC1.1 0x00723B50 PC1.0 0x00723DB0 XB1.0 ?.
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget,
        NiQuatTransform& kValue);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CBEE0 XB1.2.1 0x82670168 PC1.2 0x00966C30 PC1.1 0x00723C30 PC1.0 0x00723E90 XB1.0 ?.
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget,
        NiQuatTransform& kValue);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransformValueSupported() const;
};

#endif

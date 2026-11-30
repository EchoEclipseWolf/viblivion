// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpController.h).
#ifndef GAMEBRYO_NIFLOATINTERPCONTROLLER_H
#define GAMEBRYO_NIFLOATINTERPCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"

// Type location src: OR PDB.
// CLASS NiFloatInterpController. Name src: EXE
class NiFloatInterpController : public NiSingleInterpController
{
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC1B0 XB1.2.1 ? PC1.2 F0x00987430 PC1.1 F0x00706050 PC1.0 F0x00703B70 XB1.0 ?.
    NiFloatInterpController();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EC1A0 XB1.2.1 0x82694D08 PC1.2 0x00986A00 PC1.1 0x007BBD20 PC1.0 0x007BBC70 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075E480 XB1.2.1 ? PC1.2 F0x00987360 PC1.1 F0x007DE2B0 PC1.0 F0x007B4960 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006ECB70 XB1.2.1 ? PC1.2 F0x00986DD0 PC1.1 F0x007DE140 PC1.0 F0x007DE100 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006C3680 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x007BBC80 PC1.0 F0x006FF210 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC5B0 XB1.2.1 ? PC1.2 F0x0097CC60 PC1.1 F0x007DE150 PC1.0 F0x006FF220 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC5C0 XB1.2.1 ? PC1.2 F0x0096CF10 PC1.1 F0x007BBC90 PC1.0 F0x007DE110 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0680 XB1.2.1 ? PC1.2 0x0097F1C0 PC1.1 0x0072E470 PC1.0 0x00782C80 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator,
        UInt16 usIndex) const;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E2F90 XB1.2.1 0x8268BE80 PC1.2 0x0097F140 PC1.1 0x00782EF0 PC1.0 0x007830E0 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC080 XB1.2.1 0x82694C60 PC1.2 0x009868D0 PC1.1 0x007BBBA0 PC1.0 0x007BBB00 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EC110 XB1.2.1 0x82694D18 PC1.2 0x00986970 PC1.1 0x007BBCA0 PC1.0 0x007BBBF0 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006EC1D0 XB1.2.1 0x82694D98 PC1.2 0x00986A10 PC1.1 0x007BBD30 PC1.0 0x007BBC80 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006ECB60 XB1.2.1 ? PC1.2 F0x00986DC0 PC1.1 F0x007DE130 PC1.0 0x007BBBE0 XB1.0 ?.
    void CopyMembers(NiFloatInterpController* dest, NiCloningProcess& cloning);
    virtual void GetTargetFloatValue(float& fValue) = 0;
};

#endif

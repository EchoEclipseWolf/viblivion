// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3InterpController.h).
#ifndef GAMEBRYO_NIPOINT3INTERPCONTROLLER_H
#define GAMEBRYO_NIPOINT3INTERPCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"

class NiPoint3;

// Type location src: OR PDB.
// CLASS NiPoint3InterpController. Name src: EXE
class NiPoint3InterpController : public NiSingleInterpController
{
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECC00 XB1.2.1 0x82695900 PC1.2 F0x008F40A0 PC1.1 0x007DE1E0 PC1.0 0x007DE1A0 XB1.0 ?.
    NiPoint3InterpController();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006ECC20 XB1.2.1 0x82695940 PC1.2 0x00987420 PC1.1 0x007DE200 PC1.0 0x007DE1C0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075E480 XB1.2.1 ? PC1.2 F0x00987360 PC1.1 F0x007DE2B0 PC1.0 F0x007B4960 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006ECB70 XB1.2.1 ? PC1.2 F0x00986DD0 PC1.1 F0x007DE140 PC1.0 F0x007DE100 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006C3680 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x007BBC80 PC1.0 F0x006FF210 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC5C0 XB1.2.1 ? PC1.2 F0x0096CF10 PC1.1 F0x007BBC90 PC1.0 F0x007DE110 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC5B0 XB1.2.1 ? PC1.2 F0x0097CC60 PC1.1 F0x007DE150 PC1.0 F0x006FF220 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006ECC30 XB1.2.1 0x826959D8 PC1.2 0x00987450 PC1.1 0x007DE210 PC1.0 0x007DE1D0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E2620 XB1.2.1 0x8268B3B8 PC1.2 0x0097EB40 PC1.1 0x007824D0 PC1.0 0x007826B0 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECAB0 XB1.2.1 0x82695890 PC1.2 0x009872C0 PC1.1 0x007DE020 PC1.0 0x007DDFF0 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006ECB80 XB1.2.1 0x82695950 PC1.2 0x00987380 PC1.1 0x007DE160 PC1.0 0x007DE120 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
protected:
    virtual void GetTargetPoint3Value(NiPoint3& kValue) = 0;
public:
    // FUNCTION PC1.2.1 F0x006C3A40 XB1.2.1 ? PC1.2 F0x006A7010 PC1.1 F0x006FF3F0 PC1.0 F0x006FF600 XB1.0 ?.
    virtual ~NiPoint3InterpController();
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006ECB50 XB1.2.1 ? PC1.2 F0x0097EC20 PC1.1 F0x007DE120 PC1.0 F0x007DE0F0 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, UInt16 usIndex) const;

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006ECB60 XB1.2.1 ? PC1.2 F0x00986DC0 PC1.1 F0x007DE130 PC1.0 F0x007BBBE0 XB1.0 ?.
    void CopyMembers(NiPoint3InterpController* dest, NiCloningProcess& cloning);
};

#endif

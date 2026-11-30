// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpController.h).
#ifndef GAMEBRYO_NIBOOLINTERPCONTROLLER_H
#define GAMEBRYO_NIBOOLINTERPCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiObject;

class NiStream;

class NiBlendInterpolator;

class NiInterpolator;

// Type location src: OR PDB.
// CLASS NiBoolInterpController. Name src: EXE
class NiBoolInterpController : public NiSingleInterpController
{
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC630 XB1.2.1 0x826951F8 PC1.2 0x00986E40 PC1.1 0x007DDBE0 PC1.0 0x007DDBB0 XB1.0 ?.
    NiBoolInterpController();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EC650 XB1.2.1 ? PC1.2 0x00986E60 PC1.1 0x007DDC00 PC1.0 0x007DDBD0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECB70 XB1.2.1 0x826958F8 PC1.2 0x00986DD0 PC1.1 0x007DE140 PC1.0 0x007DE100 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0075E480 XB1.2.1 0x82695A50 PC1.2 0x00987360 PC1.1 0x007DE2B0 PC1.0 F0x007B4960 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006C3680 XB1.2.1 0x8266F258 PC1.2 0x00987370 PC1.1 0x007BBC80 PC1.0 F0x006FF210 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC5B0 XB1.2.1 0x826951F0 PC1.2 F0x0097CC60 PC1.1 0x007DE150 PC1.0 F0x006FF220 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC5C0 XB1.2.1 0x82695888 PC1.2 F0x0096CF10 PC1.1 0x007BBC90 PC1.0 0x007DE110 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC4B0 XB1.2.1 0x82695128 PC1.2 0x00986CC0 PC1.1 0x007DDA90 PC1.0 0x007DDA60 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EC5D0 XB1.2.1 0x82695248 PC1.2 0x00986DE0 PC1.1 0x007DDB80 PC1.0 0x007DDB50 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC530 XB1.2.1 0x82695188 PC1.2 0x00986D40 PC1.1 0x007DDB00 PC1.0 0x007DDAD0 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006EC660 XB1.2.1 0x826952C8 PC1.2 F0x00970DE0 PC1.1 0x007DDC10 PC1.0 0x007DDBE0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 F0x006C3A40 XB1.2.1 ? PC1.2 F0x006A7010 PC1.1 F0x006FF3F0 PC1.0 F0x006FF600 XB1.0 ?.
    virtual ~NiBoolInterpController();

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ECB60 XB1.2.1 ? PC1.2 0x00986DC0 PC1.1 0x007DE130 PC1.0 F0x007BBBE0 XB1.0 ?.
    void CopyMembers(NiBoolInterpController* dest, NiCloningProcess& cloning);
    virtual void GetTargetBoolValue(bool& bValue) = 0;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0075F350 XB1.2.1 ? PC1.2 F0x00924900 PC1.1 0x007DDB70 PC1.0 0x007DDB40 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, UInt16 usIndex) const;
};

#endif

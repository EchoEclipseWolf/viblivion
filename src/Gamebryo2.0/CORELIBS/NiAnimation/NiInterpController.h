// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiInterpController.h).
#ifndef GAMEBRYO_NIINTERPCONTROLLER_H
#define GAMEBRYO_NIINTERPCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

class NiAVObject;
class NiInterpolator;
class NiBlendInterpolator;

// Type location src: OR PDB.
// CLASS NiInterpController. Name src: EXE
class NiInterpController : public NiTimeController
{
public:
    // GLOBAL PC1.2.1 0x00A7A160 XB1.2.1 0x8204D914 PC1.2 0x00AA2730 PC1.1 0x00A4E96C PC1.0 0x00A3DDDC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const unsigned short INVALID_INDEX;
    // GLOBAL PC1.2.1 0x00A7A164 XB1.2.1 0x8204D918 PC1.2 0x00AA2734 PC1.1 0x00A4E970 PC1.0 0x00A3DDE0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const float INVALID_TIME;
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D04E0 XB1.2.1 0x82676548 PC1.2 0x0096B220 PC1.1 0x00729FB0 PC1.0 0x0072A1F0 XB1.0 ?.
    NiInterpController();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D0500 XB1.2.1 0x82676590 PC1.2 0x0096B240 PC1.1 0x00729FD0 PC1.0 0x0072A210 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0550 XB1.2.1 0x826765D0 PC1.2 0x0096B280 PC1.1 0x0072A030 PC1.0 0x0072A280 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754E90 XB1.2.1 0x826765C8 PC1.2 0x0091A450 PC1.1 0x0072A010 PC1.0 0x0072A250 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754EA0 XB1.2.1 0x82650798 PC1.2 0x0097D400 PC1.1 0x0072A020 PC1.0 0x00780D70 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00754EB0 XB1.2.1 0x8264F2D8 PC1.2 0x0091A460 PC1.1 0x007A8910 PC1.0 0x0072A260 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0540 XB1.2.1 0x82689890 PC1.2 0x00919150 PC1.1 0x007A8920 PC1.0 0x0072A270 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D05C0 XB1.2.1 0x82676678 PC1.2 0x0096B2F0 PC1.1 0x0072A0A0 PC1.0 0x0072A2F0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    virtual UInt16 GetInterpolatorCount() const = 0;
    virtual const char* GetInterpolatorID(UInt16 usIndex = 0) = 0;
    virtual UInt16 GetInterpolatorIndex(const char* pcID) const = 0;
    virtual NiInterpolator* GetInterpolator(UInt16 usIndex = 0) const = 0;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator,
        UInt16 usIndex = 0) = 0;
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D0510 XB1.2.1 0x826765A0 PC1.2 0x0096B250 PC1.1 0x00729FE0 PC1.0 0x0072A220 XB1.0 ?.
    virtual void ResetTimeExtrema();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual const char* GetCtlrID();
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0) = 0;
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0) = 0;
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const = 0;
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime) = 0;
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator,
        UInt16 usIndex) const = 0;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetManagerControlled() const { return (unsigned char)(m_uFlags >> 5) & 1; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetManagerControlled(bool value)
    {
        if (value) m_uFlags |= 0x0020u;
        else m_uFlags &= ~0x0020u;
    }
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0530 XB1.2.1 0x82676540 PC1.2 0x0096B270 PC1.1 0x0072A000 PC1.0 0x0072A240 XB1.0 ?.
    void CopyMembers(NiInterpController* dest, NiCloningProcess& cloning);
};

#if DECOMP_LTCG
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
template <> void NiTArray<NiPointer<NiInterpController> >::SetAt(unsigned int index,
    const NiPointer<NiInterpController>& element);
#endif

#endif

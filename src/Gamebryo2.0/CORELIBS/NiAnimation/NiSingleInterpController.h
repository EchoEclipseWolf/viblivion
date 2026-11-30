// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h).
#ifndef GAMEBRYO_NISINGLEINTERPCONTROLLER_H
#define GAMEBRYO_NISINGLEINTERPCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"

// Type location src: OR PDB.
// CLASS NiSingleInterpController. Name src: EXE
class NiSingleInterpController : public NiInterpController
{
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE1D0 XB1.2.1 0x826711F8 PC1.2 0x00968F20 PC1.1 0x007274A0 PC1.0 0x007276F0 XB1.0 ?.
    NiSingleInterpController();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CE1F0 XB1.2.1 0x82671240 PC1.2 0x00968F40 PC1.1 0x007274C0 PC1.0 0x00727710 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE320 XB1.2.1 0x82671380 PC1.2 0x00969070 PC1.1 0x00727600 PC1.0 0x00727850 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 2.6.0.0. Body src: Gamebryo 2.6.0.0 (verbatim).
    // FUNCTION PC1.2.1 0x006CE1C0 XB1.2.1 ? PC1.2 F0x0096AB90 PC1.1 0x00727490 PC1.0 0x007276E0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE350 XB1.2.1 0x826713E0 PC1.2 0x009690A0 PC1.1 0x00727660 PC1.0 0x007278B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE380 XB1.2.1 0x82671450 PC1.2 0x009690D0 PC1.1 0x00727690 PC1.0 0x007278E0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE3A0 XB1.2.1 0x826714A0 PC1.2 0x009690F0 PC1.1 0x007276B0 PC1.0 0x00727900 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE2F0 XB1.2.1 0x82671328 PC1.2 0x00969040 PC1.1 0x007275E0 PC1.0 0x00727830 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006CE3F0 XB1.2.1 0x82671548 PC1.2 0x00969140 PC1.1 0x00727720 PC1.0 0x00727970 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE1B0 XB1.2.1 0x826711E0 PC1.2 0x00968F10 PC1.1 0x00727480 PC1.0 0x007276D0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
    virtual UInt16 GetInterpolatorCount() const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual const char* GetInterpolatorID(UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE1A0 XB1.2.1 ? PC1.2 0x00968F00 PC1.1 0x00727470 PC1.0 0x007276C0 XB1.0 ?.
    virtual UInt16 GetInterpolatorIndex(const char* pcID) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE200 XB1.2.1 ? PC1.2 0x00968F50 PC1.1 0x007274D0 PC1.0 0x00727720 XB1.0 ?.
    virtual NiInterpolator* GetInterpolator(UInt16 usIndex = 0) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE210 XB1.2.1 ? PC1.2 0x00968F60 PC1.1 0x007274E0 PC1.0 0x00727730 XB1.0 ?.
    virtual void SetInterpolator(NiInterpolator* pkInterpolator,
        UInt16 usIndex = 0);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006CE290 XB1.2.1 0x82671278 PC1.2 0x00968FE0 PC1.1 0x00727550 PC1.0 0x007277A0 XB1.0 ?.
    virtual void ResetTimeExtrema();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CE260 XB1.2.1 0x82671258 PC1.2 0x00968FB0 PC1.1 0x00727530 PC1.0 0x00727780 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);

protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const = 0;
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006CE2C0 XB1.2.1 0x826712E0 PC1.2 0x00969010 PC1.1 0x00727580 PC1.0 0x007277D0 XB1.0 ?.
    void CopyMembers(NiSingleInterpController* dest,
        NiCloningProcess& cloning);

    NiPointer<NiInterpolator> m_spInterpolator; // 3C. Name src: Gamebryo 1.2.2.6
};

#endif

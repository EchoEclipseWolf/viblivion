// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoolTimelineInterpolator.h).
#ifndef GAMEBRYO_NIBOOLTIMELINEINTERPOLATOR_H
#define GAMEBRYO_NIBOOLTIMELINEINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiObject;

class NiCloningProcess;

class NiObjectNET;

class NiStream;

// Type location src: OR PDB.
// CLASS NiBoolTimelineInterpolator. Name src: EXE
class NiBoolTimelineInterpolator : public NiBoolInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7E70 XB1.2.1 0x8267A870 PC1.2 0x0096FE50 PC1.1 0x00787C00 PC1.0 0x00787E80 XB1.0 ?.
    static NiObject* CreateObject();

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7DB0 XB1.2.1 0x8267A768 PC1.2 0x0096FD90 PC1.1 0x00787B20 PC1.0 0x00787DA0 XB1.0 ?.
    __declspec(nothrow) explicit NiBoolTimelineInterpolator(NiBoolData* data);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoolTimelineInterpolator()
        : m_uiPreviousIdx(0), m_bPreviousValue(false) {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E7C10 XB1.2.1 ? PC1.2 0x0096FBF0 PC1.1 0x00787990 PC1.0 0x00787C10 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7DE0 XB1.2.1 0x8267A800 PC1.2 0x0096FDC0 PC1.1 0x00787B80 PC1.0 0x00787E00 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7B50 XB1.2.1 ? PC1.2 0x0096FBB0 PC1.1 0x007878E0 PC1.0 0x00787B60 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7B60 XB1.2.1 ? PC1.2 0x0096FBC0 PC1.1 0x007878F0 PC1.0 0x00787B70 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7B70 XB1.2.1 ? PC1.2 0x0096FBD0 PC1.1 0x00787900 PC1.0 0x00787B80 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7B80 XB1.2.1 ? PC1.2 0x0096FBE0 PC1.1 0x00787910 PC1.0 0x00787B90 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7C20 XB1.2.1 0x8267A540 PC1.2 0x0096FC00 PC1.1 0x007879A0 PC1.0 0x00787C20 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E7EF0 XB1.2.1 0x8267A8E8 PC1.2 0x0096FED0 PC1.1 0x00787C80 PC1.0 0x00787F00 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // FUNCTION PC1.2.1 F0x006E7B90 XB1.2.1 ? PC1.2 F0x0096D690 PC1.1 0x00787B70 PC1.0 0x00787DF0 XB1.0 ?.
    virtual ~NiBoolTimelineInterpolator();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E6380 XB1.2.1 ? PC1.2 F0x00982040 PC1.1 F0x00786250 PC1.0 F0x00785AA0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);

protected:
    UInt32 m_uiPreviousIdx; // 18. Name src: Gamebryo 1.2.2.6
    bool m_bPreviousValue;  // 1C. Name src: Gamebryo 1.2.2.6
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBoolTimelineInterpolator* pkDest, NiCloningProcess& kCloning);
};

#endif

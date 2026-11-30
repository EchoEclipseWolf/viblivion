// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysVolumeEmitter.h).
#ifndef GAMEBRYO_NIPSYSVOLUMEEMITTER_H
#define GAMEBRYO_NIPSYSVOLUMEEMITTER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiTransform;

class NiStream;

class NiObject;

class NiAVObject;

class NiPoint3;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiPSysVolumeEmitter. Name src: EXE
class NiPSysVolumeEmitter : public NiPSysEmitter
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetEmitterObj() const { return m_pkEmitterObj; }
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00752FD0 XB1.2.1 0x8264CCB0 PC1.2 0x009185F0 PC1.1 0x007DBE50 PC1.0 0x007DBE00 XB1.0 ?.
    NiPSysVolumeEmitter() throw();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00752FF0 XB1.2.1 0x8264CE50 PC1.2 0x00918610 PC1.1 0x007DBE70 PC1.0 0x007DBE20 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753010 XB1.2.1 0x8264CD00 PC1.2 0x00918630 PC1.1 0x007DBE90 PC1.0 0x007DBE40 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753030 XB1.2.1 0x8264CD38 PC1.2 0x00918650 PC1.1 0x007DBEB0 PC1.0 0x007DBE60 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753060 XB1.2.1 0x8264CD80 PC1.2 0x00918670 PC1.1 0x007DBED0 PC1.0 0x007DBE80 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753080 XB1.2.1 0x8264CDD0 PC1.2 0x00918690 PC1.1 0x007DBEF0 PC1.0 0x007DBEA0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Raw names retained pending recovery of the emitter interface.
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753180 XB1.2.1 0x8264CE60 PC1.2 0x00918790 PC1.1 0x007DBFF0 PC1.0 0x007DBFA0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006FE300 XB1.2.1 0x825AA988 PC1.2 0x007B6F90 PC1.1 0x00761D40 PC1.0 0x00761E70 XB1.0 ?.
    virtual void SetEmitterObj(NiAVObject* pkEmitterObj);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007530C0 XB1.2.1 0x8264CEC8 PC1.2 0x009186D0 PC1.1 0x007DBF30 PC1.0 0x007DBEE0 XB1.0 ?.
    virtual void ComputeInitialPositionAndVelocity(
        NiPoint3& kPosition, NiPoint3& kVelocity);
protected:
    virtual void ComputeVolumeInitialPositionAndVelocity(
        NiTransform& kEmitterToPSys, NiPoint3& kPosition,
        NiPoint3& kVelocity) = 0;
public:
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007531E0 XB1.2.1 0x8264CF90 PC1.2 0x009187F0 PC1.1 0x007DC050 PC1.0 0x007DC000 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753000 XB1.2.1 0x8264CCF8 PC1.2 0x00918620 PC1.1 0x007DBE80 PC1.0 0x007DBE30 XB1.0 ?.
    void CopyMembers(NiPSysVolumeEmitter* dest, NiCloningProcess& cloning);

    NiAVObject* m_pkEmitterObj;          // 50. Name src: Gamebryo 1.2.2.6
};

#endif

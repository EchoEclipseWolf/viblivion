// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysCylinderEmitter.h).
#ifndef GAMEBRYO_NIPSYSCYLINDEREMITTER_H
#define GAMEBRYO_NIPSYSCYLINDEREMITTER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysVolumeEmitter.h"

class NiTransform;

class NiStream;

class NiObject;

class NiPoint3;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiPSysCylinderEmitter. Name src: EXE
class NiPSysCylinderEmitter : public NiPSysVolumeEmitter
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEmitterHeight() const { return m_fEmitterHeight; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEmitterRadius() const { return m_fEmitterRadius; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEmitterHeight(float v) { m_fEmitterHeight = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEmitterRadius(float v) { m_fEmitterRadius = v; }
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysCylinderEmitter() throw();
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CC70 XB1.2.1 0x826480D8 PC1.2 0x00912130 PC1.1 0x00761DC0 PC1.0 0x00761EF0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074CC10 XB1.2.1 0x82647F58 PC1.2 0x009120D0 PC1.1 0x00761D50 PC1.0 0x00761E80 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CC20 XB1.2.1 0x82648058 PC1.2 0x009120E0 PC1.1 0x00761D60 PC1.0 0x00761E90 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CCA0 XB1.2.1 0x82648150 PC1.2 0x00912180 PC1.1 0x00761E00 PC1.0 0x00761F30 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CD00 XB1.2.1 0x826481C0 PC1.2 0x009121E0 PC1.1 0x00761E60 PC1.0 0x00761F90 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CBD0 XB1.2.1 0x82647EE8 PC1.2 0x00912090 PC1.1 0x00761D00 PC1.0 0x00761E20 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074CD60 XB1.2.1 0x82648230 PC1.2 0x00912240 PC1.1 0x00761EC0 PC1.0 0x00761FF0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CAD0 XB1.2.1 0x82647F68 PC1.2 0x00911F90 PC1.1 0x00761C30 PC1.0 0x00761D30 XB1.0 ?.
    virtual void ComputeVolumeInitialPositionAndVelocity(
        NiTransform& kEmitterToPSys, NiPoint3& kPosition,
        NiPoint3& kVelocity);
public:
    // FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
    virtual ~NiPSysCylinderEmitter();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074D200 XB1.2.1 ? PC1.2 F0x009126E0 PC1.1 F0x00762340 PC1.0 F0x007621B0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074CF40 XB1.2.1 ? PC1.2 0x00912080 PC1.1 F0x00762350 PC1.0 F0x00761E10 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysCylinderEmitter* dest, NiCloningProcess& cloning);

    float m_fEmitterRadius;             // 54. Name src: Gamebryo 1.2.2.6
    float m_fEmitterHeight;             // 58. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CBC0 XB1.2.1 ? PC1.2 F0x009126D0 PC1.1 F0x00762330 PC1.0 F0x00761E00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

#endif

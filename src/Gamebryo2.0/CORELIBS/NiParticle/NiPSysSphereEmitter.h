// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysSphereEmitter.h).
#ifndef GAMEBRYO_NIPSYSSPHEREEMITTER_H
#define GAMEBRYO_NIPSYSSPHEREEMITTER_H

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
// CLASS NiPSysSphereEmitter. Name src: EXE
class NiPSysSphereEmitter : public NiPSysVolumeEmitter
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEmitterRadius() const { return m_fEmitterRadius; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEmitterRadius(float v) { m_fEmitterRadius = v; }
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysSphereEmitter() throw();
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CFE0 XB1.2.1 0x82647D08 PC1.2 0x009124B0 PC1.1 0x00762110 PC1.0 0x00762250 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074CF80 XB1.2.1 ? PC1.2 0x00912450 PC1.1 0x007620B0 PC1.0 0x007621F0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CF90 XB1.2.1 0x82647C98 PC1.2 0x00912460 PC1.1 0x007620C0 PC1.0 0x00762200 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D010 XB1.2.1 0x82647D78 PC1.2 0x009124E0 PC1.1 0x00762140 PC1.0 0x00762280 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D050 XB1.2.1 0x82647DD8 PC1.2 0x00912520 PC1.1 0x00762180 PC1.0 0x007622C0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CF50 XB1.2.1 0x82647B18 PC1.2 0x00912420 PC1.1 0x00762080 PC1.0 0x007621C0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074D090 XB1.2.1 0x82647E38 PC1.2 0x00912560 PC1.1 0x007621C0 PC1.0 0x00762300 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CE30 XB1.2.1 0x82647B88 PC1.2 0x00912310 PC1.1 0x00761F90 PC1.0 0x007620C0 XB1.0 ?.
    virtual void ComputeVolumeInitialPositionAndVelocity(
        NiTransform& kEmitterToPSys, NiPoint3& kPosition,
        NiPoint3& kVelocity);
public:
    // FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
    virtual ~NiPSysSphereEmitter();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074CBC0 XB1.2.1 ? PC1.2 F0x009126D0 PC1.1 F0x00762330 PC1.0 F0x00761E00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074D200 XB1.2.1 ? PC1.2 F0x009126E0 PC1.1 F0x00762340 PC1.0 0x007621B0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074CF40 XB1.2.1 ? PC1.2 F0x00912080 PC1.1 F0x00762350 PC1.0 F0x00761E10 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysSphereEmitter* dest, NiCloningProcess& cloning);

    float m_fEmitterRadius;             // 54. Name src: Gamebryo 1.2.2.6
};

#endif

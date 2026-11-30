// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysBoxEmitter.h).
#ifndef GAMEBRYO_NIPSYSBOXEMITTER_H
#define GAMEBRYO_NIPSYSBOXEMITTER_H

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
// CLASS NiPSysBoxEmitter. Name src: EXE
class NiPSysBoxEmitter : public NiPSysVolumeEmitter
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEmitterDepth() const { return m_fEmitterDepth; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEmitterHeight() const { return m_fEmitterHeight; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEmitterWidth() const { return m_fEmitterWidth; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEmitterDepth(float v) { m_fEmitterDepth = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEmitterHeight(float v) { m_fEmitterHeight = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEmitterWidth(float v) { m_fEmitterWidth = v; }
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysBoxEmitter() throw();
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D2D0 XB1.2.1 0x82644058 PC1.2 0x009127B0 PC1.1 0x00762420 PC1.0 0x00762530 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0074D260 XB1.2.1 0x82643ED0 PC1.2 0x00912740 PC1.1 0x007623B0 PC1.0 0x007624C0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D270 XB1.2.1 0x82643FD0 PC1.2 0x00912750 PC1.1 0x007623C0 PC1.0 0x007624D0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D310 XB1.2.1 0x826440D0 PC1.2 0x009127F0 PC1.1 0x00762460 PC1.0 0x00762570 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D390 XB1.2.1 0x82644160 PC1.2 0x00912870 PC1.1 0x007624E0 PC1.0 0x007625F0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D210 XB1.2.1 0x82643E50 PC1.2 0x009126F0 PC1.1 0x00762360 PC1.0 0x00762470 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0074D410 XB1.2.1 0x826441F0 PC1.2 0x009128F0 PC1.1 0x00762560 PC1.0 0x00762670 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074CBC0 XB1.2.1 0x82647EE0 PC1.2 0x009126D0 PC1.1 0x00762330 PC1.0 0x00761E00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D120 XB1.2.1 0x82643EE0 PC1.2 0x009125F0 PC1.1 0x00762250 PC1.0 0x00762390 XB1.0 ?.
    virtual void ComputeVolumeInitialPositionAndVelocity(
        NiTransform& kEmitterToPSys, NiPoint3& kPosition,
        NiPoint3& kVelocity);
public:
    // FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
    virtual ~NiPSysBoxEmitter();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074D200 XB1.2.1 ? PC1.2 0x009126E0 PC1.1 F0x00762340 PC1.0 F0x007621B0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0074CF40 XB1.2.1 ? PC1.2 F0x00912080 PC1.1 F0x00762350 PC1.0 F0x00761E10 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysBoxEmitter* dest, NiCloningProcess& cloning);

    float m_fEmitterWidth;              // 54. Name src: Gamebryo 1.2.2.6
    float m_fEmitterHeight;             // 58. Name src: Gamebryo 1.2.2.6
    float m_fEmitterDepth;              // 5C. Name src: Gamebryo 1.2.2.6
};

#endif

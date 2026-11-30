// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h).
#ifndef GAMEBRYO_NIPSYSFIELDMODIFIER_H
#define GAMEBRYO_NIPSYSFIELDMODIFIER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiObject;

class NiCloningProcess;

class NiAVObject;

class NiStream;

// Type location src: OR PDB.
// CLASS NiPSysFieldModifier. Name src: EXE
class NiPSysFieldModifier : public NiPSysModifier
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetAttenuation() const { return m_fAttenuation; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetFieldObj() const { return m_pkFieldObj; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMagnitude() const { return m_fMagnitude; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMaxDistance() const { return m_fMaxDistance; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUseMaxDistance() const { return m_bUseMaxDistance; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAttenuation(float v) { m_fAttenuation = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMagnitude(float v) { m_fMagnitude = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaxDistance(float fMaxDistance) { m_fMaxDistance = fMaxDistance; m_fMaxDistanceSqr = fMaxDistance * fMaxDistance; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUseMaxDistance(bool v) { m_bUseMaxDistance = v; }
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E800 XB1.2.1 0x8265AEA0 PC1.2 0x00923DB0 PC1.1 0x008114E0 PC1.0 0x00811410 XB1.0 ?.
    NiPSysFieldModifier();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075E7F0 XB1.2.1 0x8265B058 PC1.2 0x00923DA0 PC1.1 0x008114D0 PC1.0 0x00811400 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E920 XB1.2.1 0x8265B0D0 PC1.2 0x00923ED0 PC1.1 0x008115E0 PC1.0 0x00811530 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753800 XB1.2.1 0x8265B068 PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E870 XB1.2.1 0x82655138 PC1.2 0x00923E20 PC1.1 F0x007AC120 PC1.0 0x00811480 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E9E0 XB1.2.1 0x8265B1B8 PC1.2 0x00923F90 PC1.1 0x008116A0 PC1.0 0x008115F0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E890 XB1.2.1 0x8265AF68 PC1.2 0x00923E40 PC1.1 0x00811550 PC1.0 0x008114A0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075EAA0 XB1.2.1 0x8265B290 PC1.2 0x00924050 PC1.1 0x00811750 PC1.0 0x008116A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075E830 XB1.2.1 0x8265AF00 PC1.2 0x00923DE0 PC1.1 0x00811510 PC1.0 0x00811440 XB1.0 ?.
    void CopyMembers(NiPSysFieldModifier* dest, NiCloningProcess& cloning);

    NiAVObject* m_pkFieldObj;            // 18. Name src: Gamebryo 1.2.2.6
    float m_fMagnitude;                  // 1C. Name src: Gamebryo 1.2.2.6
    float m_fAttenuation;                // 20. Name src: Gamebryo 1.2.2.6
    bool m_bUseMaxDistance;              // 24. Name src: Gamebryo 1.2.2.6
    float m_fMaxDistance;                // 28. Name src: Gamebryo 1.2.2.6
    float m_fMaxDistanceSqr;             // 2C. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFieldObj(NiAVObject* pkFieldObj);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysFieldModifier::SetFieldObj(NiAVObject* pkFieldObj)
{
    m_pkFieldObj = pkFieldObj;
}

#endif

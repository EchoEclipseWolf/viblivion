// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h).
#ifndef GAMEBRYO_NIDIRECTIONALLIGHT_H
#define GAMEBRYO_NIDIRECTIONALLIGHT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiCloningProcess;

class NiObject;

// Type location src: OR PDB.
// CLASS NiDirectionalLight. Name src: EXE
class NiDirectionalLight : public NiLight
{
    friend class BSShaderLightingProperty;
    friend void SetLight3x(SInt32 aiSlot, ShadowSceneLight* apLight, float afScale);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007197F0 XB1.2.1 0x8260E1B8 PC1.2 0x008E51D0 PC1.1 0x00731190 PC1.0 0x007313A0 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719760 XB1.2.1 0x8260E0C0 PC1.2 0x008E5140 PC1.1 0x007310F0 PC1.0 0x00731300 XB1.0 ?.
    NiDirectionalLight();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007197B0 XB1.2.1 ? PC1.2 0x008E5190 PC1.1 0x00731140 PC1.0 0x00731350 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719870 XB1.2.1 0x8260E148 PC1.2 0x008E5290 PC1.1 0x007311F0 PC1.0 0x00731400 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00719910 XB1.2.1 0x8260E250 PC1.2 0x008E5330 PC1.1 0x00731280 PC1.0 0x00731490 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007197C0 XB1.2.1 0x8260E200 PC1.2 0x008E51A0 PC1.1 0x00731150 PC1.0 0x00731360 XB1.0 ?.
    virtual void UpdateWorldData();
public:
    // FUNCTION PC1.2.1 F0x0071A540 XB1.2.1 ? PC1.2 F0x008E5F10 PC1.1 F0x00738200 PC1.0 F0x007383B0 XB1.0 ?.
    virtual ~NiDirectionalLight();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual EffectType GetEffectType() const { return DIRECTIONAL_LIGHT; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00742290 XB1.2.1 ? PC1.2 F0x008E5270 PC1.1 F0x007E40E0 PC1.0 F0x007E7630 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);

protected:
    NiPoint3 m_kWorldDir;          // 108. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetWorldDirection() const;
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiDirectionalLight* dest, NiCloningProcess& cloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00742270 XB1.2.1 ? PC1.2 F0x008E5240 PC1.1 F0x007E7740 PC1.0 F0x007E75E0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00742280 XB1.2.1 ? PC1.2 F0x008E5250 PC1.1 F0x007E7750 PC1.0 F0x007E75F0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007254F0 XB1.2.1 ? PC1.2 F0x008E5260 PC1.1 F0x007E7760 PC1.0 F0x007E7600 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00719860 XB1.2.1 ? PC1.2 F0x008E5280 PC1.1 F0x007E7780 PC1.0 F0x007E7620 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiDirectionalLight::GetWorldDirection() const
{
    return m_kWorldDir;
}

#endif

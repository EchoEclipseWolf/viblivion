// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiLight.h).
#ifndef GAMEBRYO_NILIGHT_H
#define GAMEBRYO_NILIGHT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: OR PDB.
// CLASS NiLight. Name src: EXE
class ShadowSceneLight;

class NiLight : public NiDynamicEffect
{
    friend class BSShaderLightingProperty;
    friend void SetLight3x(SInt32 aiSlot, ShadowSceneLight* apLight, float afScale);
    friend class HairShader;
    friend class InterfaceManager;
    friend class NiDX9LightManager;
    friend class TESObjectLIGH;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetRendererData() const { return m_pvRendererData; }
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0071A490 XB1.2.1 0x8261B3E8 PC1.2 0x008E5E60 PC1.1 0x00738150 PC1.0 0x00738300 XB1.0 ?.
    NiLight();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDimmer() const { return m_fDimmer; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0071A530 XB1.2.1 0x8261B3D8 PC1.2 0x008E5F00 PC1.1 0x007381F0 PC1.0 0x007383A0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A6D0 XB1.2.1 0x8261B4F0 PC1.2 0x008E60A0 PC1.1 0x00738390 PC1.0 0x00738540 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A630 XB1.2.1 0x8261B3C8 PC1.2 0x008E6000 PC1.1 0x007382E0 PC1.0 0x00738490 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A640 XB1.2.1 ? PC1.2 0x008E6010 PC1.1 F0x007DF600 PC1.0 F0x007DF530 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A730 XB1.2.1 0x8261B578 PC1.2 0x008E6100 PC1.1 0x007383F0 PC1.0 0x007385A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A650 XB1.2.1 0x8261B600 PC1.2 0x008E6020 PC1.1 0x00738310 PC1.0 0x007384C0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0071A790 XB1.2.1 0x8261B6D8 PC1.2 0x008E6160 PC1.1 0x00738450 PC1.0 0x00738600 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A540 XB1.2.1 0x8261B2E8 PC1.2 0x008E5F10 PC1.1 0x00738200 PC1.0 0x007383B0 XB1.0 ?.
    virtual ~NiLight();

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x004820F0 XB1.2.1 ? PC1.2 0x00481F10 PC1.1 - PC1.0 - XB1.0 ?.
    void SetAmbientColor(const NiColor& kColor);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00482120 XB1.2.1 ? PC1.2 0x00481F40 PC1.1 0x0047ACA0 PC1.0 0x0047ADE0 XB1.0 ?.
    void SetDiffuseColor(const NiColor& kColor);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDimmer(float dimmer)
    { m_fDimmer = dimmer; ++m_uiRevID; }

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A5A0 XB1.2.1 0x8261B328 PC1.2 0x008E5F70 PC1.1 0x00738260 PC1.0 0x00738410 XB1.0 ?.
    void CopyMembers(NiLight* pDest, NiCloningProcess& kCloning);

    float m_fDimmer;                    // DC. Name src: Gamebryo 1.2.2.6
    NiColor m_kAmb;                     // E0. Name src: Gamebryo 1.2.2.6
    NiColor m_kDiff;                    // EC. Name src: Gamebryo 1.2.2.6
    NiColor m_kSpec;                    // F8. Name src: Gamebryo 1.2.2.6
    void* m_pvRendererData;               // 104. Type src: Gamebryo. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColor& GetAmbientColor() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColor& GetDiffuseColor() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x004B0BC0 XB1.2.1 ? PC1.2 0x004B0920 PC1.1 0x004A8B10 PC1.0 0x004A8D00 XB1.0 ?.
    void SetSpecularColor(const NiColor& kColor);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColor& GetSpecularColor() const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiColor& NiLight::GetAmbientColor() const
{
    return m_kAmb;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiColor& NiLight::GetDiffuseColor() const
{
    return m_kDiff;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x004820F0 XB1.2.1 ? PC1.2 0x00481F10 PC1.1 - PC1.0 - XB1.0 ?.
inline void NiLight::SetAmbientColor(const NiColor& color)
{
    m_kAmb = color;
    IncRevisionID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00482120 XB1.2.1 ? PC1.2 0x00481F40 PC1.1 0x0047ACA0 PC1.0 0x0047ADE0 XB1.0 ?.
inline void NiLight::SetDiffuseColor(const NiColor& color)
{
    m_kDiff = color;
    IncRevisionID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x004B0BC0 XB1.2.1 ? PC1.2 0x004B0920 PC1.1 0x004A8B10 PC1.0 0x004A8D00 XB1.0 ?.
inline void NiLight::SetSpecularColor(const NiColor& color)
{
    m_kSpec = color;
    IncRevisionID();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiColor& NiLight::GetSpecularColor() const
{
    return m_kSpec;
}

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSpotLight.h).
#ifndef GAMEBRYO_NISPOTLIGHT_H
#define GAMEBRYO_NISPOTLIGHT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiCloningProcess;

class NiStream;

class NiObject;

// Type location src: OR PDB.
// CLASS NiSpotLight. Name src: EXE
class NiSpotLight : public NiPointLight
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSpotAngle() const { return m_fSpotAngle; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSpotExponent() const { return m_fSpotExponent; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpotAngle(float v) { m_fSpotAngle = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpotExponent(float fSpotExponent) { m_fSpotExponent = fSpotExponent; IncRevisionID(); }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D270 XB1.2.1 0x82639188 PC1.2 0x00900CA0 PC1.1 0x007E3FF0 PC1.0 0x007E3EA0 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D160 XB1.2.1 0x82639068 PC1.2 0x00900B90 PC1.1 0x007E3F40 PC1.0 0x007E3DF0 XB1.0 ?.
    NiSpotLight();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073D1D0 XB1.2.1 0x826390F0 PC1.2 0x00900C00 PC1.1 0x007E3FA0 PC1.0 0x007E3E50 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D370 XB1.2.1 0x82639108 PC1.2 0x00900DA0 PC1.1 0x007E40F0 PC1.0 0x007E3F90 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D3F0 XB1.2.1 0x82639220 PC1.2 0x00900E20 PC1.1 0x007E4190 PC1.0 0x007E4030 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D2E0 XB1.2.1 ? PC1.2 0x00900D10 PC1.1 0x007E4050 PC1.0 0x007E3F00 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D2F0 XB1.2.1 ? PC1.2 0x00900D20 PC1.1 0x007E4060 PC1.0 0x007E3F10 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D450 XB1.2.1 0x82639290 PC1.2 0x00900E80 PC1.1 0x007E41F0 PC1.0 0x007E4090 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D300 XB1.2.1 0x82638FF8 PC1.2 0x00900D30 PC1.1 0x007E4070 PC1.0 0x007E3F20 XB1.0 ?.
    virtual bool IsEqual(NiObject* pObject);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
    // FUNCTION PC1.2.1 0x0073D4B0 XB1.2.1 0x82639300 PC1.2 0x00900EE0 PC1.1 0x007E4250 PC1.0 0x007E40F0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D1E0 XB1.2.1 0x826391D0 PC1.2 0x00900C10 PC1.1 0x007E3FB0 PC1.0 0x007E3E60 XB1.0 ?.
    virtual void UpdateWorldData();
public:
    // FUNCTION PC1.2.1 F0x0071A540 XB1.2.1 ? PC1.2 F0x008E5F10 PC1.1 F0x00738200 PC1.0 F0x007383B0 XB1.0 ?.
    virtual ~NiSpotLight();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0073FD50 XB1.2.1 ? PC1.2 F0x004A5520 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
    virtual EffectType GetEffectType() const { return SPOT_LIGHT; }

protected:
    NiPoint3 m_kWorldDir;          // 114. Name src: Gamebryo 1.2.2.6
    float m_fSpotAngle;                  // 120, degrees. Name src: Gamebryo 1.2.2.6
    float m_fSpotExponent;               // 124. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D210 XB1.2.1 0x8261AE80 PC1.2 0x00900C40 PC1.1 - PC1.0 - XB1.0 ?.
    void CopyMembers(NiSpotLight* destination, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetWorldDirection() const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiSpotLight::GetWorldDirection() const
{
    return m_kWorldDir;
}

#endif

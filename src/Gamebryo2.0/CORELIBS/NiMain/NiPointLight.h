// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h).
#ifndef GAMEBRYO_NIPOINTLIGHT_H
#define GAMEBRYO_NIPOINTLIGHT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

class NiCloningProcess;

class NiObject;

class NiPoint3;

class NiMatrix3;

class NiStream;

// Type location src: OR PDB.
// CLASS NiPointLight. Name src: EXE
class NiPointLight : public NiLight
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetConstantAttenuation() const { return m_fAtten0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLinearAttenuation() const { return m_fAtten1; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetQuadraticAttenuation() const { return m_fAtten2; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetConstantAttenuation(float v) { m_fAtten0 = v; ++m_uiRevID; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLinearAttenuation(float v) { m_fAtten1 = v; ++m_uiRevID; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetQuadraticAttenuation(float v) { m_fAtten2 = v; ++m_uiRevID; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725470 XB1.2.1 0x8261B018 PC1.2 0x008F0DC0 PC1.1 0x007443F0 PC1.0 0x007444E0 XB1.0 ?.
    static NiObject* CreateObject();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x004B0BF0 XB1.2.1 0x821E2C60 PC1.2 0x004B0950 PC1.1 0x004A8B40 PC1.0 0x004A8D30 XB1.0 ?.
    NiPointLight()
    {
        m_fAtten0 = 0.0f;
        m_fAtten1 = 1.0f;
        m_fAtten2 = 0.0f;
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004B0C20 XB1.2.1 0x821E2D18 PC1.2 0x004B0980 PC1.1 0x004A8B70 PC1.0 0x004A8D60 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725560 XB1.2.1 0x8261AF88 PC1.2 0x008F0EA0 PC1.1 0x007444E0 PC1.0 0x007445D0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725620 XB1.2.1 0x8261B098 PC1.2 0x008F0F60 PC1.1 0x007445A0 PC1.0 0x00744690 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00742280 XB1.2.1 ? PC1.2 F0x008E5250 PC1.1 F0x007E7750 PC1.0 F0x007E75F0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007254F0 XB1.2.1 ? PC1.2 F0x008E5260 PC1.1 F0x007E7760 PC1.0 F0x007E7600 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007256B0 XB1.2.1 0x8261B128 PC1.2 0x008F0FF0 PC1.1 0x00744620 PC1.0 0x00744710 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725500 XB1.2.1 0x8261AED0 PC1.2 0x008F0E40 PC1.1 0x00744480 PC1.0 0x00744570 XB1.0 ?.
    virtual bool IsEqual(NiObject* pObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00725740 XB1.2.1 0x8261B1B8 PC1.2 0x008F1080 PC1.1 0x007446A0 PC1.0 0x00744790 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void ApplyTransform(const NiMatrix3& matrix,
        const NiPoint3& translation, bool onLeft);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x008CF6B0 XB1.2.1 ? PC1.2 F0x008D4DD0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual EffectType GetEffectType() const { return POINT_LIGHT; }
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725410 XB1.2.1 0x8261AF50 PC1.2 0x008F0D60 PC1.1 0x007443A0 PC1.0 0x00744490 XB1.0 ?.
    virtual void UpdateWorldData();
public:
    // FUNCTION PC1.2.1 F0x0071A540 XB1.2.1 ? PC1.2 F0x008E5F10 PC1.1 F0x00738200 PC1.0 F0x007383B0 XB1.0 ?.
    virtual ~NiPointLight();

protected:
    float m_fAtten0;        // 108. Name src: Gamebryo 1.2.2.6
    float m_fAtten1;          // 10C. Name src: Gamebryo 1.2.2.6
    float m_fAtten2;       // 110. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725430 XB1.2.1 ? PC1.2 0x008F0D80 PC1.1 0x007443B0 PC1.0 0x007444A0 XB1.0 ?.
    void CopyMembers(NiPointLight* destination, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetWorldLocation() const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiPointLight::GetWorldLocation() const
{
    return m_kWorld.m_Translate;
}

#endif

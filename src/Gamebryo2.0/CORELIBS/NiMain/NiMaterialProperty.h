// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h).
#ifndef GAMEBRYO_NIMATERIALPROPERTY_H
#define GAMEBRYO_NIMATERIALPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"

// Type location src: OR PDB.
// CLASS NiMaterialProperty. Name src: EXE
class NiMaterialProperty : public NiProperty
{
    friend class HighProcess;
    friend class BSFaceGenManager;
    friend class NiBSLODNode;
    friend class TESObjectLIGH;
    friend class Tile;
    friend class bhkWorldObject;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709710 XB1.2.1 0x825FA4A8 PC1.2 0x008D4EB0 PC1.1 0x006FFD20 PC1.0 0x006FFF50 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00709630 XB1.2.1 0x825FA448 PC1.2 0x008D4DC0 PC1.1 0x006FFC10 PC1.0 0x006FFE40 XB1.0 ?.
    NiDeclareRTTI;
protected:
    // GLOBAL PC1.2.1 0x00B25AF4 XB1.2.1 ? PC1.2 0x00B2C72C PC1.1 0x00AE4E50 PC1.0 0x00ACF840 XB1.0 ?. Name src: OR PDB
    static int ms_iNextIndex;

public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007098B0 XB1.2.1 0x825FA7D0 PC1.2 0x008D5040 PC1.1 0x006FFEC0 PC1.0 0x00700110 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709960 XB1.2.1 ? PC1.2 0x008D50F0 PC1.1 0x006FFF60 PC1.0 0x007001B0 XB1.0 ?.
    static void _SDMShutdown();
protected:
    // GLOBAL PC1.2.1 0x00B3FAA4 XB1.2.1 ? PC1.2 0x00BA49A4 PC1.1 0x00B6207C PC1.0 0x00B483FC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiMaterialProperty> ms_spDefault;

public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007095A0 XB1.2.1 0x825FA348 PC1.2 0x008D4D30 PC1.1 0x006FFB30 PC1.0 0x006FFD60 XB1.0 ?.
    NiMaterialProperty();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00404CC0 XB1.2.1 ? PC1.2 0x00404CD0 PC1.1 0x00777E90 PC1.0 0x004043E0 XB1.0 ?.
    virtual ~NiMaterialProperty();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007097B0 XB1.2.1 0x825FA458 PC1.2 0x008D4F40 PC1.1 0x006FFDA0 PC1.0 0x006FFFF0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007099A0 XB1.2.1 0x825FA558 PC1.2 0x008D5130 PC1.1 0x006FFFA0 PC1.0 0x007001F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709A20 XB1.2.1 0x825FA5F8 PC1.2 0x008D51B0 PC1.1 0x00700030 PC1.0 0x00700280 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709830 XB1.2.1 0x825FA698 PC1.2 0x008D4FC0 PC1.1 0x006FFE10 PC1.0 0x00700060 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00709AA0 XB1.2.1 0x825FA828 PC1.2 0x008D5230 PC1.1 0x007000C0 PC1.0 0x00700310 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008CF6B0 XB1.2.1 0x82648B18 PC1.2 0x008D4DD0 PC1.1 0x00759B60 PC1.0 0x00800FA0 XB1.0 ?.
    virtual int Type() const { return 2; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0047B150 PC1.0 0x0047B290 XB1.0 ?.
    void SetAmbientColor(const NiColor& color)
    { m_amb = color; ++m_uiRevID; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0047B180 PC1.0 0x0047B2C0 XB1.0 ?.
    void SetDiffuseColor(const NiColor& color)
    { m_diff = color; ++m_uiRevID; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00538880 PC1.0 0x00538F00 XB1.0 ?.
    void SetSpecularColor(const NiColor& color)
    { m_spec = color; ++m_uiRevID; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00405060 PC1.0 0x004050B0 XB1.0 ?.
    void SetEmissiveColor(const NiColor& color)
    { m_emit = color; ++m_uiRevID; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAlpha(float alpha)
    { m_fAlpha = alpha; ++m_uiRevID; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColor& GetAmbientColor() const { return m_amb; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColor& GetDiffuseColor() const { return m_diff; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColor& GetSpecularColor() const { return m_spec; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColor& GetEmittance() const { return m_emit; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00405060 PC1.0 0x004050B0 XB1.0 ?.
    void SetEmittance(const NiColor& color) { SetEmissiveColor(color); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetShineness() const { return m_fShine; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetShineness(float v) { m_fShine = v; ++m_uiRevID; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetAlpha() const { return m_fAlpha; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetIndex() const { return m_iIndex; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetRevisionID() const { return m_uiRevID; }
protected:
    SInt32 m_iIndex;        // 18. Name src: Gamebryo 1.2.2.6
    NiColor m_amb;      // 1C. Name src: Gamebryo 1.2.2.6
    NiColor m_diff;      // 28. Name src: Gamebryo 1.2.2.6
    NiColor m_spec;     // 34. Name src: Gamebryo 1.2.2.6
    NiColor m_emit;     // 40. Name src: Gamebryo 1.2.2.6
    float m_fShine;      // 4C. Name src: Gamebryo 1.2.2.6
    float m_fAlpha;          // 50. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRevID;           // 54. Name src: Gamebryo 1.2.2.6
    void* m_pvRendererData;    // 58. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007096A0 XB1.2.1 0x825FA280 PC1.2 0x008D4E40 PC1.1 0x006FFC80 PC1.0 0x006FFEB0 XB1.0 ?.
    void CopyMembers(NiMaterialProperty* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast (const NiMaterialProperty& prop) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetType ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiMaterialProperty* GetDefault ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRevisionID (unsigned int uiRev);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetChanged (bool bChanged);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetRendererData() const { return m_pvRendererData; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRendererData(void* pvRendererData);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiMaterialProperty::IsEqualFast (
    const NiMaterialProperty& prop) const
{
    return m_iIndex == prop.m_iIndex;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiMaterialProperty::GetType ()
{
    return NiProperty::MATERIAL;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiMaterialProperty *NiMaterialProperty::GetDefault ()
{
    return ms_spDefault;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiMaterialProperty::SetRevisionID (unsigned int uiRev)
{
    m_uiRevID = uiRev;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiMaterialProperty::SetChanged (bool bChanged)
{
    m_uiRevID++;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiMaterialProperty::SetRendererData(void* pvRendererData)
{
    m_pvRendererData = pvRendererData;
}

#endif

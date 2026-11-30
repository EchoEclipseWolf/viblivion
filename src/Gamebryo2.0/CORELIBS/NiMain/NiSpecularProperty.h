// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSpecularProperty.h).
#ifndef GAMEBRYO_NISPECULARPROPERTY_H
#define GAMEBRYO_NISPECULARPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"

// Specular highlight render state.
// Type location src: OR PDB.
// CLASS NiSpecularProperty. Name src: EXE
class NiSpecularProperty : public NiProperty
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D670 XB1.2.1 0x826394C0 PC1.2 0x0090AED0 PC1.1 0x007E4450 PC1.0 0x007E42C0 XB1.0 ?.
    static NiObject* CreateObject();
    enum
    {
        SPECULAR_MASK = 0x0001,
    };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSpecularProperty() { m_uFlags = 0; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073D5C0 XB1.2.1 0x82639438 PC1.2 0x0090AE20 PC1.1 0x007E43B0 PC1.0 0x007E4200 XB1.0 ?.
    NiDeclareRTTI;
protected:
    // GLOBAL PC1.2.1 0x00B401A0 XB1.2.1 ? PC1.2 0x00BA50E4 PC1.1 0x00B67198 PC1.0 0x00B4D510 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiSpecularProperty> ms_spDefault;

public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073D5E0 XB1.2.1 0x82639450 PC1.2 0x0090AE40 PC1.1 0x007E43C0 PC1.0 0x007E4230 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);         // 06
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007414A0 XB1.2.1 ? PC1.2 F0x008FE8A0 PC1.1 F0x007DD990 PC1.0 F0x007DD920 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00741500 XB1.2.1 ? PC1.2 F0x0090D690 PC1.1 F0x006FC5E0 PC1.0 F0x007DD980 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00706900 XB1.2.1 ? PC1.2 F0x0090D540 PC1.1 F0x007E4380 PC1.0 F0x007E6A10 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073D6F0 XB1.2.1 0x82639530 PC1.2 0x0090AF50 PC1.1 0x007E44C0 PC1.0 0x007E4330 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Shared with other `return 12` functions.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0073D5D0 XB1.2.1 ? PC1.2 F0x0090AE30 PC1.1 F0x008024D0 PC1.0 F0x00802360 XB1.0 ?.
    virtual int Type() const { return 12; }                            // 13

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSpecular(bool bSpec) { SetBit(bSpec, SPECULAR_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSpecular() const { return GetBit(SPECULAR_MASK); }

    NiDeclareFlags(unsigned short);   // 18

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiSpecularProperty* dest, NiCloningProcess& cloning)
    {
        NiProperty::CopyMembers(dest, cloning);
        dest->m_uFlags = m_uFlags;
    }

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast(const NiSpecularProperty& kProp) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetType();
public:
    enum
    {
        MAX_POS = 1,
    };
public:
    enum
    {
        SPEC_MASK = 1,
    };
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiSpecularProperty::IsEqualFast(const NiSpecularProperty& kProp)
    const
{
    return m_uFlags == kProp.m_uFlags;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiSpecularProperty::GetType()
{
    return NiProperty::SPECULAR;
}

#endif

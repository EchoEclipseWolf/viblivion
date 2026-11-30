// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDitherProperty.h).
#ifndef GAMEBRYO_NIDITHERPROPERTY_H
#define GAMEBRYO_NIDITHERPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"

// Colour dithering render state.
// Type location src: OR PDB.
// CLASS NiDitherProperty. Name src: EXE
class NiDitherProperty : public NiProperty
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741420 XB1.2.1 ? PC1.2 0x0090D610 PC1.1 0x007E6C80 PC1.0 0x007E6AE0 XB1.0 ?.
    static NiObject* CreateObject();
    enum
    {
        DITHER_MASK = 0x0001,
    };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDitherProperty() { m_uFlags = 0; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00741350 XB1.2.1 0x8263C838 PC1.2 0x0090D570 PC1.1 0x007E6BE0 PC1.0 0x007E6A40 XB1.0 ?.
    NiDeclareRTTI;
protected:
    // GLOBAL PC1.2.1 0x00B40208 XB1.2.1 ? PC1.2 0x00BA5128 PC1.1 0x00B671E0 PC1.0 0x00B4D558 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiDitherProperty> ms_spDefault;

public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741390 XB1.2.1 0x8263C8A0 PC1.2 0x0090D580 PC1.1 0x007E6BF0 PC1.0 0x007E6A50 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);         // 06
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007414A0 XB1.2.1 0x82632BF8 PC1.2 F0x008FE8A0 PC1.1 F0x007DD990 PC1.0 0x007DD920 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741340 XB1.2.1 0x8263C830 PC1.2 F0x008FE6A0 PC1.1 0x007E4360 PC1.0 0x006FFFB0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709780 XB1.2.1 0x82639430 PC1.2 0x0090AE10 PC1.1 0x007E4370 PC1.0 0x006FFFC0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741500 XB1.2.1 0x825F4A08 PC1.2 0x0090D690 PC1.1 F0x006FC5E0 PC1.0 0x007DD980 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706900 XB1.2.1 0x825F4850 PC1.2 0x0090D540 PC1.1 0x007E4380 PC1.0 0x007E6A10 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00741540 XB1.2.1 0x8263C980 PC1.2 0x0090D6D0 PC1.1 0x007E6CF0 PC1.0 0x007E6B50 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Shared with other `return 11` functions.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00741360 XB1.2.1 0x8263C848 PC1.2 0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
    virtual int Type() const { return 11; }                            // 13

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDithering(bool bDither) { SetBit(bDither, DITHER_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDithering() const { return GetBit(DITHER_MASK); }

    NiDeclareFlags(unsigned short);   // 18

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiDitherProperty* dest, NiCloningProcess& cloning)
    {
        NiProperty::CopyMembers(dest, cloning);
        dest->m_uFlags = m_uFlags;
    }

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast(const NiDitherProperty& kProp) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetType();
public:
    enum
    {
        MAX_POS = 1,
    };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiDitherProperty* GetDefault();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void _SDMInit();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void _SDMShutdown();
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiDitherProperty::IsEqualFast(const NiDitherProperty& kProp) const
{
    return m_uFlags == kProp.m_uFlags;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiDitherProperty::GetType()
{
    return NiProperty::DITHER;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiDitherProperty* NiDitherProperty::GetDefault()
{
    return ms_spDefault;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiDitherProperty::_SDMInit()
{
    ms_spDefault = new NiDitherProperty;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiDitherProperty::_SDMShutdown()
{
    ms_spDefault = NULL;
}

#endif

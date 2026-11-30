// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiShadeProperty.h).
#ifndef GAMEBRYO_NISHADEPROPERTY_H
#define GAMEBRYO_NISHADEPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"

// Smooth/flat shading render state.
// Type location src: OR PDB.
// CLASS NiShadeProperty. Name src: EXE
class NiShadeProperty : public NiProperty
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073DB40 XB1.2.1 0x82632B10 PC1.2 0x008FE740 PC1.1 0x007DD840 PC1.0 0x007DD7D0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073DBB0 XB1.2.1 0x82632B80 PC1.2 0x008FE7B0 PC1.1 0x007DD8A0 PC1.0 0x007DD830 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073DC60 XB1.2.1 ? PC1.2 0x008FE860 PC1.1 0x007DD950 PC1.0 0x007DD8E0 XB1.0 ?.
    static void _SDMShutdown();
protected:
    // GLOBAL PC1.2.1 0x00B401AC XB1.2.1 ? PC1.2 0x00BA4E88 PC1.1 0x00B66E88 PC1.0 0x00B4D200 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiShadeProperty> ms_spDefault;
public:
    enum
    {
        SMOOTH_MASK = 0x0001,
    };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiShadeProperty() { m_uFlags = SMOOTH_MASK; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073DA90 XB1.2.1 0x82632A80 PC1.2 0x007F14C0 PC1.1 0x007DD7A0 PC1.0 0x007DD730 XB1.0 ?.
    NiDeclareRTTI;

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073DAB0 XB1.2.1 0x82632AA0 PC1.2 0x008FE6B0 PC1.1 0x007DD7B0 PC1.0 0x007DD740 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);         // 06
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007414A0 XB1.2.1 ? PC1.2 0x008FE8A0 PC1.1 0x007DD990 PC1.0 F0x007DD920 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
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
    // FUNCTION PC1.2.1 0x0073DCA0 XB1.2.1 0x82632C80 PC1.2 0x008FE900 PC1.1 0x007DD9F0 PC1.0 0x007DD9C0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Shared with other `return 4` functions.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
    virtual int Type() const { return 4; }                            // 13
    // Slot 21 (Bethesda addition, overridden by BSShaderProperty::GetShaderPropertyType): returns -1.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7030 XB1.2.1 ? PC1.2 F0x007F14D0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType() { return 0xFFFFFFFF; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSmooth(bool bSmooth) { SetBit(bSmooth, SMOOTH_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSmooth() const { return GetBit(SMOOTH_MASK); }

    NiDeclareFlags(unsigned short);   // 18

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073DA70 XB1.2.1 0x82632A40 PC1.2 0x008FE680 PC1.1 0x007DD770 PC1.0 0x007DD700 XB1.0 ?.
    void CopyMembers(NiShadeProperty* dest,
        NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast(const NiShadeProperty& kProp) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiShadeProperty* GetDefault();
public:
    enum
    {
        MAX_POS = 1,
    };
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiShadeProperty::IsEqualFast(const NiShadeProperty& kProp) const
{
    return m_uFlags == kProp.m_uFlags;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiShadeProperty::GetType()
{
    return NiProperty::SHADE;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiShadeProperty* NiShadeProperty::GetDefault()
{
    return ms_spDefault;
}

#endif

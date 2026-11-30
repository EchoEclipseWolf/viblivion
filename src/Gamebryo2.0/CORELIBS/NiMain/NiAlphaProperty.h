// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h).
#ifndef GAMEBRYO_NIALPHAPROPERTY_H
#define GAMEBRYO_NIALPHAPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"

// Alpha blending and alpha testing render state.
// Type location src: OR PDB.
// CLASS NiAlphaProperty. Name src: EXE
class NiAlphaProperty : public NiProperty
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007185B0 XB1.2.1 0x8260CE10 PC1.2 0x008E3F90 PC1.1 0x0072CC50 PC1.0 0x0072CF20 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00718630 XB1.2.1 0x8260CE88 PC1.2 0x008E4010 PC1.1 0x0072CCD0 PC1.0 0x0072CFA0 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007186F0 XB1.2.1 ? PC1.2 0x008E40D0 PC1.1 0x0072CD80 PC1.0 0x0072D050 XB1.0 ?.
    static void _SDMShutdown();
protected:
    // GLOBAL PC1.2.1 0x00B3FCE4 XB1.2.1 ? PC1.2 0x00BA4BE4 PC1.1 0x00B62A3C PC1.0 0x00B48DBC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiAlphaProperty> ms_spDefault;
public:
    // Type location src: OR PDB.
    enum AlphaFunction
    {
        ALPHA_ONE,
        ALPHA_ZERO,
        ALPHA_SRCCOLOR,
        ALPHA_INVSRCCOLOR,
        ALPHA_DESTCOLOR,
        ALPHA_INVDESTCOLOR,
        ALPHA_SRCALPHA,
        ALPHA_INVSRCALPHA,
        ALPHA_DESTALPHA,
        ALPHA_INVDESTALPHA,
        ALPHA_SRCALPHASAT,
        ALPHA_MAX_MODES,
    };

    // Type location src: OR PDB.
    enum TestFunction
    {
        TEST_ALWAYS,
        TEST_LESS,
        TEST_EQUAL,
        TEST_LESSEQUAL,
        TEST_GREATER,
        TEST_NOTEQUAL,
        TEST_GREATEREQUAL,
        TEST_NEVER,
        TEST_MAX_MODES,
    };

    enum
    {
        ALPHA_MASK = 0x0001,
        SRC_BLEND_MASK = 0x001E,
        SRC_BLEND_POS = 1,
        DEST_BLEND_MASK = 0x01E0,
        DEST_BLEND_POS = 5,
        TEST_ENABLE_MASK = 0x0200,
        TEST_FUNC_MASK = 0x1C00,
        TEST_FUNC_POS = 10,
        ALPHA_NOSORTER_MASK = 0x2000,
    };

    // FUNCTION PC1.2.1 0x0047F920 XB1.2.1 0x821AD190 PC1.2 0x0047F740 PC1.1 0x004784B0 PC1.0 0x004785B0 XB1.0 ?.
    NiAlphaProperty()
    {
        m_uFlags = (ALPHA_SRCALPHA << SRC_BLEND_POS) | (ALPHA_INVSRCALPHA << DEST_BLEND_POS);
        m_ucAlphaTestRef = 0;
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0047F940 XB1.2.1 0x821AD1E0 PC1.2 0x0047F760 PC1.1 0x004784E0 PC1.0 0x004785E0 XB1.0 ?.
    NiDeclareRTTI;

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00718510 XB1.2.1 0x8260CD90 PC1.2 0x008E3EF0 PC1.1 0x0072CBB0 PC1.0 0x0072CE80 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);         // 06
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00718730 XB1.2.1 0x8260CF08 PC1.2 0x008E4110 PC1.1 0x0072CDC0 PC1.0 0x0072D090 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007187B0 XB1.2.1 0x8260CFB8 PC1.2 0x008E4190 PC1.1 0x0072CE40 PC1.0 0x0072D110 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00718220 XB1.2.1 0x8260CA68 PC1.2 0x008E3C00 PC1.1 0x0072C8A0 PC1.0 0x0072CB70 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00718810 XB1.2.1 0x8260D040 PC1.2 0x008E41F0 PC1.1 0x0072CEA0 PC1.0 0x0072D170 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual int Type() const { return ALPHA; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAlphaBlending(bool bAlpha) { SetBit(bAlpha, ALPHA_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAlphaBlending() const { return GetBit(ALPHA_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSrcBlendMode(AlphaFunction eSrcBlend)
    {
        SetField(eSrcBlend, SRC_BLEND_MASK, SRC_BLEND_POS);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AlphaFunction GetSrcBlendMode() const
    {
        return (AlphaFunction)GetField(SRC_BLEND_MASK, SRC_BLEND_POS);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDestBlendMode(AlphaFunction eDestBlend)
    {
        SetField(eDestBlend, DEST_BLEND_MASK, DEST_BLEND_POS);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AlphaFunction GetDestBlendMode() const
    {
        return (AlphaFunction)GetField(DEST_BLEND_MASK, DEST_BLEND_POS);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAlphaTesting(bool bAlpha) { SetBit(bAlpha, TEST_ENABLE_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAlphaTesting() const { return GetBit(TEST_ENABLE_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTestMode(TestFunction eTestFunc)
    {
        SetField(eTestFunc, TEST_FUNC_MASK, TEST_FUNC_POS);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TestFunction GetTestMode() const
    {
        return (TestFunction)GetField(TEST_FUNC_MASK, TEST_FUNC_POS);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTestRef(unsigned char ucRef) { m_ucAlphaTestRef = ucRef; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned char GetTestRef() const { return m_ucAlphaTestRef; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNoSorter(bool bNoSort) { SetBit(bNoSort, ALPHA_NOSORTER_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetNoSorter() const { return GetBit(ALPHA_NOSORTER_MASK); }

    NiDeclareFlags(unsigned short);           // 18
protected:
    UInt8 m_ucAlphaTestRef;     // 1A. Name src: Gamebryo 1.2.2.6

public:
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007182A0 XB1.2.1 0x8260CB60 PC1.2 0x008E3C80 PC1.1 0x0072C940 PC1.0 0x0072CC10 XB1.0 ?.
    static char* GetViewerString(const char* pcPrefix, AlphaFunction eFunc);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00718400 XB1.2.1 0x8260CC90 PC1.2 0x008E3DE0 PC1.1 0x0072CAA0 PC1.0 0x0072CD70 XB1.0 ?.
    static char* GetViewerString(const char* pcPrefix, TestFunction eFunc);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiAlphaProperty* dest, NiCloningProcess& cloning)
    {
        NiProperty::CopyMembers(dest, cloning);
        dest->m_uFlags = m_uFlags;
        dest->m_ucAlphaTestRef = m_ucAlphaTestRef;
    }

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast(const NiAlphaProperty& kProp) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiAlphaProperty* GetDefault();
public:
    enum
    {
        MAX_POS = 14,
    };
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiAlphaProperty::IsEqualFast(const NiAlphaProperty& kProp) const
{
    return m_uFlags == kProp.m_uFlags && 
        m_ucAlphaTestRef == kProp.m_ucAlphaTestRef;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiAlphaProperty::GetType()
{
    return NiProperty::ALPHA;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAlphaProperty* NiAlphaProperty::GetDefault()
{
    return ms_spDefault;
}

#endif

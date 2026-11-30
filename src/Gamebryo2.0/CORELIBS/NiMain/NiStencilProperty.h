// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h).
#ifndef GAMEBRYO_NISTENCILPROPERTY_H
#define GAMEBRYO_NISTENCILPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"

// Type location src: OR PDB.
// CLASS NiStencilProperty. Name src: EXE
class NiStencilProperty : public NiProperty
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00718F80 XB1.2.1 0x8260E678 PC1.2 0x008E4960 PC1.1 0x007308C0 PC1.0 0x00730AD0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00719010 XB1.2.1 0x8260E6F8 PC1.2 0x008E49F0 PC1.1 0x00730950 PC1.0 0x00730B60 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007190D0 XB1.2.1 ? PC1.2 0x008E4AB0 PC1.1 0x00730A10 PC1.0 0x00730C20 XB1.0 ?.
    static void _SDMShutdown();
protected:
    // GLOBAL PC1.2.1 0x00B3FCF8 XB1.2.1 ? PC1.2 0x00BA4BF8 PC1.1 0x00B62B3C PC1.0 0x00B48EBC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiStencilProperty> ms_spDefault;
public:
    // Type location src: OR PDB.
    enum TestFunc
    {
        TEST_NEVER,
        TEST_LESS,
        TEST_EQUAL,
        TEST_LESSEQUAL,
        TEST_GREATER,
        TEST_NOTEQUAL,
        TEST_GREATEREQUAL,
        TEST_ALWAYS,
        TEST_MAX,
    };
    // Type location src: OR PDB.
    enum Action
    {
        ACTION_KEEP,
        ACTION_ZERO,
        ACTION_REPLACE,
        ACTION_INCREMENT,
        ACTION_DECREMENT,
        ACTION_INVERT,
        ACTION_MAX,
    };
    // Type location src: OR PDB.
    enum DrawMode
    {
        DRAW_CCW_OR_BOTH,
        DRAW_CCW,
        DRAW_CW,
        DRAW_BOTH,
        DRAW_MAX,
    };
    enum {
        ENABLE_MASK = 0x0001,
        FAILACTION_MASK = 0x000E, FAILACTION_POS = 1,
        ZFAILACTION_MASK = 0x0070, ZFAILACTION_POS = 4,
        PASSACTION_MASK = 0x0380, PASSACTION_POS = 7,
        DRAWMODE_MASK = 0x0C00, DRAWMODE_POS = 10,
        TESTFUNC_MASK = 0xF000, TESTFUNC_POS = 12
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004825C0 XB1.2.1 0x821AF160 PC1.2 0x004823E0 PC1.1 0x0047B200 PC1.0 0x0047B340 XB1.0 ?.
    NiDeclareRTTI;

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0047B230 PC1.0 0x0047B370 XB1.0 ? NiStencilProperty::~NiStencilProperty.
    virtual ~NiStencilProperty() {}

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStencilProperty()
    {
        m_uiRef = 0;
        m_uiMask = 0xFFFFFFFF;
        m_uFlags = 0x4180;
    }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00718ED0 XB1.2.1 0x8260E5E8 PC1.2 0x008E48B0 PC1.1 0x00730800 PC1.0 0x00730A10 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00719110 XB1.2.1 0x8260E780 PC1.2 0x008E4AF0 PC1.1 0x00730A50 PC1.0 0x00730C60 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00719320 XB1.2.1 0x8260E9E8 PC1.2 0x008E4D00 PC1.1 0x00730C80 PC1.0 0x00730E90 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00718BF0 XB1.2.1 0x8260E2C8 PC1.2 0x008E45D0 PC1.1 0x00730520 PC1.0 0x00730730 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
    // FUNCTION PC1.2.1 0x00719500 XB1.2.1 0x8260EBE8 PC1.2 0x008E4EE0 PC1.1 0x00730E70 PC1.0 0x00731080 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00924E30 XB1.2.1 0x827E5B80 PC1.2 0x006C07F0 PC1.1 0x00686C40 PC1.0 0x007A3C10 XB1.0 ?.
    virtual int Type() const { return 5; }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetEnabled() const { return GetBit(ENABLE_MASK); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEnabled(bool bOn) { SetBit(bOn, ENABLE_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TestFunc GetStencilFunction() const { return (TestFunc)GetField(TESTFUNC_MASK, TESTFUNC_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStencilFunction(TestFunc v) { SetField(v, TESTFUNC_MASK, TESTFUNC_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Action GetStencilFailAction() const { return (Action)GetField(FAILACTION_MASK, FAILACTION_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStencilFailAction(Action v) { SetField(v, FAILACTION_MASK, FAILACTION_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Action GetStencilPassZFailAction() const { return (Action)GetField(ZFAILACTION_MASK, ZFAILACTION_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStencilPassZFailAction(Action v) { SetField(v, ZFAILACTION_MASK, ZFAILACTION_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Action GetStencilPassAction() const { return (Action)GetField(PASSACTION_MASK, PASSACTION_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStencilPassAction(Action v) { SetField(v, PASSACTION_MASK, PASSACTION_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DrawMode GetDrawMode() const { return (DrawMode)GetField(DRAWMODE_MASK, DRAWMODE_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDrawMode(DrawMode v) { SetField(v, DRAWMODE_MASK, DRAWMODE_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetStencilOn() const { return GetEnabled(); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStencilOn(bool v) { SetEnabled(v); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetStencilReference() const { return m_uiRef; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStencilReference(UInt32 v) { m_uiRef = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetStencilMask() const { return m_uiMask; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStencilMask(UInt32 v) { m_uiMask = v; }
    NiDeclareFlags(unsigned short);      // 18
protected:
    UInt32 m_uiRef;  // 1C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMask;       // 20. Name src: Gamebryo 1.2.2.6

public:
    static char* GetViewerString(const char* pcPrefix, TestFunc eFunc);
    static char* GetViewerString(const char* pcPrefix, Action eAct);
    static char* GetViewerString(const char* pcPrefix, DrawMode eMode);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiStencilProperty* dest, NiCloningProcess& cloning)
    {
        NiProperty::CopyMembers(dest, cloning);
        dest->m_uFlags = m_uFlags;
        dest->m_uiRef = m_uiRef;
        dest->m_uiMask = m_uiMask;
    }

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetType ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiStencilProperty *GetDefault ();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast(const NiStencilProperty& kProp) const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiStencilProperty::GetType ()
{
    return NiProperty::STENCIL;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiStencilProperty *NiStencilProperty::GetDefault ()
{
    return ms_spDefault;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiStencilProperty::IsEqualFast(
    const NiStencilProperty& kProp) const
{
    return (m_uFlags == kProp.m_uFlags);
}

#endif

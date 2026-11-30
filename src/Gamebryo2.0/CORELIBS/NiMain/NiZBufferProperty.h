// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h).
#ifndef GAMEBRYO_NIZBUFFERPROPERTY_H
#define GAMEBRYO_NIZBUFFERPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"

// Depth testing, depth writes and the depth comparison function.
// Type location src: OR PDB.
// CLASS NiZBufferProperty. Name src: EXE
class NiZBufferProperty : public NiProperty
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706CB0 XB1.2.1 0x825F4430 PC1.2 0x008D2320 PC1.1 0x006FC7B0 PC1.0 0x006FC960 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706D20 XB1.2.1 0x825F44A0 PC1.2 0x008D2390 PC1.1 0x006FC810 PC1.0 0x006FC9C0 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706DD0 XB1.2.1 ? PC1.2 0x008D2440 PC1.1 0x006FC8C0 PC1.0 0x006FCA70 XB1.0 ?.
    static void _SDMShutdown();
protected:
    // GLOBAL PC1.2.1 0x00B3F998 XB1.2.1 ? PC1.2 0x00BA4898 PC1.1 0x00B61F44 PC1.0 0x00B482C0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiZBufferProperty> ms_spDefault;
public:
    enum { ZBUFFERTEST_MASK = 1, ZBUFFERWRITE_MASK = 2, TEST_MASK = ZBUFFERTEST_MASK, WRITE_MASK = ZBUFFERWRITE_MASK, TESTFUNCTION_MASK = 0x003C, TESTFUNCTION_POS = 2, FUNCTION_MASK = TESTFUNCTION_MASK, FUNCTION_POS = TESTFUNCTION_POS };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00405A20 XB1.2.1 0x8211B6F0 PC1.2 0x004059D0 PC1.1 0x00405340 PC1.0 0x00405390 XB1.0 ?.
    NiDeclareRTTI;

    // FUNCTION PC1.2.1 0x00405A00 XB1.2.1 ? PC1.2 0x004059B0 PC1.1 0x00405320 PC1.0 0x00405370 XB1.0 ?.
    NiZBufferProperty();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706C20 XB1.2.1 0x825F43C0 PC1.2 0x008D2290 PC1.1 0x006FC720 PC1.0 0x006FC8D0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00706E10 XB1.2.1 0x825F4518 PC1.2 0x008D2480 PC1.1 0x006FC900 PC1.0 0x006FCAB0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00706EC0 XB1.2.1 0x825F45E8 PC1.2 0x008D2530 PC1.1 0x006FC9B0 PC1.0 0x006FCB60 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00706BD0 XB1.2.1 0x825F4320 PC1.2 0x008D2240 PC1.1 0x006FC6C0 PC1.0 0x006FC870 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00706F40 XB1.2.1 0x825F46A8 PC1.2 0x008D25B0 PC1.1 0x006FCA30 PC1.0 0x006FCBE0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007EB240 XB1.2.1 0x82834A78 PC1.2 0x00800CD0 PC1.1 0x00405350 PC1.0 0x00802580 XB1.0 ?.
    virtual int Type() const;

    NiDeclareFlags(unsigned short); // 18

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiZBufferProperty* dest, NiCloningProcess& cloning);

public:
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
          
            TEST_MAX_MODES
        };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetZBufferTest(bool bZBufferTest);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetZBufferTest() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetZBufferWrite(bool bZBufferWrite);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetZBufferWrite() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTestFunction(TestFunction eTest);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TestFunction GetTestFunction() const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiZBufferProperty* GetDefault();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast(const NiZBufferProperty& kProp) const;
public:
    enum
    {
        MAX_POS = 2,
    };
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.inl"

#endif

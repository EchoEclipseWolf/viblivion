// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"

// INIT PC1.2.1 0x00A09B60 XB1.2.1 ? PC1.2 0x00A05B70 PC1.1 0x009DB990 PC1.0 0x009CA340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F990 XB1.2.1 0x82A85094 PC1.2 0x00BA4890 PC1.1 0x00B61F3C PC1.0 0x00B482B8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiZBufferProperty, NiProperty);

// INIT PC1.2.1 0x00A09B80 XB1.2.1 ? PC1.2 0x00A05B90 PC1.1 0x009DB9B0 PC1.0 0x009CA360 XB1.0 ?.
// DEST PC1.2.1 0x00A26A10 XB1.2.1 ? PC1.2 0x00A27290 PC1.1 0x009FA5D0 PC1.0 0x009E8F60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F998 XB1.2.1 ? PC1.2 0x00BA4898 PC1.1 0x00B61F44 PC1.0 0x00B482C0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiZBufferProperty> NiZBufferProperty::ms_spDefault;

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706C20 XB1.2.1 0x825F43C0 PC1.2 0x008D2290 PC1.1 0x006FC720 PC1.0 0x006FC8D0 XB1.0 ?.
NiObject* NiZBufferProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiZBufferProperty* pkDest = new NiZBufferProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706CB0 XB1.2.1 0x825F4430 PC1.2 0x008D2320 PC1.1 0x006FC7B0 PC1.0 0x006FC960 XB1.0 ?.
NiObject* NiZBufferProperty::CreateObject()
{
    return new NiZBufferProperty;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00706E10 XB1.2.1 0x825F4518 PC1.2 0x008D2480 PC1.1 0x006FC900 PC1.0 0x006FCAB0 XB1.0 ?.
void NiZBufferProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A000102)
        m_uFlags = kStream.GetLastNiPropertyFlags() & (TEST_MASK | WRITE_MASK);
    else
        NiStreamLoadBinary(kStream, m_uFlags);

    if (kStream.GetFileVersion() >= 0x04010005 && kStream.GetFileVersion() < 0x14010002)
    {
        // In 20.1.0.2 and later, this value is located in the flags. 
        TestFunction eTest;
        NiStreamLoadEnum(kStream, eTest);
        SetTestFunction(eTest);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00706EC0 XB1.2.1 0x825F45E8 PC1.2 0x008D2530 PC1.1 0x006FC9B0 PC1.0 0x006FCB60 XB1.0 ?.
void NiZBufferProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    if (kStream.GetFileVersion() >= 0x04010005 && kStream.GetFileVersion() < 0x14010002)
    {
        UInt32 eTest = GetTestFunction();
        NiStreamSaveBinary(kStream, eTest);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706BD0 XB1.2.1 0x825F4320 PC1.2 0x008D2240 PC1.1 0x006FC6C0 PC1.0 0x006FC870 XB1.0 ?.
bool NiZBufferProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiZBufferProperty* pkZBuffer = (NiZBufferProperty*) pkObject;

    if (GetZBufferTest() != pkZBuffer->GetZBufferTest() ||
        GetZBufferWrite() != pkZBuffer->GetZBufferWrite() ||
        GetTestFunction() != pkZBuffer->GetTestFunction())
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00706F40 XB1.2.1 0x825F46A8 PC1.2 0x008D25B0 PC1.1 0x006FCA30 PC1.0 0x006FCBE0 XB1.0 ?.
void NiZBufferProperty::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiZBufferProperty::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bZTest", GetZBufferTest()));
    pkStrings->Add(NiGetViewerString("m_bZWrite", GetZBufferWrite()));

    char* apcTests[TEST_MAX_MODES] = 
    {
        "TEST_ALWAYS",
        "TEST_LESS",
        "TEST_EQUAL",
        "TEST_LESSEQUAL",
        "TEST_GREATER",
        "TEST_NOTEQUAL",
        "TEST_GREATEREQUAL",
        "TEST_NEVER",
    };

    pkStrings->Add(NiGetViewerString("Test Function", 
        apcTests[(unsigned int)GetTestFunction()]));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706D20 XB1.2.1 0x825F44A0 PC1.2 0x008D2390 PC1.1 0x006FC810 PC1.0 0x006FC9C0 XB1.0 ?.
void NiZBufferProperty::_SDMInit()
{
    ms_spDefault = new NiZBufferProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706DD0 XB1.2.1 ? PC1.2 0x008D2440 PC1.1 0x006FC8C0 PC1.0 0x006FCA70 XB1.0 ?.
void NiZBufferProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
void NiZBufferProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
bool NiZBufferProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}

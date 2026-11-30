// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// INIT PC1.2.1 0x00A09E80 XB1.2.1 ? PC1.2 0x00A05E90 PC1.1 0x009DD2B0 PC1.0 0x009CBC60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FCF0 XB1.2.1 0x82A85538 PC1.2 0x00BA4BF0 PC1.1 0x00B62B34 PC1.0 0x00B48EB4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiStencilProperty, NiProperty);

// INIT PC1.2.1 0x00A09EA0 XB1.2.1 ? PC1.2 0x00A05EB0 PC1.1 0x009DD2D0 PC1.0 0x009CBC80 XB1.0 ?.
// DEST PC1.2.1 0x00A26AE0 XB1.2.1 ? PC1.2 0x00A27360 PC1.1 0x009FA870 PC1.0 0x009E9200 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FCF8 XB1.2.1 ? PC1.2 0x00BA4BF8 PC1.1 0x00B62B3C PC1.0 0x00B48EBC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiStencilProperty> NiStencilProperty::ms_spDefault;

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00718ED0 XB1.2.1 0x8260E5E8 PC1.2 0x008E48B0 PC1.1 0x00730800 PC1.0 0x00730A10 XB1.0 ?.
NiObject* NiStencilProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiStencilProperty* pDest = new NiStencilProperty;
    CopyMembers(pDest, kCloning);
    return pDest;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00719110 XB1.2.1 0x8260E780 PC1.2 0x008E4AF0 PC1.1 0x00730A50 PC1.0 0x00730C60 XB1.0 ?.
void NiStencilProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(20, 1, 0, 2))
    {
        // In 20.1.0.2 and later, these values are located in the flags. 
        NiBool bEnable;
        NiStreamLoadBinary(kStream, bEnable);
        SetStencilOn(bEnable != 0);

        TestFunc eTest;
        NiStreamLoadEnum(kStream, eTest);
        SetStencilFunction(eTest);

        NiStreamLoadBinary(kStream, m_uiRef);
        NiStreamLoadBinary(kStream, m_uiMask);

        Action eAct;
        NiStreamLoadEnum(kStream, eAct);
        SetStencilFailAction(eAct);

        NiStreamLoadEnum(kStream, eAct);
        SetStencilPassZFailAction(eAct);

        NiStreamLoadEnum(kStream, eAct);
        SetStencilPassAction(eAct);

        DrawMode eDrawMode;
        NiStreamLoadEnum(kStream, eDrawMode);
        SetDrawMode(eDrawMode);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uFlags);

        NiStreamLoadBinary(kStream, m_uiRef);
        NiStreamLoadBinary(kStream, m_uiMask);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00719320 XB1.2.1 0x8260E9E8 PC1.2 0x008E4D00 PC1.1 0x00730C80 PC1.0 0x00730E90 XB1.0 ?.
void NiStencilProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    if (kStream.GetFileVersion() < 0x14010002)
    {
        bool bEnable = GetEnabled();
        NiStreamSaveBinary(kStream, bEnable);
        UInt32 eTest = GetField(TESTFUNC_MASK, TESTFUNC_POS);
        NiStreamSaveBinary(kStream, eTest);
        NiStreamSaveBinary(kStream, m_uiRef);
        NiStreamSaveBinary(kStream, m_uiMask);
        UInt32 eAct = GetField(FAILACTION_MASK, FAILACTION_POS);
        NiStreamSaveBinary(kStream, eAct);
        eAct = GetField(ZFAILACTION_MASK, ZFAILACTION_POS);
        NiStreamSaveBinary(kStream, eAct);
        eAct = GetField(PASSACTION_MASK, PASSACTION_POS);
        NiStreamSaveBinary(kStream, eAct);
        UInt32 eDrawMode = GetField(DRAWMODE_MASK, DRAWMODE_POS);
        NiStreamSaveBinary(kStream, eDrawMode);
    }
    else
    {
        NiStreamSaveBinary(kStream, m_uFlags);

        NiStreamSaveBinary(kStream, m_uiRef);
        NiStreamSaveBinary(kStream, m_uiMask);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00718BF0 XB1.2.1 0x8260E2C8 PC1.2 0x008E45D0 PC1.1 0x00730520 PC1.0 0x00730730 XB1.0 ?.
bool NiStencilProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiStencilProperty* pkStencil = (NiStencilProperty*) pkObject;

    if ((pkStencil->m_uFlags != m_uFlags) ||
        (pkStencil->m_uiRef != m_uiRef) ||
        (pkStencil->m_uiMask != m_uiMask))
    {
        return false;
    }

    return true;
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00718C30 XB1.2.1 0x8260E348 PC1.2 0x008E4610 PC1.1 0x00730570 PC1.0 0x00730780 XB1.0 ?.
char* NiStencilProperty::GetViewerString(const char* prefix,
    NiStencilProperty::TestFunc eFunc)
{
    UInt32 length = static_cast<UInt32>(strlen(prefix)) + 22;
    char* pcString = new char[length];
    switch (eFunc)
    {
    case TEST_NEVER: NiSprintf(pcString, length, "%s = TEST_NEVER", prefix); break;
    case TEST_LESS: NiSprintf(pcString, length, "%s = TEST_LESS", prefix); break;
    case TEST_EQUAL: NiSprintf(pcString, length, "%s = TEST_EQUAL", prefix); break;
    case TEST_LESSEQUAL: NiSprintf(pcString, length, "%s = TEST_LESSEQUAL", prefix); break;
    case TEST_GREATER: NiSprintf(pcString, length, "%s = TEST_GREATER", prefix); break;
    case TEST_NOTEQUAL: NiSprintf(pcString, length, "%s = TEST_NOTEQUAL", prefix); break;
    case TEST_GREATEREQUAL: NiSprintf(pcString, length, "%s = TEST_GREATEREQUAL", prefix); break;
    case TEST_ALWAYS: NiSprintf(pcString, length, "%s = TEST_ALWAYS", prefix); break;
    }

    return pcString;
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00718D40 XB1.2.1 0x8260E448 PC1.2 0x008E4720 PC1.1 0x00730680 PC1.0 0x00730890 XB1.0 ?.
char* NiStencilProperty::GetViewerString(const char* prefix,
    NiStencilProperty::Action eAct)
{
    UInt32 length = static_cast<UInt32>(strlen(prefix)) + 22;
    char* pcString = new char[length];
    switch (eAct)
    {
    case ACTION_KEEP: NiSprintf(pcString, length, "%s = ACTION_KEEP", prefix); break;
    case ACTION_ZERO: NiSprintf(pcString, length, "%s = ACTION_ZERO", prefix); break;
    case ACTION_REPLACE: NiSprintf(pcString, length, "%s = ACTION_REPLACE", prefix); break;
    case ACTION_INCREMENT: NiSprintf(pcString, length, "%s = ACTION_INCREMENT", prefix); break;
    case ACTION_DECREMENT: NiSprintf(pcString, length, "%s = ACTION_DECREMENT", prefix); break;
    case ACTION_INVERT: NiSprintf(pcString, length, "%s = ACTION_INVERT", prefix); break;
    }

    return pcString;
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00718E20 XB1.2.1 0x8260E528 PC1.2 0x008E4800 PC1.1 0x00730760 PC1.0 0x00730970 XB1.0 ?.
char* NiStencilProperty::GetViewerString(const char* prefix,
    NiStencilProperty::DrawMode eMode)
{
    UInt32 length = static_cast<UInt32>(strlen(prefix)) + 22;
    char* pcString = new char[length];
    switch (eMode)
    {
    case DRAW_CCW_OR_BOTH: NiSprintf(pcString, length, "%s = DRAW_CCW_OR_BOTH", prefix); break;
    case DRAW_CCW: NiSprintf(pcString, length, "%s = DRAW_CCW", prefix); break;
    case DRAW_CW: NiSprintf(pcString, length, "%s = DRAW_CW", prefix); break;
    case DRAW_BOTH: NiSprintf(pcString, length, "%s = DRAW_BOTH", prefix); break;
    }

    return pcString;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
// FUNCTION PC1.2.1 0x00719500 XB1.2.1 0x8260EBE8 PC1.2 0x008E4EE0 PC1.1 0x00730E70 PC1.0 0x00731080 XB1.0 ?.
void NiStencilProperty::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiProperty::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiStencilProperty::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_bEnable", GetStencilOn()));
    pStrings->Add(NiGetViewerString("m_uiRef", GetStencilReference()));
    pStrings->Add(NiGetViewerString("m_uiMask", GetStencilMask()));
    pStrings->Add(GetViewerString("m_eTest", GetStencilFunction()));
    pStrings->Add(GetViewerString("m_eFailAct", 
        GetStencilFailAction()));
    pStrings->Add(GetViewerString("m_eZFailAct", 
        GetStencilPassZFailAction()));
    pStrings->Add(GetViewerString("m_ePassAct",
        GetStencilPassAction()));
    pStrings->Add(GetViewerString("m_eDrawMode", GetDrawMode()));
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
void NiStencilProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
bool NiStencilProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x004825D0 XB1.2.1 0x821AF0F8 PC1.2 0x004823F0 PC1.1 0x0047B210 PC1.0 0x0047B350 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00718F80 XB1.2.1 0x8260E678 PC1.2 0x008E4960 PC1.1 0x007308C0 PC1.0 0x00730AD0 XB1.0 ?.
NiObject* NiStencilProperty::CreateObject()
{
    return new NiStencilProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719010 XB1.2.1 0x8260E6F8 PC1.2 0x008E49F0 PC1.1 0x00730950 PC1.0 0x00730B60 XB1.0 ?.
void NiStencilProperty::_SDMInit()
{
    ms_spDefault = new NiStencilProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007190D0 XB1.2.1 ? PC1.2 0x008E4AB0 PC1.1 0x00730A10 PC1.0 0x00730C20 XB1.0 ?.
void NiStencilProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}

// FUNCTION PC1.2.1 0x00482590 XB1.2.1 0x821AF0A0 PC1.2 0x004823B0 PC1.1 0x0047B1D0 PC1.0 0x0047B310 XB1.0 ?.


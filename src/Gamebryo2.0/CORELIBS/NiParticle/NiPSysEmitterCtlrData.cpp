// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlrData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlrData.h"

// INIT PC1.2.1 0x00A0EA20 XB1.2.1 ? PC1.2 0x00A0AA40 PC1.1 0x009E7630 PC1.0 0x009D6000 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41758 XB1.2.1 0x82A86368 PC1.2 0x00BA60DC PC1.1 0x00B66480 PC1.0 0x00B4C800 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysEmitterCtlrData, NiObject);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysEmitterCtlrData::~NiPSysEmitterCtlrData()
{
    if (m_pkBirthRateKeys)
        NiAnimationKey::GetDeleteFunction(NiAnimationKey::FLOATKEY, m_eBirthRateKeyType)(m_pkBirthRateKeys);
    if (m_pkEmitterActiveKeys)
        NiAnimationKey::GetDeleteFunction(NiAnimationKey::BOOLKEY, m_eEmitterActiveKeyType)(
            m_pkEmitterActiveKeys);
}

// FUNCTION PC1.2.1 0x00758520 XB1.2.1 0x82654B78 PC1.2 0x0091DB60 PC1.1 0x007ABCE0 PC1.0 0x007ABDB0 XB1.0 ?.

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758580 XB1.2.1 0x82654C20 PC1.2 0x0091DBC0 PC1.1 0x007ABD30 PC1.0 0x007ABE00 XB1.0 ?.
void NiPSysEmitterCtlrData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    unsigned int uiNumBirthRateKeys;
    NiStreamLoadBinary(kStream, uiNumBirthRateKeys);
    if (uiNumBirthRateKeys > 0)
    {
        NiFloatKey::KeyType eBirthRateKeyType;
        NiStreamLoadEnum(kStream, eBirthRateKeyType);
        unsigned char ucSize = NiFloatKey::GetKeySize(eBirthRateKeyType);
        
        NiFloatKey::CreateFunction pfnCreateFunc =
            NiFloatKey::GetCreateFunction(eBirthRateKeyType);
        assert(pfnCreateFunc);
        NiFloatKey* pkBirthRateKeys = (NiFloatKey*) pfnCreateFunc(kStream,
            uiNumBirthRateKeys);
        assert(pkBirthRateKeys);
        NiFloatKey::FillDerivedValsFunction pfnFillDerivedFunc =
            NiFloatKey::GetFillDerivedFunction(eBirthRateKeyType);
        assert(pfnFillDerivedFunc);
        pfnFillDerivedFunc(pkBirthRateKeys, uiNumBirthRateKeys, ucSize);
        ReplaceBirthRateKeys(pkBirthRateKeys, uiNumBirthRateKeys,
            eBirthRateKeyType);
    }

    unsigned int uiNumEmitterActiveKeys;
    NiStreamLoadBinary(kStream, uiNumEmitterActiveKeys);
    if (uiNumEmitterActiveKeys > 0)
    {
        NiBoolKey::KeyType eEmitterActiveKeyType = NiBoolKey::STEPKEY;
        if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 104))
            NiStreamLoadEnum(kStream, eEmitterActiveKeyType);

        unsigned char ucSize = NiBoolKey::GetKeySize(eEmitterActiveKeyType);
        
        NiBoolKey::CreateFunction pfnCreateFunc =
            NiBoolKey::GetCreateFunction(eEmitterActiveKeyType);
        assert(pfnCreateFunc);
        NiBoolKey* pkEmitterActiveKeys = (NiBoolKey*) pfnCreateFunc(kStream,
            uiNumEmitterActiveKeys);
        assert(pkEmitterActiveKeys);
        NiBoolKey::FillDerivedValsFunction pfnFillDerivedFunc =
            NiBoolKey::GetFillDerivedFunction(eEmitterActiveKeyType);
        assert(pfnFillDerivedFunc);
        pfnFillDerivedFunc(pkEmitterActiveKeys, uiNumEmitterActiveKeys, 
            ucSize);
        ReplaceEmitterActiveKeys(pkEmitterActiveKeys, uiNumEmitterActiveKeys,
            eEmitterActiveKeyType);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758360 XB1.2.1 0x82654808 PC1.2 0x0091D9A0 PC1.1 0x007ABB20 PC1.0 0x007ABBF0 XB1.0 ?.
NiObject* NiPSysEmitterCtlrData::CreateObject()
{
    return new NiPSysEmitterCtlrData;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007586D0 XB1.2.1 0x82654DB0 PC1.2 0x0091DD10 PC1.1 0x007ABE80 PC1.0 0x007ABF50 XB1.0 ?.
void NiPSysEmitterCtlrData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiNumBirthRateKeys);
    if (m_uiNumBirthRateKeys > 0)
    {
        NiStreamSaveBinary(kStream, m_eBirthRateKeyType);
        NiAnimationKey::GetSaveFunction(NiAnimationKey::FLOATKEY, m_eBirthRateKeyType)(kStream,
            m_pkBirthRateKeys, m_uiNumBirthRateKeys);
    }

    NiStreamSaveBinary(kStream, m_uiNumEmitterActiveKeys);
    for (UInt32 ui = 0; ui < m_uiNumEmitterActiveKeys; ++ui)
    {
        if (m_uiNumEmitterActiveKeys > 0)
        {
            NiStreamSaveBinary(kStream, m_eEmitterActiveKeyType);
            NiAnimationKey::GetSaveFunction(NiAnimationKey::BOOLKEY, m_eEmitterActiveKeyType)(kStream,
                m_pkEmitterActiveKeys, m_uiNumEmitterActiveKeys);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007583A0 XB1.2.1 0x82654928 PC1.2 0x0091D9E0 PC1.1 0x007ABB60 PC1.0 0x007ABC30 XB1.0 ?.
bool NiPSysEmitterCtlrData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiPSysEmitterCtlrData* pkDest = (NiPSysEmitterCtlrData*) pkObject;

    if (pkDest->m_uiNumBirthRateKeys != m_uiNumBirthRateKeys ||
        pkDest->m_eBirthRateKeyType != m_eBirthRateKeyType ||
        pkDest->m_uiNumEmitterActiveKeys != m_uiNumEmitterActiveKeys ||
        pkDest->m_ucBirthRateSize != m_ucBirthRateSize)
    {
        return false;
    }

    NiAnimationKey::EqualFunction pfnEqualFunc =
        NiAnimationKey::GetEqualFunction(NiAnimationKey::FLOATKEY, m_eBirthRateKeyType);
    UInt32 ui;
    for (ui = 0; ui < m_uiNumBirthRateKeys; ++ui)
    {
        const char* first = (const char*)m_pkBirthRateKeys +
            ui * m_ucBirthRateSize;
        const char* second = (const char*)pkDest->m_pkBirthRateKeys +
            ui * m_ucBirthRateSize;
        if (!pfnEqualFunc(*(const NiAnimationKey*)second, *(const NiAnimationKey*)first))
            return false;
    }
    for (ui = 0; ui < m_uiNumEmitterActiveKeys; ++ui)
    {
        const char* first = (const char*)m_pkEmitterActiveKeys +
            ui * m_ucEmitterActiveSize;
        const char* second = (const char*)pkDest->m_pkEmitterActiveKeys +
            ui * m_ucEmitterActiveSize;
        if (!pfnEqualFunc(*(const NiAnimationKey*)second, *(const NiAnimationKey*)first))
            return false;
    }
    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007587D0 XB1.2.1 0x82654EF8 PC1.2 0x0091DE10 PC1.1 0x007ABF70 PC1.0 0x007AC040 XB1.0 ?.
void NiPSysEmitterCtlrData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysEmitterCtlrData::ms_RTTI
        .GetName()));

    pkStrings->Add(NiGetViewerString("Num Birth Rate Keys",
        m_uiNumBirthRateKeys));
    const char* pcBirthRateKeyType;
    switch (m_eBirthRateKeyType)
    {
        case NiFloatKey::LINKEY:
            pcBirthRateKeyType = "LINKEY";
            break;
        case NiFloatKey::BEZKEY:
            pcBirthRateKeyType = "BEZKEY";
            break;
        case NiFloatKey::TCBKEY:
            pcBirthRateKeyType = "TCBKEY";
            break;
        default:
            pcBirthRateKeyType = "Unknown";
            break;
    }
    pkStrings->Add(NiGetViewerString("Birth Rate Key Type",
        pcBirthRateKeyType));

    pkStrings->Add(NiGetViewerString("Num Emitter Active Keys",
        m_uiNumEmitterActiveKeys));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiPSysEmitterCtlrData::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiPSysEmitterCtlrData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// GLOBAL PC1.2.1 0x00B3C220 XB1.2.1 0x82A86424 PC1.2 0x00BA6E28 PC1.1 0x00B00F80 PC1.0 0x00AE7300 XB1.0 ?. Name src: OR PDB
float NiFloatKey::ms_fDefault = 0.0f;

// GLOBAL PC1.2.1 0x00B3C27C XB1.2.1 ? PC1.2 0x00BA6E84 PC1.1 0x00B00FDC PC1.0 0x00AE735C XB1.0 ? `NiFloatKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BB550 XB1.2.1 ? PC1.2 0x009567F0 PC1.1 0x006E8E60 PC1.0 0x006E8FC0 XB1.0 ?.
int NiFloatKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(FLOATKEY, NOINTERP, NiFloatKey::CreateFromStream);
    SetSaveFunction(FLOATKEY, NOINTERP, NiFloatKey::SaveToStream);
    SetCopyFunction(FLOATKEY, NOINTERP, NiFloatKey::Copy);
    SetArrayFunction(FLOATKEY, NOINTERP, NiFloatKey::CreateArray);
    SetDeleteFunction(FLOATKEY, NOINTERP, NiFloatKey::DeleteArray);
    SetKeySize(FLOATKEY, NOINTERP, sizeof(NiFloatKey));
    RegisterSupportedFunctions(FLOATKEY, NOINTERP);
    return 1;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006BB270 XB1.2.1 0x8265EC70 PC1.2 0x00956500 PC1.1 0x006E8BD0 PC1.0 0x006E8D30 XB1.0 ?.
float NiFloatKey::GenInterp(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize)
{
    assert(uiNumKeys != 0);
    if (uiNumKeys == 1 || fTime == -NI_INFINITY)
        return pkKeys->GetKeyAt(0, ucSize)->GetValue();

    unsigned int uiNumKeysM1 = uiNumKeys - 1;
    unsigned int uiLastIdxCopy = uiLastIdx;
    float fLastTime = pkKeys->GetKeyAt(uiLastIdxCopy, ucSize)->GetTime();
    if (fTime < fLastTime)
    {
        uiLastIdxCopy = 0;
        fLastTime = pkKeys->GetKeyAt(0, ucSize)->GetTime();
    }

    unsigned int uiNextIdx;
    float fNextTime;
    for (uiNextIdx = uiLastIdxCopy + 1; uiNextIdx <= uiNumKeysM1; uiNextIdx++)
    {
        fNextTime = pkKeys->GetKeyAt(uiNextIdx, ucSize)->GetTime();
        if(fTime <= fNextTime)
            break;

        uiLastIdxCopy++;
        fLastTime = fNextTime;
    }

    assert(uiNextIdx < uiNumKeys);

    // interpolate the keys, requires that the time is normalized to [0,1]
    float fNormTime = (fTime - fLastTime)/(fNextTime - fLastTime);
    NiAnimationKey::InterpFunction interp = 
        NiFloatKey::GetInterpFunction(eType);
    assert(interp);
    float fReturn;
    interp(fNormTime, pkKeys->GetKeyAt(uiLastIdxCopy, ucSize),
        pkKeys->GetKeyAt(uiNextIdx, ucSize), &fReturn);
    uiLastIdx = uiLastIdxCopy;
    return fReturn;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BB490 XB1.2.1 0x8265EC08 PC1.2 0x00956720 PC1.1 0x006E8DA0 PC1.0 0x006E8F00 XB1.0 ?.
bool NiFloatKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;
    const NiFloatKey& float0 = (const NiFloatKey&)key0;
    const NiFloatKey& float1 = (const NiFloatKey&)key1;
    return float0.m_fValue == float1.m_fValue;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiFloatKey::Interpolate(float, const NiAnimationKey*,
    const NiAnimationKey*, void*)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiAnimationKey* NiFloatKey::CreateFromStream(NiStream&, UInt32)
{
    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiFloatKey::).
// FUNCTION PC1.2.1 0x006BB4D0 XB1.2.1 0x8265EE20 PC1.2 0x00956760 PC1.1 0x006E8DE0 PC1.0 0x006E8F40 XB1.0 ?.
float NiFloatKey::GenInterpDefault(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys)
    {
        // GenInterp no longer handles out-of-range times
        if (fTime < pkKeys->GetKeyAt(0, ucSize)->GetTime())
            return pkKeys->GetKeyAt(0, ucSize)->GetValue();
        else if (fTime > pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetTime())
            return pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetValue();
        else
        {
            unsigned int uiLastIdx = 0;
            return NiFloatKey::GenInterp(fTime, pkKeys, eType, uiNumKeys,
                uiLastIdx, ucSize);
        }
    }
    else
    {
        return NiFloatKey::ms_fDefault;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiFloatKey::RegisterSupportedFunctions(KeyContent content, KeyType type)
{
    SetCurvatureFunction(content, type, 0);
    SetInterpFunction(content, type, Interpolate);
    SetInterpD1Function(content, type, 0);
    SetInterpD2Function(content, type, 0);
    SetEqualFunction(content, type, Equal);
    SetFillDerivedValsFunction(content, type, FillDerivedVals);
    SetInsertFunction(content, type, 0);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BB5E0 XB1.2.1 0x8265EFB8 PC1.2 0x00956880 PC1.1 0x006E8EF0 PC1.0 0x006E9050 XB1.0 ?.
void NiFloatKey::LoadBinary(NiStream& stream)
{
    NiAnimationKey::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiFloatKey::SaveToStream(NiStream&, NiAnimationKey*, UInt32)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BB620 XB1.2.1 0x8265F018 PC1.2 0x009568C0 PC1.1 0x006E8F30 PC1.0 0x006E9090 XB1.0 ?.
void NiFloatKey::SaveBinary(NiStream& stream, NiAnimationKey* pkKey)
{
    NiAnimationKey::SaveBinary(stream, pkKey);

    NiFloatKey* pkFloatKey = (NiFloatKey*) pkKey;
    NiStreamSaveBinary(stream, pkFloatKey->m_fValue);
}

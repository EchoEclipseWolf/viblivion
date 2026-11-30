// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// INIT PC1.2.1 0x00A00D70 XB1.2.1 ? PC1.2 0x00A0D670 PC1.1 0x009DA3A0 PC1.0 0x009C8D50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C4E8 XB1.2.1 ? PC1.2 0x00BA70F0 PC1.1 0x00B01228 PC1.0 0x00AE75A8 XB1.0 ?. Name src: OR PDB
NiColorA NiColorKey::ms_kDefault = NiColorA::BLACK;

// GLOBAL PC1.2.1 0x00B3C4C1 XB1.2.1 ? PC1.2 0x00BA70C9 PC1.1 0x00B01225 PC1.0 0x00AE75A5 XB1.0 ? `NiColorKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BE3B0 XB1.2.1 ? PC1.2 0x00959750 PC1.1 0x006EBA50 PC1.0 0x006EBC20 XB1.0 ?.
int NiColorKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(COLORKEY, NOINTERP, NiColorKey::CreateFromStream);
    SetSaveFunction(COLORKEY, NOINTERP, NiColorKey::SaveToStream);
    SetCopyFunction(COLORKEY, NOINTERP, NiColorKey::Copy);
    SetArrayFunction(COLORKEY, NOINTERP, NiColorKey::CreateArray);
    SetDeleteFunction(COLORKEY, NOINTERP, NiColorKey::DeleteArray);
    SetKeySize(COLORKEY, NOINTERP, sizeof(NiColorKey));
    RegisterSupportedFunctions(COLORKEY, NOINTERP);
    return 1;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiColorKey::RegisterSupportedFunctions(KeyContent content, KeyType type)
{
    SetCurvatureFunction(content, type, 0);
    SetInterpFunction(content, type, Interpolate);
    SetInterpD1Function(content, type, 0);
    SetInterpD2Function(content, type, 0);
    SetEqualFunction(content, type, Equal);
    SetFillDerivedValsFunction(content, type, 0);
    SetInsertFunction(content, type, 0);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006BE040 XB1.2.1 0x826652C0 PC1.2 0x009593F0 PC1.1 0x006EB6D0 PC1.0 0x006EB8D0 XB1.0 ?.
NiColorA NiColorKey::GenInterp(float fTime, NiColorKey* pkKeys, NiColorKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize)
{
    assert(uiNumKeys != 0);
    if (uiNumKeys == 1 || fTime == -NI_INFINITY)
        return pkKeys->GetKeyAt(0, ucSize)->GetColor();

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
        if ( fTime <= fNextTime )
            break;

        uiLastIdxCopy++;
        fLastTime = fNextTime;
    }

    assert(uiNextIdx < uiNumKeys);

    // interpolate the keys, requires that the time is normalized to [0,1]
    float fNormTime = (fTime - fLastTime)/(fNextTime - fLastTime);
    NiColorKey::InterpFunction interp = 
        NiColorKey::GetInterpFunction(eType);
    assert( interp );
    NiColorA kResult;
    interp(fNormTime, pkKeys->GetKeyAt(uiLastIdxCopy, ucSize),
        pkKeys->GetKeyAt(uiNextIdx, ucSize), &kResult);
    uiLastIdx = uiLastIdxCopy;
    return kResult;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiColorKey::).
// FUNCTION PC1.2.1 0x006BE280 XB1.2.1 0x826654D8 PC1.2 0x00959630 PC1.1 0x006EB900 PC1.0 0x006EBB00 XB1.0 ?.
NiColorA NiColorKey::GenInterpDefault(float fTime, NiColorKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys)
    {
        // GenInterp no longer handles out-of-range times
        if (fTime < pkKeys->GetKeyAt(0, ucSize)->GetTime())
            return pkKeys->GetKeyAt(0, ucSize)->GetColor();
        else if (fTime > pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetTime())
            return pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetColor();
        else
        {
            unsigned int uiLastIdx = 0;
            return NiColorKey::GenInterp(fTime, pkKeys, eType, uiNumKeys,
                uiLastIdx, ucSize);
        }
    }
    else
    {
        return NiColorKey::ms_kDefault;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BE390 XB1.2.1 0x82665248 PC1.2 0x00959730 PC1.1 0x006EBA30 PC1.0 0x006EBC00 XB1.0 ?.
void NiColorKey::SaveBinary(NiStream& stream, NiAnimationKey* pkKey)
{
    NiAnimationKey::SaveBinary(stream, pkKey);

    NiColorKey* pkColorKey = (NiColorKey*) pkKey;
    pkColorKey->m_Color.SaveBinary(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BE360 XB1.2.1 ? PC1.2 F0x009586E0 PC1.1 0x006EB9E0 PC1.0 F0x006EAC00 XB1.0 ?.
bool NiColorKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;
    const NiColorKey& color0 = (const NiColorKey&)key0;
    const NiColorKey& color1 = (const NiColorKey&)key1;
    return color0.m_Color == color1.m_Color;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiAnimationKey* NiColorKey::CreateFromStream(NiStream&, UInt32)
{
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BD510 XB1.2.1 ? PC1.2 0x00959710 PC1.1 0x006EBA10 PC1.0 0x006EBBE0 XB1.0 ?.
void NiColorKey::LoadBinary(NiStream& stream)
{
    NiAnimationKey::LoadBinary(stream);
    m_Color.LoadBinary(stream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiColorKey::SaveToStream(NiStream&, NiAnimationKey*, UInt32)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float NiColorKey::ComputeMaxCurvature(NiAnimationKey*, UInt32)
{
    return 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiColorKey::InterpolateD1(float, const NiAnimationKey*,
    const NiAnimationKey*, void*)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiColorKey::InterpolateD2(float, const NiAnimationKey*,
    const NiAnimationKey*, void*)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiColorKey::FillDerivedVals(NiAnimationKey*, UInt32, UInt8)
{
}


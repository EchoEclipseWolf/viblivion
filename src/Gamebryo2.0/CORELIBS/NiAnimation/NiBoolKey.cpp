// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoolKey.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// GLOBAL PC1.2.1 0x00B3C468 XB1.2.1 0x82A86432 PC1.2 0x00BA7070 PC1.1 0x00B011C8 PC1.0 0x00AE7548 XB1.0 ?. Name src: OR PDB
bool NiBoolKey::ms_bDefault;

// GLOBAL PC1.2.1 0x00B3C4C0 XB1.2.1 ? PC1.2 0x00BA70C8 PC1.1 0x00B01224 PC1.0 0x00AE75A4 XB1.0 ? `NiBoolKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BDF00 XB1.2.1 0x82663868 PC1.2 0x009592B0 PC1.1 0x006EB590 PC1.0 0x006EB790 XB1.0 ?.
int NiBoolKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(BOOLKEY, NOINTERP, NiBoolKey::CreateFromStream);
    SetSaveFunction(BOOLKEY, NOINTERP, NiBoolKey::SaveToStream);
    SetCopyFunction(BOOLKEY, NOINTERP, NiBoolKey::Copy);
    SetArrayFunction(BOOLKEY, NOINTERP, NiBoolKey::CreateArray);
    SetDeleteFunction(BOOLKEY, NOINTERP, NiBoolKey::DeleteArray);
    SetKeySize(BOOLKEY, NOINTERP, sizeof(NiBoolKey));
    RegisterSupportedFunctions(BOOLKEY, NOINTERP);
    return 1;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BDE70 XB1.2.1 0x82663568 PC1.2 0x00959250 PC1.1 0x006EB530 PC1.0 0x006EB700 XB1.0 ?.
void NiBoolKey::RegisterSupportedFunctions(KeyContent eContent, KeyType eType)
{
    SetCurvatureFunction(eContent, eType, ComputeMaxCurvature);
    SetInterpFunction(eContent, eType, Interpolate);
    SetInterpD1Function(eContent, eType, InterpolateD1);
    SetInterpD2Function(eContent, eType, InterpolateD2);
    SetEqualFunction(eContent, eType, Equal);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInsertFunction(eContent, eType, NULL);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006BDBA0 XB1.2.1 0x82663610 PC1.2 0x00958F80 PC1.1 0x006EB2C0 PC1.0 0x006EB490 XB1.0 ?.
bool NiBoolKey::GenInterp(float fTime, NiBoolKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize)
{
    assert(uiNumKeys != 0);
    if (uiNumKeys == 1 || fTime == -NI_INFINITY)
        return pkKeys->GetKeyAt(0, ucSize)->GetBool();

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

    float fNormTime = (fTime - fLastTime) / (fNextTime - fLastTime);
    NiBoolKey::InterpFunction interp = NiBoolKey::GetInterpFunction(eType);
    bool kResult;
    interp(fNormTime, pkKeys->GetKeyAt(uiLastIdxCopy, ucSize),
        pkKeys->GetKeyAt(uiNextIdx, ucSize), &kResult);
    uiLastIdx = uiLastIdxCopy;
    return kResult;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiBoolKey::).
// FUNCTION PC1.2.1 0x006BDDC0 XB1.2.1 0x826637C0 PC1.2 0x009591A0 PC1.1 0x006EB490 PC1.0 0x006EB660 XB1.0 ?.
bool NiBoolKey::GenInterpDefault(float fTime, NiBoolKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys)
    {
        // GenInterp no longer handles out-of-range times
        if (fTime < pkKeys->GetKeyAt(0, ucSize)->GetTime())
            return pkKeys->GetKeyAt(0, ucSize)->GetBool();
        else if (fTime > pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetTime())
            return pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetBool();
        else
        {
            unsigned int uiLastIdx = 0;
            return NiBoolKey::GenInterp(fTime, pkKeys, eType, uiNumKeys,
                uiLastIdx, ucSize);
        }
    }
    else
    {
        return NiBoolKey::ms_bDefault;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BDE40 XB1.2.1 0x826634F0 PC1.2 0x00959220 PC1.1 0x006EB500 PC1.0 0x006EB6D0 XB1.0 ?.
bool NiBoolKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if ( !NiAnimationKey::Equal(key0,key1) )
        return false;

    const NiBoolKey& Bool0 = (const NiBoolKey&) key0;
    const NiBoolKey& Bool1 = (const NiBoolKey&) key1;

    return Bool0.m_bBool == Bool1.m_bBool;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiAnimationKey* NiBoolKey::CreateFromStream(NiStream&, UInt32)
{
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBoolKey::SaveToStream(NiStream&, NiAnimationKey*, UInt32)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BDF60 XB1.2.1 0x82663938 PC1.2 0x00959310 PC1.1 0x006EB5F0 PC1.0 0x006EB7F0 XB1.0 ?.
void NiBoolKey::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream,m_fTime);

    // NiBool is used for portability of NIF files
    NiBool bBool;
    NiStreamLoadBinary(stream,bBool);
    m_bBool = (bBool != 0);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BDFC0 XB1.2.1 0x826639D0 PC1.2 0x00959370 PC1.1 0x006EB650 PC1.0 0x006EB850 XB1.0 ?.
void NiBoolKey::SaveBinary(NiStream& stream, NiAnimationKey* pkKey)
{
    NiAnimationKey::SaveBinary(stream, pkKey);

    NiBoolKey* pkBool = (NiBoolKey*) pkKey;
    // NiBool is used for portability of NIF files
    NiBool bBool = ( pkBool->m_bBool ? 1 : 0 );
    NiStreamSaveBinary(stream, bBool);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (+NiBoolKey::).
// FUNCTION PC1.2.1 0x006BDB90 XB1.2.1 ? PC1.2 0x00958F70 PC1.1 0x006EB2B0 PC1.0 0x006EB480 XB1.0 ?.
void NiBoolKey::Interpolate(float, const NiAnimationKey*, const NiAnimationKey*, void* pResult)
{
    // This routine should never be called.
    assert( false );
    *(bool*)pResult = NiBoolKey::ms_bDefault;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBezFloatKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBezFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpScalar.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C27D XB1.2.1 ? PC1.2 0x00BA6E85 PC1.1 0x00B00FDD PC1.0 0x00AE735D XB1.0 ? `NiBezFloatKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BBAF0 XB1.2.1 ? PC1.2 0x00956E40 PC1.1 0x006E9420 PC1.0 0x006E9580 XB1.0 ?.
int NiBezFloatKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(FLOATKEY, BEZKEY, NiBezFloatKey::CreateFromStream);
    SetSaveFunction(FLOATKEY, BEZKEY, NiBezFloatKey::SaveToStream);
    SetCopyFunction(FLOATKEY, BEZKEY, NiBezFloatKey::Copy);
    SetArrayFunction(FLOATKEY, BEZKEY, NiBezFloatKey::CreateArray);
    SetDeleteFunction(FLOATKEY, BEZKEY, NiBezFloatKey::DeleteArray);
    SetKeySize(FLOATKEY, BEZKEY, sizeof(NiBezFloatKey));
    RegisterSupportedFunctions(FLOATKEY, BEZKEY);
    return 1;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBezFloatKey::RegisterSupportedFunctions(KeyContent eContent,
    KeyType eType)
{
    SetCurvatureFunction(eContent, eType, 0);
    SetInterpFunction(eContent, eType, Interpolate);
    SetInterpD1Function(eContent, eType, 0);
    SetInterpD2Function(eContent, eType, 0);
    SetEqualFunction(eContent, eType, Equal);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInsertFunction(eContent, eType, Insert);
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBezFloatKey::FillDerivedVals (NiAnimationKey*, UInt32,
    UInt8)
{
    // no derived values to fill in
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BB660 XB1.2.1 0x8265FA70 PC1.2 0x00956900 PC1.1 0x006E8F70 PC1.0 0x006E90D0 XB1.0 ?.
bool NiBezFloatKey::Equal (const NiAnimationKey& key0, 
    const NiAnimationKey& key1)
{
    if ( !NiFloatKey::Equal(key0,key1) )
        return false;

    const NiBezFloatKey& bez0 = (const NiBezFloatKey&) key0;
    const NiBezFloatKey& bez1 = (const NiBezFloatKey&) key1;

    return (bez0.m_fInTan == bez1.m_fInTan &&
        bez0.m_fOutTan == bez1.m_fOutTan);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BB6B0 XB1.2.1 ? PC1.2 0x00956950 PC1.1 0x006E8FC0 PC1.0 0x006E9120 XB1.0 ?.
void NiBezFloatKey::Interpolate (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    const NiBezFloatKey* pBez0 = (const NiBezFloatKey*) pKey0;
    const NiBezFloatKey* pBez1 = (const NiBezFloatKey*) pKey1;

    // interpolate between this key and pQ
    *(float*)pResult = NiInterpScalar::Bezier(fTime,pBez0->GetValue(),
        pBez0->GetOutTan(),pBez1->GetValue(),pBez1->GetInTan());
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BB710 XB1.2.1 ? PC1.2 0x009569B0 PC1.1 0x006E9010 PC1.0 0x006E9170 XB1.0 ?.
void NiBezFloatKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiBezFloatKey* pkNewBez = (NiBezFloatKey*) pkNewKey;
    NiBezFloatKey* pkOrigBez = (NiBezFloatKey*) pkOrigKey;
    pkNewBez->m_fTime = pkOrigBez->m_fTime;
    pkNewBez->m_fValue = pkOrigBez->m_fValue;
    pkNewBez->m_fInTan = pkOrigBez->m_fInTan;
    pkNewBez->m_fOutTan = pkOrigBez->m_fOutTan;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF4D0 XB1.2.1 ? PC1.2 0x009569E0 PC1.1 0x006E9030 PC1.0 0x006E9190 XB1.0 ?.
NiAnimationKey* NiBezFloatKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiBezFloatKey[uiNumKeys];
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF570 XB1.2.1 ? PC1.2 F0x0095DB30 PC1.1 F0x006ECBF0 PC1.0 F0x006EFE30 XB1.0 ?.
void NiBezFloatKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiBezFloatKey* pkBezFloatKeyArray = (NiBezFloatKey*) pkKeyArray;
    delete[] pkBezFloatKeyArray;
}
// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006BB730 XB1.2.1 0x8265FB50 PC1.2 0x00956A80 PC1.1 0x006E90B0 PC1.0 0x006E9210 XB1.0 ?.
bool NiBezFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiBezFloatKey* pkBezFloatKeys = (NiBezFloatKey*) pkKeys;

    unsigned int uiByteSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkBezFloatKeys, uiNumKeys, uiInsertAt,
        sizeof(NiBezFloatKey)))
    {
        NiBezFloatKey* pkNewKeys = new NiBezFloatKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiBezFloatKey), pkBezFloatKeys, uiInsertAt * sizeof(NiBezFloatKey));
#else
        memcpy(pkNewKeys, pkBezFloatKeys, uiInsertAt * sizeof(NiBezFloatKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiByteSize = (uiNumKeys - uiInsertAt) * sizeof(NiBezFloatKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], 
                &pkBezFloatKeys[uiInsertAt], uiByteSize);
        }

        float f = NiFloatKey::GenInterpDefault(fTime, pkBezFloatKeys, BEZKEY,
            uiNumKeys, sizeof(NiBezFloatKey));

        NiBezFloatKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_fValue = f;
        pkNewKey->m_fInTan = 0.0f;
        pkNewKey->m_fOutTan = 0.0f;

        // adjust tangents of new key and adjacent keys

        // Check if inserting at head or tail of array
        // If so, tangents are 0.0f.
        if((uiInsertAt != 0) && (uiInsertAt != uiNumKeys))
        {
            // otherwise we're inserting in the middle of the list and need
            // to set the tangents.

            // Get the Keys and their values
            NiBezFloatKey* pkLastKey = &pkNewKeys[uiInsertAt - 1];
            float fLastValue = pkLastKey->GetValue();
            float fLastTime = pkLastKey->GetTime();
            float fLastOut = pkLastKey->GetOutTan();
    
            float fCurrentValue = pkNewKey->GetValue();
            float fCurrentTime = pkNewKey->GetTime();    
            float fCurrentIn, fCurrentOut;
    
            NiBezFloatKey* pkNextKey = &pkNewKeys[uiInsertAt + 1];
            float fNextValue = pkNextKey->GetValue();
            float fNextTime = pkNextKey->GetTime();
            float fNextIn = pkNextKey->GetInTan();
    
            // Handle the middle of the list
            NiInterpScalar::AdjustBezier( fLastValue, fLastTime, fLastOut,
                fNextValue, fNextTime, fNextIn, fCurrentTime, fCurrentValue, 
                fCurrentIn, fCurrentOut);
        
            // Update the tangents
            pkLastKey->SetOutTan(fLastOut);
    
            pkNewKey->SetInTan(fCurrentIn);
            pkNewKey->SetOutTan(fCurrentOut);
    
            pkNextKey->SetInTan(fNextIn);
        }

        uiNumKeys++;
        delete[] pkBezFloatKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiBezFloatKey));
        return true;
    }
    else
    {
        return false;
    }
}
// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BB960 XB1.2.1 0x8265FDC0 PC1.2 0x00956CB0 PC1.1 0x006E92C0 PC1.0 0x006E9420 XB1.0 ?.
NiAnimationKey* NiBezFloatKey::CreateFromStream (NiStream& stream, UInt32 uiNumKeys)
{
    NiBezFloatKey* pkBezFloatKeys = new NiBezFloatKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkBezFloatKeys[ui].LoadBinary(stream);
    }
    return pkBezFloatKeys;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBezFloatKey::LoadBinary (NiStream& stream)
{
    NiFloatKey::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fInTan);
    NiStreamLoadBinary(stream, m_fOutTan);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BBA80 XB1.2.1 0x8265FE98 PC1.2 0x00956DD0 PC1.1 0x006E93B0 PC1.0 0x006E9510 XB1.0 ?.
void NiBezFloatKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiBezFloatKey* pkBezFloatKeys = (NiBezFloatKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkBezFloatKeys[ui]);
    }
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBezFloatKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiBezFloatKey* pkBezKey = (NiBezFloatKey*) pkKey;
    
    NiFloatKey::SaveBinary(stream, pkKey);
    NiStreamSaveBinary(stream, pkBezKey->m_fInTan);
    NiStreamSaveBinary(stream, pkBezKey->m_fOutTan);
}

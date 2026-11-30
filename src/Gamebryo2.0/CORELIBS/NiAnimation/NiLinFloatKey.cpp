// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLinFloatKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpScalar.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLinFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C5E4 XB1.2.1 ? PC1.2 0x00BA71EC PC1.1 0x00B01348 PC1.0 0x00AE79A8 XB1.0 ? `NiLinFloatKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BF330 XB1.2.1 ? PC1.2 0x0095A7A0 PC1.1 0x006EC9F0 PC1.0 0x006EFC70 XB1.0 ?.
int NiLinFloatKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(FLOATKEY, LINKEY, NiLinFloatKey::CreateFromStream);
    SetSaveFunction(FLOATKEY, LINKEY, NiLinFloatKey::SaveToStream);
    SetCopyFunction(FLOATKEY, LINKEY, NiLinFloatKey::Copy);
    SetArrayFunction(FLOATKEY, LINKEY, NiLinFloatKey::CreateArray);
    SetDeleteFunction(FLOATKEY, LINKEY, NiLinFloatKey::DeleteArray);
    SetKeySize(FLOATKEY, LINKEY, sizeof(NiLinFloatKey));
    RegisterSupportedFunctions(FLOATKEY, LINKEY);
    return 1;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLinFloatKey::RegisterSupportedFunctions(KeyContent eContent,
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
void NiLinFloatKey::FillDerivedVals(NiAnimationKey*, UInt32,
    UInt8)
{
    // no derived values to fill in
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF060 XB1.2.1 ? PC1.2 0x0095A440 PC1.1 0x006EC6F0 PC1.0 0x006EF920 XB1.0 ?.
bool NiLinFloatKey::Equal(const NiAnimationKey& key0, 
    const NiAnimationKey& key1)
{
    return NiFloatKey::Equal(key0,key1);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF070 XB1.2.1 ? PC1.2 0x0095A450 PC1.1 0x006EC700 PC1.0 0x006EC900 XB1.0 ?.
void NiLinFloatKey::Interpolate (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    const NiLinFloatKey* pLin0 = (const NiLinFloatKey*) pKey0;
    const NiLinFloatKey* pLin1 = (const NiLinFloatKey*) pKey1;

    // interpolate between this key and pQ
    *(float*)pResult = NiInterpScalar::Linear(fTime, pLin0->GetValue(), 
        pLin1->GetValue());
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C23F0 XB1.2.1 ? PC1.2 F0x0095D850 PC1.1 F0x006EF7B0 PC1.0 0x006EF960 XB1.0 ?.
void NiLinFloatKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiLinFloatKey* pkNewLin = (NiLinFloatKey*) pkNewKey;
    NiLinFloatKey* pkOrigLin = (NiLinFloatKey*) pkOrigKey;

    pkNewLin->m_fTime = pkOrigLin->m_fTime;
    pkNewLin->m_fValue = pkOrigLin->m_fValue;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF0B0 XB1.2.1 ? PC1.2 0x0095A490 PC1.1 0x006EC730 PC1.0 0x006EF980 XB1.0 ?.
NiAnimationKey* NiLinFloatKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiLinFloatKey[uiNumKeys];
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF150 XB1.2.1 ? PC1.2 F0x0095D1C0 PC1.1 0x006EC7B0 PC1.0 0x006EFA00 XB1.0 ?.
void NiLinFloatKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiLinFloatKey* pkLinFloatKeyArray = (NiLinFloatKey*) pkKeyArray;
    delete[] pkLinFloatKeyArray;
}
// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006BF180 XB1.2.1 ? PC1.2 0x0095A530 PC1.1 0x006EC7E0 PC1.0 0x006EC9B0 XB1.0 ?.
bool NiLinFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiLinFloatKey* pkLinFloatKeys = (NiLinFloatKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkLinFloatKeys, uiNumKeys, uiInsertAt,
        sizeof(NiLinFloatKey)))
    {
        NiLinFloatKey* pkNewKeys = new NiLinFloatKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiLinFloatKey), pkLinFloatKeys, uiInsertAt * sizeof(NiLinFloatKey));
#else
        memcpy(pkNewKeys, pkLinFloatKeys, uiInsertAt * sizeof(NiLinFloatKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinFloatKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkLinFloatKeys[uiInsertAt],
                uiDestSize);
        }

        float f = NiFloatKey::GenInterpDefault(fTime, pkLinFloatKeys,
            LINKEY, uiNumKeys, sizeof(NiLinFloatKey));

        NiLinFloatKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_fValue = f;

        uiNumKeys++;
        delete[] pkLinFloatKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiLinFloatKey));
        return true;
    }
    else
    {
        return false;
    }
}
// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C2590 XB1.2.1 ? PC1.2 0x0095A6B0 PC1.1 0x006EC950 PC1.0 0x006EFBA0 XB1.0 ?.
NiAnimationKey* NiLinFloatKey::CreateFromStream (NiStream& stream, UInt32 uiNumKeys)
{
    NiLinFloatKey* pkLinFloatKeys = new NiLinFloatKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkLinFloatKeys[ui].LoadBinary(stream);
    }
    return pkLinFloatKeys;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLinFloatKey::LoadBinary (NiStream& stream)
{
    NiFloatKey::LoadBinary(stream);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF300 XB1.2.1 0x826657C8 PC1.2 0x0095A770 PC1.1 F0x006EFA60 PC1.0 0x006EFC40 XB1.0 ?.
void NiLinFloatKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiLinFloatKey* pkLinFloatKeys = (NiLinFloatKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkLinFloatKeys[ui]);
    }
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLinFloatKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiFloatKey::SaveBinary(stream, pkKey);
}

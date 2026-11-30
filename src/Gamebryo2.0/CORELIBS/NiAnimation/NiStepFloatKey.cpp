// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStepFloatKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpScalar.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C8C4 XB1.2.1 ? PC1.2 0x00BA74CC PC1.1 0x00B01628 PC1.0 0x00AE76C8 XB1.0 ? `NiStepFloatKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C2650 XB1.2.1 ? PC1.2 0x0095D9F0 PC1.1 0x006EFA90 PC1.0 0x006ECBC0 XB1.0 ?.
int NiStepFloatKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(FLOATKEY, STEPKEY, NiStepFloatKey::CreateFromStream);
    SetSaveFunction(FLOATKEY, STEPKEY, NiStepFloatKey::SaveToStream);
    SetCopyFunction(FLOATKEY, STEPKEY, NiStepFloatKey::Copy);
    SetArrayFunction(FLOATKEY, STEPKEY, NiStepFloatKey::CreateArray);
    SetDeleteFunction(FLOATKEY, STEPKEY, NiStepFloatKey::DeleteArray);
    SetKeySize(FLOATKEY, STEPKEY, sizeof(NiStepFloatKey));
    RegisterSupportedFunctions(FLOATKEY, STEPKEY);
    return 1;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepFloatKey::RegisterSupportedFunctions(KeyContent eContent,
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
void NiStepFloatKey::FillDerivedVals(NiAnimationKey*, UInt32,
    UInt8)
{
    // no derived values to fill in
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C23C0 XB1.2.1 ? PC1.2 0x0095D820 PC1.1 0x006EF780 PC1.0 0x006EF930 XB1.0 ?.
void NiStepFloatKey::Interpolate (float fTime, const NiAnimationKey* pkKey0,
    const NiAnimationKey* pkKey1, void* pvResult)
{
    NiFloatKey* pkFloatKey0 = (NiFloatKey*)pkKey0;
    NiFloatKey* pkFloatKey1 = (NiFloatKey*)pkKey1;
    if (fTime < 1.0f)
        *(float*)pvResult = pkFloatKey0->GetValue();
    else
        *(float*)pvResult = pkFloatKey1->GetValue();
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006C2410 XB1.2.1 ? PC1.2 0x0095D870 PC1.1 0x006EF850 PC1.0 0x006EFA30 XB1.0 ?.
bool NiStepFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiStepFloatKey* pkStepFloatKeys = (NiStepFloatKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkStepFloatKeys, uiNumKeys, uiInsertAt,
        sizeof(NiStepFloatKey)))
    {
        NiStepFloatKey* pkNewKeys = new NiStepFloatKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiStepFloatKey), pkStepFloatKeys, uiInsertAt * sizeof(NiStepFloatKey));
#else
        memcpy(pkNewKeys, pkStepFloatKeys, uiInsertAt * sizeof(NiStepFloatKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiStepFloatKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkStepFloatKeys[uiInsertAt],
                uiDestSize);
        }

        float f = NiFloatKey::GenInterpDefault(fTime, pkStepFloatKeys,
            STEPKEY, uiNumKeys,sizeof(NiStepFloatKey));

        NiStepFloatKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_fValue = f;

        uiNumKeys++;
        delete[] pkStepFloatKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys,sizeof(NiStepFloatKey));
        return true;
    }
    else
    {
        return false;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BF060 XB1.2.1 ? PC1.2 F0x0095A440 PC1.1 F0x006EC6F0 PC1.0 F0x006EF920 XB1.0 ?.
bool NiStepFloatKey::Equal(const NiAnimationKey& key0, 
    const NiAnimationKey& key1)
{
    return NiFloatKey::Equal(key0,key1);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C23F0 XB1.2.1 ? PC1.2 0x0095D850 PC1.1 0x006EF7B0 PC1.0 F0x006EF960 XB1.0 ?.
void NiStepFloatKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiStepFloatKey* pkNewStep = (NiStepFloatKey*) pkNewKey;
    NiStepFloatKey* pkOrigStep = (NiStepFloatKey*) pkOrigKey;

    pkNewStep->m_fTime = pkOrigStep->m_fTime;
    pkNewStep->m_fValue = pkOrigStep->m_fValue;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BF0B0 XB1.2.1 ? PC1.2 F0x0095A490 PC1.1 F0x006EC730 PC1.0 F0x006EF980 XB1.0 ?.
NiAnimationKey* NiStepFloatKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiStepFloatKey[uiNumKeys];
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BF150 XB1.2.1 ? PC1.2 F0x0095D1C0 PC1.1 F0x006EC7B0 PC1.0 F0x006EFA00 XB1.0 ?.
void NiStepFloatKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiStepFloatKey* pkStepFloatKeyArray = (NiStepFloatKey*) pkKeyArray;
    delete[] pkStepFloatKeyArray;
}

// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 0x006C2590 XB1.2.1 ? PC1.2 F0x0095A6B0 PC1.1 F0x006EC950 PC1.0 F0x006EFBA0 XB1.0 ?.
NiAnimationKey* NiStepFloatKey::CreateFromStream (NiStream& stream,
    UInt32 uiNumKeys)
{
    NiStepFloatKey* pkStepFloatKeys = new NiStepFloatKey[uiNumKeys];
    for (UInt32 ui = 0; ui < uiNumKeys; ui++)
    {
        pkStepFloatKeys[ui].LoadBinary(stream);
    }
    return pkStepFloatKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepFloatKey::LoadBinary (NiStream& stream)
{
    NiFloatKey::LoadBinary(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 F0x006BF300 XB1.2.1 ? PC1.2 F0x0095A770 PC1.1 0x006EFA60 PC1.0 F0x006EFC40 XB1.0 ?.
void NiStepFloatKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys,
    UInt32 uiNumKeys)
{
    NiStepFloatKey* pkStepFloatKeys = (NiStepFloatKey*) pkKeys;

    for (UInt32 ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkStepFloatKeys[ui]);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepFloatKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiFloatKey::SaveBinary(stream, pkKey);
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStepBoolKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpScalar.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepBoolKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C80C XB1.2.1 ? PC1.2 0x00BA7414 PC1.1 0x00B01570 PC1.0 0x00AE78F0 XB1.0 ? `NiStepBoolKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C1F00 XB1.2.1 ? PC1.2 0x0095D450 PC1.1 0x006EF370 PC1.0 0x006EF4D0 XB1.0 ?.
int NiStepBoolKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(BOOLKEY, STEPKEY, NiStepBoolKey::CreateFromStream);
    SetSaveFunction(BOOLKEY, STEPKEY, NiStepBoolKey::SaveToStream);
    SetCopyFunction(BOOLKEY, STEPKEY, NiStepBoolKey::Copy);
    SetArrayFunction(BOOLKEY, STEPKEY, NiStepBoolKey::CreateArray);
    SetDeleteFunction(BOOLKEY, STEPKEY, NiStepBoolKey::DeleteArray);
    SetKeySize(BOOLKEY, STEPKEY, sizeof(NiStepBoolKey));
    RegisterSupportedFunctions(BOOLKEY, STEPKEY);
    return 1;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepBoolKey::RegisterSupportedFunctions(KeyContent eContent,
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

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1C60 XB1.2.1 ? PC1.2 0x0095D180 PC1.1 0x006EF060 PC1.0 0x006EF1C0 XB1.0 ?.
void NiStepBoolKey::Interpolate (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    const NiStepBoolKey* pStep0 = (const NiStepBoolKey*) pKey0;
    const NiStepBoolKey* pStep1 = (const NiStepBoolKey*) pKey1;
    if (fTime < 1.0f)
        *(bool*)pResult = pStep0->GetBool();
    else
        *(bool*)pResult = pStep1->GetBool();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1C80 XB1.2.1 ? PC1.2 0x0095D1A0 PC1.1 0x006EF090 PC1.0 0x006EF1F0 XB1.0 ?.
void NiStepBoolKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiStepBoolKey* pkNewStep = (NiStepBoolKey*) pkNewKey;
    NiStepBoolKey* pkOrigStep = (NiStepBoolKey*) pkOrigKey;

    pkNewStep->m_fTime = pkOrigStep->m_fTime;
    pkNewStep->m_bBool = pkOrigStep->m_bBool;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006C1CA0 XB1.2.1 0x826600F0 PC1.2 0x0095D1F0 PC1.1 0x006EF130 PC1.0 0x006EF290 XB1.0 ?.
bool NiStepBoolKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiStepBoolKey* pkStepBoolKeys = (NiStepBoolKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkStepBoolKeys, uiNumKeys, uiInsertAt,
        sizeof(NiStepBoolKey)))
    {
        NiStepBoolKey* pkNewKeys = new NiStepBoolKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiStepBoolKey), pkStepBoolKeys, uiInsertAt * sizeof(NiStepBoolKey));
#else
        memcpy(pkNewKeys, pkStepBoolKeys, uiInsertAt * sizeof(NiStepBoolKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiStepBoolKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkStepBoolKeys[uiInsertAt],
                uiDestSize);
        }

        bool b = NiBoolKey::GenInterpDefault(fTime, pkStepBoolKeys,
            STEPKEY, uiNumKeys,sizeof(NiStepBoolKey));

        NiStepBoolKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_bBool = b;

        uiNumKeys++;
        delete[] pkStepBoolKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys,sizeof(NiStepBoolKey));
        return true;
    }
    else
    {
        return false;
    }
}

// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1E10 XB1.2.1 ? PC1.2 0x0095D360 PC1.1 0x006EF2A0 PC1.0 0x006EF400 XB1.0 ?.
NiAnimationKey* NiStepBoolKey::CreateFromStream (NiStream& stream, UInt32 uiNumKeys)
{
    NiStepBoolKey* pkStepBoolKeys = new NiStepBoolKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkStepBoolKeys[ui].LoadBinary(stream);
    }
    return pkStepBoolKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepBoolKey::LoadBinary (NiStream& stream)
{
    NiBoolKey::LoadBinary(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1ED0 XB1.2.1 0x82660028 PC1.2 0x0095D420 PC1.1 0x006EF340 PC1.0 0x006EF4A0 XB1.0 ?.
void NiStepBoolKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiStepBoolKey* pkStepBoolKeys = (NiStepBoolKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkStepBoolKeys[ui]);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepBoolKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiBoolKey::SaveBinary(stream, pkKey);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BF0B0 XB1.2.1 ? PC1.2 F0x0095A490 PC1.1 F0x006EC730 PC1.0 F0x006EF980 XB1.0 ?.
NiAnimationKey* NiStepBoolKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiStepBoolKey[uiNumKeys];
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BF150 XB1.2.1 ? PC1.2 0x0095D1C0 PC1.1 F0x006EC7B0 PC1.0 F0x006EFA00 XB1.0 ?.
void NiStepBoolKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiStepBoolKey* pkStepBoolKeyArray = (NiStepBoolKey*) pkKeyArray;
    delete[] pkStepBoolKeyArray;
}

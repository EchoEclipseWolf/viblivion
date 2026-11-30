// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStepColorKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepColorKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C868 XB1.2.1 ? PC1.2 0x00BA7470 PC1.1 0x00B015CC PC1.0 0x00AE794C XB1.0 ? `NiStepColorKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C2330 XB1.2.1 ? PC1.2 0x0095D790 PC1.1 0x006EF6F0 PC1.0 0x006EF890 XB1.0 ?.
int NiStepColorKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(COLORKEY, STEPKEY, NiStepColorKey::CreateFromStream);
    SetSaveFunction(COLORKEY, STEPKEY, NiStepColorKey::SaveToStream);
    SetCopyFunction(COLORKEY, STEPKEY, NiStepColorKey::Copy);
    SetArrayFunction(COLORKEY, STEPKEY, NiStepColorKey::CreateArray);
    SetDeleteFunction(COLORKEY, STEPKEY, NiStepColorKey::DeleteArray);
    SetKeySize(COLORKEY, STEPKEY, sizeof(NiStepColorKey));
    RegisterSupportedFunctions(COLORKEY, STEPKEY);
    return 1;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepColorKey::RegisterSupportedFunctions(KeyContent eContent,
    KeyType eType)
{
    SetCurvatureFunction(eContent, eType, 0);
    SetInterpFunction(eContent, eType, Interpolate);
    SetInterpD1Function(eContent, eType, 0);
    SetInterpD2Function(eContent, eType, 0);
    SetEqualFunction(eContent, eType, Equal);
    SetFillDerivedValsFunction(eContent, eType, 0);
    SetInsertFunction(eContent, eType, Insert);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1FC0 XB1.2.1 ? PC1.2 0x0095D4E0 PC1.1 0x006EFFC0 PC1.0 0x006EF570 XB1.0 ?.
void NiStepColorKey::Interpolate(float fTime, const NiAnimationKey* pkKey0,
    const NiAnimationKey* pkKey1, void* pvResult)
{
    NiColorKey* pkColorKey0 = (NiColorKey*)pkKey0;
    NiColorKey* pkColorKey1 = (NiColorKey*)pkKey1;
    if (fTime < 1.0f)
        *(NiColorA*)pvResult = pkColorKey0->GetColor();
    else
        *(NiColorA*)pvResult = pkColorKey1->GetColor();
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006C20D0 XB1.2.1 0x8265E920 PC1.2 0x0095D5C0 PC1.1 0x006EF480 PC1.0 0x006EF650 XB1.0 ?.
bool NiStepColorKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiStepColorKey* pkStepColorKeys = (NiStepColorKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkStepColorKeys, uiNumKeys, uiInsertAt,
        sizeof(NiStepColorKey)))
    {
        NiStepColorKey* pkNewKeys = new NiStepColorKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiStepColorKey), pkStepColorKeys, uiInsertAt * sizeof(NiStepColorKey));
#else
        memcpy(pkNewKeys, pkStepColorKeys, uiInsertAt * sizeof(NiStepColorKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiStepColorKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkStepColorKeys[uiInsertAt],
                uiDestSize);
        }

        NiColorA kColor = NiColorKey::GenInterpDefault(fTime, pkStepColorKeys,
                STEPKEY, uiNumKeys, sizeof(NiStepColorKey));

        NiStepColorKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_Color = kColor;

        uiNumKeys++;
        delete[] pkStepColorKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    else
    {
        return false;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C29E0 XB1.2.1 ? PC1.2 F0x0095ACB0 PC1.1 F0x006EC300 PC1.0 F0x006EC4B0 XB1.0 ?.
void NiStepColorKey::Copy(NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiStepColorKey* pkNewColor = (NiStepColorKey*) pkNewKey;
    NiStepColorKey* pkOrigColor = (NiStepColorKey*) pkOrigKey;

    pkNewColor->m_fTime = pkOrigColor->m_fTime;
    pkNewColor->m_Color = pkOrigColor->m_Color;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C2000 XB1.2.1 ? PC1.2 0x0095D520 PC1.1 F0x006EC3A0 PC1.0 F0x006EC550 XB1.0 ?.
NiAnimationKey* NiStepColorKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiStepColorKey[uiNumKeys];
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C20A0 XB1.2.1 ? PC1.2 F0x0095ADD0 PC1.1 F0x006ECFE0 PC1.0 F0x006EC5D0 XB1.0 ?.
void NiStepColorKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiStepColorKey* pkStepColorKeyArray = (NiStepColorKey*) pkKeyArray;
    delete[] pkStepColorKeyArray;
}

// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 0x006C2270 XB1.2.1 ? PC1.2 F0x0095A2F0 PC1.1 F0x006EC5C0 PC1.0 F0x006EC7A0 XB1.0 ?.
NiAnimationKey* NiStepColorKey::CreateFromStream(NiStream& kStream,
    UInt32 uiNumKeys)
{
    NiStepColorKey* pkStepColorKeys = new NiStepColorKey[uiNumKeys];
    for (UInt32 ui = 0; ui < uiNumKeys; ui++)
    {
        pkStepColorKeys[ui].LoadBinary(kStream);
    }
    return pkStepColorKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepColorKey::LoadBinary(NiStream& kStream)
{
    NiColorKey::LoadBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 F0x006BEFA0 XB1.2.1 ? PC1.2 0x0095D760 PC1.1 0x006EF6C0 PC1.0 F0x006EC840 XB1.0 ?.
void NiStepColorKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys,
    UInt32 uiNumKeys)
{
    NiStepColorKey* pkStepColorKeys = (NiStepColorKey*) pkKeys;

    for (UInt32 ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkStepColorKeys[ui]);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepColorKey::SaveBinary(NiStream& kStream, NiAnimationKey* pkKey)
{
    NiColorKey::SaveBinary(kStream, pkKey);
}

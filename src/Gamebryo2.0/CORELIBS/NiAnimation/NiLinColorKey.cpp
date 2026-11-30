// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLinColorKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLinColorKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C588 XB1.2.1 ? PC1.2 0x00BA7190 PC1.1 0x00B012EC PC1.0 0x00AE766C XB1.0 ? `NiLinColorKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BEFD0 XB1.2.1 ? PC1.2 0x0095A3B0 PC1.1 0x006EC660 PC1.0 0x006EC870 XB1.0 ?.
int NiLinColorKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(COLORKEY, LINKEY, NiLinColorKey::CreateFromStream);
    SetSaveFunction(COLORKEY, LINKEY, NiLinColorKey::SaveToStream);
    SetCopyFunction(COLORKEY, LINKEY, NiLinColorKey::Copy);
    SetArrayFunction(COLORKEY, LINKEY, NiLinColorKey::CreateArray);
    SetDeleteFunction(COLORKEY, LINKEY, NiLinColorKey::DeleteArray);
    SetKeySize(COLORKEY, LINKEY, sizeof(NiLinColorKey));
    RegisterSupportedFunctions(COLORKEY, LINKEY);
    return 1;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLinColorKey::RegisterSupportedFunctions(KeyContent eContent,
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
// FUNCTION PC1.2.1 0x006C29E0 XB1.2.1 ? PC1.2 F0x0095ACB0 PC1.1 0x006EC300 PC1.0 0x006EC4B0 XB1.0 ?.
void NiLinColorKey::Copy(NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiLinColorKey* pkNewColor = (NiLinColorKey*) pkNewKey;
    NiLinColorKey* pkOrigColor = (NiLinColorKey*) pkOrigKey;

    pkNewColor->m_fTime = pkOrigColor->m_fTime;
    pkNewColor->m_Color = pkOrigColor->m_Color;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C2000 XB1.2.1 ? PC1.2 F0x0095D520 PC1.1 0x006EC3A0 PC1.0 0x006EC550 XB1.0 ?.
NiAnimationKey* NiLinColorKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiLinColorKey[uiNumKeys];
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C20A0 XB1.2.1 ? PC1.2 F0x0095ADD0 PC1.1 F0x006ECFE0 PC1.0 0x006EC5D0 XB1.0 ?.
void NiLinColorKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiLinColorKey* pkLinColorKeyArray = (NiLinColorKey*) pkKeyArray;
    delete[] pkLinColorKeyArray;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BECE0 XB1.2.1 0x8265F540 PC1.2 0x0095A030 PC1.1 0x006EC330 PC1.0 0x006EC4E0 XB1.0 ?.
void NiLinColorKey::Interpolate(float fTime, const NiAnimationKey* pkKey0,
    const NiAnimationKey* pkKey1, void* pvResult)
{
    NiColorKey* pkColorKey0 = (NiColorKey*)pkKey0;
    NiColorKey* pkColorKey1 = (NiColorKey*)pkKey1;

    *(NiColorA*)pvResult = fTime*pkColorKey1->GetColor() + 
        (1.0f-fTime)*pkColorKey0->GetColor();
}
// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006BEE00 XB1.2.1 0x8265F788 PC1.2 0x0095A150 PC1.1 0x006EC420 PC1.0 0x006EC600 XB1.0 ?.
bool NiLinColorKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiLinColorKey* pkLinColorKeys = (NiLinColorKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkLinColorKeys, uiNumKeys, uiInsertAt,
        sizeof(NiLinColorKey)))
    {
        NiLinColorKey* pkNewKeys = new NiLinColorKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiLinColorKey), pkLinColorKeys, uiInsertAt * sizeof(NiLinColorKey));
#else
        memcpy(pkNewKeys, pkLinColorKeys, uiInsertAt * sizeof(NiLinColorKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinColorKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkLinColorKeys[uiInsertAt],
                uiDestSize);
        }

        NiColorA kColor = NiColorKey::GenInterpDefault(fTime, pkLinColorKeys,
                LINKEY, uiNumKeys, sizeof(NiLinColorKey));

        NiLinColorKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_Color = kColor;

        uiNumKeys++;
        delete[] pkLinColorKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    else
    {
        return false;
    }
}
// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C2270 XB1.2.1 ? PC1.2 0x0095A2F0 PC1.1 0x006EC5C0 PC1.0 0x006EC7A0 XB1.0 ?.
NiAnimationKey* NiLinColorKey::CreateFromStream(NiStream& kStream, UInt32 uiNumKeys)
{
    NiLinColorKey* pkLinColorKeys = new NiLinColorKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkLinColorKeys[ui].LoadBinary(kStream);
    }
    return pkLinColorKeys;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLinColorKey::LoadBinary(NiStream& kStream)
{
    NiColorKey::LoadBinary(kStream);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BEFA0 XB1.2.1 0x8265F740 PC1.2 F0x0095D760 PC1.1 F0x006EF6C0 PC1.0 0x006EC840 XB1.0 ?.
void NiLinColorKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiLinColorKey* pkLinColorKeys = (NiLinColorKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkLinColorKeys[ui]);
    }
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLinColorKey::SaveBinary(NiStream& kStream, NiAnimationKey* pkKey)
{
    NiColorKey::SaveBinary(kStream, pkKey);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004BFB30 XB1.2.1 ? PC1.2 0x004BFA20 PC1.1 0x004B5E30 PC1.0 0x004B5F50 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x004BFBD0 XB1.2.1 ? PC1.2 0x004BFAC0 PC1.1 0x004B5F20 PC1.0 0x004B6040 XB1.0 ?.

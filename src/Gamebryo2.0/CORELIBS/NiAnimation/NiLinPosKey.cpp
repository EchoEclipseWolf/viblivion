// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLinPosKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLinPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C640 XB1.2.1 ? PC1.2 0x00BA7248 PC1.1 0x00B013A4 PC1.0 0x00AE7724 XB1.0 ? `NiLinPosKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BF880 XB1.2.1 0x8265F440 PC1.2 0x0095AC10 PC1.1 0x006ECEB0 PC1.0 0x006ED070 XB1.0 ?.
int NiLinPosKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(POSKEY, LINKEY, NiLinPosKey::CreateFromStream);
    SetSaveFunction(POSKEY, LINKEY, NiLinPosKey::SaveToStream);
    SetCopyFunction(POSKEY, LINKEY, NiLinPosKey::Copy);
    SetArrayFunction(POSKEY, LINKEY, NiLinPosKey::CreateArray);
    SetDeleteFunction(POSKEY, LINKEY, NiLinPosKey::DeleteArray);
    SetKeySize(POSKEY, LINKEY, sizeof(NiLinPosKey));
    RegisterSupportedFunctions(POSKEY, LINKEY);
    return 1;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF820 XB1.2.1 0x8265F390 PC1.2 0x0095ABB0 PC1.1 0x006ECE50 PC1.0 0x006ED010 XB1.0 ?.
void NiLinPosKey::RegisterSupportedFunctions(KeyContent eContent,
    KeyType eType)
{
    SetCurvatureFunction(eContent, eType, ComputeMaxCurvature);
    SetInterpFunction(eContent, eType, Interpolate);
    SetInterpD1Function(eContent, eType, InterpolateD1);
    SetInterpD2Function(eContent, eType, InterpolateD2);
    SetEqualFunction(eContent, eType, Equal);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInsertFunction(eContent, eType, Insert);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF3D0 XB1.2.1 ? PC1.2 0x0060CEF0 PC1.1 0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
float NiLinPosKey::ComputeMaxCurvature (NiAnimationKey*, unsigned int)
{
    // curvature for a line segment is identically zero
    return 0.0f;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C26E0 XB1.2.1 ? PC1.2 0x0095DA80 PC1.1 0x006EFB30 PC1.0 0x006ECC50 XB1.0 ?.
void NiLinPosKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiLinPosKey* pkNewPos = (NiLinPosKey*) pkNewKey;
    NiLinPosKey* pkOrigPos = (NiLinPosKey*) pkOrigKey;

    pkNewPos->m_fTime = pkOrigPos->m_fTime;
    pkNewPos->m_Pos = pkOrigPos->m_Pos;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF3E0 XB1.2.1 ? PC1.2 0x0095A840 PC1.1 0x006ECA90 PC1.0 0x006ECC80 XB1.0 ?.
void NiLinPosKey::Interpolate (float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1, void* pResult)
{
    NiPosKey* pPosKey0 = (NiPosKey*)pKey0;
    NiPosKey* pPosKey1 = (NiPosKey*)pKey1;

    // interpolate positions
    *(NiPoint3*)pResult = fTime*pPosKey1->GetPos() + 
        (1.0f-fTime)*pPosKey0->GetPos();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF480 XB1.2.1 ? PC1.2 0x0095A8E0 PC1.1 0x006ECB20 PC1.0 0x006ECD10 XB1.0 ?.
void NiLinPosKey::InterpolateD1 (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    NiPosKey* pPosKey0 = (NiPosKey*)pKey0;
    NiPosKey* pPosKey1 = (NiPosKey*)pKey1;

    // interpolate first derivative
    *(NiPoint3*)pResult = pPosKey1->GetPos() - pPosKey0->GetPos();
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006BF5A0 XB1.2.1 0x8265F238 PC1.2 0x0095A930 PC1.1 0x006ECC20 PC1.0 0x006ECDE0 XB1.0 ?.
bool NiLinPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiLinPosKey* pkLinPosKeys = (NiLinPosKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkLinPosKeys, uiNumKeys, uiInsertAt,
        sizeof(NiLinPosKey)))
    {
        NiLinPosKey* pkNewKeys = new NiLinPosKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiLinPosKey), pkLinPosKeys, uiInsertAt * sizeof(NiLinPosKey));
#else
        memcpy(pkNewKeys, pkLinPosKeys, uiInsertAt * sizeof(NiLinPosKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinPosKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkLinPosKeys[uiInsertAt],
                uiDestSize);
        }

        NiPoint3 kPt = NiPosKey::GenInterpDefault(fTime, pkLinPosKeys,
                LINKEY, uiNumKeys, sizeof(NiLinPosKey));

        NiLinPosKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_Pos = kPt;

        uiNumKeys++;
        delete[] pkLinPosKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiLinPosKey));
        return true;
    }
    else
    {
        return false;
    }
}

// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF730 XB1.2.1 0x8265F160 PC1.2 0x0095AAC0 PC1.1 0x006ECDB0 PC1.0 0x006ECF70 XB1.0 ?.
NiAnimationKey* NiLinPosKey::CreateFromStream (NiStream& stream, UInt32 uiNumKeys)
{
    NiLinPosKey* pkLinPosKeys = new NiLinPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkLinPosKeys[ui].LoadBinary(stream);
    }
    return pkLinPosKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLinPosKey::LoadBinary (NiStream& stream)
{
    NiPosKey::LoadBinary(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF7F0 XB1.2.1 0x8265F1F0 PC1.2 0x0095AB80 PC1.1 F0x006EFED0 PC1.0 F0x006F0090 XB1.0 ?.
void NiLinPosKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiLinPosKey* pkLinPosKeys = (NiLinPosKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkLinPosKeys[ui]);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLinPosKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiPosKey::SaveBinary(stream, pkKey);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BF4D0 XB1.2.1 ? PC1.2 F0x009569E0 PC1.1 F0x006E9030 PC1.0 F0x006E9190 XB1.0 ?.
NiAnimationKey* NiLinPosKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiLinPosKey[uiNumKeys];
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BF570 XB1.2.1 ? PC1.2 F0x0095DB30 PC1.1 0x006ECBF0 PC1.0 F0x006EFE30 XB1.0 ?.
void NiLinPosKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiLinPosKey* pkLinPosKeyArray = (NiLinPosKey*) pkKeyArray;
    delete[] pkLinPosKeyArray;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BBB80 XB1.2.1 ? PC1.2 0x00956ED0 PC1.1 F0x006EFC00 PC1.0 0x006E9610 XB1.0 ?.
void NiLinPosKey::InterpolateD2 (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    // interpolate second derivative
    *(NiPoint3*)pResult = NiPoint3::ZERO;
}

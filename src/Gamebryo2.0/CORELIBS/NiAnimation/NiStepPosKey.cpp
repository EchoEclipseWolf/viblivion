// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStepPosKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C920 XB1.2.1 ? PC1.2 0x00BA7528 PC1.1 0x00B01684 PC1.0 0x00AE7A04 XB1.0 ? `NiStepPosKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C2980 XB1.2.1 ? PC1.2 0x0095DD50 PC1.1 0x006EFF60 PC1.0 0x006F0120 XB1.0 ?.
int NiStepPosKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(POSKEY, STEPKEY, NiStepPosKey::CreateFromStream);
    SetSaveFunction(POSKEY, STEPKEY, NiStepPosKey::SaveToStream);
    SetCopyFunction(POSKEY, STEPKEY, NiStepPosKey::Copy);
    SetArrayFunction(POSKEY, STEPKEY, NiStepPosKey::CreateArray);
    SetDeleteFunction(POSKEY, STEPKEY, NiStepPosKey::DeleteArray);
    SetKeySize(POSKEY, STEPKEY, sizeof(NiStepPosKey));
    RegisterSupportedFunctions(POSKEY, STEPKEY);
    return 1;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C2920 XB1.2.1 ? PC1.2 0x0095DCF0 PC1.1 0x006EFF00 PC1.0 0x006F00C0 XB1.0 ?.
void NiStepPosKey::RegisterSupportedFunctions(KeyContent eContent,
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
// FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
float NiStepPosKey::ComputeMaxCurvature (NiAnimationKey*, UInt32)
{
    // curvature for a line segment is identically zero
    return 0.0f;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C2710 XB1.2.1 ? PC1.2 0x0095DAB0 PC1.1 0x006EFB60 PC1.0 0x006EFD10 XB1.0 ?.
void NiStepPosKey::Interpolate (float fTime, const NiAnimationKey* pkKey0,
    const NiAnimationKey* pkKey1, void* pvResult)
{
    NiPosKey* pkPosKey0 = (NiPosKey*)pkKey0;
    NiPosKey* pkPosKey1 = (NiPosKey*)pkKey1;
    if (fTime < 1.0f)
        *(NiPoint3*)pvResult = pkPosKey0->GetPos();
    else
        *(NiPoint3*)pvResult = pkPosKey1->GetPos();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C2740 XB1.2.1 ? PC1.2 0x0095DAE0 PC1.1 0x006EFBB0 PC1.0 0x006EFD60 XB1.0 ?.
void NiStepPosKey::InterpolateD1 (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    NiPosKey* pPosKey0 = (NiPosKey*)pKey0;
    NiPosKey* pPosKey1 = (NiPosKey*)pKey1;

    // interpolate first derivative
    *(NiPoint3*)pResult = pPosKey0->GetPos() - pPosKey1->GetPos();
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006C2790 XB1.2.1 ? PC1.2 0x0095DB60 PC1.1 0x006EFCA0 PC1.0 0x006EFE60 XB1.0 ?.
bool NiStepPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiStepPosKey* pkStepPosKeys = (NiStepPosKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkStepPosKeys, uiNumKeys, uiInsertAt,
        sizeof(NiStepPosKey)))
    {
        NiStepPosKey* pkNewKeys = new NiStepPosKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiStepPosKey), pkStepPosKeys, uiInsertAt * sizeof(NiStepPosKey));
#else
        memcpy(pkNewKeys, pkStepPosKeys, uiInsertAt * sizeof(NiStepPosKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiStepPosKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkStepPosKeys[uiInsertAt],
                uiDestSize);
        }

        NiPoint3 kPt = NiPosKey::GenInterpDefault(fTime, pkStepPosKeys,
                STEPKEY, uiNumKeys,sizeof(NiStepPosKey));

        NiStepPosKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_Pos = kPt;

        uiNumKeys++;
        delete[] pkStepPosKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys,sizeof(NiStepPosKey));
        return true;
    }
    else
    {
        return false;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C26E0 XB1.2.1 ? PC1.2 F0x0095DA80 PC1.1 F0x006EFB30 PC1.0 F0x006ECC50 XB1.0 ?.
void NiStepPosKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiStepPosKey* pkNewPos = (NiStepPosKey*) pkNewKey;
    NiStepPosKey* pkOrigPos = (NiStepPosKey*) pkOrigKey;

    pkNewPos->m_fTime = pkOrigPos->m_fTime;
    pkNewPos->m_Pos = pkOrigPos->m_Pos;
}

// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 F0x006BF730 XB1.2.1 ? PC1.2 F0x0095AAC0 PC1.1 F0x006ECDB0 PC1.0 F0x006ECF70 XB1.0 ?.
NiAnimationKey* NiStepPosKey::CreateFromStream (NiStream& stream,
    UInt32 uiNumKeys)
{
    NiStepPosKey* pkStepPosKeys = new NiStepPosKey[uiNumKeys];
    for (UInt32 ui = 0; ui < uiNumKeys; ui++)
    {
        pkStepPosKeys[ui].LoadBinary(stream);
    }
    return pkStepPosKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepPosKey::LoadBinary (NiStream& stream)
{
    NiPosKey::LoadBinary(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 F0x006BF7F0 XB1.2.1 ? PC1.2 F0x0095AB80 PC1.1 0x006EFED0 PC1.0 0x006F0090 XB1.0 ?.
void NiStepPosKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys,
    UInt32 uiNumKeys)
{
    NiStepPosKey* pkStepPosKeys = (NiStepPosKey*) pkKeys;

    for (UInt32 ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkStepPosKeys[ui]);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepPosKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiPosKey::SaveBinary(stream, pkKey);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BF4D0 XB1.2.1 ? PC1.2 F0x009569E0 PC1.1 F0x006E9030 PC1.0 F0x006E9190 XB1.0 ?.
NiAnimationKey* NiStepPosKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiStepPosKey[uiNumKeys];
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BF570 XB1.2.1 ? PC1.2 0x0095DB30 PC1.1 F0x006ECBF0 PC1.0 0x006EFE30 XB1.0 ?.
void NiStepPosKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiStepPosKey* pkStepPosKeyArray = (NiStepPosKey*) pkKeyArray;
    delete[] pkStepPosKeyArray;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BBB80 XB1.2.1 ? PC1.2 F0x00956ED0 PC1.1 0x006EFC00 PC1.0 F0x006E9610 XB1.0 ?.
void NiStepPosKey::InterpolateD2 (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    // interpolate second derivative
    *(NiPoint3*)pResult = NiPoint3::ZERO;
}

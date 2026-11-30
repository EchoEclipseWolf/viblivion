// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLinRotKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLinRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C69C XB1.2.1 ? PC1.2 0x00BA72A4 PC1.1 0x00B01400 PC1.0 0x00AE7780 XB1.0 ? `NiLinRotKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BFB20 XB1.2.1 ? PC1.2 0x0095B0A0 PC1.1 0x006ED250 PC1.0 0x006ED3D0 XB1.0 ?.
int NiLinRotKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(ROTKEY, LINKEY, NiLinRotKey::CreateFromStream);
    SetSaveFunction(ROTKEY, LINKEY, NiLinRotKey::SaveToStream);
    SetCopyFunction(ROTKEY, LINKEY, NiLinRotKey::Copy);
    SetArrayFunction(ROTKEY, LINKEY, NiLinRotKey::CreateArray);
    SetDeleteFunction(ROTKEY, LINKEY, NiLinRotKey::DeleteArray);
    SetKeySize(ROTKEY, LINKEY, sizeof(NiLinRotKey));
    RegisterSupportedFunctions(ROTKEY, LINKEY);
    return 1;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLinRotKey::RegisterSupportedFunctions(KeyContent eContent,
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

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF8E0 XB1.2.1 ? PC1.2 0x0095ACA0 PC1.1 0x006ECF10 PC1.0 0x006F0190 XB1.0 ?.
void NiLinRotKey::FillDerivedVals (NiAnimationKey* pkKeys, 
    UInt32 uiNumKeys, UInt8 ucSize)
{
    NiRotKey::FillDerivedVals(pkKeys,uiNumKeys,ucSize);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C2A10 XB1.2.1 ? PC1.2 0x0095AD30 PC1.1 0x006ECF60 PC1.0 0x006ED110 XB1.0 ?.
NiAnimationKey* NiLinRotKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiLinRotKey[uiNumKeys];
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF8F0 XB1.2.1 0x82661DB0 PC1.2 0x0095ACE0 PC1.1 0x006ECF20 PC1.0 0x006ED0D0 XB1.0 ?.
void NiLinRotKey::Interpolate (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    NiRotKey* pRotKey0 = (NiRotKey*)pKey0;
    NiRotKey* pRotKey1 = (NiRotKey*)pKey1;

    *(NiQuaternion*)pResult = NiQuaternion::Slerp(fTime,
        pRotKey0->GetQuaternion(), pRotKey1->GetQuaternion());
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006BF940 XB1.2.1 0x82661F30 PC1.2 0x0095AE00 PC1.1 0x006ED010 PC1.0 0x006ED190 XB1.0 ?.
bool NiLinRotKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiLinRotKey* pkLinRotKeys = (NiLinRotKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkLinRotKeys, uiNumKeys, uiInsertAt,
        sizeof(NiLinRotKey)))
    {
        NiLinRotKey* pkNewKeys = new NiLinRotKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiLinRotKey), pkLinRotKeys, uiInsertAt * sizeof(NiLinRotKey));
#else
        memcpy(pkNewKeys, pkLinRotKeys, uiInsertAt * sizeof(NiLinRotKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinRotKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkLinRotKeys[uiInsertAt], 
                uiDestSize);
        }

        NiQuaternion kQ = NiRotKey::GenInterpDefault(fTime, pkLinRotKeys,
            LINKEY, uiNumKeys, sizeof(NiLinRotKey));

        NiLinRotKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_quat = kQ;

        uiNumKeys++;
        delete[] pkLinRotKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiLinRotKey));
        return true;
    }
    else
    {
        return false;
    }
}

// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C2C60 XB1.2.1 ? PC1.2 0x0095AFB0 PC1.1 0x006ED1B0 PC1.0 0x006ED330 XB1.0 ?.
NiAnimationKey* NiLinRotKey::CreateFromStream (NiStream& stream, UInt32 uiNumKeys)
{
    NiLinRotKey* pkLinRotKeys = new NiLinRotKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkLinRotKeys[ui].LoadBinary(stream);
    }
    return pkLinRotKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLinRotKey::LoadBinary (NiStream& stream)
{
    NiRotKey::LoadBinary(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BFAF0 XB1.2.1 0x82661EE8 PC1.2 0x0095B070 PC1.1 F0x006F02F0 PC1.0 F0x006F0470 XB1.0 ?.
void NiLinRotKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiLinRotKey* pkLinRotKeys = (NiLinRotKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkLinRotKeys[ui]);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiLinRotKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiRotKey::SaveBinary(stream, pkKey);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C29E0 XB1.2.1 ? PC1.2 0x0095ACB0 PC1.1 F0x006EC300 PC1.0 F0x006EC4B0 XB1.0 ?.
void NiLinRotKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiLinRotKey* pkNewRot = (NiLinRotKey*) pkNewKey;
    NiLinRotKey* pkOrigRot = (NiLinRotKey*) pkOrigKey;

    pkNewRot->m_fTime = pkOrigRot->m_fTime;
    pkNewRot->m_quat = pkOrigRot->m_quat;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C20A0 XB1.2.1 ? PC1.2 0x0095ADD0 PC1.1 0x006ECFE0 PC1.0 F0x006EC5D0 XB1.0 ?.
void NiLinRotKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiLinRotKey* pkLinRotKeyArray = (NiLinRotKey*) pkKeyArray;
    delete[] pkLinRotKeyArray;
}

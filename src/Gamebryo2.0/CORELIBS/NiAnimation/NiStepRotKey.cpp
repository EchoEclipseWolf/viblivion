// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStepRotKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStepRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C97C XB1.2.1 ? PC1.2 0x00BA7584 PC1.1 0x00B016E0 PC1.0 0x00AE7A60 XB1.0 ? `NiStepRotKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C2D20 XB1.2.1 ? PC1.2 0x0095DF70 PC1.1 0x006F0320 PC1.0 0x006F04A0 XB1.0 ?.
int NiStepRotKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(ROTKEY, STEPKEY, NiStepRotKey::CreateFromStream);
    SetSaveFunction(ROTKEY, STEPKEY, NiStepRotKey::SaveToStream);
    SetCopyFunction(ROTKEY, STEPKEY, NiStepRotKey::Copy);
    SetArrayFunction(ROTKEY, STEPKEY, NiStepRotKey::CreateArray);
    SetDeleteFunction(ROTKEY, STEPKEY, NiStepRotKey::DeleteArray);
    SetKeySize(ROTKEY, STEPKEY, sizeof(NiStepRotKey));
    RegisterSupportedFunctions(ROTKEY, STEPKEY);
    return 1;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepRotKey::RegisterSupportedFunctions(KeyContent eContent,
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

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006C2AB0 XB1.2.1 ? PC1.2 0x0095DDC0 PC1.1 0x006F00A0 PC1.0 0x006F0220 XB1.0 ?.
bool NiStepRotKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiStepRotKey* pkStepRotKeys = (NiStepRotKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkStepRotKeys, uiNumKeys, uiInsertAt,
        sizeof(NiStepRotKey)))
    {
        NiStepRotKey* pkNewKeys = new NiStepRotKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiStepRotKey), pkStepRotKeys, uiInsertAt * sizeof(NiStepRotKey));
#else
        memcpy(pkNewKeys, pkStepRotKeys, uiInsertAt * sizeof(NiStepRotKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiStepRotKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkStepRotKeys[uiInsertAt],
                uiDestSize);
        }

        NiQuaternion kQ = NiRotKey::GenInterpDefault(fTime, pkStepRotKeys,
            STEPKEY, uiNumKeys, sizeof(NiStepRotKey));

        NiStepRotKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_quat = kQ;

        uiNumKeys++;
        delete[] pkStepRotKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiStepRotKey));
        return true;
    }
    else
    {
        return false;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BF8E0 XB1.2.1 ? PC1.2 F0x0095ACA0 PC1.1 F0x006ECF10 PC1.0 F0x006F0190 XB1.0 ?.
void NiStepRotKey::FillDerivedVals (NiAnimationKey* pkKeys, 
    UInt32 uiNumKeys, UInt8 ucSize)
{
    NiRotKey::FillDerivedVals(pkKeys,uiNumKeys,ucSize);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C2A10 XB1.2.1 ? PC1.2 F0x0095AD30 PC1.1 F0x006ECF60 PC1.0 F0x006ED110 XB1.0 ?.
NiAnimationKey* NiStepRotKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiStepRotKey[uiNumKeys];
}

// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 0x006C2C60 XB1.2.1 ? PC1.2 F0x0095AFB0 PC1.1 F0x006ED1B0 PC1.0 F0x006ED330 XB1.0 ?.
NiAnimationKey* NiStepRotKey::CreateFromStream (NiStream& stream,
    UInt32 uiNumKeys)
{
    NiStepRotKey* pkStepRotKeys = new NiStepRotKey[uiNumKeys];
    for (UInt32 ui = 0; ui < uiNumKeys; ui++)
    {
        pkStepRotKeys[ui].LoadBinary(stream);
    }
    return pkStepRotKeys;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepRotKey::LoadBinary (NiStream& stream)
{
    NiRotKey::LoadBinary(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 F0x006BFAF0 XB1.2.1 ? PC1.2 F0x0095B070 PC1.1 0x006F02F0 PC1.0 0x006F0470 XB1.0 ?.
void NiStepRotKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys,
    UInt32 uiNumKeys)
{
    NiStepRotKey* pkStepRotKeys = (NiStepRotKey*) pkKeys;

    for (UInt32 ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkStepRotKeys[ui]);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiStepRotKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiRotKey::SaveBinary(stream, pkKey);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C29E0 XB1.2.1 ? PC1.2 F0x0095ACB0 PC1.1 F0x006EC300 PC1.0 F0x006EC4B0 XB1.0 ?.
void NiStepRotKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiStepRotKey* pkNewRot = (NiStepRotKey*) pkNewKey;
    NiStepRotKey* pkOrigRot = (NiStepRotKey*) pkOrigKey;

    pkNewRot->m_fTime = pkOrigRot->m_fTime;
    pkNewRot->m_quat = pkOrigRot->m_quat;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C20A0 XB1.2.1 ? PC1.2 F0x0095ADD0 PC1.1 F0x006ECFE0 PC1.0 F0x006EC5D0 XB1.0 ?.
void NiStepRotKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiStepRotKey* pkStepRotKeyArray = (NiStepRotKey*) pkKeyArray;
    delete[] pkStepRotKeyArray;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C1FC0 XB1.2.1 ? PC1.2 F0x0095D4E0 PC1.1 F0x006EFFC0 PC1.0 F0x006EF570 XB1.0 ?.
void NiStepRotKey::Interpolate (float fTime, const NiAnimationKey* pkKey0,
    const NiAnimationKey* pkKey1, void* pvResult)
{
    NiRotKey* pkRotKey0 = (NiRotKey*)pkKey0;
    NiRotKey* pkRotKey1 = (NiRotKey*)pkKey1;
    if (fTime < 1.0f)
        *(NiQuaternion*)pvResult = pkRotKey0->GetQuaternion();
    else
        *(NiQuaternion*)pvResult = pkRotKey1->GetQuaternion();
}

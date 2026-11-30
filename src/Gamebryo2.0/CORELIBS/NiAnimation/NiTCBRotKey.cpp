// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTCBRotKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTCBRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C754 XB1.2.1 ? PC1.2 0x00BA735C PC1.1 0x00B014B8 PC1.0 0x00AE7838 XB1.0 ? `NiTCBRotKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C13B0 XB1.2.1 0x82661CD0 PC1.2 0x0095C8D0 PC1.1 0x006EE8D0 PC1.0 0x006EEA30 XB1.0 ?.
int NiTCBRotKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(ROTKEY, TCBKEY, NiTCBRotKey::CreateFromStream);
    SetSaveFunction(ROTKEY, TCBKEY, NiTCBRotKey::SaveToStream);
    SetCopyFunction(ROTKEY, TCBKEY, NiTCBRotKey::Copy);
    SetArrayFunction(ROTKEY, TCBKEY, NiTCBRotKey::CreateArray);
    SetDeleteFunction(ROTKEY, TCBKEY, NiTCBRotKey::DeleteArray);
    SetKeySize(ROTKEY, TCBKEY, sizeof(NiTCBRotKey));
    RegisterSupportedFunctions(ROTKEY, TCBKEY);
    return 1;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82661A38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiTCBRotKey::RegisterSupportedFunctions(KeyContent eContent,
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
// FUNCTION PC1.2.1 0x006C0B00 XB1.2.1 0x82661708 PC1.2 0x0095C050 PC1.1 0x006EE070 PC1.0 0x006EE200 XB1.0 ?.
bool NiTCBRotKey::Equal (const NiAnimationKey& key0, 
    const NiAnimationKey& key1)
{
    if ( !NiRotKey::Equal(key0,key1) )
        return false;

    const NiTCBRotKey& tcb0 = (const NiTCBRotKey&) key0;
    const NiTCBRotKey& tcb1 = (const NiTCBRotKey&) key1;

    return tcb0.m_fTension == tcb1.m_fTension &&
           tcb0.m_fContinuity == tcb1.m_fContinuity &&
           tcb0.m_fBias == tcb1.m_fBias &&
           tcb0.m_A == tcb1.m_A &&
           tcb0.m_B == tcb1.m_B;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0B80 XB1.2.1 ? PC1.2 0x0095C0D0 PC1.1 0x006EE0F0 PC1.0 0x006EE280 XB1.0 ?.
void NiTCBRotKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiTCBRotKey* pkNewTCB = (NiTCBRotKey*) pkNewKey;
    NiTCBRotKey* pkOrigTCB = (NiTCBRotKey*) pkOrigKey;

    pkNewTCB->m_fTime = pkOrigTCB->m_fTime;
    pkNewTCB->m_quat = pkOrigTCB->m_quat;
    pkNewTCB->m_fTension = pkOrigTCB->m_fTension;
    pkNewTCB->m_fContinuity = pkOrigTCB->m_fContinuity;
    pkNewTCB->m_fBias = pkOrigTCB->m_fBias;
    pkNewTCB->m_A = pkOrigTCB->m_A;
    pkNewTCB->m_B = pkOrigTCB->m_B;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0F40 XB1.2.1 0x826617C0 PC1.2 0x0095C490 PC1.1 0x006EE4A0 PC1.0 0x006EE630 XB1.0 ?.
NiAnimationKey* NiTCBRotKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiTCBRotKey[uiNumKeys];
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0BF0 XB1.2.1 0x826613F0 PC1.2 0x0095C140 PC1.1 0x006EE170 PC1.0 0x006EE300 XB1.0 ?.
void NiTCBRotKey::Interpolate (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    NiTCBRotKey* pTCB0 = (NiTCBRotKey*) pKey0;
    NiTCBRotKey* pTCB1 = (NiTCBRotKey*) pKey1;

    *(NiQuaternion*)pResult = NiQuaternion::Squad(fTime,pTCB0->m_quat,
        pTCB0->m_A,pTCB1->m_B,pTCB1->m_quat);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0C40 XB1.2.1 0x82661450 PC1.2 0x0095C190 PC1.1 0x006EE1C0 PC1.0 0x006EE350 XB1.0 ?.
void NiTCBRotKey::CalculateDVals (const NiTCBRotKey* pPrev, 
    const NiTCBRotKey* pNext)
{
    // Build logs and angles between prev, this, and next quats
    NiQuaternion logPrev =
        NiQuaternion::Log(NiQuaternion::UnitInverse(pPrev->m_quat)*m_quat);
    NiQuaternion logNext =
        NiQuaternion::Log(NiQuaternion::UnitInverse(m_quat)*pNext->m_quat);

    // Build multipliers 
    float fInv = 1.0f/(pNext->m_fTime - pPrev->m_fTime);
    float mt = 1.0f - m_fTension;
    float mc = 1.0f - m_fContinuity;
    float pc = 1.0f + m_fContinuity;
    float mb = 1.0f - m_fBias;
    float pb = 1.0f + m_fBias;
    float adjVal = (m_fTime - pPrev->m_fTime)*fInv;
    float d0 = adjVal * mt * pc * pb;
    float d1 = adjVal * mt * mc * mb;

    // Build outgoing tangent
    NiQuaternion Tout = d1 * logNext + d0 * logPrev;

    // Set A
    m_A = m_quat * NiQuaternion::Exp(0.5f * (Tout - logNext));

    // Adjust multipliers
    adjVal = (pNext->m_fTime - m_fTime)*fInv;
    d0 = adjVal * mt * mc * pb;
    d1 = adjVal * mt * pc * mb;

    // Build incoming tangent 
    NiQuaternion Tin = d1 * logNext + d0 * logPrev;

    // Set B
    m_B = m_quat * NiQuaternion::Exp(0.5f * (logPrev - Tin));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0EC0 XB1.2.1 0x82661680 PC1.2 0x0095C410 PC1.1 0x006EE420 PC1.0 0x006EE5B0 XB1.0 ?.
void NiTCBRotKey::FillDerivedVals (NiAnimationKey* pkKeys, UInt32 uiNumKeys, UInt8 ucSize)
{
    if ( uiNumKeys >= 2 )
    {
        // consecutive quaternions are set to have an acute angle
        NiRotKey::FillDerivedVals(pkKeys, uiNumKeys, ucSize);

        // calculate the derived A & B quaternion values
        NiTCBRotKey* pkTCBRotKeys = (NiTCBRotKey*) pkKeys;

        pkTCBRotKeys[0].CalculateDVals(&pkTCBRotKeys[0], &pkTCBRotKeys[1]);

        unsigned int uiNumKeysM1 = uiNumKeys-1;
        for (unsigned int uiI = 1; uiI < uiNumKeysM1; uiI++)
        {
            pkTCBRotKeys[uiI].CalculateDVals(&pkTCBRotKeys[uiI-1],
                &pkTCBRotKeys[uiI+1]);
        }

        pkTCBRotKeys[uiNumKeysM1].CalculateDVals(&pkTCBRotKeys[uiNumKeys-2],
            &pkTCBRotKeys[uiNumKeysM1]);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006C1010 XB1.2.1 0x82661870 PC1.2 0x0095C530 PC1.1 0x006EE550 PC1.0 0x006EE6B0 XB1.0 ?.
bool NiTCBRotKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiTCBRotKey* pkTCBRotKeys = (NiTCBRotKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkTCBRotKeys, uiNumKeys, uiInsertAt,
        sizeof(NiTCBRotKey)))
    {
        NiTCBRotKey* pkNewKeys = new NiTCBRotKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiTCBRotKey), pkTCBRotKeys, uiInsertAt * sizeof(NiTCBRotKey));
#else
        memcpy(pkNewKeys, pkTCBRotKeys, uiInsertAt * sizeof(NiTCBRotKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiTCBRotKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkTCBRotKeys[uiInsertAt], 
                uiDestSize);
        }

        NiQuaternion kQ = NiRotKey::GenInterpDefault(fTime, pkTCBRotKeys,
            TCBKEY, uiNumKeys, sizeof(NiTCBRotKey));

        // Default Tension = 0, Continuity = 0, Bias = 0.
        NiTCBRotKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_quat = kQ;
        pkNewKey->m_fTension = 0.0f;
        pkNewKey->m_fContinuity = 0.0f;
        pkNewKey->m_fBias = 0.0f;

        uiNumKeys++;
        delete[] pkTCBRotKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiTCBRotKey));
        return true;
    }
    else
    {
        return false;
    }
}

// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C12C0 XB1.2.1 0x82661AD0 PC1.2 0x0095C7E0 PC1.1 0x006EE800 PC1.0 0x006EE960 XB1.0 ?.
NiAnimationKey* NiTCBRotKey::CreateFromStream (NiStream& stream, UInt32 uiNumKeys)
{
    NiTCBRotKey* pkTCBRotKeys = new NiTCBRotKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkTCBRotKeys[ui].LoadBinary(stream);
    }
    return pkTCBRotKeys;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C11C0 XB1.2.1 ? PC1.2 0x0095C6E0 PC1.1 0x006EE700 PC1.0 0x006EE860 XB1.0 ?.
void NiTCBRotKey::LoadBinary (NiStream& stream)
{
    NiRotKey::LoadBinary(stream);

    NiStreamLoadBinary(stream,m_fTension);
    NiStreamLoadBinary(stream,m_fContinuity);
    NiStreamLoadBinary(stream,m_fBias);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1380 XB1.2.1 0x82661C18 PC1.2 0x0095C8A0 PC1.1 0x006EE8A0 PC1.0 0x006EEA00 XB1.0 ?.
void NiTCBRotKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiTCBRotKey* pkTCBRotKeys = (NiTCBRotKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkTCBRotKeys[ui]);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1240 XB1.2.1 ? PC1.2 0x0095C760 PC1.1 0x006EE780 PC1.0 0x006EE8E0 XB1.0 ?.
void NiTCBRotKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiRotKey::SaveBinary(stream, pkKey);

    NiTCBRotKey* pkTCBKey = (NiTCBRotKey*) pkKey;
    NiStreamSaveBinary(stream, pkTCBKey->m_fTension);
    NiStreamSaveBinary(stream, pkTCBKey->m_fContinuity);
    NiStreamSaveBinary(stream, pkTCBKey->m_fBias);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0FE0 XB1.2.1 ? PC1.2 F0x00957CF0 PC1.1 0x006EE520 PC1.0 F0x006EA2C0 XB1.0 ?.
void NiTCBRotKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiTCBRotKey* pkTCBRotKeyArray = (NiTCBRotKey*) pkKeyArray;
    delete[] pkTCBRotKeyArray;
}

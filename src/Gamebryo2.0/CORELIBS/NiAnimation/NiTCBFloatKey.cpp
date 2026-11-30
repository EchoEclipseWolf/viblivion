// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTCBFloatKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpScalar.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTCBFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C7B0 XB1.2.1 ? PC1.2 0x00BA73B8 PC1.1 0x00B01514 PC1.0 0x00AE7894 XB1.0 ? `NiTCBFloatKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C1BC0 XB1.2.1 ? PC1.2 0x0095D0E0 PC1.1 0x006EEFC0 PC1.0 0x006EF120 XB1.0 ?.
int NiTCBFloatKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(FLOATKEY, TCBKEY, NiTCBFloatKey::CreateFromStream);
    SetSaveFunction(FLOATKEY, TCBKEY, NiTCBFloatKey::SaveToStream);
    SetCopyFunction(FLOATKEY, TCBKEY, NiTCBFloatKey::Copy);
    SetArrayFunction(FLOATKEY, TCBKEY, NiTCBFloatKey::CreateArray);
    SetDeleteFunction(FLOATKEY, TCBKEY, NiTCBFloatKey::DeleteArray);
    SetKeySize(FLOATKEY, TCBKEY, sizeof(NiTCBFloatKey));
    RegisterSupportedFunctions(FLOATKEY, TCBKEY);
    return 1;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiTCBFloatKey::RegisterSupportedFunctions(KeyContent eContent,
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
// FUNCTION PC1.2.1 0x006C1440 XB1.2.1 0x82662A38 PC1.2 0x0095C960 PC1.1 0x006EE960 PC1.0 0x006EEAC0 XB1.0 ?.
bool NiTCBFloatKey::Equal (const NiAnimationKey& key0,
    const NiAnimationKey& key1)
{
    if ( !NiFloatKey::Equal(key0,key1) )
        return false;

    const NiTCBFloatKey& tcb0 = (const NiTCBFloatKey&) key0;
    const NiTCBFloatKey& tcb1 = (const NiTCBFloatKey&) key1;

    return tcb0.m_fTension == tcb1.m_fTension &&
           tcb0.m_fContinuity == tcb1.m_fContinuity &&
           tcb0.m_fBias == tcb1.m_fBias &&
           tcb0.m_fDS == tcb1.m_fDS &&
           tcb0.m_fDD == tcb1.m_fDD;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C14C0 XB1.2.1 ? PC1.2 0x0095C9E0 PC1.1 0x006EE9E0 PC1.0 0x006EEB40 XB1.0 ?.
void NiTCBFloatKey::Interpolate (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    const NiTCBFloatKey* pTcb0 = (const NiTCBFloatKey*) pKey0;
    const NiTCBFloatKey* pTcb1 = (const NiTCBFloatKey*) pKey1;

    // interpolate between this key and pQ
    *(float*)pResult = NiInterpScalar::TCB(fTime,pTcb0->GetValue(),
        pTcb0->m_fDD,pTcb1->GetValue(),pTcb1->m_fDS);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1510 XB1.2.1 ? PC1.2 0x0095CA30 PC1.1 0x006EEA20 PC1.0 0x006EEB80 XB1.0 ?.
void NiTCBFloatKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiTCBFloatKey* pkNewTCB = (NiTCBFloatKey*) pkNewKey;
    NiTCBFloatKey* pkOrigTCB = (NiTCBFloatKey*) pkOrigKey;

    pkNewTCB->m_fTime = pkOrigTCB->m_fTime;
    pkNewTCB->m_fValue = pkOrigTCB->m_fValue;
    pkNewTCB->m_fTension = pkOrigTCB->m_fTension;
    pkNewTCB->m_fContinuity = pkOrigTCB->m_fContinuity;
    pkNewTCB->m_fBias = pkOrigTCB->m_fBias;
    pkNewTCB->m_fDS = pkOrigTCB->m_fDS;
    pkNewTCB->m_fDD = pkOrigTCB->m_fDD;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1740 XB1.2.1 ? PC1.2 0x0095CC60 PC1.1 0x006EEBB0 PC1.0 0x006EED10 XB1.0 ?.
NiAnimationKey* NiTCBFloatKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiTCBFloatKey[uiNumKeys];
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C17E0 XB1.2.1 ? PC1.2 0x0095CD00 PC1.1 0x006EEC30 PC1.0 0x006EED90 XB1.0 ?.
void NiTCBFloatKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiTCBFloatKey* pkTCBFloatKeyArray = (NiTCBFloatKey*) pkKeyArray;
    delete[] pkTCBFloatKeyArray;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1550 XB1.2.1 ? PC1.2 0x0095CA70 PC1.1 0x006EEA60 PC1.0 0x006EEBC0 XB1.0 ?.
void NiTCBFloatKey::CalculateDVals (NiTCBFloatKey& result, float fValSub1,
    float fValPlus1, float fPreLen, float fNextLen)
{
    float diff1 = result.GetValue() - fValSub1;
    float diff2 = fValPlus1 - result.GetValue();

    float opc = 1.0f + result.GetContinuity();
    float omc = 1.0f - result.GetContinuity();
    float opb = 1.0f + result.GetBias();
    float omb = 1.0f - result.GetBias();
    float homt = 0.5f*(1.0f-result.GetTension());
    float homtopc = homt*opc;
    float homtomc = homt*omc;

    result.m_fDS = (homtomc*opb)*diff1 + (homtopc*omb)*diff2;
    result.m_fDD = (homtopc*opb)*diff1 + (homtomc*omb)*diff2;

    // These adjustments compensate for varying numbers of "inbetweens" 
    // that will be calculated between keys.  They are approximate. 
    // See Kochanek, D. H. U., Bartels, R. "Interpolating Splines with 
    // Local Tension, Continuity, and Bias Control", SIGGRAPH 1984.
    // The code here is an interpretation for time-based 
    // animations based on their discussion of adjustments for 
    // parameter step size.  The length of the segment between keys
    // is used to calculate the adjustment.

    float fInv = 2.0f/(fPreLen + fNextLen);
    result.m_fDS *= fPreLen*fInv;
    result.m_fDD *= fNextLen*fInv;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1650 XB1.2.1 ? PC1.2 0x0095CB70 PC1.1 0x006EEB00 PC1.0 0x006EEC60 XB1.0 ?.
void NiTCBFloatKey::FillDerivedVals (NiAnimationKey* pkKeys, UInt32 uiNumKeys, UInt8 ucSize)
{
    NiTCBFloatKey* pkTCBFloatKeys = (NiTCBFloatKey*) pkKeys;

    if ( uiNumKeys >= 2 )
    {
        // Extend the previous value a magnitude equivalent to the
        // difference between the first and second values.
        NiTCBFloatKey::CalculateDVals(pkTCBFloatKeys[0],
            (pkTCBFloatKeys[0].m_fValue * 2.0f) - pkTCBFloatKeys[1].m_fValue,
            pkTCBFloatKeys[1].m_fValue, 1, 1);

        unsigned int uiNumKeysM1 = uiNumKeys - 1;
        for (unsigned int uiI = 1; uiI < uiNumKeysM1; uiI++)
        {
            NiTCBFloatKey::CalculateDVals(pkTCBFloatKeys[uiI],
                pkTCBFloatKeys[uiI-1].m_fValue, 
                pkTCBFloatKeys[uiI+1].m_fValue,
                pkTCBFloatKeys[uiI].m_fTime - pkTCBFloatKeys[uiI-1].m_fTime,
                pkTCBFloatKeys[uiI+1].m_fTime - pkTCBFloatKeys[uiI].m_fTime);
        }

        // Extend the next value an amount equivalent to the
        // difference between the last and second.
        unsigned int uiNumKeysM2 = uiNumKeys - 2;
        NiTCBFloatKey::CalculateDVals(pkTCBFloatKeys[uiNumKeysM1],
            pkTCBFloatKeys[uiNumKeysM2].m_fValue,
            2.0f * pkTCBFloatKeys[uiNumKeysM1].m_fValue -
            pkTCBFloatKeys[uiNumKeysM2].m_fValue, 1, 1);
    }
}
// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006C1810 XB1.2.1 0x82663088 PC1.2 0x0095CD30 PC1.1 0x006EEC60 PC1.0 0x006EEDC0 XB1.0 ?.
bool NiTCBFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiTCBFloatKey* pkTCBFloatKeys = (NiTCBFloatKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkTCBFloatKeys, uiNumKeys, uiInsertAt,
        sizeof(NiTCBFloatKey)))
    {
        NiTCBFloatKey* pkNewKeys = new NiTCBFloatKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiTCBFloatKey), pkTCBFloatKeys, uiInsertAt * sizeof(NiTCBFloatKey));
#else
        memcpy(pkNewKeys, pkTCBFloatKeys, uiInsertAt * sizeof(NiTCBFloatKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiTCBFloatKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkTCBFloatKeys[uiInsertAt],
                uiDestSize);
        }

        float f = NiFloatKey::GenInterpDefault(fTime, pkTCBFloatKeys,
            TCBKEY, uiNumKeys,sizeof(NiTCBFloatKey));

        // Default Tension = 0, Continuity = 0, Bias = 0.
        NiTCBFloatKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_fValue = f;
        pkNewKey->m_fTension = 0.0f;
        pkNewKey->m_fContinuity = 0.0f;
        pkNewKey->m_fBias = 0.0f;

        uiNumKeys++;
        delete[] pkTCBFloatKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiTCBFloatKey));
        return true;
    }
    else
    {
        return false;
    }
}
// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1AD0 XB1.2.1 ? PC1.2 0x0095CFF0 PC1.1 0x006EEEF0 PC1.0 0x006EF050 XB1.0 ?.
NiAnimationKey* NiTCBFloatKey::CreateFromStream (NiStream& stream, UInt32 uiNumKeys)
{
    NiTCBFloatKey* pkTCBFloatKeys = new NiTCBFloatKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkTCBFloatKeys[ui].LoadBinary(stream);
    }
    return pkTCBFloatKeys;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C19D0 XB1.2.1 0x82663280 PC1.2 0x0095CEF0 PC1.1 0x006EEDF0 PC1.0 0x006EEF50 XB1.0 ?.
void NiTCBFloatKey::LoadBinary (NiStream& stream)
{
    NiFloatKey::LoadBinary(stream);

    NiStreamLoadBinary(stream,m_fTension);
    NiStreamLoadBinary(stream,m_fContinuity);
    NiStreamLoadBinary(stream,m_fBias);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1B90 XB1.2.1 ? PC1.2 0x0095D0B0 PC1.1 0x006EEF90 PC1.0 0x006EF0F0 XB1.0 ?.
void NiTCBFloatKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiTCBFloatKey* pkTCBFloatKeys = (NiTCBFloatKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkTCBFloatKeys[ui]);
    }
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1A50 XB1.2.1 0x82663380 PC1.2 0x0095CF70 PC1.1 0x006EEE70 PC1.0 0x006EEFD0 XB1.0 ?.
void NiTCBFloatKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiFloatKey::SaveBinary(stream,pkKey);

    NiTCBFloatKey* pkTCBKey = (NiTCBFloatKey*) pkKey;
    NiStreamSaveBinary(stream, pkTCBKey->m_fTension);
    NiStreamSaveBinary(stream, pkTCBKey->m_fContinuity);
    NiStreamSaveBinary(stream, pkTCBKey->m_fBias);
}

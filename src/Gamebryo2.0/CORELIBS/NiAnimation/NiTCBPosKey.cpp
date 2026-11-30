// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTCBPosKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTCBPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C6F8 XB1.2.1 ? PC1.2 0x00BA7300 PC1.1 0x00B0145C PC1.0 0x00AE77DC XB1.0 ? `NiTCBPosKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006C0A70 XB1.2.1 0x82661288 PC1.2 0x0095BFF0 PC1.1 0x006EE010 PC1.0 0x006EE190 XB1.0 ?.
int NiTCBPosKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(POSKEY, TCBKEY, NiTCBPosKey::CreateFromStream);
    SetSaveFunction(POSKEY, TCBKEY, NiTCBPosKey::SaveToStream);
    SetCopyFunction(POSKEY, TCBKEY, NiTCBPosKey::Copy);
    SetArrayFunction(POSKEY, TCBKEY, NiTCBPosKey::CreateArray);
    SetDeleteFunction(POSKEY, TCBKEY, NiTCBPosKey::DeleteArray);
    SetKeySize(POSKEY, TCBKEY, sizeof(NiTCBPosKey));
    RegisterSupportedFunctions(POSKEY, TCBKEY);
    return 1;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0820 XB1.2.1 ? PC1.2 0x0095BDA0 PC1.1 0x006EDDE0 PC1.0 0x006EDF60 XB1.0 ?.
void NiTCBPosKey::RegisterSupportedFunctions(KeyContent eContent,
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
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BFBB0 XB1.2.1 ? PC1.2 0x0095B130 PC1.1 0x006ED2E0 PC1.0 0x006ED460 XB1.0 ?.
bool NiTCBPosKey::Equal (const NiAnimationKey& key0, 
    const NiAnimationKey& key1)
{
    if ( !NiPosKey::Equal(key0, key1) )
        return false;

    const NiTCBPosKey& tcb0 = (const NiTCBPosKey&) key0;
    const NiTCBPosKey& tcb1 = (const NiTCBPosKey&) key1;

    return tcb0.m_fTension == tcb1.m_fTension &&
           tcb0.m_fContinuity == tcb1.m_fContinuity &&
           tcb0.m_fBias == tcb1.m_fBias &&
           tcb0.m_DS == tcb1.m_DS &&
           tcb0.m_DD == tcb1.m_DD &&
           tcb0.m_A == tcb1.m_A &&
           tcb0.m_B == tcb1.m_B;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BFC50 XB1.2.1 ? PC1.2 0x0095B1D0 PC1.1 0x006ED380 PC1.0 0x006ED500 XB1.0 ?.
void NiTCBPosKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiTCBPosKey* pkNewTCB = (NiTCBPosKey*) pkNewKey;
    NiTCBPosKey* pkOrigTCB = (NiTCBPosKey*) pkOrigKey;

    pkNewTCB->m_fTime = pkOrigTCB->m_fTime;
    pkNewTCB->m_Pos = pkOrigTCB->m_Pos;
    pkNewTCB->m_fTension = pkOrigTCB->m_fTension;
    pkNewTCB->m_fContinuity = pkOrigTCB->m_fContinuity;
    pkNewTCB->m_fBias = pkOrigTCB->m_fBias;
    pkNewTCB->m_DS = pkOrigTCB->m_DS;
    pkNewTCB->m_DD = pkOrigTCB->m_DD;
    pkNewTCB->m_A = pkOrigTCB->m_A;
    pkNewTCB->m_B = pkOrigTCB->m_B;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C05B0 XB1.2.1 ? PC1.2 0x0095BB30 PC1.1 0x006EDB80 PC1.0 0x006EDD00 XB1.0 ?.
NiAnimationKey* NiTCBPosKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiTCBPosKey[uiNumKeys];
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0650 XB1.2.1 ? PC1.2 0x0095BBD0 PC1.1 0x006EDC00 PC1.0 0x006EDD80 XB1.0 ?.
void NiTCBPosKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiTCBPosKey* pkTCBPosKeyArray = (NiTCBPosKey*) pkKeyArray;
    delete[] pkTCBPosKeyArray;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BFCD0 XB1.2.1 ? PC1.2 0x0095B250 PC1.1 0x006ED420 PC1.0 0x006ED5A0 XB1.0 ?.
void NiTCBPosKey::Interpolate (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    NiTCBPosKey* pTCBKey0 = (NiTCBPosKey*) pKey0;

    // interpolate position
    *(NiPoint3*)pResult = pTCBKey0->m_Pos + (pTCBKey0->m_DD + 
        (pTCBKey0->m_A + pTCBKey0->m_B*fTime)*fTime)*fTime;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BFDB0 XB1.2.1 ? PC1.2 0x0095B330 PC1.1 0x006ED4E0 PC1.0 0x006ED660 XB1.0 ?.
void NiTCBPosKey::InterpolateD1 (float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1, void* pResult)
{
    NiTCBPosKey* pTCBKey0 = (NiTCBPosKey*) pKey0;

    // interpolate first derivative
    *(NiPoint3*)pResult = pTCBKey0->m_DD + (2.0f*pTCBKey0->m_A +
        pTCBKey0->m_B*(3.0f*fTime))*fTime;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BFE90 XB1.2.1 ? PC1.2 0x0095B410 PC1.1 0x006ED580 PC1.0 0x006ED700 XB1.0 ?.
void NiTCBPosKey::InterpolateD2 (float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1, void* pResult)
{
    NiTCBPosKey* pTCBKey0 = (NiTCBPosKey*) pKey0;

    // interpolate second derivative
    *(NiPoint3*)pResult = 2.0f*pTCBKey0->m_A + pTCBKey0->m_B*(6.0f*fTime);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BFF30 XB1.2.1 0x826608C0 PC1.2 0x0095B4B0 PC1.1 0x006ED600 PC1.0 0x006ED780 XB1.0 ?.
void NiTCBPosKey::CalculateDVals (const NiPoint3& ptSub1, 
    const NiPoint3& ptPlus1, float fPreLen, float fNextLen)
{
    NiPoint3 diff1 = m_Pos - ptSub1;
    NiPoint3 diff2 = ptPlus1 - m_Pos;

    float opc = 1.0f + m_fContinuity;
    float omc = 1.0f - m_fContinuity;
    float opb = 1.0f + m_fBias;
    float omb = 1.0f - m_fBias;
    float homt = 0.5f*(1.0f-m_fTension);
    float homtopc = homt*opc;
    float homtomc = homt*omc;

    m_DS = (homtomc*opb)*diff1 + (homtopc*omb)*diff2;
    m_DD = (homtopc*opb)*diff1 + (homtomc*omb)*diff2;

    // These adjustments compensate for varying numbers of "inbetweens" 
    // that will be calculated between keys.  They are approximate. 
    // See Kochanek, D. H. U., Bartels, R. "Interpolating Splines with 
    // Local Tension, Continuity, and Bias Control", SIGGRAPH 1984.
    // The code here is an interpretation for time-based 
    // animations based on their discussion of adjustments for 
    // parameter step size.  The length of the segment between keys
    // is used to calculate the adjustment.

    float fInv = 2.0f/(fPreLen + fNextLen);
    m_DS *= fPreLen*fInv;
    m_DD *= fNextLen*fInv;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0170 XB1.2.1 0x82660A68 PC1.2 0x0095B6F0 PC1.1 0x006ED7C0 PC1.0 0x006ED940 XB1.0 ?.
void NiTCBPosKey::FillDerivedVals (NiAnimationKey* pkKeys, UInt32 uiNumKeys, UInt8 ucSize)
{
    NiTCBPosKey* pkTCBPosKeys = (NiTCBPosKey*) pkKeys;

    unsigned int uiNumKeysM1 = uiNumKeys - 1;
    unsigned int i;

    if ( uiNumKeys >= 2 )
    {
        // Extend the previous point a distance equivalent to the difference
        // between the first and second points on the line between the two.
        pkTCBPosKeys[0].CalculateDVals(2 * pkTCBPosKeys[0].m_Pos
            - pkTCBPosKeys[1].m_Pos, pkTCBPosKeys[1].m_Pos, 1, 1);
       
        for (i = 1; i < uiNumKeysM1; i++)
        {
            NiTCBPosKey* pkTCBM = &pkTCBPosKeys[i-1];
            NiTCBPosKey* pkTCBZ = &pkTCBPosKeys[i];
            NiTCBPosKey* pkTCBP = &pkTCBPosKeys[i+1];

            pkTCBZ->CalculateDVals(pkTCBM->m_Pos, pkTCBP->m_Pos,
                pkTCBZ->m_fTime - pkTCBM->m_fTime,
                pkTCBP->m_fTime - pkTCBZ->m_fTime);
        }

        // Extend the next point a distance equivalent to the
        // difference between the last and second to last points 
        // on the line between the two.
        unsigned int uiNumKeysM2 = uiNumKeys - 2;
        pkTCBPosKeys[uiNumKeysM1].CalculateDVals(
            pkTCBPosKeys[uiNumKeysM2].m_Pos,
            2.0f * pkTCBPosKeys[uiNumKeysM1].m_Pos -
            pkTCBPosKeys[uiNumKeysM2].m_Pos, 1, 1);
    }

    for (i = 0; i < uiNumKeysM1; i++)
    {
        NiTCBPosKey* pTCB0 = &pkTCBPosKeys[i];
        NiTCBPosKey* pTCB1 = &pkTCBPosKeys[i+1];

        // A = 3(P1 - P0) - (D1 + 2D0)
        pTCB0->m_A = 3.0f*(pTCB1->m_Pos - pTCB0->m_Pos)
            - (pTCB1->m_DS + 2.0f*pTCB0->m_DD);

        // B = (D0 + D1) - 2(P1 - P0)
        pTCB0->m_B = pTCB0->m_DD + pTCB1->m_DS
            - 2.0f*(pTCB1->m_Pos - pTCB0->m_Pos);
    }
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0430 XB1.2.1 0x82660D18 PC1.2 0x0095B9B0 PC1.1 0x006ED9F0 PC1.0 0x006EDB70 XB1.0 ?.
float NiTCBPosKey::ComputeMaxCurvature (NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiTCBPosKey* pkTCBPosKeys = (NiTCBPosKey*) pkKeys;

    float fMaxCurvature = 0.0f;

    for (unsigned int uiI = 0; uiI < uiNumKeys-1; uiI++)
    {
        NiTCBPosKey* pTCB0 = &pkTCBPosKeys[uiI];
        NiTCBPosKey* pTCB1 = &pkTCBPosKeys[uiI+1];

        for (int uiJ = 0; uiJ <= ms_iSampleSize; uiJ++)
        {
            float fTime = uiJ*GetMaxCurvatureSampleDelta();
            NiPoint3 d1, d2;
            InterpolateD1(fTime,pTCB0,pTCB1,&d1);
            InterpolateD2(fTime,pTCB0,pTCB1,&d2);
            float fCurvature = d1.Cross(d2).Length()/d1.SqrLength();
            if ( fCurvature > fMaxCurvature )
                fMaxCurvature = fCurvature;
        }
    }

    return fMaxCurvature;
}
// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006C0680 XB1.2.1 0x82660EA8 PC1.2 0x0095BC00 PC1.1 0x006EDC30 PC1.0 0x006EDDB0 XB1.0 ?.
bool NiTCBPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiTCBPosKey* pkTCBPosKeys = (NiTCBPosKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkTCBPosKeys, uiNumKeys, uiInsertAt,
        sizeof(NiTCBPosKey)))
    {
        NiTCBPosKey* pkNewKeys = new NiTCBPosKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiTCBPosKey), pkTCBPosKeys, uiInsertAt * sizeof(NiTCBPosKey));
#else
        memcpy(pkNewKeys, pkTCBPosKeys, uiInsertAt * sizeof(NiTCBPosKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiTCBPosKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkTCBPosKeys[uiInsertAt], 
                uiDestSize);
        }

        NiPoint3 kPt = NiPosKey::GenInterpDefault(fTime, pkTCBPosKeys,
            TCBKEY, uiNumKeys,sizeof(NiTCBPosKey));

        // Default Tension = 0, Continuity = 0, Bias = 0.
        NiTCBPosKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_Pos = kPt;
        pkNewKey->m_fTension = 0.0f;
        pkNewKey->m_fContinuity = 0.0f;
        pkNewKey->m_fBias = 0.0f;

        uiNumKeys++;
        delete[] pkTCBPosKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys,sizeof(NiTCBPosKey));
        return true;
    }
    else
    {
        return false;
    }
}
// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0980 XB1.2.1 ? PC1.2 0x0095BF00 PC1.1 0x006EDF40 PC1.0 0x006EE0C0 XB1.0 ?.
NiAnimationKey* NiTCBPosKey::CreateFromStream (NiStream& stream, UInt32 uiNumKeys)
{
    NiTCBPosKey* pkTCBPosKeys = new NiTCBPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkTCBPosKeys[ui].LoadBinary(stream);
    }
    return pkTCBPosKeys;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0880 XB1.2.1 0x826610D0 PC1.2 0x0095BE00 PC1.1 0x006EDE40 PC1.0 0x006EDFC0 XB1.0 ?.
void NiTCBPosKey::LoadBinary (NiStream& stream)
{
    NiPosKey::LoadBinary(stream);

    NiStreamLoadBinary(stream,m_fTension);
    NiStreamLoadBinary(stream,m_fContinuity);
    NiStreamLoadBinary(stream,m_fBias);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0A40 XB1.2.1 ? PC1.2 0x0095BFC0 PC1.1 0x006EDFE0 PC1.0 0x006EE160 XB1.0 ?.
void NiTCBPosKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiTCBPosKey* pkTCBPosKeys = (NiTCBPosKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkTCBPosKeys[ui]);
    }
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C0900 XB1.2.1 0x826611D0 PC1.2 0x0095BE80 PC1.1 0x006EDEC0 PC1.0 0x006EE040 XB1.0 ?.
void NiTCBPosKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiPosKey::SaveBinary(stream, pkKey);

    NiTCBPosKey* pkTCBKey = (NiTCBPosKey*) pkKey;
    NiStreamSaveBinary(stream, pkTCBKey->m_fTension);
    NiStreamSaveBinary(stream, pkTCBKey->m_fContinuity);
    NiStreamSaveBinary(stream, pkTCBKey->m_fBias);
}

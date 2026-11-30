// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBezPosKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBezPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpScalar.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C344 XB1.2.1 ? PC1.2 0x00BA6F4C PC1.1 0x00B010A4 PC1.0 0x00AE7424 XB1.0 ? `NiBezPosKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BCF10 XB1.2.1 ? PC1.2 0x00958290 PC1.1 0x006EA670 PC1.0 0x006EA820 XB1.0 ?.
int NiBezPosKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(POSKEY, BEZKEY, NiBezPosKey::CreateFromStream);
    SetSaveFunction(POSKEY, BEZKEY, NiBezPosKey::SaveToStream);
    SetCopyFunction(POSKEY, BEZKEY, NiBezPosKey::Copy);
    SetArrayFunction(POSKEY, BEZKEY, NiBezPosKey::CreateArray);
    SetDeleteFunction(POSKEY, BEZKEY, NiBezPosKey::DeleteArray);
    SetKeySize(POSKEY, BEZKEY, sizeof(NiBezPosKey));
    RegisterSupportedFunctions(POSKEY, BEZKEY);
    return 1;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BCEB0 XB1.2.1 ? PC1.2 0x00958230 PC1.1 0x006EA610 PC1.0 0x006EA7C0 XB1.0 ?.
void NiBezPosKey::RegisterSupportedFunctions(KeyContent eContent,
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
// FUNCTION PC1.2.1 0x006BC2C0 XB1.2.1 ? PC1.2 0x00957610 PC1.1 0x006E9B30 PC1.0 0x006E9CB0 XB1.0 ?.
bool NiBezPosKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if ( !NiPosKey::Equal(key0,key1) )
        return false;

    const NiBezPosKey& bez0 = (const NiBezPosKey&) key0;
    const NiBezPosKey& bez1 = (const NiBezPosKey&) key1;

    return bez0.m_InTan == bez1.m_InTan &&
           bez0.m_OutTan == bez1.m_OutTan;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BC330 XB1.2.1 ? PC1.2 0x00957680 PC1.1 0x006E9BA0 PC1.0 0x006E9D20 XB1.0 ?.
void NiBezPosKey::Copy(NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiBezPosKey* pkNewBez = (NiBezPosKey*) pkNewKey;
    NiBezPosKey* pkOrigBez = (NiBezPosKey*) pkOrigKey;

    pkNewBez->m_fTime = pkOrigBez->m_fTime;
    pkNewBez->m_Pos = pkOrigBez->m_Pos;
    pkNewBez->m_InTan = pkOrigBez->m_InTan;
    pkNewBez->m_OutTan = pkOrigBez->m_OutTan;
    pkNewBez->m_A = pkOrigBez->m_A;
    pkNewBez->m_B = pkOrigBez->m_B;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BC900 XB1.2.1 ? PC1.2 0x00957C50 PC1.1 0x006EA0C0 PC1.0 0x006EA240 XB1.0 ?.
NiAnimationKey* NiBezPosKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiBezPosKey[uiNumKeys];
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C0FE0 XB1.2.1 ? PC1.2 0x00957CF0 PC1.1 F0x006EE520 PC1.0 0x006EA2C0 XB1.0 ?.
void NiBezPosKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiBezPosKey* pkBezPosKeyArray = (NiBezPosKey*) pkKeyArray;
    delete[] pkBezPosKeyArray;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BC3A0 XB1.2.1 ? PC1.2 0x009576F0 PC1.1 0x006E9C20 PC1.0 0x006E9DA0 XB1.0 ?.
void NiBezPosKey::Interpolate(float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    NiBezPosKey* pBezKey0 = (NiBezPosKey*) pKey0;

    // interpolate function
    *(NiPoint3*)pResult = pBezKey0->GetPos() + (pBezKey0->m_OutTan + 
        (pBezKey0->m_A + pBezKey0->m_B*fTime)*fTime)*fTime;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BC480 XB1.2.1 ? PC1.2 0x009577D0 PC1.1 0x006E9CE0 PC1.0 0x006E9E60 XB1.0 ?.
void NiBezPosKey::InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1, void* pResult)
{
    NiBezPosKey* pBezKey0 = (NiBezPosKey*) pKey0;

    // interpolate first derivative
    *(NiPoint3*)pResult = pBezKey0->m_OutTan + (2.0f*pBezKey0->m_A +
        pBezKey0->m_B*(3.0f*fTime))*fTime;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BC560 XB1.2.1 ? PC1.2 0x009578B0 PC1.1 0x006E9D80 PC1.0 0x006E9F00 XB1.0 ?.
void NiBezPosKey::InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1, void* pResult)
{
    NiBezPosKey* pBezKey0 = (NiBezPosKey*) pKey0;

    // interpolate second derivative
    *(NiPoint3*)pResult = 2.0f*pBezKey0->m_A + pBezKey0->m_B*(6.0f*fTime);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BC600 XB1.2.1 ? PC1.2 0x00957950 PC1.1 0x006E9E00 PC1.0 0x006E9F80 XB1.0 ?.
void NiBezPosKey::FillDerivedVals(NiAnimationKey* pkKeys, UInt32 uiNumKeys, UInt8 ucSize)
{
    NiBezPosKey* pkBezPosKeys = (NiBezPosKey*) pkKeys;

    for (unsigned int uiI = 0; uiI < uiNumKeys-1; uiI++)
    {
        NiBezPosKey* pBez0 = &pkBezPosKeys[uiI];
        NiBezPosKey* pBez1 = &pkBezPosKeys[uiI+1];

        // A = 3(X1 - X0) - (T1 + 2T0)
        pBez0->m_A = 3*(pBez1->m_Pos - pBez0->m_Pos)
            - (pBez1->m_InTan + 2*pBez0->m_OutTan);

        // B = (T0 + T1) - 2(X1 - X0)
        pBez0->m_B = pBez0->m_OutTan + pBez1->m_InTan
            - 2*(pBez1->m_Pos - pBez0->m_Pos);
    }
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BC780 XB1.2.1 ? PC1.2 0x00957AD0 PC1.1 0x006E9F30 PC1.0 0x006EA0B0 XB1.0 ?.
float NiBezPosKey::ComputeMaxCurvature(NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiBezPosKey* pkBezPosKeys = (NiBezPosKey*) pkKeys;

    float fMaxCurvature = 0.0f;
    for (unsigned int uiI = 0; uiI < uiNumKeys-1; uiI++)
    {
        NiBezPosKey* pBez0 = &pkBezPosKeys[uiI];
        NiBezPosKey* pBez1 = &pkBezPosKeys[uiI+1];

        for (int uiJ = 0; uiJ <= ms_iSampleSize; uiJ++)
        {
            float fTime = uiJ*GetMaxCurvatureSampleDelta();
            NiPoint3 d1,d2;
            InterpolateD1(fTime,pBez0,pBez1,&d1);
            InterpolateD2(fTime,pBez0,pBez1,&d2);
            float fCurvature = d1.Cross(d2).Length()/d1.SqrLength();
            if ( fCurvature > fMaxCurvature )
                fMaxCurvature = fCurvature;
        }
    }

    return fMaxCurvature;
}
// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x006BC9A0 XB1.2.1 0x82664D20 PC1.2 0x00957D20 PC1.1 0x006EA140 PC1.0 0x006EA2F0 XB1.0 ?.
bool NiBezPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiBezPosKey* pkBezPosKeys = (NiBezPosKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkBezPosKeys, uiNumKeys, uiInsertAt,
        sizeof(NiBezPosKey)))
    {
        NiBezPosKey* pkNewKeys = new NiBezPosKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiBezPosKey), pkBezPosKeys,
            uiInsertAt * sizeof(NiBezPosKey));
#else
        memcpy(pkNewKeys, pkBezPosKeys, uiInsertAt * sizeof(NiBezPosKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiBezPosKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkBezPosKeys[uiInsertAt], 
                uiDestSize);
        }

        NiPoint3 kPt = NiPosKey::GenInterpDefault(fTime, pkBezPosKeys,
                BEZKEY, uiNumKeys, sizeof(NiBezPosKey));

        NiBezPosKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_Pos = kPt;
        pkNewKey->m_InTan = NiPoint3::ZERO;
        pkNewKey->m_OutTan = NiPoint3::ZERO;

        // adjust tangents of new key and adjacent keys

        // Check if inserting at head or tail of array
        // If so, tangents are zero.
        if((uiInsertAt != 0) && (uiInsertAt != uiNumKeys))
        {
            // otherwise we're inserting in the middle of the list and need
            // to set the tangents.

            // Get the Keys and their values
            NiBezPosKey* pkLastKey = &pkNewKeys[uiInsertAt - 1];
            NiPoint3 kLastValue = pkLastKey->GetPos();
            float fLastTime = pkLastKey->GetTime();
            NiPoint3 kLastOut = pkLastKey->GetOutTan();
    
            NiPoint3 kCurrentValue = pkNewKey->GetPos();
            float fCurrentTime = pkNewKey->GetTime();    
            NiPoint3 kCurrentIn, kCurrentOut;
    
            NiBezPosKey* pkNextKey = &pkNewKeys[uiInsertAt + 1];
            NiPoint3 kNextValue = pkNextKey->GetPos();
            float fNextTime = pkNextKey->GetTime();
            NiPoint3 kNextIn = pkNextKey->GetInTan();
    
            // Handle the middle of the list
            NiInterpScalar::AdjustBezier( kLastValue.x, fLastTime,
                kLastOut.x, kNextValue.x, fNextTime, kNextIn.x,
                fCurrentTime, kCurrentValue.x, kCurrentIn.x, 
                kCurrentOut.x);
            NiInterpScalar::AdjustBezier( kLastValue.y, fLastTime,
                kLastOut.y, kNextValue.y, fNextTime, kNextIn.y,
                fCurrentTime, kCurrentValue.y, kCurrentIn.y, 
                kCurrentOut.y);
            NiInterpScalar::AdjustBezier( kLastValue.z, fLastTime,
                kLastOut.z, kNextValue.z, fNextTime, kNextIn.z,
                fCurrentTime, kCurrentValue.z, kCurrentIn.z, 
                kCurrentOut.z);
        
            // Update the tangents
            pkLastKey->SetOutTan(kLastOut);
    
            pkNewKey->SetInTan(kCurrentIn);
            pkNewKey->SetOutTan(kCurrentOut);
    
            pkNextKey->SetInTan(kNextIn);
        }

        uiNumKeys++;
        delete[] pkBezPosKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiBezPosKey));
        return true;
    }
    else
    {
        return false;
    }
}
// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BCDA0 XB1.2.1 ? PC1.2 0x00958120 PC1.1 0x006EA520 PC1.0 0x006EA6D0 XB1.0 ?.
NiAnimationKey* NiBezPosKey::CreateFromStream(NiStream& stream, UInt32 uiNumKeys)
{
    NiBezPosKey* pkBezPosKeys = new NiBezPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkBezPosKeys[ui].LoadBinary(stream);
    }
    return pkBezPosKeys;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBezPosKey::LoadBinary(NiStream& stream)
{
    NiPosKey::LoadBinary(stream);

    m_InTan.LoadBinary(stream);
    m_OutTan.LoadBinary(stream);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BCE70 XB1.2.1 0x82664CC0 PC1.2 0x009581F0 PC1.1 0x006EA5D0 PC1.0 0x006EA780 XB1.0 ?.
void NiBezPosKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiBezPosKey* pkBezPosKeys = (NiBezPosKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkBezPosKeys[ui]);
    }
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBezPosKey::SaveBinary(NiStream& stream, NiAnimationKey* pkKey)
{
    NiPosKey::SaveBinary(stream, pkKey);

    NiBezPosKey* pkBezKey = (NiBezPosKey*) pkKey;

    pkBezKey->m_InTan.SaveBinary(stream);
    pkBezKey->m_OutTan.SaveBinary(stream);
}

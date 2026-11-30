// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <math.h>

int NiPosKey::ms_iSampleSize = 20;
float NiPosKey::ms_fSampleDelta = 1.0f / ms_iSampleSize;
NiPoint3 NiPosKey::ms_kDefault = NiPoint3::ZERO;

// GLOBAL PC1.2.1 0x00B3C2D8 XB1.2.1 ? PC1.2 0x00BA6EE0 PC1.1 0x00B01038 PC1.0 0x00AE73B8 XB1.0 ? `NiPosKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BC260 XB1.2.1 0x8265D3E8 PC1.2 0x009575B0 PC1.1 0x006E9AD0 PC1.0 0x006E9C50 XB1.0 ?.
int NiPosKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(POSKEY, NOINTERP, NiPosKey::CreateFromStream);
    SetSaveFunction(POSKEY, NOINTERP, NiPosKey::SaveToStream);
    SetCopyFunction(POSKEY, NOINTERP, NiPosKey::Copy);
    SetArrayFunction(POSKEY, NOINTERP, NiPosKey::CreateArray);
    SetDeleteFunction(POSKEY, NOINTERP, NiPosKey::DeleteArray);
    SetKeySize(POSKEY, NOINTERP, sizeof(NiPosKey));
    RegisterSupportedFunctions(POSKEY, NOINTERP);
    return 1;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BC200 XB1.2.1 0x8265D340 PC1.2 0x00957550 PC1.1 0x006E9A70 PC1.0 0x006E9BF0 XB1.0 ?.
void NiPosKey::RegisterSupportedFunctions(KeyContent eContent, KeyType eType)
{
    SetCurvatureFunction(eContent, eType, ComputeMaxCurvature);
    SetInterpFunction(eContent, eType, Interpolate);
    SetInterpD1Function(eContent, eType, InterpolateD1);
    SetInterpD2Function(eContent, eType, InterpolateD2);
    SetEqualFunction(eContent, eType, Equal);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInsertFunction(eContent, eType, NULL);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006BBBA0 XB1.2.1 0x8265CD78 PC1.2 0x00956EF0 PC1.1 0x006E94B0 PC1.0 0x006E9630 XB1.0 ?.
NiPoint3 NiPosKey::GenInterp(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize)
{
    assert(uiNumKeys != 0);
    if (uiNumKeys == 1 || fTime == -NI_INFINITY)
        return pkKeys->GetKeyAt(0, ucSize)->GetPos();

    unsigned int uiNumKeysM1 = uiNumKeys - 1;
    unsigned int uiLastIdxCopy = uiLastIdx;
    float fLastTime = pkKeys->GetKeyAt(uiLastIdxCopy, ucSize)->GetTime();
    if (fTime < fLastTime)
    {
        uiLastIdxCopy = 0;
        fLastTime = pkKeys->GetKeyAt(0, ucSize)->GetTime();
    }

    unsigned int uiNextIdx;
    float fNextTime;
    for (uiNextIdx = uiLastIdxCopy + 1; uiNextIdx <= uiNumKeysM1; uiNextIdx++)
    {
        fNextTime = pkKeys->GetKeyAt(uiNextIdx, ucSize)->GetTime();
        if ( fTime <= fNextTime )
            break;

        uiLastIdxCopy++;
        fLastTime = fNextTime;
    }

    assert(uiNextIdx < uiNumKeys);

    // interpolate the keys, requires that the time is normalized to [0,1]
    float fNormTime = (fTime - fLastTime)/(fNextTime - fLastTime);
    NiPosKey::InterpFunction interp = NiPosKey::GetInterpFunction(eType);
    assert( interp );
    NiPoint3 kResult;
    interp(fNormTime, pkKeys->GetKeyAt(uiLastIdxCopy, ucSize),
        pkKeys->GetKeyAt(uiNextIdx, ucSize), &kResult);
    uiLastIdx = uiLastIdxCopy;
    return kResult;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BBDC0 XB1.2.1 0x8265CF68 PC1.2 0x00957110 PC1.1 0x006E96B0 PC1.0 0x006E9830 XB1.0 ?.
NiPoint3 NiPosKey::GenInterpDefault(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys)
    {
        // GenInterp no longer handles out-of-range times
        if (fTime < pkKeys->GetKeyAt(0, ucSize)->GetTime())
            return pkKeys->GetKeyAt(0, ucSize)->GetPos();
        else if (fTime > pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetTime())
            return pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetPos();
        else
        {
            unsigned int uiLastIdx = 0;
            return NiPosKey::GenInterp(fTime, pkKeys, eType, uiNumKeys,
                uiLastIdx, ucSize);
        }
    }
    else
    {
        return ms_kDefault;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BBE80 XB1.2.1 0x8265D030 PC1.2 0x009571D0 PC1.1 0x006E9780 PC1.0 0x006E9900 XB1.0 ?.
bool NiPosKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if ( !NiAnimationKey::Equal(key0,key1) )
        return false;
    const NiPosKey& pos0 = (const NiPosKey&)key0;
    const NiPosKey& pos1 = (const NiPosKey&)key1;
    return pos0.m_Pos == pos1.m_Pos;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BBEE0 XB1.2.1 0x8265D0B8 PC1.2 0x00957230 PC1.1 0x006E97E0 PC1.0 0x006E9960 XB1.0 ?.
void NiPosKey::CoordinateFrame(float fTime, NiPosKey* pKey0, NiPosKey* pKey1, NiPosKey::KeyType eType, NiPoint3& tangent, NiPoint3& normal, NiPoint3& binormal, float& curvature)
{
    InterpFunction d1Func = NiPosKey::GetInterpD1Function(eType);
    InterpFunction d2Func = NiPosKey::GetInterpD2Function(eType);

    NiPoint3 d1, d2;
    d1Func(fTime,pKey0,pKey1,&d1);  // assert: d1 is not zero
    d2Func(fTime,pKey0,pKey1,&d2);

    // compute unit-length tangent vector
    float fLengthSqr = d1.SqrLength();
    float fLength = NiSqrt(fLengthSqr);
    float fInvLength = 1.0f/fLength;
    tangent = fInvLength*d1;

    // NOTE.  Let L = Length(d1).  Curvature is K = Length(Cross(d1,d2))/L^3.
    // The pseudo-curvature K*L is a dimensionless quantity (invariant to
    // changes in units of measurements) and is used to decide how to compute

    NiPoint3 cross = d1.Cross(d2);
    curvature = cross.Length()*fInvLength*fInvLength;

    const float epsilon = 1e-06f;
    if ( NiAbs(curvature) > epsilon )
    {
        normal = fLengthSqr*d2 - d1.Dot(d2)*d1;
    }
    else
    {
        curvature = 0.0f;
        if ( NiAbs(tangent.x) > epsilon || NiAbs(tangent.y) > epsilon )
        {
            normal.x = tangent.y;
            normal.y = -tangent.x;
            normal.z = 0;
        }
        else
        {
            normal.z = tangent.y;
            normal.y = -tangent.z;
            normal.x = 0;
        }
    }
    normal.Unitize();

    // compute unit-length binormal (TxN is already unit length)
    binormal = tangent.Cross(normal);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiAnimationKey* NiPosKey::CreateFromStream(NiStream&, UInt32)
{
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BC1C0 XB1.2.1 0x8265CCE8 PC1.2 0x00957510 PC1.1 0x006E9A30 PC1.0 0x006E9BB0 XB1.0 ?.
void NiPosKey::LoadBinary(NiStream& stream)
{
    NiAnimationKey::LoadBinary(stream);
    m_Pos.LoadBinary(stream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPosKey::SaveToStream(NiStream&, NiAnimationKey*, UInt32)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BC1E0 XB1.2.1 0x8265CD30 PC1.2 0x00957530 PC1.1 0x006E9A50 PC1.0 0x006E9BD0 XB1.0 ?.
void NiPosKey::SaveBinary(NiStream& stream, NiAnimationKey* pkKey)
{
    NiAnimationKey::SaveBinary(stream, pkKey);

    NiPosKey* pkPos = (NiPosKey*) pkKey;
    pkPos->m_Pos.SaveBinary(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BBB80 XB1.2.1 ? PC1.2 F0x00956ED0 PC1.1 F0x006EFC00 PC1.0 F0x006E9610 XB1.0 ?.
void NiPosKey::Interpolate(float, const NiAnimationKey*, const NiAnimationKey*, void* pResult)
{
    // This routine should never be called.
    assert( false );
    *(NiPoint3*)pResult = NiPoint3::ZERO;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
float NiPosKey::ComputeMaxCurvature (NiAnimationKey*, unsigned int)
{
    // This routine should never be called.
    assert( false );
    return 0.0f;
}


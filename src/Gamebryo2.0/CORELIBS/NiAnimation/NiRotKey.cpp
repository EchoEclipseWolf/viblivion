// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A00920 XB1.2.1 ? PC1.2 0x00A0D220 PC1.1 0x009D9F50 PC1.0 0x009C8900 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C3A4 XB1.2.1 ? PC1.2 0x00BA6FAC PC1.1 0x00B01104 PC1.0 0x00AE7484 XB1.0 ?. Name src: OR PDB
NiQuaternion NiRotKey::ms_kDefault = NiQuaternion::IDENTITY;

// GLOBAL PC1.2.1 0x00B3C3A0 XB1.2.1 ? PC1.2 0x00BA6FA8 PC1.1 0x00B01100 PC1.0 0x00AE7480 XB1.0 ? `NiRotKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BD550 XB1.2.1 ? PC1.2 0x00958930 PC1.1 0x006EAC70 PC1.0 0x006EAE50 XB1.0 ?.
int NiRotKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(ROTKEY, NOINTERP, NiRotKey::CreateFromStream);
    SetSaveFunction(ROTKEY, NOINTERP, NiRotKey::SaveToStream);
    SetCopyFunction(ROTKEY, NOINTERP, NiRotKey::Copy);
    SetArrayFunction(ROTKEY, NOINTERP, NiRotKey::CreateArray);
    SetDeleteFunction(ROTKEY, NOINTERP, NiRotKey::DeleteArray);
    SetKeySize(ROTKEY, NOINTERP, sizeof(NiRotKey));
    RegisterSupportedFunctions(ROTKEY, NOINTERP);
    return 1;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiRotKey::RegisterSupportedFunctions(KeyContent content, KeyType type)
{
    SetCurvatureFunction(content, type, 0);
    SetInterpFunction(content, type, Interpolate);
    SetInterpD1Function(content, type, 0);
    SetInterpD2Function(content, type, 0);
    SetEqualFunction(content, type, Equal);
    SetFillDerivedValsFunction(content, type, FillDerivedVals);
    SetInsertFunction(content, type, 0);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006BCF70 XB1.2.1 0x8265E0C0 PC1.2 0x00958340 PC1.1 0x006EA6D0 PC1.0 0x006EA880 XB1.0 ?.
NiQuaternion NiRotKey::GenInterp(float fTime, NiRotKey* pkKeys, KeyType eType, UInt32 uiNumKeys, UInt32& uiLastIdx, UInt8 ucSize)
{
    assert(uiNumKeys != 0);
    if (uiNumKeys == 1 || fTime == -NI_INFINITY)
    {
        if (eType != EULERKEY)
            return pkKeys->GetKeyAt(0, ucSize)->GetQuaternion();
    }

    // If rotation keys are specified as Euler angles then execution is
    // directed to another routine due to the special requirements in
    // handling Euler angles.
    if ( eType == EULERKEY )
    {
        NiRotKey::InterpFunction eulerInterp = NiRotKey::GetInterpFunction(eType);
        NiQuaternion kQuat;
        eulerInterp(fTime, pkKeys->GetKeyAt(0, ucSize), 0, &kQuat);
        return kQuat;
    }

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
    NiRotKey::InterpFunction interp = NiRotKey::GetInterpFunction(eType);
    NiQuaternion kResult;
    interp(fNormTime, pkKeys->GetKeyAt(uiLastIdxCopy, ucSize),
        pkKeys->GetKeyAt(uiNextIdx, ucSize), &kResult);
    uiLastIdx = uiLastIdxCopy;
    return kResult;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiRotKey::).
// FUNCTION PC1.2.1 0x006BD1F0 XB1.2.1 0x8265E328 PC1.2 0x009585C0 PC1.1 0x006EA930 PC1.0 0x006EAAE0 XB1.0 ?.
NiQuaternion NiRotKey::GenInterpDefault(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys)
    {
        // GenInterp no longer handles out-of-range times
        if (fTime < pkKeys->GetKeyAt(0, ucSize)->GetTime())
            return pkKeys->GetKeyAt(0, ucSize)->GetQuaternion();
        else if (fTime > pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetTime())
            return pkKeys->GetKeyAt(uiNumKeys-1, ucSize)->GetQuaternion();
        else
        {
            unsigned int uiLastIdx = 0;
            return NiRotKey::GenInterp(fTime, pkKeys, eType, uiNumKeys,
                uiLastIdx, ucSize);
        }
    }
    else
    {
        return NiRotKey::ms_kDefault;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BD2D0 XB1.2.1 0x8265DFC0 PC1.2 0x009586A0 PC1.1 0x006EAA10 PC1.0 0x006EABC0 XB1.0 ?.
void NiRotKey::Interpolate(float, const NiAnimationKey*, const NiAnimationKey*, void* pResult)
{
    // This routine should never be called.
    assert( false );
    *(NiQuaternion*)pResult = NiQuaternion(1.0f,0.0f,0.0f,0.0f);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006BE360 XB1.2.1 ? PC1.2 0x009586E0 PC1.1 F0x006EB9E0 PC1.0 0x006EAC00 XB1.0 ?.
bool NiRotKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;
    const NiRotKey& rot0 = (const NiRotKey&)key0;
    const NiRotKey& rot1 = (const NiRotKey&)key1;
    return rot0.m_quat == rot1.m_quat;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BD310 XB1.2.1 0x8265E4D8 PC1.2 0x00958710 PC1.1 0x006EAA50 PC1.0 0x006EAC30 XB1.0 ?.
void NiRotKey::FillDerivedVals(NiAnimationKey* pkKeys, UInt32 uiNumKeys, UInt8 ucSize)
{
    // Eliminate any non-acute angles between successive quaternions.  This
    // is done to prevent potential discontinuities that are the result of
    // invalid intermediate value quaternions.
    unsigned int i;
    for (i = 0; i < uiNumKeys-1; i++)
    {
        NiRotKey* pkKey0 = (NiRotKey*) pkKeys->GetKeyAt(i, ucSize);
        NiRotKey* pkKey1 = (NiRotKey*) pkKeys->GetKeyAt(i+1, ucSize);
        if ( NiQuaternion::Dot(pkKey0->m_quat, pkKey1->m_quat) < 0.0f )
            pkKey1->m_quat = -pkKey1->m_quat;
    }

    // Clamp identity quaternions so that |w| <= 1 (avoids problems with
    // call to acos in SlerpExtraSpins).
    for (i = 0; i < uiNumKeys; i++)
    {
        NiRotKey* pkKey = (NiRotKey*) pkKeys->GetKeyAt(i, ucSize);
        float fW = pkKey->m_quat.GetW();
        if ( fW < -1.0f )
            pkKey->m_quat.SetW(-1.0f);
        else if ( fW > 1.0f )
            pkKey->m_quat.SetW(1.0f);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiAnimationKey* NiRotKey::CreateFromStream(NiStream&, UInt32)
{
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BD510 XB1.2.1 0x82665200 PC1.2 F0x00959710 PC1.1 F0x006EBA10 PC1.0 F0x006EBBE0 XB1.0 ?.
void NiRotKey::LoadBinary(NiStream& stream)
{
    NiAnimationKey::LoadBinary(stream);
    m_quat.LoadBinary(stream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiRotKey::SaveToStream(NiStream&, NiAnimationKey*, UInt32)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BD530 XB1.2.1 0x8265E028 PC1.2 0x00958910 PC1.1 0x006EAC50 PC1.0 0x006EAE30 XB1.0 ?.
void NiRotKey::SaveBinary(NiStream& stream, NiAnimationKey* pkKey)
{
    NiAnimationKey::SaveBinary(stream, pkKey);

    NiRotKey* pkRot = (NiRotKey*) pkKey;
    pkRot->m_quat.SaveBinary(stream);
}

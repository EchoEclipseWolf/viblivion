// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBezRotKey.cpp).

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBezRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B3C40C XB1.2.1 ? PC1.2 0x00BA7014 PC1.1 0x00B0116C PC1.0 0x00AE74EC XB1.0 ? `NiBezRotKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BDB00 XB1.2.1 0x82662968 PC1.2 0x00958EE0 PC1.1 0x006EB220 PC1.0 0x006EB3F0 XB1.0 ?.
int NiBezRotKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(ROTKEY, BEZKEY, NiBezRotKey::CreateFromStream);
    SetSaveFunction(ROTKEY, BEZKEY, NiBezRotKey::SaveToStream);
    SetCopyFunction(ROTKEY, BEZKEY, NiBezRotKey::Copy);
    SetArrayFunction(ROTKEY, BEZKEY, NiBezRotKey::CreateArray);
    SetDeleteFunction(ROTKEY, BEZKEY, NiBezRotKey::DeleteArray);
    SetKeySize(ROTKEY, BEZKEY, sizeof(NiBezRotKey));
    RegisterSupportedFunctions(ROTKEY, BEZKEY);
    return 1;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x826628D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiBezRotKey::RegisterSupportedFunctions(KeyContent eContent,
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
// FUNCTION PC1.2.1 0x006BD5E0 XB1.2.1 ? PC1.2 0x009589C0 PC1.1 0x006EAD20 PC1.0 0x006EAF00 XB1.0 ?.
bool NiBezRotKey::Equal (const NiAnimationKey& key0, 
    const NiAnimationKey& key1)
{
    if ( !NiRotKey::Equal(key0,key1) )
        return false;

    const NiBezRotKey& bez0 = (const NiBezRotKey&) key0;
    const NiBezRotKey& bez1 = (const NiBezRotKey&) key1;

    return bez0.m_IntQuat == bez1.m_IntQuat;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BD610 XB1.2.1 ? PC1.2 0x009589F0 PC1.1 0x006EAD50 PC1.0 0x006EAF30 XB1.0 ?.
void NiBezRotKey::Copy (NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiBezRotKey* pkNewBez = (NiBezRotKey*) pkNewKey;
    NiBezRotKey* pkOrigBez = (NiBezRotKey*) pkOrigKey;

    pkNewBez->m_fTime = pkOrigBez->m_fTime;
    pkNewBez->m_quat = pkOrigBez->m_quat;
    pkNewBez->m_IntQuat = pkOrigBez->m_IntQuat;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BD790 XB1.2.1 0x82662538 PC1.2 0x00958B70 PC1.1 0x006EAEF0 PC1.0 0x006EB0C0 XB1.0 ?.
NiAnimationKey* NiBezRotKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiBezRotKey[uiNumKeys];
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BD830 XB1.2.1 ? PC1.2 0x00958C10 PC1.1 0x006EAF70 PC1.0 0x006EB140 XB1.0 ?.
void NiBezRotKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiBezRotKey* pkBezRotKeyArray = (NiBezRotKey*) pkKeyArray;
    delete[] pkBezRotKeyArray;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BD660 XB1.2.1 0x826622E0 PC1.2 0x00958A40 PC1.1 0x006EADA0 PC1.0 0x006EAF80 XB1.0 ?.
void NiBezRotKey::Interpolate (float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    NiBezRotKey* pBez0 = (NiBezRotKey*) pKey0;
    NiBezRotKey* pBez1 = (NiBezRotKey*) pKey1;

    *(NiQuaternion*)pResult = NiQuaternion::Squad(fTime,pBez0->m_quat,
        pBez0->m_IntQuat,pBez1->m_IntQuat,pBez1->m_quat);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BD6B0 XB1.2.1 0x82662340 PC1.2 0x00958A90 PC1.1 0x006EADF0 PC1.0 0x006EAFD0 XB1.0 ?.
void NiBezRotKey::FillDerivedVals (NiAnimationKey* pkKeys, UInt32 uiNumKeys, UInt8 ucSize)
{
    if ( uiNumKeys >= 2 )
    {
        // consecutive quaternions are set to have an acute angle
        NiRotKey::FillDerivedVals(pkKeys, uiNumKeys, ucSize);

        // calculate the intermediate quaternions and angles
        NiBezRotKey* pkBezRotKeys = (NiBezRotKey*) pkKeys;

        pkBezRotKeys[0].m_IntQuat = NiQuaternion::Intermediate(
            pkBezRotKeys[0].m_quat, pkBezRotKeys[0].m_quat,
            pkBezRotKeys[1].m_quat);

        unsigned int uiNumKeysM1 = uiNumKeys - 1;
        for (unsigned int uiI = 1; uiI < uiNumKeysM1; uiI++)
        {
            pkBezRotKeys[uiI].m_IntQuat = NiQuaternion::Intermediate(
                pkBezRotKeys[uiI-1].m_quat, pkBezRotKeys[uiI].m_quat,
                pkBezRotKeys[uiI+1].m_quat);
        }

        pkBezRotKeys[uiNumKeysM1].m_IntQuat = NiQuaternion::Intermediate(
            pkBezRotKeys[uiNumKeys-2].m_quat,
            pkBezRotKeys[uiNumKeysM1].m_quat,
            pkBezRotKeys[uiNumKeysM1].m_quat);
    }
}
// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x006BD860 XB1.2.1 0x82662608 PC1.2 0x00958C40 PC1.1 0x006EAFA0 PC1.0 0x006EB170 XB1.0 ?.
bool NiBezRotKey::Insert(float fTime, NiAnimationKey*& pkKeys, UInt32& uiNumKeys)
{
    NiBezRotKey* pkBezRotKeys = (NiBezRotKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkBezRotKeys, uiNumKeys, uiInsertAt,
        sizeof(NiBezRotKey)))
    {
        NiBezRotKey* pkNewKeys = new NiBezRotKey[uiNumKeys + 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: 1.0/1.1 checked the destination size before copying the leading keys.
        NiMemcpy(pkNewKeys, (uiNumKeys + 1) * sizeof(NiBezRotKey), pkBezRotKeys, uiInsertAt * sizeof(NiBezRotKey));
#else
        memcpy(pkNewKeys, pkBezRotKeys, uiInsertAt * sizeof(NiBezRotKey));
#endif
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiBezRotKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkBezRotKeys[uiInsertAt],
                uiDestSize);
        }

        NiQuaternion kQ = NiRotKey::GenInterpDefault(fTime, pkBezRotKeys,
            BEZKEY, uiNumKeys, sizeof(NiBezRotKey));

        NiBezRotKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_quat = kQ;

        uiNumKeys++;
        delete[] pkBezRotKeys;
        pkKeys = pkNewKeys;
        FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiBezRotKey));
        return true;
    }
    else
    {
        return false;
    }
}
// streaming
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BDA10 XB1.2.1 0x826627F0 PC1.2 0x00958DF0 PC1.1 0x006EB150 PC1.0 0x006EB320 XB1.0 ?.
NiAnimationKey* NiBezRotKey::CreateFromStream (NiStream& stream, UInt32 uiNumKeys)
{
    NiBezRotKey* pkBezRotKeys = new NiBezRotKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkBezRotKeys[ui].LoadBinary(stream);
    }
    return pkBezRotKeys;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBezRotKey::LoadBinary (NiStream& stream)
{
    NiRotKey::LoadBinary(stream);
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BDAD0 XB1.2.1 0x826624F0 PC1.2 0x00958EB0 PC1.1 0x006EB1F0 PC1.0 0x006EB3C0 XB1.0 ?.
void NiBezRotKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiBezRotKey* pkBezRotKeys = (NiBezRotKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkBezRotKeys[ui]);
    }
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBezRotKey::SaveBinary (NiStream& stream, NiAnimationKey* pkKey)
{
    NiRotKey::SaveBinary(stream, pkKey);
}

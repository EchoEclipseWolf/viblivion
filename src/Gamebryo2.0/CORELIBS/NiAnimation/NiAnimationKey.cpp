// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiEulerRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// Per key type function tables, filled by each key class's RegisterLoader at static init.
NiAnimationKey::CreateFunction NiAnimationKey::ms_loaders[NUMKEYCONTENTS * NUMKEYTYPES];
NiAnimationKey::CurvatureFunction NiAnimationKey::ms_curves[NUMKEYCONTENTS * NUMKEYTYPES];
NiAnimationKey::InterpFunction NiAnimationKey::ms_interps[NUMKEYCONTENTS * NUMKEYTYPES];
NiAnimationKey::InterpFunction NiAnimationKey::ms_interpd1s[NUMKEYCONTENTS * NUMKEYTYPES];
NiAnimationKey::InterpFunction NiAnimationKey::ms_interpd2s[NUMKEYCONTENTS * NUMKEYTYPES];
NiAnimationKey::EqualFunction NiAnimationKey::ms_equals[NUMKEYCONTENTS * NUMKEYTYPES];
NiAnimationKey::SaveFunction NiAnimationKey::ms_saves[NUMKEYCONTENTS * NUMKEYTYPES];
NiAnimationKey::CopyFunction NiAnimationKey::ms_copies[NUMKEYCONTENTS * NUMKEYTYPES];
NiAnimationKey::ArrayFunction NiAnimationKey::ms_arrays[NUMKEYCONTENTS * NUMKEYTYPES];
// GLOBAL PC1.2.1 0x00B3D2C8 XB1.2.1 0x82A86678 PC1.2 0x00BA7F28 PC1.1 0x00B63E48 PC1.0 0x00B4A1D0 XB1.0 ?. Name src: EXE.
NiAnimationKey::DeleteFunction NiAnimationKey::ms_deletes[NUMKEYCONTENTS * NUMKEYTYPES];
NiAnimationKey::InsertFunction NiAnimationKey::ms_inserts[NUMKEYCONTENTS * NUMKEYTYPES];
NiAnimationKey::FillDerivedValsFunction NiAnimationKey::ms_fillderived[NUMKEYCONTENTS * NUMKEYTYPES];
// GLOBAL PC1.2.1 0x00B3D3E8 XB1.2.1 ? PC1.2 0x00BA8048 PC1.1 0x00B63F68 PC1.0 0x00B4A2F0 XB1.0 ?. Name src: EXE.
UInt8 NiAnimationKey::ms_keysizes[NUMKEYCONTENTS * NUMKEYTYPES];

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D3630 XB1.2.1 0x82679840 PC1.2 0x0096E4C0 PC1.1 0x00773540 PC1.0 0x007737E0 XB1.0 ?.
void NiAnimationKey::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, m_fTime);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D3660 XB1.2.1 0x82679888 PC1.2 0x0096E4F0 PC1.1 0x00773570 PC1.0 0x00773810 XB1.0 ?.
void NiAnimationKey::SaveBinary(NiStream& stream, NiAnimationKey* pkKey)
{
    NiStreamSaveBinary(stream, pkKey->m_fTime);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D3190 XB1.2.1 0x82679208 PC1.2 0x0096E020 PC1.1 0x007730E0 PC1.0 0x00773380 XB1.0 ?.
bool NiAnimationKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    return key0.m_fTime == key1.m_fTime;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D31B0 XB1.2.1 ? PC1.2 0x0096E040 PC1.1 0x00773100 PC1.0 0x007733A0 XB1.0 ?.
bool NiAnimationKey::OkayToInsert(float fTime, const NiAnimationKey* pkKeys, UInt32 uiNumKeys, UInt32& uiInsertAt, UInt8 ucSize)
{
    // Check to see if there's already a key at the time.
    // This is used as a helper by the other key Insert routines,
    // except NiEulerRotKey::Insert.

    // returns true if we should insert, false if there is already a key
    // at that time.

    // uiInsertAt is set to the proper insertion index.

    bool bOkay = true;
    for (uiInsertAt = 0; uiInsertAt < uiNumKeys; uiInsertAt++)
    {
        const NiAnimationKey* pkKey = pkKeys->GetKeyAt(uiInsertAt,
            ucSize);
        if (pkKey->GetTime() < fTime)
            continue;
        if (pkKey->GetTime() > fTime)
            break;

        assert(pkKey->GetTime() == fTime);
        bOkay = false;
        break;
    }

    return bOkay;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D3210 XB1.2.1 0x82679340 PC1.2 0x0096E0A0 PC1.1 0x00773160 PC1.0 0x00773400 XB1.0 ?.
void NiAnimationKey::CopySequence(KeyContent eContent, KeyType eType, const NiAnimationKey* pkOrigKeys, unsigned int uiOrigNumKeys, float fStartTime, float fEndTime, NiAnimationKey*& pkNewKeys, unsigned int& uiNewNumKeys)
{
    // CopySequence copies the keys in the sequence range from pkOrigKeys
    // to pkNewKeys.

    // Euler rotation keys are special case, the rest are all the same
    if (eType == EULERKEY)
    {
        const NiEulerRotKey* pkNewEulerKey =
            reinterpret_cast<const NiEulerRotKey*>(pkOrigKeys->GetKeyAt(
                0, sizeof(NiEulerRotKey)));
        NiFloatKey* apkNewFloatKeys[3];
        UInt32 auiNewNumFloatKeys[3];
        KeyType aeFloatTypes[3];

        for (UInt32 i = 0; i < 3; ++i)
        {
            const NiAnimationKey* pkFloatKeys =
                static_cast<const NiAnimationKey*>(pkNewEulerKey->GetKeys(i));
            UInt32 uiNumFloatKeys = pkNewEulerKey->GetNumKeys(i);
            aeFloatTypes[i] = static_cast<KeyType>(pkNewEulerKey->GetType(i));
            CopySequence(FLOATKEY, aeFloatTypes[i], pkFloatKeys,
                uiNumFloatKeys, fStartTime, fEndTime,
                reinterpret_cast<NiAnimationKey*&>(apkNewFloatKeys[i]),
                auiNewNumFloatKeys[i]);
        }

        // Create the new Euler key with the copied keys
        pkNewKeys = new NiEulerRotKey[1];
        uiNewNumKeys = 1;
        reinterpret_cast<NiEulerRotKey*>(pkNewKeys)->Initialize(
            apkNewFloatKeys[0], auiNewNumFloatKeys[0], aeFloatTypes[0],
            apkNewFloatKeys[1], auiNewNumFloatKeys[1], aeFloatTypes[1],
            apkNewFloatKeys[2], auiNewNumFloatKeys[2], aeFloatTypes[2]);
        return;
    }

    uiNewNumKeys = 0;
    UInt32 uiKey;
    UInt32 tableIndex = eContent * NUMKEYTYPES + eType;
    UInt8 keySize = ms_keysizes[tableIndex];
    for (uiKey = 0; uiKey < uiOrigNumKeys; ++uiKey)
    {
        const NiAnimationKey* pkKey = pkOrigKeys->GetKeyAt(uiKey, keySize);
        if (pkKey->GetTime() < fStartTime)
            continue;
        if (pkKey->GetTime() > fEndTime)
            break;
            
            uiNewNumKeys++;
    }

    if (uiNewNumKeys)
    {
        NiAnimationKey::ArrayFunction pfnArrayFunc =
            NiAnimationKey::ms_arrays[tableIndex];
        pkNewKeys = static_cast<NiAnimationKey*>(
            pfnArrayFunc(uiNewNumKeys));
        NiAnimationKey::CopyFunction pfnCopy = NiAnimationKey::ms_copies[tableIndex];
        for (uiKey = 0, uiNewNumKeys = 0; uiKey < uiOrigNumKeys; ++uiKey)
        {
            const NiAnimationKey* pkKey =
                pkOrigKeys->GetKeyAt(uiKey, keySize);
            if (pkKey->GetTime() < fStartTime)
                continue;
            if (pkKey->GetTime() > fEndTime)
                break;
            NiAnimationKey* pkDest = pkNewKeys->GetKeyAt(uiNewNumKeys, keySize);
            pfnCopy(pkDest, pkKey);
            pkDest->SetTime(pkKey->GetTime() - fStartTime);
            ++uiNewNumKeys;
        }
    }
    else
    {
        pkNewKeys = 0;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D3540 XB1.2.1 0x826796B0 PC1.2 0x0096E3D0 PC1.1 0x00773470 PC1.0 0x00773710 XB1.0 ?.
void NiAnimationKey::GuaranteeKeyAtStartAndEnd(KeyContent eContent, KeyType eType, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys, float fStartTime, float fEndTime)
{
    // This assertion will only be hit if the time range is zero. The function
    // will work correctly in this case, but this assertion will help catch
    // bad use cases.
    assert(fStartTime != fEndTime);

    assert(uiNumKeys != 0);

    if (eType == EULERKEY)
    {
        NiEulerRotKey* pkERKey = static_cast<NiEulerRotKey*>(pkKeys);
        for (unsigned int i = 0; i < 3; ++i)
        {
            NiFloatKey* pkERKeys = pkERKey->GetKeys(i);
            UInt32 uiNumERKeys = pkERKey->GetNumKeys(i);
            KeyType eERType = static_cast<KeyType>(pkERKey->GetType(i));
            if (uiNumERKeys)
            {
                GuaranteeKeyAtStartAndEnd(FLOATKEY, eERType, (NiAnimationKey*&)pkERKeys,
                    uiNumERKeys, fStartTime, fEndTime);
            }
            pkERKey->SetKeys(i, pkERKeys);
            pkERKey->SetNumKeys(i, uiNumERKeys);
            pkERKey->SetType(i, eERType);
        }
        return;
    }

    InsertFunction fnInsert =
        NiAnimationKey::GetInsertFunction(eContent, eType);
    if (uiNumKeys == 1 && static_cast<NiAnimationKey*>(pkKeys)->m_fTime == fStartTime)
        return;
    fnInsert(fStartTime, reinterpret_cast<NiAnimationKey*&>(pkKeys), uiNumKeys);
    fnInsert(fEndTime, reinterpret_cast<NiAnimationKey*&>(pkKeys), uiNumKeys);
}

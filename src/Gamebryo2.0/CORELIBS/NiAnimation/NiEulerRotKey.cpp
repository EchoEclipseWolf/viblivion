// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiEulerRotKey.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiEulerRotKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// GLOBAL PC1.2.1 0x00B3C52C XB1.2.1 ? PC1.2 0x00BA7134 PC1.1 0x00B01290 PC1.0 0x00AE7610 XB1.0 ? `NiEulerRotKey::RegisterLoader'::`2'::registered. Name src: Gamebryo 1.2.2.6
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006BEC50 XB1.2.1 0x8265DEF0 PC1.2 0x00959F80 PC1.1 0x006EC230 PC1.0 0x006EC400 XB1.0 ?.
int NiEulerRotKey::RegisterLoader()
{
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    SetCreateFunction(ROTKEY, EULERKEY, NiEulerRotKey::CreateFromStream);
    SetSaveFunction(ROTKEY, EULERKEY, NiEulerRotKey::SaveToStream);
    SetCopyFunction(ROTKEY, EULERKEY, NiEulerRotKey::Copy);
    SetArrayFunction(ROTKEY, EULERKEY, NiEulerRotKey::CreateArray);
    SetDeleteFunction(ROTKEY, EULERKEY, NiEulerRotKey::DeleteArray);
    SetKeySize(ROTKEY, EULERKEY, sizeof(NiEulerRotKey));
    RegisterSupportedFunctions(ROTKEY, EULERKEY);
    return 1;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8265DB28 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiEulerRotKey::RegisterSupportedFunctions(KeyContent eContent,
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

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006BE490 XB1.2.1 0x8265D4B0 PC1.2 0x00959830 PC1.1 0x006EBB10 PC1.0 0x006EBCE0 XB1.0 ?.
void NiEulerRotKey::CleanUp()
{
    for (int i = 0; i < 3; i++)
    {
        if (m_apkKeys[i])
        {
            DeleteFunction pfnDeleteFunc = ms_deletes[m_eType[i]];
            pfnDeleteFunc(reinterpret_cast<NiAnimationKey*>(m_apkKeys[i]));
        }

        m_apkKeys[i] = 0;
        m_uiNumKeys[i] = 0;
        m_eType[i] = NiAnimationKey::NOINTERP;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+(NiFloatKey*); +(NiFloatKey::KeyType)).
// FUNCTION PC1.2.1 0x006BE4D0 XB1.2.1 0x8265D518 PC1.2 0x00959870 PC1.1 0x006EBB50 PC1.0 0x006EBD20 XB1.0 ?.
void NiEulerRotKey::Interpolate(float fTime, const NiAnimationKey* pkKey0, const NiAnimationKey* pkKey1, void* pkResult)
{
    assert(pkKey1 == 0);

    NiEulerRotKey* pkEuler = (NiEulerRotKey*) pkKey0;
    float angles[3];
    unsigned int i;
    for (i = 0; i < 3; i++)
    {
        if (pkEuler->m_uiNumKeys[i] == 0)
        {
            angles[i] = 0.0f;
        }
        else
        {
            angles[i] = NiFloatKey::GenInterp(fTime, (NiFloatKey*)pkEuler->m_apkKeys[i], (NiFloatKey::KeyType)pkEuler->m_eType[i], pkEuler->m_uiNumKeys[i], pkEuler->m_uiLastIdx[i], pkEuler->m_ucSizes[i]);
        }
    }

    // Since axes in these cases are the unit basis vectors, we can optimize
    // the FromAxisAngle function for each axis. Since we are no longer
    // calling the NiQuaternion::FromAngleAxis function, we do not need to

    float fsin0, fcos0, fsin1, fcos1, fsin2, fcos2;
    NiSinCos(angles[0] * 0.5f, fsin0, fcos0);
    NiSinCos(angles[1] * 0.5f, fsin1, fcos1);
    NiSinCos(angles[2] * 0.5f, fsin2, fcos2);

    // Multiply the final component quaternions in proper order to create a
    // single result quaternion, holding the composite rotation. We are
    // performing a reduced version of the quaternion multiply here.
    ((NiQuaternion*) pkResult)->SetValues(
        fcos2 * fcos1 * fcos0 + fsin2 * fsin1 * fsin0,
        fcos2 * fcos1 * fsin0 - fsin2 * fsin1 * fcos0,
        fcos2 * fsin1 * fcos0 + fsin2 * fcos1 * fsin0,
       -fcos2 * fsin1 * fsin0 + fsin2 * fcos1 * fcos0);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006BE5E0 XB1.2.1 0x8265D658 PC1.2 0x00959980 PC1.1 0x006EBC60 PC1.0 0x006EBE30 XB1.0 ?.
bool NiEulerRotKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    const NiEulerRotKey& euler0 = (const NiEulerRotKey&) key0;
    const NiEulerRotKey& euler1 = (const NiEulerRotKey&) key1;

    for (unsigned int uiI = 0; uiI < 3; uiI++)
    {
        if (euler0.m_uiNumKeys[uiI] != euler1.m_uiNumKeys[uiI] ||
            euler0.m_eType[uiI] != euler1.m_eType[uiI] ||
            euler0.m_ucSizes[uiI] != euler1.m_ucSizes[uiI])
        {
            return false;
        }

        if (euler0.m_uiNumKeys[uiI] > 0)
        {
            EqualFunction equal = ms_equals[euler0.m_eType[uiI]];

            for (unsigned int uiJ = 0; uiJ < euler0.m_uiNumKeys[uiI]; uiJ++)
            {
                if (!equal(*((NiAnimationKey*) euler0.m_apkKeys[uiI])->GetKeyAt(uiJ,
                    euler0.m_ucSizes[uiI]),
                    *((NiAnimationKey*) euler1.m_apkKeys[uiI])->GetKeyAt(uiJ,
                    euler1.m_ucSizes[uiI])))
                {
                    return false;
                }
            }
        }
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006BE6B0 XB1.2.1 0x8265D750 PC1.2 0x00959A50 PC1.1 0x006EBD40 PC1.0 0x006EBF10 XB1.0 ?.
void NiEulerRotKey::Copy(NiAnimationKey* pkNewKey, const NiAnimationKey* pkOrigKey)
{
    NiEulerRotKey* pkNewEuler = (NiEulerRotKey*) pkNewKey;
    NiEulerRotKey* pkOrigEuler = (NiEulerRotKey*) pkOrigKey;

    for (int uiI = 0; uiI < 3; uiI++)
    {
        pkNewEuler->m_uiNumKeys[uiI] = pkOrigEuler->m_uiNumKeys[uiI];
        pkNewEuler->m_eType[uiI] = pkOrigEuler->m_eType[uiI];

        unsigned int uiNumKeys = pkOrigEuler->m_uiNumKeys[uiI];
        if (uiNumKeys)
        {
            ArrayFunction array = ms_arrays[pkOrigEuler->m_eType[uiI]];
            pkNewEuler->m_apkKeys[uiI] = (NiFloatKey*)array(uiNumKeys);

            CopyFunction copy = ms_copies[pkOrigEuler->m_eType[uiI]];

            for (unsigned int uiJ = 0; uiJ < uiNumKeys; uiJ++)
            {
                copy(((NiAnimationKey*) pkNewEuler->m_apkKeys[uiI])->GetKeyAt(uiJ,
                    pkNewEuler->m_ucSizes[uiI]),
                    ((NiAnimationKey*) pkOrigEuler->m_apkKeys[uiI])->GetKeyAt(uiJ,
                    pkOrigEuler->m_ucSizes[uiI]));
            }
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BE770 XB1.2.1 0x8265D830 PC1.2 0x00959B10 PC1.1 0x006EBE10 PC1.0 0x006EBFE0 XB1.0 ?.
NiAnimationKey* NiEulerRotKey::CreateArray(UInt32 uiNumKeys)
{
    return new NiEulerRotKey[uiNumKeys];
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BE810 XB1.2.1 ? PC1.2 0x00959BB0 PC1.1 0x006EBE90 PC1.0 0x006EC060 XB1.0 ?.
void NiEulerRotKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiEulerRotKey* pkEulerRotKeyArray = (NiEulerRotKey*) pkKeyArray;
    delete[] pkEulerRotKeyArray;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x006BE840 XB1.2.1 0x8265D928 PC1.2 0x00959BE0 PC1.1 0x006EBEC0 PC1.0 0x006EC090 XB1.0 ?.
void NiEulerRotKey::FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize)
{
    NiEulerRotKey* pkEulerKey = (NiEulerRotKey*) pkKeys->GetKeyAt(0, ucSize);

    for (unsigned int uiI = 0; uiI < 3; uiI++)
    {
        if ( pkEulerKey->m_apkKeys[uiI] )
        {
            FillDerivedValsFunction derived =
                ms_fillderived[pkEulerKey->m_eType[uiI]];
            derived((NiAnimationKey*) pkEulerKey->m_apkKeys[uiI],
                pkEulerKey->m_uiNumKeys[uiI], pkEulerKey->m_ucSizes[uiI]);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiFloatKey -> NiAnimationKey; +(NiAnimationKey*); -(NiAnimationKey*&); +(NiFloatKey*)).
// FUNCTION PC1.2.1 0x006BE880 XB1.2.1 0x8265D990 PC1.2 0x00959C20 PC1.1 0x006EBF00 PC1.0 0x006EC0D0 XB1.0 ?.
bool NiEulerRotKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    // Euler key insertion is a special case. Must insert a key in each
    // of the 3 float key arrays.

    if (uiNumKeys == 0)
    {
        pkKeys = new NiEulerRotKey[1];
        uiNumKeys = 1;
    }

    NiEulerRotKey* pkEulerKey = (NiEulerRotKey*) pkKeys->GetKeyAt(0,
        sizeof(NiEulerRotKey));

    bool bInsertedKey = false;

    // Handle each of 3 sets of float keys
    for (unsigned int i = 0; i < 3; i++)
    {
        NiAnimationKey* pkFloatKeys;
        unsigned int uiNumFloatKeys;
        NiAnimationKey::KeyType eFloatType;

        pkFloatKeys = (NiAnimationKey*) pkEulerKey->GetKeys(i);
        uiNumFloatKeys = pkEulerKey->GetNumKeys(i);

        if (uiNumFloatKeys == 0)
            continue;

        eFloatType = pkEulerKey->GetType(i);

        InsertFunction fnInsert = NiAnimationKey::GetInsertFunction(FLOATKEY,
            eFloatType);
        assert(fnInsert);

        if (fnInsert(fTime, pkFloatKeys, uiNumFloatKeys))
        {
            bInsertedKey = true;
        }

        pkEulerKey->SetNumKeys(i, uiNumFloatKeys);
        pkEulerKey->SetKeys(i, (NiFloatKey*)pkFloatKeys);
    }

    if (bInsertedKey)
    {
        return true;
    }
    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BEB60 XB1.2.1 0x8265DD80 PC1.2 0x00959E90 PC1.1 0x006EC160 PC1.0 0x006EC330 XB1.0 ?.
NiAnimationKey* NiEulerRotKey::CreateFromStream(NiStream& stream, UInt32 uiNumKeys)
{
    NiEulerRotKey* pkEulerRotKeys = new NiEulerRotKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkEulerRotKeys[ui].LoadBinary(stream);
    }
    return pkEulerRotKeys;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BEA00 XB1.2.1 0x8265DBC0 PC1.2 0x00959D30 PC1.1 0x006EC000 PC1.0 0x006EC1D0 XB1.0 ?.
void NiEulerRotKey::LoadBinary(NiStream& stream)
{
    if (stream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {    
        int iOrder;
        NiStreamLoadEnum(stream, iOrder);
    }

    for (unsigned int uiI = 0; uiI < 3; uiI++)
    {
        NiStreamLoadBinary(stream, m_uiNumKeys[uiI]);

        if (m_uiNumKeys[uiI] > 0)
        {
            // load type of rotation
            NiFloatKey::KeyType eType;
            NiStreamLoadEnum(stream, eType);

            m_eType[uiI] = eType;

            m_ucSizes[uiI] = NiFloatKey::GetKeySize(eType);
            
            // load rotations
            NiFloatKey::CreateFunction cf =
                NiFloatKey::GetCreateFunction(eType);
            m_apkKeys[uiI] = (NiFloatKey*) cf(stream, m_uiNumKeys[uiI]);
            assert(m_apkKeys[uiI]);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BEC20 XB1.2.1 0x8265DEA8 PC1.2 0x00959F50 PC1.1 0x006EC200 PC1.0 0x006EC3D0 XB1.0 ?.
void NiEulerRotKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys, UInt32 uiNumKeys)
{
    NiEulerRotKey* pkEulerRotKeys = (NiEulerRotKey*) pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkEulerRotKeys[ui]);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006BEAD0 XB1.2.1 0x8265DCC8 PC1.2 0x00959E00 PC1.1 0x006EC0D0 PC1.0 0x006EC2A0 XB1.0 ?.
void NiEulerRotKey::SaveBinary(NiStream& stream, NiAnimationKey* pkKey)
{
    NiEulerRotKey* pkEuler = (NiEulerRotKey*) pkKey;

    for (unsigned int uiI = 0; uiI < 3; uiI++)
    {
        NiStreamSaveBinary(stream, pkEuler->m_uiNumKeys[uiI]);
        if (pkEuler->m_uiNumKeys[uiI] > 0)
        {
            NiStreamSaveBinary(stream, pkEuler->m_eType[uiI]);

            SaveFunction sf = ms_saves[pkEuler->m_eType[uiI]];
            sf(stream, (NiAnimationKey*) pkEuler->m_apkKeys[uiI],
                pkEuler->m_uiNumKeys[uiI]);
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00532C20 XB1.2.1 ? PC1.2 0x00532880 PC1.1 0x005275A0 PC1.0 0x00527AB0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006BE990 XB1.2.1 0x82654BC8 PC1.2 F0x006CF100 PC1.1 - PC1.0 - XB1.0 ?.
template void NiStreamLoadEnum<int>(NiStream& stream, int& value);

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiEulerRotKey::ReplaceKeys(unsigned char ucIndex, unsigned int uiNumKeys,
    NiFloatKey* pkKeys)
{
    assert(ucIndex <= 2);

    // Delete the old data.
    if (m_apkKeys[ucIndex])
    {
        NiFloatKey::DeleteFunction pfnDeleteFunc =
            NiFloatKey::GetDeleteFunction(m_eType[ucIndex]);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_apkKeys[ucIndex]);
    }

    SetKeys(ucIndex, pkKeys);
    SetNumKeys(ucIndex, uiNumKeys);
}

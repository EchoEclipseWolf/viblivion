// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h).
#ifndef GAMEBRYO_NIANIMATIONKEY_H
#define GAMEBRYO_NIANIMATIONKEY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Types.h"

class NiStream;
class NiPoint3;

// Type location src: OR PDB.
// CLASS NiAnimationKey. Name src: Gamebryo 1.2.2.6
class NiAnimationKey
{
public:
    // Type location src: Gamebryo 2.3.0.1.
    enum KeyContent
    {
        FLOATKEY,
        POSKEY,
        ROTKEY,
        COLORKEY,
        TEXTKEY,
        BOOLKEY,
        NUMKEYCONTENTS
    };

    // Type location src: Gamebryo 2.3.0.1.
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    // Manual virtual-function tables, indexed content * NUMKEYTYPES + type.
    typedef float (__cdecl* CurvatureFunction)(NiAnimationKey* keys,
        UInt32 count);
    typedef void (__cdecl* InterpFunction)(float time,
        const NiAnimationKey* key0, const NiAnimationKey* key1,
        void* result);
    typedef void (__cdecl* FillDerivedValsFunction)(NiAnimationKey* keys,
        UInt32 count, UInt8 size);
    typedef NiAnimationKey* (__cdecl* CreateFunction)(NiStream& stream,
        UInt32 count);
    typedef void (__cdecl* SaveFunction)(NiStream& stream,
        NiAnimationKey* keys, UInt32 count);
    typedef bool (__cdecl* EqualFunction)(const NiAnimationKey& key0,
        const NiAnimationKey& key1);
    typedef void (__cdecl* CopyFunction)(NiAnimationKey* newKey,
        const NiAnimationKey* origKey);
    typedef NiAnimationKey* (__cdecl* ArrayFunction)(UInt32 count);
    typedef void (__cdecl* DeleteFunction)(NiAnimationKey* keys);
    typedef bool (__cdecl* InsertFunction)(float time, NiAnimationKey*& keys,
        UInt32& count);

protected:
    // GLOBAL PC1.2.1 0x00B3D088 XB1.2.1 0x82A86530 PC1.2 0x00BA7CE8 PC1.1 0x00B63C08 PC1.0 0x00B49F90 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static CreateFunction ms_loaders[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3D118 XB1.2.1 ? PC1.2 0x00BA7D78 PC1.1 0x00B63C98 PC1.0 0x00B4A020 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static CurvatureFunction ms_curves[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3CFF8 XB1.2.1 ? PC1.2 0x00BA7C58 PC1.1 0x00B63B78 PC1.0 0x00B49F00 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static InterpFunction ms_interps[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3D238 XB1.2.1 ? PC1.2 0x00BA7E98 PC1.1 0x00B63DB8 PC1.0 0x00B4A140 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static InterpFunction ms_interpd1s[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3D650 XB1.2.1 ? PC1.2 0x00BA82B0 PC1.1 0x00B641D0 PC1.0 0x00B4A558 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static InterpFunction ms_interpd2s[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3D4A0 XB1.2.1 0x82A868B8 PC1.2 0x00BA8100 PC1.1 0x00B64020 PC1.0 0x00B4A3A8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static EqualFunction ms_equals[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3D5C0 XB1.2.1 0x82A86828 PC1.2 0x00BA8220 PC1.1 0x00B64140 PC1.0 0x00B4A4C8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static SaveFunction ms_saves[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3D530 XB1.2.1 ? PC1.2 0x00BA8190 PC1.1 0x00B640B0 PC1.0 0x00B4A438 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static CopyFunction ms_copies[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3D358 XB1.2.1 ? PC1.2 0x00BA7FB8 PC1.1 0x00B63ED8 PC1.0 0x00B4A260 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static ArrayFunction ms_arrays[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3D2C8 XB1.2.1 0x82A86678 PC1.2 0x00BA7F28 PC1.1 0x00B63E48 PC1.0 0x00B4A1D0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static DeleteFunction ms_deletes[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3D1A8 XB1.2.1 ? PC1.2 0x00BA7E08 PC1.1 0x00B63D28 PC1.0 0x00B4A0B0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static InsertFunction ms_inserts[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3D410 XB1.2.1 0x82A86558 PC1.2 0x00BA8070 PC1.1 0x00B63F90 PC1.0 0x00B4A318 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static FillDerivedValsFunction ms_fillderived[NUMKEYCONTENTS * NUMKEYTYPES];
    // GLOBAL PC1.2.1 0x00B3D3E8 XB1.2.1 ? PC1.2 0x00BA8048 PC1.1 0x00B63F68 PC1.0 0x00B4A2F0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt8 ms_keysizes[NUMKEYCONTENTS * NUMKEYTYPES];

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetCreateFunction(KeyContent c, KeyType t, CreateFunction f)
        { ms_loaders[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetCurvatureFunction(KeyContent c, KeyType t, CurvatureFunction f)
        { ms_curves[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetInterpFunction(KeyContent c, KeyType t, InterpFunction f)
        { ms_interps[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetInterpD1Function(KeyContent c, KeyType t, InterpFunction f)
        { ms_interpd1s[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetInterpD2Function(KeyContent c, KeyType t, InterpFunction f)
        { ms_interpd2s[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetEqualFunction(KeyContent c, KeyType t, EqualFunction f)
        { ms_equals[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetCopyFunction(KeyContent c, KeyType t, CopyFunction f)
        { ms_copies[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetArrayFunction(KeyContent c, KeyType t, ArrayFunction f)
        { ms_arrays[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetDeleteFunction(KeyContent c, KeyType t, DeleteFunction f)
        { ms_deletes[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetInsertFunction(KeyContent c, KeyType t, InsertFunction f)
        { ms_inserts[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetSaveFunction(KeyContent c, KeyType t, SaveFunction f)
        { ms_saves[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetFillDerivedValsFunction(KeyContent c, KeyType t,
        FillDerivedValsFunction f)
        { ms_fillderived[c * NUMKEYTYPES + t] = f; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetKeySize(KeyContent c, KeyType t, UInt8 size)
        { ms_keysizes[c * NUMKEYTYPES + t] = size; }
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt8 GetKeySize(KeyContent c, KeyType t)
        { return ms_keysizes[c * NUMKEYTYPES + t]; }

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D3190 XB1.2.1 0x82679208 PC1.2 0x0096E020 PC1.1 0x007730E0 PC1.0 0x00773380 XB1.0 ?.
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D3660 XB1.2.1 0x82679888 PC1.2 0x0096E4F0 PC1.1 0x00773570 PC1.0 0x00773810 XB1.0 ?.
    static void SaveBinary(NiStream& stream, NiAnimationKey* pkKey);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D31B0 XB1.2.1 ? PC1.2 0x0096E040 PC1.1 0x00773100 PC1.0 0x007733A0 XB1.0 ?.
    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys,
        UInt32 uiNumKeys, UInt32& uiInsertAt, UInt8 ucSize);

public:
    // Donor-backed key range helper shared by all key-data families.
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3540 XB1.2.1 0x826796B0 PC1.2 0x0096E3D0 PC1.1 0x00773470 PC1.0 0x00773710 XB1.0 ?.
    static void GuaranteeKeyAtStartAndEnd(KeyContent eContent, KeyType eType,
        NiAnimationKey*& pkKeys, unsigned int& uiNumKeys, float fStartTime,
        float fEndTime);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3210 XB1.2.1 0x82679340 PC1.2 0x0096E0A0 PC1.1 0x00773160 PC1.0 0x00773400 XB1.0 ?.
    static void CopySequence(KeyContent eContent, KeyType eType,
        const NiAnimationKey* pkOrigKeys, UInt32 uiOrigNumKeys,
        float fStartTime, float fEndTime, NiAnimationKey*& pkNewKeys,
        UInt32& uiNewNumKeys);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
        { return (NiAnimationKey*) ((uintptr_t) this + uiIndex * ucKeySize); }
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D3630 XB1.2.1 0x82679840 PC1.2 0x0096E4C0 PC1.1 0x00773540 PC1.0 0x007737E0 XB1.0 ?.
    void LoadBinary(NiStream& stream);
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiAnimationKey() {}
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAnimationKey() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAnimationKey(float time) : m_fTime(time) {}
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTime() const { return m_fTime; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTime(float time) { m_fTime = time; }

protected:
    float m_fTime;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CurvatureFunction GetCurvatureFunction (KeyContent eContent,
            KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static InterpFunction GetInterpFunction(KeyContent eContent, 
            KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static InterpFunction GetInterpD1Function(KeyContent eContent, 
            KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static InterpFunction GetInterpD2Function(KeyContent eContent, 
            KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CreateFunction GetCreateFunction(KeyContent eContent, 
            KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SaveFunction GetSaveFunction(KeyContent eContent, KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static EqualFunction GetEqualFunction(KeyContent eContent, KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CopyFunction GetCopyFunction(KeyContent eContent, KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static ArrayFunction GetArrayFunction(KeyContent eContent, KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static DeleteFunction GetDeleteFunction(KeyContent eContent,
            KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static InsertFunction GetInsertFunction(KeyContent eContent, KeyType eType);
    static FillDerivedValsFunction GetFillDerivedFunction(KeyContent eContent,
            KeyType eType);
    typedef float (*CurvatureFunction)(NiAnimationKey* pkKeys, unsigned int uiNumKeys);
    typedef void (*InterpFunction)(float, const class NiAnimationKey*, const class NiAnimationKey*, void*);
    typedef void (*FillDerivedValsFunction)(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
    typedef NiAnimationKey* (*CreateFunction)(NiStream&, unsigned int);
    typedef void (*SaveFunction)(NiStream& stream, NiAnimationKey* pkKeys, unsigned int uiNumKeys);
    typedef bool (*EqualFunction)(const NiAnimationKey& key0, const NiAnimationKey& key1);
    typedef void (*CopyFunction)(NiAnimationKey* pkNewKey, const NiAnimationKey* pkOrigKey);
    typedef NiAnimationKey* (*ArrayFunction)(unsigned int uiNumKeys);
    typedef void (*DeleteFunction)(NiAnimationKey* pkKeyArray);
    typedef bool (*InsertFunction)(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::CurvatureFunction NiAnimationKey::GetCurvatureFunction(
    KeyContent eContent, KeyType eType)
{
    return ms_curves[eContent * NUMKEYTYPES + eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::InterpFunction NiAnimationKey::GetInterpFunction(
    KeyContent eContent, KeyType eType)
{
    return ms_interps[eContent * NUMKEYTYPES + eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::InterpFunction NiAnimationKey::GetInterpD1Function(
    KeyContent eContent, KeyType eType)
{
    return ms_interpd1s[eContent * NUMKEYTYPES + eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::InterpFunction NiAnimationKey::GetInterpD2Function(
    KeyContent eContent, KeyType eType)
{
    return ms_interpd2s[eContent * NUMKEYTYPES + eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::CreateFunction NiAnimationKey::GetCreateFunction(
    KeyContent eContent, KeyType eType)
{
    return ms_loaders[eContent * NUMKEYTYPES + eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::SaveFunction NiAnimationKey::GetSaveFunction(
    KeyContent eContent, KeyType eType)
{
    return ms_saves[eContent * NUMKEYTYPES + eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::EqualFunction NiAnimationKey::GetEqualFunction(
    KeyContent eContent, KeyType eType)
{
    return ms_equals[eContent * NUMKEYTYPES + eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::CopyFunction NiAnimationKey::GetCopyFunction(
    KeyContent eContent, KeyType eType)
{
    return ms_copies[eContent * NUMKEYTYPES + eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::ArrayFunction NiAnimationKey::GetArrayFunction(
    KeyContent eContent, KeyType eType)
{
    return ms_arrays[eContent * NUMKEYTYPES + eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::DeleteFunction NiAnimationKey::GetDeleteFunction(
    KeyContent eContent, KeyType eType)
{
    return ms_deletes[eContent * NUMKEYTYPES + eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::InsertFunction NiAnimationKey::GetInsertFunction(
    KeyContent eContent, KeyType eType)
{
    return ms_inserts[eContent * NUMKEYTYPES + eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey::FillDerivedValsFunction
NiAnimationKey::GetFillDerivedFunction(KeyContent eContent, KeyType eType)
{
    return ms_fillderived[eContent * NUMKEYTYPES + eType];
}

// Insert in class declaration for NiFloatKey-derived classes.
#define NiDeclareAnimationStream     public:         static int RegisterLoader();         static void RegisterSupportedFunctions(KeyContent content,             KeyType type);     protected:         static NiAnimationKey* __cdecl CreateFromStream(NiStream& stream,             UInt32 count);         void LoadBinary(NiStream& stream);         static void __cdecl SaveToStream(NiStream& stream,             NiAnimationKey* keys, UInt32 count);         static void SaveBinary(NiStream& stream, NiAnimationKey* key);         static void __cdecl Copy(NiAnimationKey* newKey,             const NiAnimationKey* origKey);         static NiAnimationKey* __cdecl CreateArray(UInt32 count);         static void __cdecl DeleteArray(NiAnimationKey* keys);         static bool __cdecl Insert(float time, NiAnimationKey*& keys,             UInt32& count);         static float __cdecl ComputeMaxCurvature(NiAnimationKey* keys,             UInt32 count);         static void __cdecl Interpolate(float time, const NiAnimationKey* key0,             const NiAnimationKey* key1, void* result);         static void __cdecl InterpolateD1(float time, const NiAnimationKey* key0,             const NiAnimationKey* key1, void* result);         static void __cdecl InterpolateD2(float time, const NiAnimationKey* key0,             const NiAnimationKey* key1, void* result);         static bool __cdecl Equal(const NiAnimationKey& key0,             const NiAnimationKey& key1);         static void __cdecl FillDerivedVals(NiAnimationKey* keys,             UInt32 count, UInt8 size)

// Insert in source for class.
#define NiImplementAnimationStream(classname, content, type)     int classname::RegisterLoader()     {         static bool registered = false;         if (registered)             return 0;         registered = true;         SetCreateFunction(content, type, classname::CreateFromStream);         SetSaveFunction(content, type, classname::SaveToStream);         SetCopyFunction(content, type, classname::Copy);         SetArrayFunction(content, type, classname::CreateArray);         SetDeleteFunction(content, type, classname::DeleteArray);         SetKeySize(content, type, sizeof(classname));         RegisterSupportedFunctions(content, type);         return 1;     }

#endif

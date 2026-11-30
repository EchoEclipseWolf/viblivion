// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatKey.h).
#ifndef GAMEBRYO_NIFLOATKEY_H
#define GAMEBRYO_NIFLOATKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"

// Type location src: OR PDB.
// CLASS NiFloatKey. Name src: Gamebryo 1.2.2.6
class NiFloatKey : public NiAnimationKey
{
    NiDeclareAnimationStream;
protected:
    // GLOBAL PC1.2.1 0x00B3C220 XB1.2.1 0x82A86424 PC1.2 0x00BA6E28 PC1.1 0x00B00F80 PC1.0 0x00AE7300 XB1.0 ?. Name src: OR PDB
    static float ms_fDefault;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiFloatKey() {}
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey(float time, float value)
        : NiAnimationKey(time), m_fValue(value) {}

public:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006BB270 XB1.2.1 0x8265EC70 PC1.2 0x00956500 PC1.1 0x006E8BD0 PC1.0 0x006E8D30 XB1.0 ?.
    static float GenInterp(float fTime, NiFloatKey* pkKeys, KeyType eType,
        unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiFloatKey::).
    // FUNCTION PC1.2.1 0x006BB4D0 XB1.2.1 0x8265EE20 PC1.2 0x00956760 PC1.1 0x006E8DE0 PC1.0 0x006E8F40 XB1.0 ?.
    static float GenInterpDefault(float fTime, NiFloatKey* pkKeys, KeyType eType,
        UInt32 uiNumKeys, UInt8 ucSize);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetValue() const { return m_fValue; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetValue(float value) { m_fValue = value; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFloatKey* GetKeyAt(UInt32 index, UInt8 keySize)
    { return (NiFloatKey*)NiAnimationKey::GetKeyAt(index, keySize); }

protected:
    float m_fValue;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned char GetKeySize(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CreateFunction GetCreateFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static InterpFunction GetInterpFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static EqualFunction GetEqualFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SaveFunction GetSaveFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CopyFunction GetCopyFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static ArrayFunction GetArrayFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static DeleteFunction GetDeleteFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static InsertFunction GetInsertFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static FillDerivedValsFunction GetFillDerivedFunction(KeyType eType);
};

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiFloatKeyGenInterp(float time, void* keys, UInt32 type,
    UInt32 count, UInt32* lastIndex, UInt8 keySize)
{
    return NiFloatKey::GenInterp(time, (NiFloatKey*)keys, (NiFloatKey::KeyType)type, count, *lastIndex, keySize);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatKey::FillDerivedValsFunction NiFloatKey::GetFillDerivedFunction(
    KeyType eType)
{
    return NiAnimationKey::GetFillDerivedFunction(FLOATKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned char NiFloatKey::GetKeySize(KeyType eType) 
{
     return NiAnimationKey::GetKeySize(FLOATKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatKey::CreateFunction NiFloatKey::GetCreateFunction(KeyType eType)
{
    return NiAnimationKey::GetCreateFunction(FLOATKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatKey::InterpFunction NiFloatKey::GetInterpFunction(KeyType eType)
{
    return NiAnimationKey::GetInterpFunction(FLOATKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatKey::EqualFunction NiFloatKey::GetEqualFunction(KeyType eType)
{
    return NiAnimationKey::GetEqualFunction(FLOATKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatKey::SaveFunction NiFloatKey::GetSaveFunction(KeyType eType)
{
    return NiAnimationKey::GetSaveFunction(FLOATKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatKey::CopyFunction NiFloatKey::GetCopyFunction(KeyType eType)
{
    return NiAnimationKey::GetCopyFunction(FLOATKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatKey::ArrayFunction NiFloatKey::GetArrayFunction(KeyType eType)
{
    return NiAnimationKey::GetArrayFunction(FLOATKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatKey::DeleteFunction NiFloatKey::GetDeleteFunction(KeyType eType)
{
    return NiAnimationKey::GetDeleteFunction(FLOATKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatKey::InsertFunction NiFloatKey::GetInsertFunction(KeyType eType)
{
    return NiAnimationKey::GetInsertFunction(FLOATKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiFloatKey::ComputeMaxCurvature(NiAnimationKey*, UInt32)
{
    return 0.0f;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFloatKey::InterpolateD1(float, const NiAnimationKey*,
    const NiAnimationKey*, void*)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFloatKey::InterpolateD2(float, const NiAnimationKey*,
    const NiAnimationKey*, void*)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFloatKey::FillDerivedVals(NiAnimationKey*, UInt32, UInt8)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFloatKey::Copy(NiAnimationKey*, const NiAnimationKey*)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey* NiFloatKey::CreateArray(UInt32 uiNumKeys)
{
    return 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFloatKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
}

#endif

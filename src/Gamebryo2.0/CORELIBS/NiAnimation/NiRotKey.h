// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiRotKey.h).
#ifndef GAMEBRYO_NIROTKEY_H
#define GAMEBRYO_NIROTKEY_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include <math.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS NiRotKey. Name src: Gamebryo 1.2.2.6
class NiRotKey : public NiAnimationKey
{
    NiDeclareAnimationStream;
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiRotKey() : m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRotKey(float time, const NiQuaternion& quat)
        : NiAnimationKey(time), m_quat(quat) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRotKey(float time, float angle, const NiPoint3& axis)
        : NiAnimationKey(time)
    {
        float half = 0.5f * angle;
        float s = sinf(half);
        m_quat = NiQuaternion(cosf(half), s * axis.x, s * axis.y, s * axis.z);
    }
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiRotKey() {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRotKey* GetKeyAt(UInt32 index, UInt8 size)
    { return (NiRotKey*)NiAnimationKey::GetKeyAt(index, size); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiQuaternion& GetQuaternion() const { return m_quat; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetQuaternion(const NiQuaternion& quat) { m_quat = quat; }
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+NiRotKey::).
    // FUNCTION PC1.2.1 0x006BD1F0 XB1.2.1 0x8265E328 PC1.2 0x009585C0 PC1.1 0x006EA930 PC1.0 0x006EAAE0 XB1.0 ?.
    static NiQuaternion GenInterpDefault(float fTime, NiRotKey* pkKeys, KeyType eType,
        UInt32 uiNumKeys, UInt8 ucSize);
public:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006BCF70 XB1.2.1 0x8265E0C0 PC1.2 0x00958340 PC1.1 0x006EA6D0 PC1.0 0x006EA880 XB1.0 ?.
    static NiQuaternion GenInterp(float fTime, NiRotKey* pkKeys, KeyType eType,
        UInt32 uiNumKeys, UInt32& uiLastIdx, UInt8 ucSize);
protected:
    NiQuaternion m_quat;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned char GetKeySize(KeyType eType) ;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static InterpFunction GetInterpFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CreateFunction GetCreateFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static EqualFunction GetEqualFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CopyFunction GetCopyFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static ArrayFunction GetArrayFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static DeleteFunction GetDeleteFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static InsertFunction GetInsertFunction (KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static FillDerivedValsFunction GetFillDerivedFunction(KeyType eType);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SaveFunction GetSaveFunction (KeyType eType);
protected:
    // GLOBAL PC1.2.1 0x00B3C3A4 XB1.2.1 ? PC1.2 0x00BA6FAC PC1.1 0x00B01104 PC1.0 0x00AE7484 XB1.0 ?. Name src: OR PDB
    static NiQuaternion ms_kDefault;
};

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiQuaternion NiRotKeyGenInterp(float time, void* keys, UInt32 type,
    UInt32 count, UInt32* lastIndex, UInt8 keySize)
{
    return NiRotKey::GenInterp(time, (NiRotKey*)keys, (NiRotKey::KeyType)type, count, *lastIndex, keySize);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned char NiRotKey::GetKeySize(KeyType eType) 
{
     return NiAnimationKey::GetKeySize(ROTKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRotKey::InterpFunction NiRotKey::GetInterpFunction (KeyType eType)
{
    return NiAnimationKey::GetInterpFunction(ROTKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRotKey::CreateFunction NiRotKey::GetCreateFunction (KeyType eType)
{
    return NiAnimationKey::GetCreateFunction(ROTKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRotKey::EqualFunction NiRotKey::GetEqualFunction (KeyType eType)
{
    return NiAnimationKey::GetEqualFunction(ROTKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRotKey::CopyFunction NiRotKey::GetCopyFunction (KeyType eType)
{
    return NiAnimationKey::GetCopyFunction(ROTKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRotKey::ArrayFunction NiRotKey::GetArrayFunction (KeyType eType)
{
    return NiAnimationKey::GetArrayFunction(ROTKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRotKey::DeleteFunction NiRotKey::GetDeleteFunction (KeyType eType)
{
    return NiAnimationKey::GetDeleteFunction(ROTKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRotKey::InsertFunction NiRotKey::GetInsertFunction (KeyType eType)
{
    return NiAnimationKey::GetInsertFunction(ROTKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRotKey::SaveFunction NiRotKey::GetSaveFunction (KeyType eType)
{
    return NiAnimationKey::GetSaveFunction(ROTKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRotKey::FillDerivedValsFunction NiRotKey::GetFillDerivedFunction(
    KeyType eType)
{
    return NiAnimationKey::GetFillDerivedFunction(ROTKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiRotKey::ComputeMaxCurvature(NiAnimationKey*, UInt32)
{
    return 0.0f;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiRotKey::InterpolateD1(float, const NiAnimationKey*,
    const NiAnimationKey*, void*)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiRotKey::InterpolateD2(float, const NiAnimationKey*,
    const NiAnimationKey*, void*)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiRotKey::Copy(NiAnimationKey*, const NiAnimationKey*)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey* NiRotKey::CreateArray(UInt32 uiNumKeys)
{
    return 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiRotKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
}

#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPosKey.inl).
// Inline functions of NiPosKey.h; included at the end of it, like Gamebryo's NiPosKey.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::FillDerivedValsFunction NiPosKey::GetFillDerivedFunction(
    KeyType eType)
{
    return NiAnimationKey::GetFillDerivedFunction(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned char NiPosKey::GetKeySize(KeyType eType) 
{
     return NiAnimationKey::GetKeySize(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::CreateFunction NiPosKey::GetCreateFunction (KeyType eType)
{
    return NiAnimationKey::GetCreateFunction(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::CurvatureFunction NiPosKey::GetCurvatureFunction (
    KeyType eType)
{
    return NiAnimationKey::GetCurvatureFunction(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::InterpFunction NiPosKey::GetInterpFunction (KeyType eType)
{
    return NiAnimationKey::GetInterpFunction(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::InterpFunction NiPosKey::GetInterpD1Function (KeyType eType)
{
    return NiAnimationKey::GetInterpD1Function(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::InterpFunction NiPosKey::GetInterpD2Function (KeyType eType)
{
    return NiAnimationKey::GetInterpD2Function(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::EqualFunction NiPosKey::GetEqualFunction (KeyType eType)
{
    return NiAnimationKey::GetEqualFunction(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::SaveFunction NiPosKey::GetSaveFunction (KeyType eType)
{
    return NiAnimationKey::GetSaveFunction(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::CopyFunction NiPosKey::GetCopyFunction (KeyType eType)
{
    return NiAnimationKey::GetCopyFunction(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::ArrayFunction NiPosKey::GetArrayFunction (KeyType eType)
{
    return NiAnimationKey::GetArrayFunction(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::DeleteFunction NiPosKey::GetDeleteFunction (KeyType eType)
{
    return NiAnimationKey::GetDeleteFunction(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::InsertFunction NiPosKey::GetInsertFunction (KeyType eType)
{
    return NiAnimationKey::GetInsertFunction(POSKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPosKey::FillDerivedVals(NiAnimationKey*, UInt32, UInt8)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPosKey::Copy(NiAnimationKey*, const NiAnimationKey*)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey* NiPosKey::CreateArray(UInt32 uiNumKeys)
{
    return 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPosKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006BBB80 XB1.2.1 ? PC1.2 F0x00956ED0 PC1.1 F0x006EFC00 PC1.0 F0x006E9610 XB1.0 ?.
inline void NiPosKey::InterpolateD1(float, const NiAnimationKey*,
    const NiAnimationKey*, void* pResult)
{
    *(NiPoint3*)pResult = NiPoint3::ZERO;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006BBB80 XB1.2.1 ? PC1.2 F0x00956ED0 PC1.1 F0x006EFC00 PC1.0 F0x006E9610 XB1.0 ?.
inline void NiPosKey::InterpolateD2(float, const NiAnimationKey*,
    const NiAnimationKey*, void* pResult)
{
    *(NiPoint3*)pResult = NiPoint3::ZERO;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::NiPosKey()
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::NiPosKey(float time, const NiPoint3& pos)
    : NiAnimationKey(time), m_Pos(pos)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey::~NiPosKey()
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPosKey* NiPosKey::GetKeyAt(UInt32 index, UInt8 size)
{
    return (NiPosKey*)NiAnimationKey::GetKeyAt(index, size);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPosKey::SetPos(const NiPoint3& pos)
{
    m_Pos = pos;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPosKey::SetMaxCurvatureSampleSize(int sampleSize)
{
    ms_iSampleSize = sampleSize;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPosKey::GetMaxCurvatureSampleDelta()
{
    return ms_fSampleDelta;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiPosKey::GetPos() const
{
    return m_Pos;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoolKey.inl).
// Inline functions of NiBoolKey.h; included at the end of it, like Gamebryo's NiBoolKey.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned char NiBoolKey::GetKeySize(KeyType eType)
{
     return NiAnimationKey::GetKeySize(BOOLKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::InterpFunction NiBoolKey::GetInterpFunction (KeyType eType)
{
    return NiAnimationKey::GetInterpFunction(BOOLKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::CreateFunction NiBoolKey::GetCreateFunction (KeyType eType)
{
    return NiAnimationKey::GetCreateFunction(BOOLKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::EqualFunction NiBoolKey::GetEqualFunction (KeyType eType)
{
    return NiAnimationKey::GetEqualFunction(BOOLKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::CopyFunction NiBoolKey::GetCopyFunction (KeyType eType)
{
    return NiAnimationKey::GetCopyFunction(BOOLKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::ArrayFunction NiBoolKey::GetArrayFunction (KeyType eType)
{
    return NiAnimationKey::GetArrayFunction(BOOLKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::DeleteFunction NiBoolKey::GetDeleteFunction (KeyType eType)
{
    return NiAnimationKey::GetDeleteFunction(BOOLKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::InsertFunction NiBoolKey::GetInsertFunction (KeyType eType)
{
    return NiAnimationKey::GetInsertFunction(BOOLKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::SaveFunction NiBoolKey::GetSaveFunction (KeyType eType)
{
    return NiAnimationKey::GetSaveFunction(BOOLKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::FillDerivedValsFunction NiBoolKey::GetFillDerivedFunction(
    KeyType eType)
{
    return NiAnimationKey::GetFillDerivedFunction(BOOLKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBoolKey::FillDerivedVals(NiAnimationKey*, UInt32, UInt8)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBoolKey::ComputeMaxCurvature(NiAnimationKey*, UInt32)
{
    return 0.0f;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBoolKey::Copy(NiAnimationKey*, const NiAnimationKey*)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey* NiBoolKey::CreateArray(UInt32 uiNumKeys)
{
    return 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBoolKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006BDB90 XB1.2.1 ? PC1.2 F0x00958F70 PC1.1 F0x006EB2B0 PC1.0 F0x006EB480 XB1.0 ?.
inline void NiBoolKey::InterpolateD1(float, const NiAnimationKey*,
    const NiAnimationKey*, void* pResult)
{
    *(bool*)pResult = NiBoolKey::ms_bDefault;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006BDB90 XB1.2.1 ? PC1.2 F0x00958F70 PC1.1 F0x006EB2B0 PC1.0 F0x006EB480 XB1.0 ?.
inline void NiBoolKey::InterpolateD2(float, const NiAnimationKey*,
    const NiAnimationKey*, void* pResult)
{
    *(bool*)pResult = NiBoolKey::ms_bDefault;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::~NiBoolKey()
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::NiBoolKey()
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey::NiBoolKey(float time, const bool value)
    : NiAnimationKey(time), m_bBool(value)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBoolKey::SetBool(bool v)
{
    m_bBool = v;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolKey* NiBoolKey::GetKeyAt(UInt32 index, UInt8 size)
{
    return (NiBoolKey*)NiAnimationKey::GetKeyAt(index, size);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const bool NiBoolKey::GetBool() const
{
    return m_bBool;
}

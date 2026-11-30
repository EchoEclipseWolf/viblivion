// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiColorKey.inl).
// Inline functions of NiColorKey.h; included at the end of it, like Gamebryo's NiColorKey.inl.
#include <assert.h>

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned char NiColorKey::GetKeySize(KeyType eType) 
{
     return NiAnimationKey::GetKeySize(COLORKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey::InterpFunction NiColorKey::GetInterpFunction(KeyType eType)
{
    return NiAnimationKey::GetInterpFunction(COLORKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey::CreateFunction NiColorKey::GetCreateFunction(KeyType eType)
{
    return NiAnimationKey::GetCreateFunction(COLORKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey::SaveFunction NiColorKey::GetSaveFunction(KeyType eType)
{
    return NiAnimationKey::GetSaveFunction(COLORKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey::EqualFunction NiColorKey::GetEqualFunction(KeyType eType)
{
    return NiAnimationKey::GetEqualFunction(COLORKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey::CopyFunction NiColorKey::GetCopyFunction(KeyType eType)
{
    return NiAnimationKey::GetCopyFunction(COLORKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey::ArrayFunction NiColorKey::GetArrayFunction(KeyType eType)
{
    return NiAnimationKey::GetArrayFunction(COLORKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey::DeleteFunction NiColorKey::GetDeleteFunction(KeyType eType)
{
    return NiAnimationKey::GetDeleteFunction(COLORKEY, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiColorKey::Copy(NiAnimationKey*, const NiAnimationKey*)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAnimationKey* NiColorKey::CreateArray(UInt32 uiNumKeys)
{
    return 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiColorKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey::NiColorKey()
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey::NiColorKey(float time, const NiColorA& color)
    : NiAnimationKey(time), m_Color(color)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey::~NiColorKey()
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiColorA& NiColorKey::GetColor() const
{
    return m_Color;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorKey* NiColorKey::GetKeyAt(UInt32 index, UInt8 size)
{
    return (NiColorKey*)NiAnimationKey::GetKeyAt(index, size);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiColorKey::SetColor(const NiColorA& color)
{
    m_Color = color;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BE010 XB1.2.1 ? PC1.2 0x009593C0 PC1.1 0x006EB6A0 PC1.0 0x006EB8A0 XB1.0 ?.
inline void NiColorKey::Interpolate(float fTime, const NiAnimationKey* pKey0,
    const NiAnimationKey* pKey1, void* pResult)
{
    // This routine should never be called.
    assert( false );
    *(NiColorA*)pResult = NiColorA::BLACK;
}

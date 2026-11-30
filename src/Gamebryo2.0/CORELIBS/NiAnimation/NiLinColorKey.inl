// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLinColorKey.inl).
// Inline functions of NiLinColorKey.h; included at the end of it, like Gamebryo's NiLinColorKey.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiLinColorKey::NiLinColorKey ()
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiLinColorKey::NiLinColorKey (float fTime, const NiColorA& color)
    :
    NiColorKey(fTime,color)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiLinColorKey::Equal (const NiAnimationKey& key0,
    const NiAnimationKey& key1)
{
    return NiColorKey::Equal(key0,key1);
}

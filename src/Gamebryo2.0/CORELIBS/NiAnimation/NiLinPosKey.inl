// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLinPosKey.inl).
// Inline functions of NiLinPosKey.h; included at the end of it, like Gamebryo's NiLinPosKey.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiLinPosKey::NiLinPosKey ()
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiLinPosKey::NiLinPosKey (float fTime, const NiPoint3& pos)
    :
    NiPosKey(fTime,pos)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006BF3C0 XB1.2.1 ? PC1.2 0x0095A830 PC1.1 0x006ECA80 PC1.0 0x006EFD00 XB1.0 ?.
inline bool NiLinPosKey::Equal(const NiAnimationKey& key0, 
    const NiAnimationKey& key1)
{
    return NiPosKey::Equal(key0,key1);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiLinPosKey::FillDerivedVals (NiAnimationKey*, UInt32, 
    UInt8)
{
    // no derived values to fill in
}

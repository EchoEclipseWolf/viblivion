// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStepBoolKey.inl).
// Inline functions of NiStepBoolKey.h; included at the end of it, like Gamebryo's NiStepBoolKey.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiStepBoolKey::NiStepBoolKey ()
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiStepBoolKey::NiStepBoolKey (float fTime, const bool bBool)
    :
    NiBoolKey(fTime,bBool)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C1C50 XB1.2.1 ? PC1.2 0x0095D170 PC1.1 0x006EF050 PC1.0 0x006EF1B0 XB1.0 ?.
inline bool NiStepBoolKey::Equal(const NiAnimationKey& key0, 
    const NiAnimationKey& key1)
{
    return NiBoolKey::Equal(key0,key1);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiStepBoolKey::FillDerivedVals (NiAnimationKey*, UInt32, 
    UInt8)
{
    // no derived values to fill in
}

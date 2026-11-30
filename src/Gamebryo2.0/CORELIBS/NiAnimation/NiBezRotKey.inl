// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBezRotKey.inl).
// Inline functions of NiBezRotKey.h; included at the end of it, like Gamebryo's NiBezRotKey.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBezRotKey::NiBezRotKey ()
{
    // for streaming, members will be filled in by LoadBinary
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBezRotKey::NiBezRotKey (float fTime, float fAngle,
    const NiPoint3& axis)
    :
    NiRotKey(fTime,fAngle,axis)
{
    // additional members filled in by FillDerivedVals
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBezRotKey::NiBezRotKey (float fTime, const NiQuaternion& quat)
    :
    NiRotKey(fTime,quat)
{
    // additional members filled in by FillDerivedVals
}

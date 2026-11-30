// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkSweptTransform.inl).

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkReal hkSweptTransform::getBaseTime() const { return m_centerOfMass0(3); }

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkReal hkSweptTransform::getInterpolationValue(hkReal t) const { return (t - m_centerOfMass0(3)) * m_centerOfMass1(3); }

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkReal hkSweptTransform::getInterpolationValueHiAccuracy(hkReal t, hkReal deltaTimeAddon) const
{ hkReal dt = t - m_centerOfMass0(3); dt += deltaTimeAddon; return dt * m_centerOfMass1(3); }

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkReal hkSweptTransform::getInvDeltaTime() const { return m_centerOfMass1(3); }

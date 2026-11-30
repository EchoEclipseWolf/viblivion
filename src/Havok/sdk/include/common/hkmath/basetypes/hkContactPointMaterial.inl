// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/basetypes/hkContactPointMaterial.inl).

/* 3.1 keeps friction as 8.8 fixed point (setFriction scales by 256; hkSimpleContactConstraintData reads it back the same way) */
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float hkContactPointMaterial::getFriction() const
{
	return hkReal(m_friction) * (1.0f / 256.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int hkContactPointMaterial::getFriction8_8() const
{
	return m_friction;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float hkContactPointMaterial::getRestitution() const
{
	return hkReal(m_restitution) * (1.0f / 128.0f);
}

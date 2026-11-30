// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkLinearCastCollisionInput.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkLinearCastCollisionInput::hkLinearCastCollisionInput()
{
    m_maxExtraPenetration = HK_REAL_EPSILON;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkLinearCastCollisionInput::set(const hkProcessCollisionInput& input)
{
    hkCollisionInput* thisPtr = this;
    *thisPtr = input;
    m_config = input.m_config;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D9870 XB1.2.1 ? PC1.2 0x00731AB0 PC1.1 0x007C2D40 PC1.0 0x007C2CC0 XB1.0 ?.
inline void hkLinearCastCollisionInput::setPathAndTolerance(const hkVector4& path, float tolerance)
{
	m_path = path;
	m_cachedPathLength = path.length3();
	m_tolerance = tolerance;
}

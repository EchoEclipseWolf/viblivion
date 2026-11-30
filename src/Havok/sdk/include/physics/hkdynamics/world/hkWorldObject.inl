// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/world/hkWorldObject.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBool hkWorldObject::hasProperty( hkUint32 key ) const
{
	for (int i = 0; i < m_properties.getSize(); ++i)
	{
		if (m_properties[i].m_key == key)
		{
			return true;
		}
	}
	return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047F990 XB1.2.1 0x821AD7B0 PC1.2 0x0047F7B0 PC1.1 0x004784F0 PC1.0 0x004785F0 XB1.0 ?.
inline hkPropertyValue hkWorldObject::getProperty(hkUint32 key) const
{
    for (int i = 0; i < m_properties.m_size; ++i)
    {
        if (m_properties.m_data[i].m_key == key)
        {
            return m_properties.m_data[i].m_value;
        }
    }
    hkPropertyValue result;
    result.m_data = 0;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBool hkWorldObject::isAddedToWorld() const
{
	return m_world != HK_NULL;
}

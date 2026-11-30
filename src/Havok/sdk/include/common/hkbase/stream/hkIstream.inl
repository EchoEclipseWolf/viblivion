// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/stream/hkistream.inl).

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkStreamReader* hkIstream::getStreamReader()
{
	return m_streamReader;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkIstream::setStreamReader(hkStreamReader* v)
{
	m_streamReader = v;
}

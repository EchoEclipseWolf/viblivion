// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stopwatch/hkStopwatch.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const char* hkStopwatch::getName() const { return m_name; }

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE float hkStopwatch::getElapsedSeconds() const
{
	return divide64(getElapsedTicks(), getTicksPerSecond());
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE unsigned __int64 hkStopwatch::getElapsedTicks() const
{
	hkUint64 ticks = m_ticks_total;
	if (m_running_flag)
	{
		ticks += getTickCounter() - m_ticks_at_start;
	}
	return ticks;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkStopwatch::hkStopwatch(const char* name)
{
	m_name = name;
	reset();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBool hkStopwatch::isRunning() const
{
	return m_running_flag;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkStopwatch::reset()
{
	m_ticks_at_start = 0;
	m_ticks_total = 0;
	m_ticks_at_split = 0;
	m_split_total = 0;
	m_running_flag = false;
	m_num_timings = 0;
}

// Inline bodies.
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkStopwatch::start()
{
	m_running_flag = true;
	m_ticks_at_split = m_ticks_at_start = getTickCounter();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkStopwatch::stop()
{
	m_running_flag = false;
	hkUint64 ticks_now = getTickCounter();
	m_ticks_total += ticks_now - m_ticks_at_start;
	m_split_total += ticks_now - m_ticks_at_split;
	m_num_timings++;
}

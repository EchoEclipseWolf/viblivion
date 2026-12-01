// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/multithreaded/hkCriticalSection.inl).

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkCriticalSection::hkCriticalSection(int spinCount)
{
	InitializeCriticalSectionAndSpinCount(&m_section, spinCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkCriticalSection::~hkCriticalSection()
{
	DeleteCriticalSection(&m_section);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkCriticalSection::leave()
{
	LeaveCriticalSection(&m_section);
}

/* NT4+ API; windows.h was already included without _WIN32_WINNT >= 0x400 */
#if !defined(XENON) && defined(_WIN32)
extern "C" __declspec(dllimport) BOOL WINAPI TryEnterCriticalSection(LPCRITICAL_SECTION);
extern "C" __declspec(dllimport) void WINAPI EnterCriticalSection(LPCRITICAL_SECTION);
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A7720 XB1.2.1 0x827B30B8 PC1.2 0x006FFAB0 PC1.1 0x0074B880 PC1.0 0x0074B920 XB1.0 ?.
inline void hkCriticalSection::enter()
{
	if (TryEnterCriticalSection(&m_section))
	{
		return;
	}
	if (m_timeLocks)
	{
		HK_TIMER_BEGIN("CriticalLock", HK_NULL);
		EnterCriticalSection(&m_section);
		HK_TIMER_END();
	}
	else
	{
		EnterCriticalSection(&m_section);
	}
}

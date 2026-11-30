// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/debugutil/hkMonitorStream.h).
// x86 3.1 shape: a thread-local stream char* m_ptr[4] {begin, end, capacityMinus16, capacity} (TLS slot +0x1A0);
// timer commands are {name, time0, time1} with name prefixes Tt (begin) / Et (end) / Lt (begin list) / St (split) /
// lt (end list). The time is the low dword of rdtsc.
#ifndef HK_BASE_MONITOR_STREAM_H
#define HK_BASE_MONITOR_STREAM_H

#include <hkbase/types/hkBaseTypes.h>

// Type location src: FNV PDB.
class hkMonitorStream
{
public:
	// Type location src: inferred.
	struct Command
	{
		const char* m_commandAndMonitor;  // Name src: OR PDB
	};

	// Type location src: FNV PDB.
	struct TimerCommand : public Command
	{
		hkUint32 m_time0;  // Name src: OR PDB
		hkUint32 m_time1;  // Name src: OR PDB

		HK_FORCE_INLINE void setTime();
	};

	// Type location src: inferred.
	struct TimerBeginListCommand : public TimerCommand
	{
		const char* m_nameOfFirstSplit;  // Name src: OR PDB
	};

	// Name and members src: OR PDB.
	// Type location src: inferred.
	struct IdStringMapCommand : public Command
	{
		const char* m_id;  // Name src: OR PDB
		int m_sizeOfString;  // Name src: OR PDB
	};
	// Type location src: inferred.
	struct AddValueCommand : public Command
	{
		float m_value;  // Name src: OR PDB
	};

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE char*& begin() { return m_ptr[0]; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE char*& end() { return m_ptr[1]; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE char*& capacityMinus16() { return m_ptr[2]; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE char*& capacity() { return m_ptr[3]; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE hkBool memoryAvailable() { return end() < capacityMinus16(); }

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008BA9C0 XB1.2.1 0x827CB108 PC1.2 0x00712D50 PC1.1 0x0078C060 PC1.0 0x0078C2C0 XB1.0 ?.
	static void HK_CALL init();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008BA9F0 XB1.2.1 ? PC1.2 0x00712D80 PC1.1 0x0078C090 PC1.0 0x0078C2F0 XB1.0 ?.
	static void HK_CALL reset();
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x008BAA60 XB1.2.1 0x827CB1E8 PC1.2 0x00712DF0 PC1.1 0x0078C100 PC1.0 0x0078C360 XB1.0 ?.
	static void HK_CALL resize(int newSize);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008BAA10 XB1.2.1 0x827CB160 PC1.2 0x00712DA0 PC1.1 0x0078C0B0 PC1.0 0x0078C310 XB1.0 ?.
	static void HK_CALL quit();

private:
	static __declspec(thread) char* m_ptr[4];
public:
	static void* expandby(int);
};

// Command and type prefixes of the monitor stream strings.
#define HK_MONITOR_COMMAND_PUSH_DIR "Pd"
#define HK_MONITOR_COMMAND_POP_DIR "pd"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_MONITOR_COMMAND_BEGIN_LIST "L"
#define HK_MONITOR_COMMAND_SPLIT_LIST "S"
#define HK_MONITOR_COMMAND_END_LIST "l"
#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_TYPE_SINGLE "f"
#define HK_MONITOR_TYPE_INT "i"

#define HK_TIMER_INTERN(NAME, COMMAND, OBJECT) \
	{ \
		if (hkMonitorStream::memoryAvailable()) \
		{ \
			hkMonitorStream::TimerCommand* h_command = (hkMonitorStream::TimerCommand*)hkMonitorStream::end(); \
			h_command->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; \
			h_command->setTime(); \
			hkMonitorStream::end() = (char*)(h_command + 1); \
		} \
	}

#define HK_TIMER_INTERN_LIST(NAME1, NAME2, COMMAND, OBJECT) \
	{ \
		if (hkMonitorStream::memoryAvailable()) \
		{ \
			hkMonitorStream::TimerBeginListCommand* h_command = (hkMonitorStream::TimerBeginListCommand*)hkMonitorStream::end(); \
			h_command->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME1; \
			h_command->m_nameOfFirstSplit = NAME2; \
			h_command->setTime(); \
			hkMonitorStream::end() = (char*)(h_command + 1); \
		} \
	}

#define HK_TIMER_BEGIN(NAME, OBJECT) HK_TIMER_INTERN(NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT)
#define HK_TIMER_END() HK_TIMER_INTERN("", HK_MONITOR_COMMAND_END_TIMER, HK_NULL)
#define HK_TIMER_BEGIN_LIST(NAME, FIRSTITEM) HK_TIMER_INTERN_LIST(NAME, FIRSTITEM, HK_MONITOR_COMMAND_BEGIN_LIST, HK_NULL)
#define HK_TIMER_SPLIT_LIST(NEXTITEM) HK_TIMER_INTERN(NEXTITEM, HK_MONITOR_COMMAND_SPLIT_LIST, HK_NULL)
#define HK_TIMER_END_LIST() HK_TIMER_INTERN("", HK_MONITOR_COMMAND_END_LIST, HK_NULL)

#define HK_MONITOR_ADD_VALUE(NAME, VALUE, MONITOR_TYPE) \
	{ \
		if (hkMonitorStream::memoryAvailable()) \
		{ \
			hkMonitorStream::AddValueCommand* h_command = (hkMonitorStream::AddValueCommand*)hkMonitorStream::end(); \
			h_command->m_commandAndMonitor = "M" MONITOR_TYPE NAME; \
			h_command->m_value = (VALUE); \
			hkMonitorStream::end() = (char*)(h_command + 1); \
		} \
	}

#include <hkbase/debugutil/hkMonitorStream.inl>

#endif

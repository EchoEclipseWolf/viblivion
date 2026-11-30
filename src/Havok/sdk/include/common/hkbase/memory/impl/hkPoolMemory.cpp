// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/memory/impl/hkpoolmemory.h).
// Only the hkCriticalSection thread-local survives in the game from this object.

#include <hkbase/multithreaded/hkCriticalSection.h>

__declspec(thread) int hkCriticalSection::m_timeLocks;

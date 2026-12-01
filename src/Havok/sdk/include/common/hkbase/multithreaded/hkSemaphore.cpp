// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkSemaphore.obj).
// Win32 implementation.

#include <hkbase/multithreaded/hkSemaphore.h>

#if !defined(XENON) && defined(_WIN32)
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void*, long, long, const char*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
#endif

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F5870 XB1.2.1 ? PC1.2 0x0074DA70 PC1.1 0x007E7860 PC1.0 0x007E7710 XB1.0 ?.
hkSemaphore::hkSemaphore(int initialCount, int maxCount)
{
	m_semaphore = CreateSemaphoreA(HK_NULL, initialCount, maxCount, HK_NULL);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5890 XB1.2.1 ? PC1.2 0x0074DA90 PC1.1 0x007E7880 PC1.0 0x007E7730 XB1.0 ?.
hkSemaphore::~hkSemaphore()
{
	CloseHandle(m_semaphore);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F58A0 XB1.2.1 ? PC1.2 0x0074DAA0 PC1.1 0x007E7890 PC1.0 0x007E7740 XB1.0 ?.
void hkSemaphore::acquire()
{
	WaitForSingleObject(m_semaphore, 0xffffffff);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F58B0 XB1.2.1 0x828118E8 PC1.2 0x0074DAB0 PC1.1 0x007E78A0 PC1.0 0x007E7750 XB1.0 ?.
void hkSemaphore::release(int count)
{
	ReleaseSemaphore(m_semaphore, count, HK_NULL);
}

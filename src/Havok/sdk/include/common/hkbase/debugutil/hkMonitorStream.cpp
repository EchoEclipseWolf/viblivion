// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/debugutil/hkmonitorstream.h).
// Thread-local stream helpers.

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/memory/hkMemory.h>

// The thread's timer stream (TLS +0x1A0).
__declspec(thread) char* hkMonitorStream::m_ptr[4];

#if defined(XENON)
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A51600 PC1.2 - PC1.1 - PC1.0 - XB1.0 ? (Xbox .data). Name inferred; statically initialised to 0x8FFF1230 (64-bit time counter read by setTime).
volatile hkUint64* g_pHkXenonTimeCounter = (volatile hkUint64*)0x8FFF1230;
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BA9C0 XB1.2.1 0x827CB108 PC1.2 0x00712D50 PC1.1 0x0078C060 PC1.0 0x0078C2C0 XB1.0 ?.
void hkMonitorStream::init()
{
	hkMonitorStream::begin() = HK_NULL;
	hkMonitorStream::capacity() = HK_NULL;
	hkMonitorStream::end() = HK_NULL;
	hkMonitorStream::capacityMinus16() = HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BA9F0 XB1.2.1 ? PC1.2 0x00712D80 PC1.1 0x0078C090 PC1.0 0x0078C2F0 XB1.0 ?.
void hkMonitorStream::reset()
{
	hkMonitorStream::end() = hkMonitorStream::begin();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BAA10 XB1.2.1 0x827CB160 PC1.2 0x00712DA0 PC1.1 0x0078C0B0 PC1.0 0x0078C310 XB1.0 ?.
void hkMonitorStream::quit()
{
	if (hkMonitorStream::begin())
		hkMemory::getInstance().deallocate(hkMonitorStream::begin());
	hkMonitorStream::begin() = HK_NULL;
	hkMonitorStream::capacity() = HK_NULL;
	hkMonitorStream::end() = HK_NULL;
	hkMonitorStream::capacityMinus16() = HK_NULL;
}

// The +0x1AC slot holds the buffer end here and +0x1A8 the end less one command (16 bytes).
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BAA60 XB1.2.1 0x827CB1E8 PC1.2 0x00712DF0 PC1.1 0x0078C100 PC1.0 0x0078C360 XB1.0 ?.
void hkMonitorStream::resize(int newSize)
{
	if (newSize != hkMonitorStream::capacity() - hkMonitorStream::begin())
	{
		if (hkMonitorStream::begin())
			hkMemory::getInstance().deallocate(hkMonitorStream::begin());
		hkMonitorStream::begin() = (char*)hkMemory::getInstance().allocate(newSize, (HK_MEMORY_CLASS)0x18);
		hkMonitorStream::end() = hkMonitorStream::begin();
		hkMonitorStream::capacity() = hkMonitorStream::begin() + newSize;
		hkMonitorStream::capacityMinus16() = hkMonitorStream::capacity() - 16;
	}
}

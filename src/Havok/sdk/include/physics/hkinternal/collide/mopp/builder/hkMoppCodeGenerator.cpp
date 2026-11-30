// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppCodeGenerator.obj).

#include <hkbase/htl/hkArray.h>
#include <hkbase/string/hkString.h>
#include <hkinternal/collide/mopp/builder/hkMoppCodeGenerator.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <new>

// Writes one byte at the back of the buffer (the code is built from its end), growing when full.

// FUNCTION PC1.2.1 0x00956490 XB1.2.1 0x82884128 PC1.2 0x007AE7C0 PC1.1 0x00849420 PC1.0 0x00849340 XB1.0 ?.
hkMoppCodeGenerator::hkMoppCodeGenerator(int capacity)
{
	unsigned char* buffer = static_cast<unsigned char*>(hkMemory::getInstance().allocate(capacity, HK_MEMORY_CLASS_MOPP));
	m_capacity = capacity;
	m_buffer = buffer;
	m_writeOffset = 0;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009564D0 XB1.2.1 0x828841A8 PC1.2 0x007AE830 PC1.1 0x00849490 PC1.0 0x00849380 XB1.0 ?.
void hkMoppCodeGenerator::resize()
{
	const int newCapacity = m_capacity * 2;
	unsigned char* newBuffer = static_cast<unsigned char*>(hkMemory::getInstance().allocate(newCapacity, HK_MEMORY_CLASS_MOPP));
	hkString::memCpy(newBuffer + m_capacity, m_buffer, m_capacity);
	m_capacity = m_capacity * 2;
	hkMemory::getInstance().deallocate(m_buffer);
	m_buffer = newBuffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00956520 XB1.2.1 0x82884220 PC1.2 0x007AE880 PC1.1 0x008494E0 PC1.0 0x008493D0 XB1.0 ?.
void hkMoppCodeGenerator::addCode(int code)
{
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>(code); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00956550 XB1.2.1 ? PC1.2 F0x007AE8B0 PC1.1 F0x00849510 PC1.0 F0x00849400 XB1.0 ?.
// FUNCTION PC1.2.1 0x00956550 XB1.2.1 ? PC1.2 0x007AE8B0 PC1.1 0x00849510 PC1.0 0x00849400 XB1.0 ?.
void hkMoppCodeGenerator::addCommand4(int command, int offset)
{
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>(static_cast<unsigned char>(command) + static_cast<unsigned char>(offset)); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00956580 XB1.2.1 0x82884298 PC1.2 0x007AE8E0 PC1.1 0x00849540 PC1.0 0x00849430 XB1.0 ?.
void hkMoppCodeGenerator::addCommand8(int command, int param)
{
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>(param); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>(command); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009565E0 XB1.2.1 0x82884338 PC1.2 0x007AE940 PC1.1 0x008495A0 PC1.0 0x00849490 XB1.0 ?.
void hkMoppCodeGenerator::addCommand16(int command, int param)
{
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>(param); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>((param >> 8)); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>(command); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00956670 XB1.2.1 0x82884400 PC1.2 0x007AE9D0 PC1.1 0x00849630 PC1.0 0x00849520 XB1.0 ?.
void hkMoppCodeGenerator::addCommand24(int command, int param)
{
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>(param); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>((param >> 8)); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>((param >> 16)); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>(command); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00956730 XB1.2.1 0x82884508 PC1.2 0x007AEA90 PC1.1 0x008496F0 PC1.0 0x008495E0 XB1.0 ?.
void hkMoppCodeGenerator::addParam24(int param)
{
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>(param); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>((param >> 8)); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>((param >> 16)); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009567C0 XB1.2.1 0x828845E8 PC1.2 0x007AEB20 PC1.1 0x00849780 PC1.0 0x00849670 XB1.0 ?.
void hkMoppCodeGenerator::addCommand32(int command, unsigned int param)
{
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>(param); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>((param >> 8)); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>((param >> 16)); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>((param >> 24)); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
	do { m_buffer[m_capacity - m_writeOffset - 1] = static_cast<unsigned char>(command); ++m_writeOffset; if (m_writeOffset >= m_capacity) resize(); } while (0);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009568A0 XB1.2.1 0x82884728 PC1.2 0x007AEC00 PC1.1 0x00849860 PC1.0 0x00849750 XB1.0 ?.
hkMoppCode* hkMoppCodeGenerator::compileCode()
{
	const int byteCount = m_writeOffset;
	hkMoppCode* code = new hkMoppCode;
	code->m_data.reserveExactly(byteCount);
	code->m_data.setSize(byteCount);
	hkString::memCpy(code->m_data.begin(), m_buffer + m_capacity - m_writeOffset, byteCount);
	hkMemory::getInstance().deallocate(m_buffer);
	m_writeOffset = 0;
	m_capacity = byteCount;
	return code;
}

// FUNCTION PC1.2.1 0x009558A0 XB1.2.1 ? PC1.2 0x007AE800 PC1.1 0x00849460 PC1.0 0x00848750 XB1.0 ?.

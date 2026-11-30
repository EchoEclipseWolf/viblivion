// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stream/impl/hkStdioStreamReader.cxx).
#ifndef HK_SDK_COMMON_HKBASE_STREAM_IMPL_HKSTDIOSTREAMREADER_CXX
#define HK_SDK_COMMON_HKBASE_STREAM_IMPL_HKSTDIOSTREAMREADER_CXX
#include <hkbase/hkBase.h>
#include <hkbase/stream/impl/hkSeekableStreamReader.h>

#include <stdio.h>

// Type location src: FNV PDB.
class hkStdioStreamReader : public hkSeekableStreamReader
{
public:
	// Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x008BB120 XB1.2.1 ? PC1.2 0x007134E0 PC1.1 0x0078C780 PC1.0 0x0078C9E0 XB1.0 ?.
	hkStdioStreamReader(const char* nameIn);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkStdioStreamReader() { if (m_handle) { fclose(m_handle); } }
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x008BB190 XB1.2.1 ? PC1.2 0x00713550 PC1.1 0x0078C7F0 PC1.0 0x0078CA50 XB1.0 ?.
	virtual int read(void* buf, int nbytes);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008BB1C0 XB1.2.1 ? PC1.2 0x00713580 PC1.1 0x0078C820 PC1.0 0x0078CA80 XB1.0 ?.
	virtual hkBool isOk() const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
	virtual hkBool seekTellSupported() const;
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x008BB1D0 XB1.2.1 ? PC1.2 0x00713590 PC1.1 0x0078C830 PC1.0 0x0078CA90 XB1.0 ?.
	virtual hkResult seek(int offset, hkStreamReader::SeekWhence whence);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008BB1F0 XB1.2.1 ? PC1.2 0x007135B0 PC1.1 0x0078C850 PC1.0 0x0078CAB0 XB1.0 ?.
	virtual int tell() const;
	_iobuf* m_handle;  // +0xC. Name src: OR PDB
	hkBool m_isOk;  // +0x10. Name src: OR PDB
};


// FUNCTION PC1.2.1 0x008BB200 XB1.2.1 0x827CB570 PC1.2 0x007135C0 PC1.1 0x0078C860 PC1.0 0x0078CAC0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB1F0 XB1.2.1 ? PC1.2 0x007135B0 PC1.1 0x0078C850 PC1.0 0x0078CAB0 XB1.0 ?.
int hkStdioStreamReader::tell() const
{
	return ftell(m_handle);
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BB120 XB1.2.1 ? PC1.2 0x007134E0 PC1.1 0x0078C780 PC1.0 0x0078C9E0 XB1.0 ?.
hkStdioStreamReader::hkStdioStreamReader(const char* nameIn)
	: m_isOk(true)
{
	m_handle = fopen(nameIn, "rb");
	m_isOk = m_handle != 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BB190 XB1.2.1 ? PC1.2 0x00713550 PC1.1 0x0078C7F0 PC1.0 0x0078CA50 XB1.0 ?.
int hkStdioStreamReader::read(void* buf, int nbytes)
{
	int n = fread(buf, 1, nbytes, m_handle);
	if (n <= 0)
	{
		m_isOk = false;
	}
	return n;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB1C0 XB1.2.1 ? PC1.2 0x00713580 PC1.1 0x0078C820 PC1.0 0x0078CA80 XB1.0 ?.
hkBool hkStdioStreamReader::isOk() const
{
	return m_isOk;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BB1D0 XB1.2.1 ? PC1.2 0x00713590 PC1.1 0x0078C830 PC1.0 0x0078CA90 XB1.0 ?.
hkResult hkStdioStreamReader::seek(int offset, hkStreamReader::SeekWhence whence)
{
	return fseek(m_handle, offset, whence) == 0 ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkStdioStreamReader::seekTellSupported() const
{
    return true;
}

#endif

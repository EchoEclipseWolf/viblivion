// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stream/impl/hkStdioStreamWriter.cxx).
#ifndef HK_SDK_COMMON_HKBASE_STREAM_IMPL_HKSTDIOSTREAMWRITER_CXX
#define HK_SDK_COMMON_HKBASE_STREAM_IMPL_HKSTDIOSTREAMWRITER_CXX
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkStreamWriter.h>

#include <stdio.h>

// Type location src: FNV PDB.
class hkStdioStreamWriter : public hkStreamWriter
{
public:
	// FUNCTION PC1.2.1 0x008BB2B0 XB1.2.1 0x827CB5D8 PC1.2 0x00713670 PC1.1 0x0078C910 PC1.0 0x0078CB70 XB1.0 ?.
	hkStdioStreamWriter(const char* filename);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkStdioStreamWriter() { close(); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008BB320 XB1.2.1 0x827CB638 PC1.2 0x007136E0 PC1.1 0x0078C980 PC1.0 0x0078CBE0 XB1.0 ?.
	void close();
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x008BB2E0 XB1.2.1 0x827CB698 PC1.2 0x007136A0 PC1.1 0x0078C940 PC1.0 0x0078CBA0 XB1.0 ?.
	virtual int write(const void* buf, int nbytes);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008BB350 XB1.2.1 0x827CB700 PC1.2 0x00713710 PC1.1 0x0078C9B0 PC1.0 0x0078CC10 XB1.0 ?.
	virtual void flush();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008BB360 XB1.2.1 0x827CB718 PC1.2 0x00713720 PC1.1 0x0078C9C0 PC1.0 0x0078CC20 XB1.0 ?.
	virtual hkBool isOk() const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
	virtual hkBool seekTellSupported() const;
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x008BB380 XB1.2.1 0x827CB730 PC1.2 0x00713750 PC1.1 0x0078C9E0 PC1.0 0x0078CC40 XB1.0 ?.
	virtual hkResult seek(int offset, hkStreamWriter::SeekWhence whence);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008BB3A0 XB1.2.1 ? PC1.2 0x00713770 PC1.1 0x0078CA00 PC1.0 0x0078CC60 XB1.0 ?.
	virtual int tell() const;
protected:
	_iobuf* m_handle;  // +0x8. Name src: OR PDB
	hkBool m_owned;  // +0xC. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB320 XB1.2.1 0x827CB638 PC1.2 0x007136E0 PC1.1 0x0078C980 PC1.0 0x0078CBE0 XB1.0 ?.
void hkStdioStreamWriter::close()
{
	if (m_handle > 0 && m_owned)
	{
		fclose(m_handle);
	}
	m_handle = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB350 XB1.2.1 0x827CB700 PC1.2 0x00713710 PC1.1 0x0078C9B0 PC1.0 0x0078CC10 XB1.0 ?.
void hkStdioStreamWriter::flush()
{
	if (m_handle)
		fflush(m_handle);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB3A0 XB1.2.1 ? PC1.2 0x00713770 PC1.1 0x0078CA00 PC1.0 0x0078CC60 XB1.0 ?.
int hkStdioStreamWriter::tell() const
{
	return ftell(m_handle);
}

// FUNCTION PC1.2.1 0x008BB2B0 XB1.2.1 0x827CB5D8 PC1.2 0x00713670 PC1.1 0x0078C910 PC1.0 0x0078CB70 XB1.0 ?.
hkStdioStreamWriter::hkStdioStreamWriter(const char* filename)
{
	m_owned = true;
	m_handle = fopen(filename, "wb");
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BB2E0 XB1.2.1 0x827CB698 PC1.2 0x007136A0 PC1.1 0x0078C940 PC1.0 0x0078CBA0 XB1.0 ?.
int hkStdioStreamWriter::write(const void* buf, int nbytes)
{
	if (m_handle)
	{
		int n = fwrite(buf, 1, nbytes, m_handle);
		if (n <= 0)
		{
			close();
		}
		return n;
	}
	return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB360 XB1.2.1 0x827CB718 PC1.2 0x00713720 PC1.1 0x0078C9C0 PC1.0 0x0078CC20 XB1.0 ?.
hkBool hkStdioStreamWriter::isOk() const
{
	return m_handle != 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BB380 XB1.2.1 0x827CB730 PC1.2 0x00713750 PC1.1 0x0078C9E0 PC1.0 0x0078CC40 XB1.0 ?.
hkResult hkStdioStreamWriter::seek(int offset, hkStreamWriter::SeekWhence whence)
{
	return fseek(m_handle, offset, whence) == 0 ? HK_SUCCESS : HK_FAILURE;
}

// FUNCTION PC1.2.1 0x008BB3B0 XB1.2.1 0x827CB768 PC1.2 0x00713780 PC1.1 0x0078CA10 PC1.0 0x0078CC70 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkStdioStreamWriter::seekTellSupported() const
{
    return true;
}

#endif

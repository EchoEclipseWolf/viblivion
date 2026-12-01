// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/stream/hkostream.h).

#include <hkbase/stream/hkOstream.h>
#include <hkbase/stream/hkStreambufFactory.h>
#include <hkbase/stream/hkStreamWriter.h>
#include <hkbase/stream/impl/hkArrayStreamWriter.h>
#include <hkbase/stream/impl/hkBufferedStreamWriter.h>
#include <hkbase/string/hkString.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC000 XB1.2.1 0x828737E0 PC1.2 0x007143A0 PC1.1 0x0078D630 PC1.0 0x0078D890 XB1.0 ?.
hkOstream::~hkOstream()
{
    if (m_writer)
    {
        m_writer->removeReference();
    }
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0078D850 PC1.0 0x0078DAA0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BBF80 XB1.2.1 0x827CC918 PC1.2 0x00714320 PC1.1 0x0078D5B0 PC1.0 0x0078D810 XB1.0 ?.
hkOstream::hkOstream(const char* fileName)
{
    m_writer = hkStreambufFactory::s_instance->openWriter(fileName);
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008BBEE0 XB1.2.1 0x827CC7F8 PC1.2 0x00714280 PC1.1 0x0078D510 PC1.0 0x0078D770 XB1.0 ?.
void HK_CALL hkOstream::printf(const char* fmt, ...)
{
    char buf[1024];
#ifdef _WIN32
    char* args = reinterpret_cast<char*>(&fmt) + sizeof(fmt);  /* va_start */
    hkString::vsnprintf(buf, sizeof(buf), fmt, args);
#else
    va_list args;
    va_start(args, fmt);
    hkString::vsnprintf(buf, sizeof(buf), fmt, &args);
    va_end(args);
#endif
    *this << buf;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BBFB0 XB1.2.1 0x827CC978 PC1.2 0x00714350 PC1.1 0x0078D5E0 PC1.0 0x0078D840 XB1.0 ?.
hkOstream::hkOstream(void* mem, int memSize, hkBool isString)
    : m_writer(new hkBufferedStreamWriter(mem, memSize, isString))
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BC270 XB1.2.1 0x827CCC28 PC1.2 0x00714610 PC1.1 0x0078D8A0 PC1.0 0x0078DAF0 XB1.0 ?.
hkOstream::hkOstream(hkArray<char>& buf)
    : m_writer(new hkArrayStreamWriter(&buf, hkArrayStreamWriter::ARRAY_BORROW))
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BBD90 XB1.2.1 0x827CC6D0 PC1.2 0x00714130 PC1.1 0x0078D3C0 PC1.0 0x0078D620 XB1.0 ?.
hkOstream& hkOstream::operator<<(char C)
{
	m_writer->write(&C, 1);
	return *this;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static void HK_CALL writeString(hkStreamWriter* sb, const char* s)
{
	if (s)
	{
		sb->write(const_cast<char*>(s), hkString::strLen(s));
	}
	else
	{
		sb->write(const_cast<char*>("(null)"), 6);
	}
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BBDB0 XB1.2.1 0x827CC658 PC1.2 0x00714150 PC1.1 0x0078D3E0 PC1.0 0x0078D640 XB1.0 ?.
hkOstream& hkOstream::operator<<(const char* S)
{
	writeString(m_writer, S);
	return *this;
}

// Name & args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008BBE00 XB1.2.1 0x827CC758 PC1.2 0x007141A0 PC1.1 0x0078D430 PC1.0 0x0078D690 XB1.0 ?.
hkOstream& hkOstream::operator<<(int I)
{
	char buf[1024];
	hkString::snprintf(buf, sizeof(buf), "%i", I);
	return *this << buf;
}

// Name & args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008BBE70 XB1.2.1 0x827CC7A8 PC1.2 0x00714210 PC1.1 0x0078D4A0 PC1.0 0x0078D700 XB1.0 ?.
hkOstream& hkOstream::operator<<(unsigned int I)
{
	char buf[1024];
	hkString::snprintf(buf, sizeof(buf), "%u", I);
	return *this << buf;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BBF50 XB1.2.1 ? PC1.2 0x007142F0 PC1.1 0x0078D580 PC1.0 0x0078D7E0 XB1.0 ?.
hkOstream::hkOstream(hkStreamWriter* writer)
    : m_writer(writer)
{
    m_writer->addReference();
}

// FUNCTION PC1.2.1 0x008BC030 XB1.2.1 0x827CC9F8 PC1.2 0x007143D0 PC1.1 0x0078D660 PC1.0 0x0078D8C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x008BC310 XB1.2.1 0x827CCDB0 PC1.2 0x007146B0 PC1.1 0x0078D940 PC1.0 0x0078DB90 XB1.0 ?.
// (compiler-generated scalar deleting destructor of hkArray<char>, emitted for `delete m_arr` in ~hkArrayStreamWriter)

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC0A0 XB1.2.1 ? PC1.2 0x00714440 PC1.1 0x0078D6D0 PC1.0 0x0078D920 XB1.0 ?.
void hkArrayStreamWriter::clear()
{
    m_arr->clear();
    m_offset = 0;
    nullTerminate();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BC0F0 XB1.2.1 ? PC1.2 0x00714490 PC1.1 0x0078D720 PC1.0 0x0078D970 XB1.0 ?.
int hkArrayStreamWriter::write(const void* mem, int size)
{
    int spaceLeft = m_arr->getSize() - m_offset;
    if (size > spaceLeft)
    {
        int newSize = size + m_arr->getSize() - spaceLeft;
        m_arr->reserve(1 + newSize);
        m_arr->m_size = newSize;
        m_arr->begin()[newSize] = 0;
    }
    else if (m_arr->getCapacity() > m_arr->getSize())
    {
        m_arr->begin()[m_arr->getSize()] = 0;
    }
    char* dst = m_arr->begin() + m_offset;
    hkString::memCpy(dst, mem, size);
    m_offset += size;
    return size;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BC180 XB1.2.1 ? PC1.2 0x00714520 PC1.1 0x0078D7B0 PC1.0 0x0078DA00 XB1.0 ?.
hkResult hkArrayStreamWriter::seek(int offset, hkStreamWriter::SeekWhence whence)
{
    int absoluteOffset = m_offset;
    switch (whence)
    {
        case STREAM_SET:
            absoluteOffset = offset;
            break;
        case STREAM_CUR:
            absoluteOffset = m_offset + offset;
            break;
        case STREAM_END:
            absoluteOffset = m_arr->getSize() - offset;
            break;
    }
    if (absoluteOffset >= 0)
    {
        if (absoluteOffset > m_arr->getSize())
        {
            const char zero = 0;
            m_arr->setSize(absoluteOffset + 1, zero);
            m_arr->setSizeUnchecked(absoluteOffset);
        }
        m_offset = absoluteOffset;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0088D370 XB1.2.1 ? PC1.2 0x00714430 PC1.1 0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
int hkArrayStreamWriter::tell() const
{
    return m_offset;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkArrayStreamWriter::seekTellSupported() const
{
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00918060 XB1.2.1 ? PC1.2 F0x007703E0 PC1.1 F0x007FF780 PC1.0 F0x00809D10 XB1.0 ?.
hkBool hkOstream::isOk() const
{
    return m_writer->isOk();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00918390 XB1.2.1 ? PC1.2 F0x00770690 PC1.1 F0x0083A9B0 PC1.0 F0x00809FC0 XB1.0 ?.
int hkOstream::write(const char* buf, int nbytes)
{
    return m_writer->write(buf, nbytes);
}

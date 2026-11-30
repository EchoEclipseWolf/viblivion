// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkBufferedStreamWriter.obj).

#include <hkbase/memory/hkMemory.h>
#include <hkbase/stream/impl/hkBufferedStreamWriter.h>
#include <hkbase/string/hkString.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5C80 XB1.2.1 0x82811F68 PC1.2 0x0074DE80 PC1.1 0x007E7C70 PC1.0 0x007E7B20 XB1.0 ?.
int hkBufferedStreamWriter::flushBuffer()
{
    if (m_stream)
    {
        const int byteCount = m_bufSize;
        int bytesWritten = 0;
        while (bytesWritten < byteCount)
        {
            const int thisWrite = m_stream->write(m_buf + bytesWritten, byteCount - bytesWritten);
            bytesWritten += thisWrite;
            if (thisWrite == 0)
            {
                return bytesWritten;
            }
        }
        m_bufSize = 0;
        return bytesWritten;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5D90 XB1.2.1 0x828120A8 PC1.2 0x0074DF90 PC1.1 0x007E7D80 PC1.0 0x007E7C30 XB1.0 ?.
void hkBufferedStreamWriter::flush()
{
    flushBuffer();
    if (m_stream)
    {
        m_stream->flush();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5DB0 XB1.2.1 0x828120F8 PC1.2 0x0074DFB0 PC1.1 0x007E7DA0 PC1.0 0x007E7C50 XB1.0 ?.
hkBool hkBufferedStreamWriter::isOk() const
{
    return m_stream ? m_stream->isOk() : hkBool(m_bufSize != m_bufCapacity);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5DF0 XB1.2.1 0x82812170 PC1.2 0x0074DFF0 PC1.1 F0x007FF7B0 PC1.0 0x007E7C90 XB1.0 ?.
hkBool hkBufferedStreamWriter::seekTellSupported() const
{
    return m_stream->seekTellSupported();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F5E10 XB1.2.1 0x828121B0 PC1.2 0x0074E010 PC1.1 0x007E7DE0 PC1.0 0x007E7CB0 XB1.0 ?.
hkResult hkBufferedStreamWriter::seek(int relOffset, SeekWhence whence)
{
    flushBuffer();
    return m_stream->seek(relOffset, whence);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5E30 XB1.2.1 0x828121F0 PC1.2 0x0074E030 PC1.1 0x007E7E00 PC1.0 0x007E7CD0 XB1.0 ?.
int hkBufferedStreamWriter::tell() const
{
    const int childPosition = m_stream->tell();
    if (childPosition >= 0)
    {
        return childPosition + m_bufSize;
    }
    return -1;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F5E50 XB1.2.1 0x82812248 PC1.2 0x0074E050 PC1.1 0x007E7E20 PC1.0 0x007E7CF0 XB1.0 ?.
hkBufferedStreamWriter::hkBufferedStreamWriter(void* mem, int memSize, hkBool memoryIsString)
{
    m_stream = 0;
    m_buf = static_cast<char*>(mem);
    m_bufSize = 0;
    m_bufCapacity = memoryIsString ? memSize - 1 : memSize;
    m_ownBuffer = false;
    if (memoryIsString)
    {
        hkString::memSet(mem, 0, memSize);
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F5F10 XB1.2.1 0x82812398 PC1.2 0x0074E110 PC1.1 0x007E7EE0 PC1.0 0x007E7DB0 XB1.0 ?.
hkBufferedStreamWriter::hkBufferedStreamWriter(hkStreamWriter* s, int bufSize)
{
    m_stream = s;
    m_ownBuffer = true;
    if (m_stream != 0) m_stream->addReference();
    m_buf = static_cast<char*>(hkMemory::getInstance().alignedAllocate(64, bufSize, (HK_MEMORY_CLASS)0x17));
    m_bufSize = 0;
    m_bufCapacity = bufSize;
}

// FUNCTION PC1.2.1 0x008F5EB0 XB1.2.1 0x828122D8 PC1.2 0x0074E0B0 PC1.1 0x007E7E80 PC1.0 0x007E7D50 XB1.0 ?.
hkBufferedStreamWriter::~hkBufferedStreamWriter()
{
    flushBuffer();
#ifndef XENON  // The game's destructor has no separate stream flush.
    if (m_stream)
    {
        m_stream->flush();
    }
#endif
    if (m_stream)
    {
        m_stream->removeReference();
    }
    if (m_ownBuffer)
    {
        hkMemory::getInstance().alignedDeallocate(m_buf);
    }
}

// FUNCTION PC1.2.1 0x008F5F70 XB1.2.1 0x82812448 PC1.2 0x0074E170 PC1.1 0x007E7F40 PC1.0 0x007E7E10 XB1.0 ?.
// (compiler-generated scalar deleting destructor; emitted from the vtable)

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F5CD0 XB1.2.1 0x82811FF0 PC1.2 0x0074DED0 PC1.1 0x007E7CC0 PC1.0 0x007E7B70 XB1.0 ?.
int hkBufferedStreamWriter::write(const void* mem, int memSize)
{
    int bytesLeft = memSize;
    int bytesSpare = m_bufCapacity - m_bufSize;
    const char* source = static_cast<const char*>(mem);
    while (bytesLeft > bytesSpare)
    {
        hkString::memCpy(m_buf + m_bufSize, source, bytesSpare);
        source += bytesSpare;
        m_bufSize += bytesSpare;
        bytesLeft -= bytesSpare;
        const int bytesInBuffer = m_bufSize;
        if (flushBuffer() != bytesInBuffer)
        {
            return memSize - bytesLeft;
        }
        bytesSpare = m_bufCapacity - m_bufSize;
    }
    hkString::memCpy(m_buf + m_bufSize, source, bytesLeft);
    m_bufSize += bytesLeft;
    return memSize;
}

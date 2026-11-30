// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkBufferedStreamReader.obj).

#include <hkbase/stream/impl/hkBufferedStreamReader.h>
#include <hkbase/string/hkString.h>
#include <hkbase/types/hkBaseTypes.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008F58D0 XB1.2.1 0x828118F8 PC1.2 0x0074DAD0 PC1.1 0x007E78C0 PC1.0 0x007E7770 XB1.0 ?.
void hkBufferedStreamReader::prepareBufferForRefill()
{
    const int bufferBlockSize = 512;
    if (m_buf.markPos < 0)
    {
        m_buf.current = 0;
        m_buf.size = 0;
    }
    else if (m_buf.current - m_buf.markPos > m_buf.markLimit)
    {
        m_buf.current = 0;
        m_buf.size = 0;
        m_buf.markPos = -1;
        m_buf.markLimit = -1;
    }
    else if (m_buf.markPos > 0)
    {
        const int nbytesMarked = m_buf.current - m_buf.markPos;
        const int rounded = nbytesMarked % bufferBlockSize;
        const int destPos = rounded ? bufferBlockSize - rounded : 0;
        hkString::memMove(m_buf.begin + destPos,
                          m_buf.begin + m_buf.markPos,
                          nbytesMarked);
        m_buf.markPos = destPos;
        const int blocksUsed = (nbytesMarked / bufferBlockSize) +
                               (rounded ? 1 : 0);
        m_buf.current = blocksUsed * bufferBlockSize;
        m_buf.size = m_buf.current;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5970 XB1.2.1 ? PC1.2 0x0074DB70 PC1.1 0x007E7960 PC1.0 0x007E7810 XB1.0 ?.
hkResult hkBufferedStreamReader::refillBuffer()
{
    if (m_stream->isOk() == false)
    {
        return HK_FAILURE;
    }
    prepareBufferForRefill();

    const int nbytes = m_buf.capacity - m_buf.size;
    int bytesRead = 0;
    while (bytesRead < nbytes)
    {
        const int thisRead = m_stream->read(m_buf.begin + m_buf.current,
                                            nbytes);
        bytesRead += thisRead;
        m_buf.size += thisRead;
        if (thisRead != nbytes)
        {
            return bytesRead ? HK_SUCCESS : HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F59E0 XB1.2.1 0x828119B0 PC1.2 0x0074DBE0 PC1.1 0x007E79D0 PC1.0 0x007E7880 XB1.0 ?.
int hkBufferedStreamReader::read(void* buf, int nbytes)
{
    int bytesLeft = nbytes;
    int bytesAvailable = m_buf.size - m_buf.current;
    char* destination = static_cast<char*>(buf);

    while (bytesLeft > bytesAvailable)
    {
        hkString::memCpy(destination, m_buf.begin + m_buf.current,
                         bytesAvailable);
        destination += bytesAvailable;
        bytesLeft -= bytesAvailable;
        m_buf.current += bytesAvailable;
        if (refillBuffer() != HK_SUCCESS)
        {
            return nbytes - bytesLeft;
        }
        bytesAvailable = m_buf.size - m_buf.current;
    }

    hkString::memCpy(destination, m_buf.begin + m_buf.current, bytesLeft);
    m_buf.current += bytesLeft;
    return nbytes;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F5A70 XB1.2.1 0x82811A70 PC1.2 0x0074DC70 PC1.1 0x007E7A60 PC1.0 0x007E7910 XB1.0 ?.
int hkBufferedStreamReader::skip(int nbytes)
{
    int bytesLeft = nbytes;
    int bytesAvailable = m_buf.size - m_buf.current;
    while (bytesLeft > bytesAvailable)
    {
        bytesLeft -= bytesAvailable;
        if (refillBuffer() != HK_SUCCESS)
        {
            return nbytes - bytesLeft;
        }
        bytesAvailable = m_buf.size - m_buf.current;
    }
    m_buf.current += bytesLeft;
    return nbytes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5AC0 XB1.2.1 0x82811AF0 PC1.2 0x0074DCC0 PC1.1 0x007E7AB0 PC1.0 0x007E7960 XB1.0 ?.
hkBool hkBufferedStreamReader::isOk() const
{
    return m_buf.current != m_buf.size || m_stream->isOk();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5B00 XB1.2.1 ? PC1.2 0x0074DD00 PC1.1 0x007E7AF0 PC1.0 0x007E79A0 XB1.0 ?.
hkBool hkBufferedStreamReader::markSupported() const
{
    return m_buf.capacity != 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F5B20 XB1.2.1 ? PC1.2 0x0074DD20 PC1.1 0x007E7B10 PC1.0 0x007E79C0 XB1.0 ?.
hkResult hkBufferedStreamReader::setMark(int markLimit)
{
    m_buf.markPos = m_buf.current;
    m_buf.markLimit = markLimit;
    return markLimit <= m_buf.capacity ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5B40 XB1.2.1 ? PC1.2 0x0074DD40 PC1.1 0x007E7B30 PC1.0 0x007E79E0 XB1.0 ?.
hkResult hkBufferedStreamReader::rewindToMark()
{
    if (m_buf.markPos >= 0)
    {
        m_buf.current = m_buf.markPos;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5B60 XB1.2.1 0x82811BD8 PC1.2 0x0074DD60 PC1.1 0x007E7B50 PC1.0 0x007E7A00 XB1.0 ?.
hkBool hkBufferedStreamReader::seekTellSupported() const
{
    return m_stream->seekTellSupported();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F5B80 XB1.2.1 0x82811C18 PC1.2 0x0074DD80 PC1.1 0x007E7B70 PC1.0 0x007E7A20 XB1.0 ?.
hkResult hkBufferedStreamReader::seek(int offset, SeekWhence whence)
{
    m_buf.markPos = -1;
    m_buf.markLimit = -1;
    m_buf.current = 0;
    m_buf.size = 0;
    return m_stream->seek(offset, whence);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008F5BA0 XB1.2.1 0x82811C48 PC1.2 0x0074DDA0 PC1.1 0x007E7B90 PC1.0 0x007E7A40 XB1.0 ?.
int hkBufferedStreamReader::tell() const
{
    const int childPos = m_stream->tell();
    if (childPos >= 0)
    {
        const int buffered = m_buf.size - m_buf.current;
        return childPos - buffered;
    }
    return -1;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008F5BC0 XB1.2.1 0x82811CA8 PC1.2 0x0074DDC0 PC1.1 0x007E7BB0 PC1.0 0x007E7A60 XB1.0 ?.
hkBufferedStreamReader::hkBufferedStreamReader(hkStreamReader* s, int bufSize)
    : m_stream(s), m_buf(bufSize)
{
    m_stream->addReference();
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBufferedStreamReader::Buffer::~Buffer()
{
    hkMemory::getInstance().alignedDeallocate(begin);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBufferedStreamReader::~hkBufferedStreamReader()
{
    m_stream->removeReference();
}

// FUNCTION PC1.2.1 0x008F5C20 XB1.2.1 0x82811D28 PC1.2 0x0074DE20 PC1.1 0x007E7C10 PC1.0 0x007E7AC0 XB1.0 ?.

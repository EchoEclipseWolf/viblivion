// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkSocket.obj).

#include <hkbase/stream/hkSocket.h>
#include <hkbase/stream/impl/hkSubStreamWriter.h>
#include <hkbase/stream/impl/hkBsdSocket.h>

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00917FE0 XB1.2.1 0x8283CA88 PC1.2 0x00770320 PC1.1 0x00809D80 PC1.0 0x00809C50 XB1.0 ?.
hkSocket* HK_CALL hkSocketCreate()
{
	return new hkBsdSocket();
}

// GLOBAL PC1.2.1 0x00B3004C XB1.2.1 ? PC1.2 0x00B25E5C PC1.1 0x00AE6F40 PC1.0 0x00AD1930 XB1.0 ? hkSocket::s_create. Name src: inferred
hkSocket* (HK_CALL* hkSocket::s_create)() = hkSocketCreate;


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918100 XB1.2.1 ? PC1.2 0x00770400 PC1.1 0x00809E40 PC1.0 0x00809D30 XB1.0 ?.
hkSocket::hkSocket()
{
    m_reader.m_socket = this;
    m_writer.m_socket = this;
}

// FUNCTION PC1.2.1 0x00918150 XB1.2.1 0x8283CC38 PC1.2 0x00770450 PC1.1 0x00809E90 PC1.0 0x00809D80 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918140 XB1.2.1 ? PC1.2 0x00770440 PC1.1 0x00809E80 PC1.0 0x00809D70 XB1.0 ?.
hkResult hkSocket::asyncSelect(void*, hkUint32, SOCKET_EVENTS)
{
    return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009180D0 XB1.2.1 ? PC1.2 F0x00713420 PC1.1 F0x008340C0 PC1.0 F0x00809D10 XB1.0 ?.
// FUNCTION PC1.2.1 0x00918010 XB1.2.1 0x8283CAD8 PC1.2 0x00770340 PC1.1 0x00809DA0 PC1.0 0x00809C70 XB1.0 ?.
int hkSocket::ReaderAdapter::read(void* buf, int byteCount)
{
	char* bytes = static_cast<char*>(buf);
	int size = 0;
	while (size < byteCount)
	{
		int readCount = m_socket->read(bytes + size, byteCount - size);
		size += readCount;
		if (readCount == 0)
		{
			return size;
		}
	}
	return byteCount;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00918060 XB1.2.1 ? PC1.2 0x007703E0 PC1.1 F0x007FF780 PC1.0 0x00809D10 XB1.0 ?.
hkBool hkSocket::ReaderAdapter::isOk() const
{
	return m_socket->isOk();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009180D0 XB1.2.1 ? PC1.2 F0x00713420 PC1.1 F0x008340C0 PC1.0 F0x00809D10 XB1.0 ?.
// FUNCTION PC1.2.1 0x00918080 XB1.2.1 0x8283CB80 PC1.2 0x00770390 PC1.1 0x00809DF0 PC1.0 0x00809CC0 XB1.0 ?.
int hkSocket::WriterAdapter::write(const void* buf, int byteCount)
{
	const char* bytes = static_cast<const char*>(buf);
	int size = 0;
	while (size < byteCount)
	{
		int writeCount = m_socket->write(bytes + size, byteCount - size);
		size += writeCount;
		if (writeCount == 0)
		{
			return size;
		}
	}
	return byteCount;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00918060 XB1.2.1 ? PC1.2 F0x007703E0 PC1.1 F0x007FF780 PC1.0 F0x00809D10 XB1.0 ?.
hkBool hkSocket::WriterAdapter::isOk() const
{
	return m_socket->isOk();
}

// FUNCTION PC1.2.1 0x0090D8F0 XB1.2.1 0x8282FE60 PC1.2 0x00765B70 PC1.1 0x007FF820 PC1.0 0x007FF690 XB1.0 ?.
// Emitted with the vtable from the creator below.
hkStreamWriter* HK_CALL hkSubStreamWriter_create(hkStreamWriter* child)
{
	return new hkSubStreamWriter(child);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D840 XB1.2.1 ? PC1.2 0x00765AC0 PC1.1 F0x007FF780 PC1.0 F0x00809D10 XB1.0 ?.
hkBool hkSubStreamWriter::isOk() const
{
	return m_childStream->isOk();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D860 XB1.2.1 ? PC1.2 0x00765AE0 PC1.1 F0x0083A9B0 PC1.0 F0x00809FC0 XB1.0 ?.
int hkSubStreamWriter::write(const void* buf, int nbytes)
{
	return m_childStream->write(buf, nbytes);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D870 XB1.2.1 ? PC1.2 0x00765AF0 PC1.1 F0x007FF7A0 PC1.0 F0x007FF630 XB1.0 ?.
void hkSubStreamWriter::flush()
{
	m_childStream->flush();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D880 XB1.2.1 ? PC1.2 0x00765B00 PC1.1 0x007FF7B0 PC1.0 F0x007E7C90 XB1.0 ?.
hkBool hkSubStreamWriter::seekTellSupported() const
{
	return m_childStream->seekTellSupported();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D8A0 XB1.2.1 0x8282FDF0 PC1.2 0x00765B20 PC1.1 0x007FF7D0 PC1.0 0x007FF640 XB1.0 ?.
hkResult hkSubStreamWriter::seek(int offset, hkStreamWriter::SeekWhence whence)
{
	const int realOffset = whence == STREAM_SET ? m_startOffset + offset : offset;
	return m_childStream->seek(realOffset, whence);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D8E0 XB1.2.1 0x8282FE18 PC1.2 0x00765B60 PC1.1 0x007FF810 PC1.0 0x007FF680 XB1.0 ?.
int hkSubStreamWriter::tell() const
{
	return m_childStream->tell() - m_startOffset;
}

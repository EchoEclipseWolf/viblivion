// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkOffsetOnlyStreamWriter.obj).

#include <hkbase/stream/hkStreamWriter.h>
#include <hkbase/stream/impl/hkOffsetOnlyStreamWriter.h>
#include <hkbase/types/hkBaseTypes.h>
#include <hkdynamics/world/hkWorldObject.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x009180D0 XB1.2.1 ? PC1.2 F0x00713420 PC1.1 F0x008340C0 PC1.0 F0x00809D10 XB1.0 ?.
// FUNCTION PC1.2.1 0x009530B0 XB1.2.1 ? PC1.2 0x007AB410 PC1.1 0x008460A0 PC1.0 0x00845FA0 XB1.0 ?.
int hkOffsetOnlyStreamWriter::write(const void*, int n)
{
	const int newOffset = m_offset + n;
	const int eofOffset = m_eofOffset;
	m_offset = newOffset;
	m_eofOffset = newOffset > eofOffset ? newOffset : eofOffset;
	return n;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009530E0 XB1.2.1 ? PC1.2 0x007AB440 PC1.1 0x008460E0 PC1.0 0x00845FD0 XB1.0 ?.
hkResult hkOffsetOnlyStreamWriter::seek(int offset, SeekWhence whence)
{
	switch (whence)
	{
	case hkStreamWriter::STREAM_SET:
		m_offset = offset;
		break;
	case STREAM_CUR:
		m_offset += offset;
		break;
	case STREAM_END:
		m_offset = m_eofOffset - offset;
		break;
	}
	m_eofOffset = m_offset > m_eofOffset ? m_offset : m_eofOffset;
	return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00953140 XB1.2.1 ? PC1.2 0x007AB490 PC1.1 0x00846130 PC1.0 0x00846020 XB1.0 ?.
hkOffsetOnlyStreamWriter::hkOffsetOnlyStreamWriter()
	: m_offset(0), m_eofOffset(0)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00953130 XB1.2.1 ? PC1.2 F0x00798EB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkOffsetOnlyStreamWriter::isOk() const
{
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkOffsetOnlyStreamWriter::seekTellSupported() const
{
    return true;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00953130 XB1.2.1 ? PC1.2 F0x00798EB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
int hkOffsetOnlyStreamWriter::tell() const
{
    return m_offset;
}

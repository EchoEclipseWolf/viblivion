// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkOffsetOnlyStreamWriter.obj).
#ifndef HK_SDK_COMMON_HKBASE_STREAM_WRITER_OFFSETONLY_HKOFFSETONLYSTREAMWRITER_H
#define HK_SDK_COMMON_HKBASE_STREAM_WRITER_OFFSETONLY_HKOFFSETONLYSTREAMWRITER_H
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkStreamWriter.h>
#include <hkmath/hkMath.h>
// Type location src: FNV PDB.
class hkOffsetOnlyStreamWriter : public hkStreamWriter
{
	public:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00953140 XB1.2.1 ? PC1.2 0x007AB490 PC1.1 0x00846130 PC1.0 0x00846020 XB1.0 ?.
		hkOffsetOnlyStreamWriter();
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
		virtual hkBool isOk() const;
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x009180D0 XB1.2.1 ? PC1.2 F0x00713420 PC1.1 F0x008340C0 PC1.0 F0x00809D10 XB1.0 ?.
		virtual int write(const void*, int n);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
		virtual hkBool seekTellSupported() const;
		virtual hkResult seek(int offset, hkStreamWriter::SeekWhence whence);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 F0x00953130 XB1.2.1 ? PC1.2 F0x00798EB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
		virtual int tell() const;
	protected:
		int m_offset;  // Name src: FNV PDB
		int m_eofOffset;  // Name src: FNV PDB
};
#endif

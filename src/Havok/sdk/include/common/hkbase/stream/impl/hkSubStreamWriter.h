// File src: inferred.
#ifndef HK_SDK_COMMON_HKBASE_STREAM_WRITER_SUBSTREAM_HKSUBSTREAMWRITER_H
#define HK_SDK_COMMON_HKBASE_STREAM_WRITER_SUBSTREAM_HKSUBSTREAMWRITER_H
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkStreamWriter.h>

// Type location src: FNV PDB.
class hkSubStreamWriter : public hkStreamWriter
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSubStreamWriter(hkStreamWriter* child)
		: m_childStream(child)
	{
		m_startOffset = m_childStream->tell();
	}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSubStreamWriter(hkStreamWriter* child, int offset)
		: m_childStream(child), m_startOffset(offset)
	{
	}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0090D840 XB1.2.1 ? PC1.2 0x00765AC0 PC1.1 F0x007FF780 PC1.0 F0x00809D10 XB1.0 ?.
	virtual hkBool isOk() const;
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x0090D860 XB1.2.1 ? PC1.2 0x00765AE0 PC1.1 F0x0083A9B0 PC1.0 F0x00809FC0 XB1.0 ?.
	virtual int write(const void* buf, int nbytes);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0090D870 XB1.2.1 ? PC1.2 0x00765AF0 PC1.1 F0x007FF7A0 PC1.0 F0x007FF630 XB1.0 ?.
	virtual void flush();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0090D880 XB1.2.1 ? PC1.2 0x00765B00 PC1.1 0x007FF7B0 PC1.0 F0x007E7C90 XB1.0 ?.
	virtual hkBool seekTellSupported() const;
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x0090D8A0 XB1.2.1 0x8282FDF0 PC1.2 0x00765B20 PC1.1 0x007FF7D0 PC1.0 0x007FF640 XB1.0 ?.
	virtual hkResult seek(int offset, hkStreamWriter::SeekWhence whence);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0090D8E0 XB1.2.1 0x8282FE18 PC1.2 0x00765B60 PC1.1 0x007FF810 PC1.0 0x007FF680 XB1.0 ?.
	virtual int tell() const;
public:
	hkStreamWriter* m_childStream;  // Name src: FNV PDB
	int m_startOffset;  // Name src: FNV PDB
};


#endif

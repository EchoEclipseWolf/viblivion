// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stream/impl/hkBufferedStreamReader.h).
#ifndef HK_SDK_COMMON_HKBASE_STREAM_READER_BUFFERED_HKBUFFEREDSTREAMREADER_H
#define HK_SDK_COMMON_HKBASE_STREAM_READER_BUFFERED_HKBUFFEREDSTREAMREADER_H
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkStreamReader.h>
#include <hkmath/hkMath.h>
// Type location src: FNV PDB.
class hkBufferedStreamReader : public hkStreamReader
{
	public:
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x008F5BC0 XB1.2.1 0x82811CA8 PC1.2 0x0074DDC0 PC1.1 0x007E7BB0 PC1.0 0x007E7A60 XB1.0 ?.
		hkBufferedStreamReader(hkStreamReader* s, int bufSize=4096);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		~hkBufferedStreamReader();
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x008F59E0 XB1.2.1 0x828119B0 PC1.2 0x0074DBE0 PC1.1 0x007E79D0 PC1.0 0x007E7880 XB1.0 ?.
		virtual int read(void* buf, int nbytes);
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x008F5A70 XB1.2.1 0x82811A70 PC1.2 0x0074DC70 PC1.1 0x007E7A60 PC1.0 0x007E7910 XB1.0 ?.
		virtual int skip(int nbytes);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008F5AC0 XB1.2.1 0x82811AF0 PC1.2 0x0074DCC0 PC1.1 0x007E7AB0 PC1.0 0x007E7960 XB1.0 ?.
		virtual hkBool isOk() const;
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008F5B00 XB1.2.1 ? PC1.2 0x0074DD00 PC1.1 0x007E7AF0 PC1.0 0x007E79A0 XB1.0 ?.
		virtual hkBool markSupported() const;
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x008F5B20 XB1.2.1 ? PC1.2 0x0074DD20 PC1.1 0x007E7B10 PC1.0 0x007E79C0 XB1.0 ?.
		virtual hkResult setMark(int markLimit);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008F5B40 XB1.2.1 ? PC1.2 0x0074DD40 PC1.1 0x007E7B30 PC1.0 0x007E79E0 XB1.0 ?.
		virtual hkResult rewindToMark();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008F5B60 XB1.2.1 0x82811BD8 PC1.2 0x0074DD60 PC1.1 0x007E7B50 PC1.0 0x007E7A00 XB1.0 ?.
		virtual hkBool seekTellSupported() const;
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x008F5B80 XB1.2.1 0x82811C18 PC1.2 0x0074DD80 PC1.1 0x007E7B70 PC1.0 0x007E7A20 XB1.0 ?.
		virtual hkResult seek( int offset, SeekWhence whence);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008F5BA0 XB1.2.1 0x82811C48 PC1.2 0x0074DDA0 PC1.1 0x007E7B90 PC1.0 0x007E7A40 XB1.0 ?.
		virtual int tell() const;
	protected:
		hkStreamReader* m_stream;  // Name src: FNV PDB
		// Type location src: FNV PDB.
		struct Buffer
		{
			HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR( HK_MEMORY_CLASS_BASE_CLASS, hkBufferedStreamReader::Buffer );
			// Name src: TDU PDB.
			// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
			HK_FORCE_INLINE Buffer(int cap) : begin(static_cast<char*>(hkMemory::getInstance().alignedAllocate(64, cap, HK_MEMORY_CLASS_STREAM))), current(0), size(0), capacity(cap), markPos(-1), markLimit(-1) {}
			// Name src: TDU PDB.
			// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
			~Buffer();
			char* begin;  // Name src: FNV PDB
			int current;  // Name src: FNV PDB
			int size;  // Name src: FNV PDB
			int capacity;  // Name src: FNV PDB
			int markPos;  // Name src: FNV PDB
			int markLimit;  // Name src: FNV PDB
		};
		Buffer m_buf;  // Name src: FNV PDB
	protected:
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 0x008F58D0 XB1.2.1 0x828118F8 PC1.2 0x0074DAD0 PC1.1 0x007E78C0 PC1.0 0x007E7770 XB1.0 ?.
		void prepareBufferForRefill();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008F5970 XB1.2.1 ? PC1.2 0x0074DB70 PC1.1 0x007E7960 PC1.0 0x007E7810 XB1.0 ?.
		virtual hkResult refillBuffer();
};
#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stream/impl/hkSeekableStreamReader.h).
#ifndef HK_SDK_HKBASE_STREAM_IMPL_HKSEEKABLESTREAMREADER_H
#define HK_SDK_HKBASE_STREAM_IMPL_HKSEEKABLESTREAMREADER_H
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkStreamReader.h>
#include <hkmath/hkMath.h>

// Type location src: FNV PDB.
class hkSeekableStreamReader : public hkStreamReader
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STREAM)
    hkSeekableStreamReader(hkSeekableStreamReader*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSeekableStreamReader() : m_markPos(-1) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
    virtual hkBool markSupported() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BB160 XB1.2.1 0x827CB3B8 PC1.2 0x00713520 PC1.1 0x0078C7C0 PC1.0 0x0078CA20 XB1.0 ?.
    virtual hkResult setMark(int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BB180 XB1.2.1 ? PC1.2 0x00713540 PC1.1 0x0078C7E0 PC1.0 0x0078CA40 XB1.0 ?.
    virtual hkResult rewindToMark();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
    virtual hkBool seekTellSupported() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkSeekableStreamReader() {}
protected:
    int m_markPos;  // x64 +0x10. Name src: OR PDB
};

#endif

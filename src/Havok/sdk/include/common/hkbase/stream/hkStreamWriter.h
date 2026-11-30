// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stream/hkStreamWriter.h).
#ifndef HK_SDK_COMMON_HKBASE_STREAM_HKSTREAMWRITER_H
#define HK_SDK_COMMON_HKBASE_STREAM_HKSTREAMWRITER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: OR PDB.
// CLASS hkStreamWriter. Name src: TDU PDB
class hkStreamWriter : public hkReferencedObject
{
public:
    // Type location src: inferred.
    enum SeekWhence 
    {
        STREAM_SET = 0, STREAM_CUR = 1, STREAM_END = 2
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STREAM)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
    virtual hkBool isOk() const;
    virtual int write(const void*, int) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void flush();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B1680 XB1.2.1 0x82802BA8 PC1.2 F0x00709AD0 PC1.1 0x00757DD0 PC1.0 0x00757E00 XB1.0 ?.
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, hkStreamWriter::SeekWhence);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B1690 XB1.2.1 ? PC1.2 F0x00709AB0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
    virtual int tell() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkStreamWriter() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkStreamWriter() {}
};


#endif

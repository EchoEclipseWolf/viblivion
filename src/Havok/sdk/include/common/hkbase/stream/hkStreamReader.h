// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stream/hkStreamReader.h).
#ifndef HK_SDK_HKBASE_STREAM_HKSTREAMREADER_H
#define HK_SDK_HKBASE_STREAM_HKSTREAMREADER_H
#include <hkbase/baseobject/hkReferencedObject.h>
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: FNV PDB.
class hkStreamReader : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STREAM)
    // Type location src: inferred.
    enum SeekWhence { STREAM_SET = 0, STREAM_CUR = 1, STREAM_END = 2 };
    hkStreamReader(hkStreamReader*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkStreamReader() {}
    virtual hkBool isOk() const = 0;
    virtual int read(void*,int) = 0;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B1600 XB1.2.1 0x827BEAF8 PC1.2 0x00709A30 PC1.1 0x00758E20 PC1.0 0x00758E50 XB1.0 ?.
    virtual int skip(int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B1680 XB1.2.1 ? PC1.2 F0x00709AD0 PC1.1 F0x00757DD0 PC1.0 F0x00757E00 XB1.0 ?.
    virtual hkBool markSupported() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BC710 XB1.2.1 ? PC1.2 F0x00709AA0 PC1.1 F0x004039F0 PC1.0 F0x00758EC0 XB1.0 ?.
    virtual hkResult setMark(int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008ECC50 XB1.2.1 ? PC1.2 F0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual hkResult rewindToMark();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B1680 XB1.2.1 ? PC1.2 F0x00709AD0 PC1.1 F0x00757DD0 PC1.0 F0x00757E00 XB1.0 ?.
    virtual hkBool seekTellSupported() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B1670 XB1.2.1 ? PC1.2 F0x00709AC0 PC1.1 F0x00528B80 PC1.0 F0x00758ED0 XB1.0 ?.
    virtual hkResult seek(int,hkStreamReader::SeekWhence);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B1690 XB1.2.1 ? PC1.2 F0x00709AB0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
    virtual int tell() const;
    /* implicit destructor in 3.1 */
};

#endif

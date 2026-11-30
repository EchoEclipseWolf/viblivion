// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/packfile/binary/hkbinarypackfilewriter.h).
#ifndef HK_SDK_COMMON_HKSERIALIZE_PACKFILE_BINARY_HKBINARYPACKFILEWRITER_H
#define HK_SDK_COMMON_HKSERIALIZE_PACKFILE_BINARY_HKBINARYPACKFILEWRITER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkserialize/packfile/hkPackfileWriter.h>
#include <hkbase/htl/hkObjectArray.h>
#include <hkserialize/packfile/binary/hkPackfileSectionHeader.h>
#include <hkserialize/serialize/hkRelocationInfo.h>
#include <hkserialize/serialize/platform/hkPlatformObjectWriter.h>
class hkStreamWriter;

// Type location src: FNV PDB.
// CLASS hkBinaryPackfileWriter. Name src: TDU PDB
class hkBinaryPackfileWriter : public hkPackfileWriter
{
public:
    static const char* SECTION_TAG_CLASSNAMES;  // "__classnames__".
    static const char* SECTION_TAG_CLASS_INDEX;  // "__classindex__".
    static const char* SECTION_TAG_DATA_INDEX;  // "__dataindex__".
    struct SaveContext;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090D7D0 XB1.2.1 0x8282FB28 PC1.2 0x00765A50 PC1.1 0x007FF710 PC1.0 0x007FF5C0 XB1.0 ?.
    hkBinaryPackfileWriter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkBinaryPackfileWriter() {}
    virtual hkResult save(hkStreamWriter*, const hkPackfileWriter::Options&);
private:
    void fillSectionTags(hkBinaryPackfileWriter::SaveContext&);
    void writeAllObjects(hkBinaryPackfileWriter::SaveContext&);
    void doDeferredWrites(hkBinaryPackfileWriter::SaveContext&, int);
};


#endif

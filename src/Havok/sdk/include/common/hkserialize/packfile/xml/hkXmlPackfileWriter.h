// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/packfile/xml/hkxmlpackfilewriter.h).
#ifndef HK_SDK_COMMON_HKSERIALIZE_PACKFILE_XML_HKXMLPACKFILEWRITER_H
#define HK_SDK_COMMON_HKSERIALIZE_PACKFILE_XML_HKXMLPACKFILEWRITER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkserialize/packfile/hkPackfileWriter.h>
class hkStreamWriter;

// Type location src: TDU PDB.
// CLASS hkXmlPackfileWriter. Name src: TDU PDB
class hkXmlPackfileWriter : public hkPackfileWriter
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090D430 XB1.2.1 0x8282F688 PC1.2 0x007656E0 PC1.1 0x007FF3A0 PC1.0 0x007FF250 XB1.0 ?.
    hkXmlPackfileWriter();
    virtual hkResult save(hkStreamWriter*, const hkPackfileWriter::Options&);
};


#endif

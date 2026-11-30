// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/packfile/binary/hkpackfilesectionheader.h).
#ifndef HK_SDK_COMMON_HKSERIALIZE_PACKFILE_BINARY_HKPACKFILESECTIONHEADER_H
#define HK_SDK_COMMON_HKSERIALIZE_PACKFILE_BINARY_HKPACKFILESECTIONHEADER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkInternalClassMember;

// Type location src: FNV PDB.
// CLASS hkPackfileSectionHeader. Name src: TDU PDB
class hkPackfileSectionHeader
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SERIALIZE, hkPackfileSectionHeader)
    hkPackfileSectionHeader();
    char m_sectionTag[19];  // +0x0. Name src: TDU PDB
    char m_nullByte;  // +0x13. Name src: TDU PDB
    int m_absoluteDataStart;  // +0x14. Name src: TDU PDB
    int m_localFixupsOffset;  // +0x18. Name src: TDU PDB
    int m_globalFixupsOffset;  // +0x1C. Name src: TDU PDB
    int m_virtualFixupsOffset;  // +0x20. Name src: TDU PDB
    int m_externalFixupsOffset;  // +0x24. Name src: TDU PDB
    int m_endOffset;  // +0x28. Name src: TDU PDB
    int m_spare;  // +0x2C. Name src: inferred
};


#endif

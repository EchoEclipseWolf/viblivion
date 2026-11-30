// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/packfile/binary/hkpackfileheader.h).
#ifndef HK_SDK_COMMON_HKSERIALIZE_PACKFILE_BINARY_HKPACKFILEHEADER_H
#define HK_SDK_COMMON_HKSERIALIZE_PACKFILE_BINARY_HKPACKFILEHEADER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkInternalClassMember;

// Type location src: FNV PDB.
// CLASS hkPackfileHeader. Name src: TDU PDB
class hkPackfileHeader
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SERIALIZE, hkPackfileHeader)
    HK_FORCE_INLINE hkPackfileHeader() {}
    int m_magic[2];  // +0x0. Name src: TDU PDB
    int m_userTag;  // +0x8. Name src: TDU PDB
    int m_fileVersion;  // +0xC. Name src: TDU PDB
    unsigned char m_layoutRules[4];  // +0x10. Name src: TDU PDB
    int m_numSections;  // +0x14. Name src: TDU PDB
    int m_contentsSectionIndex;  // +0x18. Name src: TDU PDB
    int m_contentsSectionOffest;  // +0x1C. Name src: TDU PDB
    int m_contentsClassSectionIndex;  // +0x20. Name src: TDU PDB
    int m_contentsClassSectionOffest;  // +0x24. Name src: TDU PDB
    int m_pad[6];  // +0x28. Name src: inferred
};


#endif

// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/packfile/binary/hkbinarypackfilereader.h).
#ifndef HK_SDK_COMMON_HKSERIALIZE_PACKFILE_BINARY_HKBINARYPACKFILEREADER_H
#define HK_SDK_COMMON_HKSERIALIZE_PACKFILE_BINARY_HKBINARYPACKFILEREADER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkserialize/packfile/hkPackfileReader.h>
#include <hkbase/htl/hkPointerMap.h>
class hkClass;
class hkClassNameRegistry;
class hkFinishLoadedObjectRegistry;
class hkPackfileHeader;
class hkPackfileSectionHeader;
class hkStreamReader;

// Type location src: TDU PDB.
// CLASS hkBinaryPackfileReader. Name src: TDU PDB
class hkBinaryPackfileReader : public hkPackfileReader
{
public:
    // Type location src: inferred.
    struct BinaryAllocations : public hkPackfileReader::AllocatedData
    {
    public:
        virtual ~BinaryAllocations();
        void pushBack(void*);
        BinaryAllocations(const hkBinaryPackfileReader::BinaryAllocations&);
        BinaryAllocations();
        hkBinaryPackfileReader::BinaryAllocations& operator=(const hkBinaryPackfileReader::BinaryAllocations&);
        hkInplaceArray<void*,16> m_memory;  // +0x8. Name src: TDU PDB
    };
    hkBinaryPackfileReader();
    virtual ~hkBinaryPackfileReader();
    virtual hkResult loadEntireFile(hkStreamReader*);
    virtual hkResult loadEntireFileInplace(void*, int);
    virtual void* getContentsWithRegistry(const hkClass*, const hkFinishLoadedObjectRegistry*, const hkClassNameRegistry*);
    virtual hkPackfileReader::AllocatedData* getAllocatedData();
    hkResult loadFileHeader(hkStreamReader*, hkPackfileHeader*);
    const hkPackfileHeader& getFileHeader() const;
    int getNumSections() const;
    hkResult loadSectionHeaders(hkStreamReader*, hkPackfileSectionHeader*);
    hkPackfileSectionHeader& getSectionHeader(int);
    hkResult loadSection(hkStreamReader*, int, void*);
    hkResult unloadSection(int);
    hkResult fixupGlobalReferences();
    hkResult versionObjects(const hkClassNameRegistry&);
    hkResult finishLoadedObjects(const hkFinishLoadedObjectRegistry&);
    virtual int getSectionIndex(char*);
    virtual void* getSectionDataByTag(char*, int);
    virtual void* getSectionDataByIndex(int, int);
    hkResult loadSectionNoSeek(hkStreamReader*, int, void*);
    hkBinaryPackfileReader::BinaryAllocations* m_allocatedData;  // +0x8. Name src: TDU PDB
    hkPackfileHeader* m_header;  // +0xC. Name src: TDU PDB
    hkPackfileSectionHeader* m_sections;  // +0x10. Name src: TDU PDB
    hkInplaceArray<void*,16> m_sectionData;  // +0x14. Name src: TDU PDB
    hkPointerMap<void*, void*> m_overrides;  // +0x60. Name src: TDU PDB
    int m_streamOffset;  // +0x6C. Name src: TDU PDB
};


#endif

// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/packfile/xml/hkxmlpackfilereader.h).
#ifndef HK_SDK_COMMON_HKSERIALIZE_PACKFILE_XML_HKXMLPACKFILEREADER_H
#define HK_SDK_COMMON_HKSERIALIZE_PACKFILE_XML_HKXMLPACKFILEREADER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkserialize/packfile/hkPackfileReader.h>
#include <hkbase/htl/hkPointerMap.h>
#include <hkbase/htl/hkStringMap.h>
class hkClass;
class hkClassNameRegistry;
class hkFinishLoadedObjectRegistry;
class hkRelocationInfo;
class hkStreamReader;
struct hkVariant;

// Type location src: TDU PDB.
// CLASS hkXmlPackfileReader. Name src: TDU PDB
class hkXmlPackfileReader : public hkPackfileReader
{
public:
    // Type location src: inferred.
    struct FinishFixup
    {
    public:
        void* object;  // +0x0. Name src: TDU PDB
        char* className;  // +0x4. Name src: TDU PDB
    };
    // Type location src: inferred.
    struct Reference
    {
    public:
        Reference(void*, int);
        void* location;  // +0x0. Name src: TDU PDB
        int next;  // +0x4. Name src: TDU PDB
    };
    // Type location src: inferred.
    struct XmlAllocations : public hkPackfileReader::AllocatedData
    {
    public:
        virtual ~XmlAllocations();
        XmlAllocations(const hkXmlPackfileReader::XmlAllocations&);
        XmlAllocations();
        hkXmlPackfileReader::XmlAllocations& operator=(const hkXmlPackfileReader::XmlAllocations&);
        hkArray<void*> m_memory;  // +0x8. Name src: TDU PDB
    };
    hkXmlPackfileReader();
    virtual ~hkXmlPackfileReader();
    virtual hkResult loadEntireFile(hkStreamReader*);
    virtual hkResult loadEntireFileWithRegistry(hkStreamReader*, const hkClassNameRegistry*);
    virtual void* getContentsWithRegistry(const hkClass*, const hkFinishLoadedObjectRegistry*, const hkClassNameRegistry*);
    virtual hkPackfileReader::AllocatedData* getAllocatedData();
    const hkClass* getClassByName(char*, hkClassNameRegistry&, hkStringMap<const hkClass*>&, int);
    void handleInterObjectReferences(char*, void*, const hkRelocationInfo&, const hkStringMap<void*>&, hkStringMap<int>&);
    hkXmlPackfileReader::XmlAllocations* m_data;  // +0x8. Name src: TDU PDB
    hkArray<char*> m_knownSections;  // +0xC. Name src: TDU PDB
    hkStringMap<int> m_sectionTagToIndex;  // +0x18. Name src: TDU PDB
    void* m_contents;  // +0x24. Name src: TDU PDB
    hkArray<hkXmlPackfileReader::FinishFixup> m_finishFixups;  // +0x28. Name src: TDU PDB
    hkArray<hkVariant> m_loadedObjects;  // +0x34. Name src: TDU PDB
    hkArray<hkXmlPackfileReader::Reference> m_referenceChain;  // +0x40. Name src: TDU PDB
    hkPointerMap<void*, int> m_reverseReferences;  // +0x4C. Name src: TDU PDB
};


#endif

// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/packfile/hkpackfilewriter.h).
#ifndef HK_SDK_COMMON_HKSERIALIZE_PACKFILE_HKPACKFILEWRITER_H
#define HK_SDK_COMMON_HKSERIALIZE_PACKFILE_HKPACKFILEWRITER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkPointerMap.h>
#include <hkbase/htl/hkPointerMap.h>
#include <hkbase/htl/hkPointerMap.h>
#include <hkbase/htl/hkStringMap.h>
#include <hkserialize/util/hkStructureLayout.h>
class hkClass;
class hkStreamWriter;
class hkVtableClassRegistry;

// Type location src: FNV PDB.
// CLASS hkPackfileWriter. Name src: TDU PDB
class hkPackfileWriter : public hkReferencedObject
{
public:
    enum 
    {
        INDEX_IGNORE = -1, INDEX_ERROR = -2
    };
    // Type location src: inferred.
    class AddObjectListener
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual ~AddObjectListener() {}
        virtual void addObjectCallback(const void*&, const void*&) = 0;
        AddObjectListener(const hkPackfileWriter::AddObjectListener&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE AddObjectListener() {}
        hkPackfileWriter::AddObjectListener& operator=(const hkPackfileWriter::AddObjectListener&);
    };
    // Type location src: inferred.
    struct Options
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE Options() : m_userTag(0), m_writeMetaInfo(true) {}
        unsigned int m_userTag;  // +0x0. Name src: TDU PDB
        hkStructureLayout m_layout;  // +0x4. Name src: TDU PDB
        hkBool m_writeMetaInfo;  // +0x8. Name src: TDU PDB
    };
    // Type location src: inferred.
    struct PendingWrite
    {
    public:
        void* m_pointer;  // +0x0. Name src: TDU PDB
        const hkClass* m_klass;  // +0x4. Name src: TDU PDB
        void* m_origPointer;  // +0x8. Name src: TDU PDB
        const hkClass* m_origClass;  // +0xC. Name src: TDU PDB
        int m_sectionIndex;  // +0x10. Name src: TDU PDB
        int m_dataSize;  // +0x14. Name src: TDU PDB
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SERIALIZE)
    static const char* SECTION_TAG_DATA;  // "__data__", the default section.
    static const char* SECTION_TAG_TYPES;  // "__types__".
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00940D90 XB1.2.1 0x8286AE38 PC1.2 0x007990D0 PC1.1 0x00833CC0 PC1.0 0x00833C00 XB1.0 ?.
    hkPackfileWriter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00940E30 XB1.2.1 0x8286AF08 PC1.2 0x00799170 PC1.1 0x00833D60 PC1.0 0x00833CA0 XB1.0 ?.
    virtual ~hkPackfileWriter();
    virtual void setContentsWithRegistry(void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, hkPackfileWriter::AddObjectListener* addListener);
    virtual void setContents(void* object, const hkClass& klass, hkPackfileWriter::AddObjectListener* addListen);
    virtual hkResult save(hkStreamWriter*, const hkPackfileWriter::Options&) = 0;
    virtual void addSection(const char*);
    virtual void setSectionForPointer(const void* ptr, const char* sectionTag);
    virtual void setSectionForClass(const hkClass& k, const char* sectionTag);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00940F60 XB1.2.1 0x8286B0C0 PC1.2 0x007992A0 PC1.1 0x00833E90 PC1.0 0x00833DD0 XB1.0 ?.
    unsigned int findSectionFor(void*, const hkClass&, char*);
    void addObject(void* pointerIn, const hkClass& klassIn, const hkVtableClassRegistry* classRegistry, hkPackfileWriter::AddObjectListener* addListener, char* sectionTag);
    const hkClass* addObjectRecursive(void*, const hkClass&, const hkVtableClassRegistry*, hkPackfileWriter::AddObjectListener*, char*);
    unsigned int sectionTagToIndex(const char*);
    hkArray<hkPackfileWriter::PendingWrite> m_pendingWrites;  // +0x8. Name src: TDU PDB
    hkPointerMap<const void*, int> m_knownObjects;  // +0x14. Name src: TDU PDB
    hkArray<char*> m_knownSections;  // +0x20. Name src: TDU PDB
    hkStringMap<int> m_sectionTagToIndex;  // +0x2C. Name src: TDU PDB
    hkStringMap<int> m_finishObjectNames;  // +0x38. Name src: TDU PDB
    int m_contentsPtrPWIndex;  // +0x44. Name src: TDU PDB
    int m_contentsClassPWIndex;  // +0x48. Name src: TDU PDB
    int m_numDataInstances;  // +0x4C. Name src: TDU PDB
    int m_numClassInstances;  // +0x50. Name src: TDU PDB
    hkPointerMap<const void*, unsigned int> m_sectionOverrideByPointer;  // +0x54. Name src: TDU PDB
    hkPointerMap<const hkClass*, unsigned int> m_sectionOverrideByType;  // +0x60. Name src: TDU PDB
};


#endif

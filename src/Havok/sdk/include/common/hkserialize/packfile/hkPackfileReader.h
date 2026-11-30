// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkserialize/packfile/hkPackfileReader.h).
#ifndef HK_SDK_COMMON_HKSERIALIZE_PACKFILE_HKPACKFILEREADER_H
#define HK_SDK_COMMON_HKSERIALIZE_PACKFILE_HKPACKFILEREADER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/types/hkBaseTypes.h>
class hkClass;
class hkClassNameRegistry;
class hkFinishLoadedObjectRegistry;
class hkStreamReader;

// Type location src: TDU PDB.
// CLASS hkPackfileReader. Name src: TDU PDB
class hkPackfileReader : public hkReferencedObject
{
public:
    // Type location src: inferred.
    struct AllocatedData : public hkReferencedObject
    {
    public:
        AllocatedData(const hkPackfileReader::AllocatedData&);
        AllocatedData();
        virtual ~AllocatedData();
        hkPackfileReader::AllocatedData& operator=(const hkPackfileReader::AllocatedData&);
    };
    // Type location src: inferred.
    struct VersionUpdate
    {
    public:
        hkVariant m_old;  // +0x0. Name src: TDU PDB
        hkVariant m_new;  // +0x8. Name src: TDU PDB
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SERIALIZE)
    virtual hkResult loadEntireFile(hkStreamReader*);
    virtual void* getContentsWithRegistry(const hkClass*, const hkFinishLoadedObjectRegistry*, const hkClassNameRegistry*);
    virtual void* getContents(const hkClass*);
    virtual hkPackfileReader::AllocatedData* getAllocatedData();
    void* versionObjects(const hkArray<hkVariant>&, const hkClassNameRegistry&, hkArray<hkPackfileReader::VersionUpdate>*);
    void convertClassVersion1Inplace(hkClass*);
    hkPackfileReader();
    virtual ~hkPackfileReader();
};


#endif

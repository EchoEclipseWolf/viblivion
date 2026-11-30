// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkserialize/hkPlatformObjectWriter.obj).
// Writes objects through an hkObjectCopier into a target layout.
#ifndef HK_SDK_COMMON_HKSERIALIZE_SERIALIZE_PLATFORM_HKPLATFORMOBJECTWRITER_H
#define HK_SDK_COMMON_HKSERIALIZE_SERIALIZE_PLATFORM_HKPLATFORMOBJECTWRITER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkserialize/util/hkStructureLayout.h>
#include <hkserialize/serialize/hkObjectWriter.h>
#include <hkserialize/copier/hkObjectCopier.h>
#include <hkbase/htl/hkPointerMapBase.h>

// Type location src: FNV PDB.
class hkPlatformObjectWriter : public hkObjectWriter
{
public:
    // Type location src: FNV PDB.
    struct Cache : public hkPointerMapBase<hkUlong>
    {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_EXPORT, Cache)
        // Name src: inferred.
        // FUNCTION PC1.2.1 0x00942CB0 XB1.2.1 0x8286D610 PC1.2 0x0079B040 PC1.1 0x00835C50 PC1.0 0x00835B50 XB1.0 ?.
        const hkClass* getClass(const hkClass& klass, const hkStructureLayout& layout);
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SERIALIZE)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00942D70 XB1.2.1 0x8286D798 PC1.2 0x0079B100 PC1.1 0x00835D10 PC1.0 0x00835C10 XB1.0 ?.
    hkPlatformObjectWriter(const hkStructureLayout& layout);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00942E10 XB1.2.1 0x8286D8B8 PC1.2 0x0079B1A0 PC1.1 0x00835DB0 PC1.0 0x00835CB0 XB1.0 ?.
    virtual ~hkPlatformObjectWriter();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00942D10 XB1.2.1 0x8286D6E8 PC1.2 0x0079B0A0 PC1.1 0x00835CB0 PC1.0 0x00835BB0 XB1.0 ?.
    virtual hkResult writeObject(hkStreamWriter* writer, const void* dataIn, const hkClass& klass, hkRelocationInfo& reloc);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00942C70 XB1.2.1 0x8286D5A8 PC1.2 0x0079B000 PC1.1 0x00835C10 PC1.0 0x00835B10 XB1.0 ?.
    virtual hkResult writeRaw(hkStreamWriter* writer, const void* data, int dataLen);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00942CA0 XB1.2.1 ? PC1.2 0x0079B030 PC1.1 0x00835C40 PC1.0 0x00835B40 XB1.0 ?.
    const hkStructureLayout& getLayout() const;
    hkObjectCopier* m_copier;  // +0x8. Name src: FNV PDB
    Cache* m_cache;            // +0xC. Name src: FNV PDB
};


#endif

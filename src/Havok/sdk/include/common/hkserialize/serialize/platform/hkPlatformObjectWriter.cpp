// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkserialize/hkPlatformObjectWriter.obj).

#include <hkserialize/serialize/platform/hkPlatformObjectWriter.h>
#include <hkserialize/util/hkStructureLayout.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00942CA0 XB1.2.1 ? PC1.2 0x0079B030 PC1.1 0x00835C40 PC1.0 0x00835B40 XB1.0 ?.
const hkStructureLayout& hkPlatformObjectWriter::getLayout() const
{
    return m_copier->getLayoutOut();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00942E10 XB1.2.1 0x8286D8B8 PC1.2 0x0079B1A0 PC1.1 0x00835DB0 PC1.0 0x00835CB0 XB1.0 ?.
hkPlatformObjectWriter::~hkPlatformObjectWriter()
{
    m_copier->removeReference();
    delete m_cache;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00942C70 XB1.2.1 0x8286D5A8 PC1.2 0x0079B000 PC1.1 0x00835C10 PC1.0 0x00835B10 XB1.0 ?.
hkResult hkPlatformObjectWriter::writeRaw(hkStreamWriter* writer, const void* data, int dataLen)
{
    return writer->write(data, dataLen) != dataLen ? HK_FAILURE : HK_SUCCESS;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00942D10 XB1.2.1 0x8286D6E8 PC1.2 0x0079B0A0 PC1.1 0x00835CB0 PC1.0 0x00835BB0 XB1.0 ?.
hkResult hkPlatformObjectWriter::writeObject(hkStreamWriter* writer, const void* dataIn, const hkClass& klass, hkRelocationInfo& reloc)
{
    const hkClass* outputClass = m_cache ? m_cache->getClass(klass, m_copier->m_layoutOut) : &klass;
    m_copier->copyObject(dataIn, klass, writer, *outputClass, reloc);
    return writer->isOk() ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00942D70 XB1.2.1 0x8286D798 PC1.2 0x0079B100 PC1.1 0x00835D10 PC1.0 0x00835C10 XB1.0 ?.
hkPlatformObjectWriter::hkPlatformObjectWriter(const hkStructureLayout& layout)
{
    void* copierMemory = hkObjectCopier::operator new(sizeof(hkObjectCopier));
    hkStructureLayout hostLayout(hkStructureLayout::HostLayoutRules);
    m_copier = new (copierMemory) hkObjectCopier(hostLayout, layout);
    m_cache = (m_copier->getLayoutOut().getRules() == hkStructureLayout::HostLayoutRules) ? 0 : new Cache;
}

// FUNCTION PC1.2.1 0x00942E60 XB1.2.1 0x8286D948 PC1.2 0x0079B1F0 PC1.1 0x00835E00 PC1.0 0x00835D00 XB1.0 ?.

namespace hkDeepCopier
{
	void* HK_CALL deepCopy(const void* object, const hkClass& klass);
}
extern const hkClass hkClassClass;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00942CB0 XB1.2.1 0x8286D610 PC1.2 0x0079B040 PC1.1 0x00835C50 PC1.0 0x00835B50 XB1.0 ?.
const hkClass* hkPlatformObjectWriter::Cache::getClass(const hkClass& klass, const hkStructureLayout& layout)
{
	hkClass* result = HK_NULL;
	if (get(reinterpret_cast<hkUlong>(&klass), reinterpret_cast<hkUlong*>(&result)) == HK_FAILURE)
	{
		result = static_cast<hkClass*>(hkDeepCopier::deepCopy(&klass, hkClassClass));
		layout.computeMemberOffsetsInplace(*result);
		insert(reinterpret_cast<hkUlong>(&klass), reinterpret_cast<hkUlong>(result));
	}
	return result;
}

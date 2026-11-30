// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/util/hkvtableclassregistry.h).

#include <hkbase/class/hkTypeInfo.h>
#include <hkserialize/util/hkVtableClassRegistry.h>
#include <hkserialize/util/hkFinishLoadedObjectRegistry.h>
#include <new>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00942FC0 XB1.2.1 0x8286DC10 PC1.2 0x0079B350 PC1.1 0x00835F60 PC1.0 0x00835E60 XB1.0 ?.
void hkVtableClassRegistry::registerVtable(const void* vtable, const hkClass* klass)
{
    m_map.insert(vtable, klass);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00942FD0 XB1.2.1 0x8286DC18 PC1.2 0x0079B360 PC1.1 0x00835F70 PC1.0 0x00835E70 XB1.0 ?.
const hkClass* hkVtableClassRegistry::getClassFromVirtualInstance(const void* obj) const
{
    return m_map.getWithDefault(*static_cast<const void* const*>(obj), HK_NULL);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009546D0 XB1.2.1 0x82882228 PC1.2 0x007ACA20 PC1.1 0x00847690 PC1.0 0x00847590 XB1.0 ?.
void hkVtableClassRegistry::registerList(const hkTypeInfo* const* infos, const hkClass* const* classes)
{
	const hkTypeInfo* const* ti = infos;
	const hkClass* const* ci = classes;
	while (*ti && *ci)
	{
		registerVtable((*ti)->m_vtable, *ci);
		++ti;
		++ci;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00942F70 XB1.2.1 0x8286DBA8 PC1.2 0x0079B300 PC1.1 0x00835F10 PC1.0 0x00835E10 XB1.0 ?.
void hkFinishLoadedObjectRegistry::registerTypeInfo(const hkTypeInfo* info)
{
	m_map.m_map.insert(const_cast<char*>(info->getTypeName()), reinterpret_cast<unsigned long>(info));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00942F90 XB1.2.1 0x8286DBB8 PC1.2 0x0079B320 PC1.1 0x00835F30 PC1.0 0x00835E30 XB1.0 ?.
void hkFinishLoadedObjectRegistry::finishLoadedObject(void* object, const char* className) const
{
	const hkTypeInfo* type = reinterpret_cast<const hkTypeInfo*>(m_map.m_map.getWithDefault(const_cast<char*>(className), 0));
	if (type)
	{
		typedef void (HK_CALL *FinishFunction)(void*);
		if (FinishFunction finish = reinterpret_cast<FinishFunction>(type->m_finishLoadedObjectFunction))
		{
			finish(object);
		}
	}
}

// FUNCTION PC1.2.1 0x00942FF0 XB1.2.1 0x8286DC28 PC1.2 0x0079B380 PC1.1 0x00835F90 PC1.0 0x00835E90 XB1.0 ?.

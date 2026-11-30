// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkProcessFactory.obj).

#include <hkbase/singleton/hkSingleton.h>
#include <hkbase/htl/hkObjectArray.h>
#include <hkbase/string/hkString.h>
#include <hkvisualize/hkProcessFactory.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947A20 XB1.2.1 0x82873948 PC1.2 0x0079FDD0 PC1.1 0x0083AA70 PC1.0 0x0083A960 XB1.0 ?.
const char* hkProcessFactory::getProcessName(int id)
{
	m_criticalSection->enter();
	const char* name = m_name2creationFunction[id].m_name.m_string;
	m_criticalSection->leave();
	return name;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00947A50 XB1.2.1 0x828739A0 PC1.2 0x0079FE00 PC1.1 0x0083AAA0 PC1.0 0x0083A990 XB1.0 ?.
int hkProcessFactory::getProcessId(const char* processName)
{
	m_criticalSection->enter();
	for (int i = 0; i < m_name2creationFunction.getSize(); ++i)
	{
		const char* name = m_name2creationFunction[i].m_name.m_string;
		if (hkString::strCmp(name, processName) == 0)
		{
			m_criticalSection->leave();
			return i;
		}
	}
	m_criticalSection->leave();
	return -1;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947AC0 XB1.2.1 0x82873A28 PC1.2 0x0079FE70 PC1.1 0x0083AB10 PC1.0 0x0083AA00 XB1.0 ?.
hkProcess* hkProcessFactory::createProcess(int tag, hkArray<hkProcessContext*>& contexts)
{
	hkCriticalSection* cs = m_criticalSection;
	cs->enter();
	hkProcess* p = m_name2creationFunction[tag].m_processCreationFunction(contexts);
	cs->leave();
	return p;
}

// Name src: Havok 5.1.
// FUNCTION PC1.2.1 0x00947B00 XB1.2.1 0x82873A80 PC1.2 0x0079FEB0 PC1.1 0x0083AB50 PC1.0 0x0083AA40 XB1.0 ?.
hkProcessFactory::hkProcessFactory()
	: m_freeTag(0)
{
	m_criticalSection = new hkCriticalSection(2000);
}

// Name src: Havok 5.1.
// FUNCTION PC1.2.1 0x00947B60 XB1.2.1 0x82873B08 PC1.2 0x0079FF10 PC1.1 0x0083ABB0 PC1.0 0x0083AAA0 XB1.0 ?.
hkProcessFactory::~hkProcessFactory()
{
	delete m_criticalSection;
}

// FUNCTION PC1.2.1 0x00947C20 XB1.2.1 0x82873C18 PC1.2 0x0079FFD0 PC1.1 0x0083AC70 PC1.0 0x0083AB60 XB1.0 ?.

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947C50 XB1.2.1 0x82873C80 PC1.2 0x007A0000 PC1.1 0x0083ACA0 PC1.0 0x0083AB90 XB1.0 ?.
int hkProcessFactory::registerProcess(const char* viewerName, ProcessCreationFunction creationFunction)
{
	ProcessIdPair* pair = HK_NULL;
	hkBool found = false;
	m_criticalSection->enter();
	for (int i = 0; i < m_name2creationFunction.getSize(); i++)
	{
		if (m_name2creationFunction[i].m_name == viewerName)
		{
			pair = &m_name2creationFunction[i];
			found = true;
		}
	}
	if (!found)
	{
		hkObjectArray<ProcessIdPair>& arr = m_name2creationFunction;
		const int size = arr.getSize();
		arr.setSize(size + 1);
		pair = &arr[size];
		pair->m_name = viewerName;
		pair->m_processCreationFunction = creationFunction;
		pair->m_tag = m_freeTag++;
	}
	m_criticalSection->leave();
	return pair->m_tag;
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00947C00 XB1.2.1 0x82873BD0 PC1.2 0x0079FFB0 PC1.1 0x0083AC50 PC1.0 0x0083AB40 XB1.0 ?.
hkReferencedObject* HK_CALL hkProcessFactorycreate()
{
	return new hkProcessFactory();
}

// GLOBAL PC1.2.1 0x00BA950C XB1.2.1 0x82AED9B4 PC1.2 0x00B9DF0C PC1.1 0x00B68774 PC1.0 0x00B4EAF4 XB1.0 ? hkSingleton<hkProcessFactory>::s_instance. Name src: OR PDB
template<> hkProcessFactory* hkSingleton<hkProcessFactory>::s_instance = HK_NULL;

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A159F0 XB1.2.1 ? PC1.2 0x00A03B20 PC1.1 0x009ED910 PC1.0 0x009DC2C0 XB1.0 ?.
static hkSingletonInitNode hkSingletonRegisterhkProcessFactory(&hkProcessFactorycreate, (void**)&hkSingleton<hkProcessFactory>::s_instance);

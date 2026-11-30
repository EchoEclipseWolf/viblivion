// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/htl/hkarray.h).

#include <hkbase/htl/hkArray.h>
#include <hkbase/string/hkString.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008A6F90 XB1.2.1 0x827B1C10 PC1.2 0x006FF320 PC1.1 0x007496A0 PC1.0 0x00749740 XB1.0 ?.
void HK_CALL hkArrayUtil::_reduce(void* array, int sizeElem, char* inplaceMem, int requestedCapacity)
{
	hkArray<char>* a = static_cast<hkArray<char>*>(array);
	int newCap;
	int flag;
	char* p;
	if (inplaceMem && a->m_size < requestedCapacity)
	{
		newCap = requestedCapacity;
		flag = hkArray<char>::DONT_DEALLOCATE_FLAG;
		p = inplaceMem;
	}
	else
	{
		newCap = (a->m_capacityAndFlags >> 1) & 0x1fffffff;
		p = static_cast<char*>(hkThreadMemory::getInstance().allocateChunk(newCap * sizeElem, HK_MEMORY_CLASS_ARRAY));
		flag = 0;
	}
	hkString::memCpy(p, a->m_data, a->m_size * sizeElem);
	hkThreadMemory::getInstance().deallocateChunk(a->m_data, (a->m_capacityAndFlags & hkArray<char>::CAPACITY_MASK) * sizeElem, HK_MEMORY_CLASS_ARRAY);
	a->m_data = p;
	a->m_capacityAndFlags = (a->m_capacityAndFlags & hkArray<char>::LOCKED_FLAG) | flag | newCap;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008A6E40 XB1.2.1 0x827B1AB0 PC1.2 0x006FF1D0 PC1.1 0x00749550 PC1.0 0x007495F0 XB1.0 ?.
void HK_CALL hkArrayUtil::_reserve(void* array, int numElem, int sizeElem)
{
	hkArray<char>* a = static_cast<hkArray<char>*>(array);
	char* p = static_cast<char*>(hkThreadMemory::getInstance().allocateChunk(numElem * sizeElem, HK_MEMORY_CLASS_ARRAY));
	hkString::memCpy(p, a->m_data, a->m_size * sizeElem);
	if (!(a->m_capacityAndFlags & hkArray<char>::DONT_DEALLOCATE_FLAG))
	{
		hkThreadMemory::getInstance().deallocateChunk(a->m_data, (a->m_capacityAndFlags & hkArray<char>::CAPACITY_MASK) * sizeElem, HK_MEMORY_CLASS_ARRAY);
	}
	a->m_data = p;
	a->m_capacityAndFlags = (a->m_capacityAndFlags & hkArray<char>::LOCKED_FLAG) | numElem;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008A6EE0 XB1.2.1 0x827B1B58 PC1.2 0x006FF270 PC1.1 0x007495F0 PC1.0 0x00749690 XB1.0 ?.
void HK_CALL hkArrayUtil::_reserveMore(void* array, int sizeElem)
{
	hkArray<char>* a = static_cast<hkArray<char>*>(array);
	int reqNumBytes = a->m_size ? a->m_size * 2 : 1;
	char* p = static_cast<char*>(hkThreadMemory::getInstance().allocateChunk(reqNumBytes * sizeElem, HK_MEMORY_CLASS_ARRAY));
	hkString::memCpy(p, a->m_data, a->m_size * sizeElem);
	if (!(a->m_capacityAndFlags & hkArray<char>::DONT_DEALLOCATE_FLAG))
	{
		hkThreadMemory::getInstance().deallocateChunk(a->m_data, (a->m_capacityAndFlags & hkArray<char>::CAPACITY_MASK) * sizeElem, HK_MEMORY_CLASS_ARRAY);
	}
	a->m_data = p;
	a->m_capacityAndFlags = (a->m_capacityAndFlags & hkArray<char>::LOCKED_FLAG) | reqNumBytes;
}

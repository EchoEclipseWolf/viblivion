// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/debugutil/hkStatisticsCollector.h).
#ifndef HK_BASE_STATISTICS_COLLECTOR_H
#define HK_BASE_STATISTICS_COLLECTOR_H

#include <hkbase/types/hkBaseTypes.h>
#include <hkbase/htl/hkArray.h>

class hkReferencedObject;

// Type location src: FNV PDB.
class hkStatisticsCollector
{
public:
	// Type location src: inferred.
	enum StatisticClass
	{
		MEMORY_SHARED = 1,
		MEMORY_INSTANCE = 2,
		MEMORY_ENGINE = 4,
		MEMORY_RUNTIME = 8,
		MEMORY_ALL = 15,
		MEMORY_APPLICATION = 16
	};

	virtual void beginObject(const char* name, StatisticClass statisticClass, const hkReferencedObject* object) = 0;
	virtual void addChunk(const char* name, StatisticClass statisticClass, const void* chunkAddress, int usedSize, int allocatedSize = 0) = 0;
	virtual void addChildObject(const char* name, StatisticClass statisticClass, const hkReferencedObject* object) = 0;
	virtual void pushDir(const char* dirName) = 0;
	virtual void popDir() = 0;
	virtual void endObject() = 0;

	/* owned storage only: arrays over user/inplace buffers (DONT_DEALLOCATE) are not reported */
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	template <class T>
	HK_FORCE_INLINE void addArray(const char* name, StatisticClass statisticClass, const hkArray<T>& array)
	{
		if ((array.m_capacityAndFlags & hkArray<T>::DONT_DEALLOCATE_FLAG) == 0)
		{
			addChunk(name, statisticClass, array.m_data, array.getSize() * int(sizeof(T)), array.getCapacity() * int(sizeof(T)));
		}
	}
};

#endif

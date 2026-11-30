// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/memoryclasses/hkMemoryClassesTable.h).
#ifndef HK_SDK_COMMON_HKBASE_MEMORY_MEMORYCLASSES_HKMEMORYCLASSSTATISTICS_H
#define HK_SDK_COMMON_HKBASE_MEMORY_MEMORYCLASSES_HKMEMORYCLASSSTATISTICS_H
#include <hkbase/types/hkBaseTypes.h>

// Type location src: inferred.
// CLASS hkMemoryClassStatistics. Name src: TDU PDB
struct hkMemoryClassStatistics
{
    unsigned int m_size_in_use;  // +0x0. Name src: OR PDB
    int m_n_allocates;  // +0x4. Name src: OR PDB
    int m_n_news;  // +0x8. Name src: OR PDB
    unsigned int m_new_size_in_use;  // +0xC. Name src: OR PDB
    int m_blocks_in_use;  // +0x10. Name src: OR PDB
    unsigned int m_max_size_in_use;  // +0x14. Name src: OR PDB
};


#endif

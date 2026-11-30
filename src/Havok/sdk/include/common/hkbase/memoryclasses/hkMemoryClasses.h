// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/memoryclasses/hkMemoryClasses.h).
#ifndef HK_SDK_COMMON_HKBASE_MEMORYCLASSES_HKMEMORYCLASSES_H
#define HK_SDK_COMMON_HKBASE_MEMORYCLASSES_HKMEMORYCLASSES_H
#include <hkbase/types/hkBaseTypes.h>
// Type location src: inferred.
enum HK_MEMORY_CLASS 
{
#define HK_MEMORY_CLASS_DEFINITION(A) HK_MEMORY_CLASS_##A,
#include <hkbase/memoryclasses/hkMemoryClassDefinitions.h>
#undef HK_MEMORY_CLASS_DEFINITION
    HK_MEMORY_CLASS_MAX
};
#endif

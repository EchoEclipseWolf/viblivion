// File src: inferred.
#ifndef HK_SERIALIZE_ROOT_LEVEL_CONTAINER_H
#define HK_SERIALIZE_ROOT_LEVEL_CONTAINER_H
#include <hkbase/hkBase.h>
#include <hkbase/types/hkBaseTypes.h>

// Type location src: FNV PDB.
class hkRootLevelContainer
{
public:
    // Type location src: FNV PDB.
    struct NamedVariant
    {
        const char* m_name;  // +0x0. Name src: FNV PDB
        hkVariant m_variant;  // +0x4. Name src: FNV PDB
    };
    NamedVariant* m_namedVariants;  // +0x0. Name src: FNV PDB
    int m_numNamedVariants;  // +0x4. Name src: inferred
};

extern const hkClass hkRootLevelContainerClass;

#endif

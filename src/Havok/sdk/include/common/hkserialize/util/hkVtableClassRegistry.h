// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/util/hkvtableclassregistry.h).
#ifndef HK_SDK_COMMON_HKBASE_CLASS_REGISTRY_HKVTABLECLASSREGISTRY_H
#define HK_SDK_COMMON_HKBASE_CLASS_REGISTRY_HKVTABLECLASSREGISTRY_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkPointerMap.h>
class hkClass;
class hkTypeInfo;

// Type location src: FNV PDB.
// CLASS hkVtableClassRegistry. Name src: TDU PDB
class hkVtableClassRegistry : public hkReferencedObject
{
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00942FC0 XB1.2.1 0x8286DC10 PC1.2 0x0079B350 PC1.1 0x00835F60 PC1.0 0x00835E60 XB1.0 ?.
    virtual void registerVtable(const void*, const hkClass*);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00942FD0 XB1.2.1 0x8286DC18 PC1.2 0x0079B360 PC1.1 0x00835F70 PC1.0 0x00835E70 XB1.0 ?.
    virtual const hkClass* getClassFromVirtualInstance(const void*) const;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009546D0 XB1.2.1 0x82882228 PC1.2 0x007ACA20 PC1.1 0x00847690 PC1.0 0x00847590 XB1.0 ?.
    void registerList(const hkTypeInfo* const*, const hkClass* const*);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkVtableClassRegistry() {}
    // Destructor is compiler-generated.
    hkPointerMap<const void*, const hkClass*> m_map;  // +0x8. Name src: TDU PDB
};


#endif

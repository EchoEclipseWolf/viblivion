// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/util/hkfinishloadedobjectregistry.h).
#ifndef HK_SDK_COMMON_HKSERIALIZE_UTIL_HKFINISHLOADEDOBJECTREGISTRY_H
#define HK_SDK_COMMON_HKSERIALIZE_UTIL_HKFINISHLOADEDOBJECTREGISTRY_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkStringMap.h>
class hkTypeInfo;

// Type location src: TDU PDB.
// CLASS hkFinishLoadedObjectRegistry. Name src: TDU PDB
class hkFinishLoadedObjectRegistry : public hkReferencedObject
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00942F70 XB1.2.1 0x8286DBA8 PC1.2 0x0079B300 PC1.1 0x00835F10 PC1.0 0x00835E10 XB1.0 ?.
    virtual void registerTypeInfo(const hkTypeInfo*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00942F90 XB1.2.1 0x8286DBB8 PC1.2 0x0079B320 PC1.1 0x00835F30 PC1.0 0x00835E30 XB1.0 ?.
    virtual void finishLoadedObject(void*, const char*) const;
    void registerList(const hkTypeInfo* const*);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkFinishLoadedObjectRegistry() {}
    // Destructor is compiler-generated.
    hkStringMap<const hkTypeInfo*> m_map;  // +0x8. Name src: TDU PDB
};


#endif

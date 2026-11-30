// File src: inferred.
// Class name -> hkClass map.
#ifndef HK_SDK_COMMON_HKSERIALIZE_UTIL_HKCLASSNAMEREGISTRY_H
#define HK_SDK_COMMON_HKSERIALIZE_UTIL_HKCLASSNAMEREGISTRY_H
#include <hkbase/hkBase.h>
#include <hkbase/htl/hkStringMapBase.h>
class hkClass;

// Type location src: TDU PDB.
class hkClassNameRegistry : public hkReferencedObject
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00942FF0 XB1.2.1 ? PC1.2 F0x0079B380 PC1.1 F0x00835F90 PC1.0 F0x00835E90 XB1.0 ?.
    virtual void registerClass(const hkClass* klass, const char* name);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00942F50 XB1.2.1 0x8286DB98 PC1.2 0x0079B2E0 PC1.1 0x00835EF0 PC1.0 0x00835DF0 XB1.0 ?.
    virtual const hkClass* getClassByName(const char* className) const;
    hkStringMapBase m_map;  // +0x8. Name src: inferred
};

#endif

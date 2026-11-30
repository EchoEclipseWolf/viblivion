// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkserialize/util/hkBuiltinTypeRegistry.h).
#ifndef HK_SDK_COMMON_HKSERIALIZE_UTIL_HKBUILTINTYPEREGISTRY_H
#define HK_SDK_COMMON_HKSERIALIZE_UTIL_HKBUILTINTYPEREGISTRY_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/singleton/hkSingleton.h>
class hkClass;
class hkClassNameRegistry;
class hkFinishLoadedObjectRegistry;
class hkTypeInfo;
class hkVtableClassRegistry;

// Type location src: FNV PDB.
// CLASS hkBuiltinTypeRegistry. Name src: TDU PDB
class hkBuiltinTypeRegistry : public hkSingleton<hkBuiltinTypeRegistry>
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON)
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    virtual hkFinishLoadedObjectRegistry* getFinishLoadedObjectRegistry();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    virtual hkClassNameRegistry* getClassNameRegistry();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 ? PC1.2 F0x00810390 PC1.1 F0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
    virtual hkVtableClassRegistry* getVtableClassRegistry();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00942ED0 XB1.2.1 0x8286DA88 PC1.2 0x0079B260 PC1.1 0x00835E70 PC1.0 0x00835D70 XB1.0 ?.
    virtual void addType(hkTypeInfo*, hkClass*);
    // FUNCTION PC1.2.1 0x00943070 XB1.2.1 0x8286DD18 PC1.2 0x0079B400 PC1.1 0x00836010 PC1.0 0x00835F10 XB1.0 ?.
    hkBuiltinTypeRegistry();
    // FUNCTION PC1.2.1 0x009431A0 XB1.2.1 0x8286DE48 PC1.2 0x0079B530 PC1.1 0x00836140 PC1.0 0x00836040 XB1.0 ?.
    virtual ~hkBuiltinTypeRegistry();
    static const hkTypeInfo* const StaticLinkedTypeInfos[];
    static const hkClass* const StaticLinkedClasses[];
    hkClassNameRegistry* m_classNameRegistry;  // +0x8. Name src: inferred
    hkFinishLoadedObjectRegistry* m_finishLoadedObjectRegistry;  // +0xC. Name src: inferred
    hkVtableClassRegistry* m_vtableClassRegistry;  // +0x10. Name src: inferred
};


#endif

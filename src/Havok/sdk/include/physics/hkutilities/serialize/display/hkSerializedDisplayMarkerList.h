// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSerializedDisplayMarkerList.obj).
#ifndef HK_SDK_HKSERIALIZEDDISPLAYMARKERLIST_H
#define HK_SDK_HKSERIALIZEDDISPLAYMARKERLIST_H
#include <hkbase/hkBase.h>
#include <hkbase/class/hkFinishLoadedObjectFlag.h>

// Type location src: TDU PDB.
class hkSerializedDisplayMarkerList : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_UTILITIES)
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSerializedDisplayMarkerList(hkFinishLoadedObjectFlag);
    // FUNCTION PC1.2.1 0x00926D90 XB1.2.1 ? PC1.2 0x0077F080 PC1.1 0x00813910 PC1.0 0x00813870 XB1.0 ?.
    virtual ~hkSerializedDisplayMarkerList();
    hkArray<hkReferencedObject*> m_markers;  // Name src: inferred
};

#endif

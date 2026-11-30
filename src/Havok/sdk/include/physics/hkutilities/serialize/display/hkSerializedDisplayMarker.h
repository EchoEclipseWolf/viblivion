// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSerializedDisplayMarker.obj).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_SERIALIZE_DISPLAY_HKSERIALIZEDDISPLAYMARKER_H
#define HK_SDK_PHYSICS_HKUTILITIES_SERIALIZE_DISPLAY_HKSERIALIZEDDISPLAYMARKER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/class/hkFinishLoadedObjectFlag.h>

// Type location src: TDU PDB.
class hkSerializedDisplayMarker : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_EXPORT)
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	hkSerializedDisplayMarker(hkFinishLoadedObjectFlag flag);
	hkTransform m_transform;  // +0x10. Name src: inferred
};
#endif

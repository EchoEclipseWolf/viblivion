// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSerializedDisplayRbTransforms.obj).
#ifndef HK_SDK_HKSERIALIZEDDISPLAYRBTRANSFORMS_H
#define HK_SDK_HKSERIALIZEDDISPLAYRBTRANSFORMS_H
#include <hkbase/hkBase.h>
#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkmath/linear/hkTransform.h>

// Type location src: TDU PDB.
class hkSerializedDisplayRbTransforms : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_UTILITIES)
    hkSerializedDisplayRbTransforms(hkFinishLoadedObjectFlag);
    // FUNCTION PC1.2.1 0x00926CA0 XB1.2.1 ? PC1.2 0x0077EF90 PC1.1 0x00813820 PC1.0 0x00813780 XB1.0 ?.
    virtual ~hkSerializedDisplayRbTransforms();
    // Type location src: inferred.
    struct DisplayTransformPair { class hkRigidBody* m_rb; hkTransform m_localToDisplay; };  // Name src: FNV PDB
    hkArray<DisplayTransformPair> m_transforms;  // Name src: inferred
};

#endif

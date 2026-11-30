// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkObjectSerialize.obj).
// Static packet writer for one object plus its fix-ups.
#ifndef HK_SDK_COMMON_HKVISUALIZE_SERIALIZE_HKOBJECTSERIALIZE_H
#define HK_SDK_COMMON_HKVISUALIZE_SERIALIZE_HKOBJECTSERIALIZE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkserialize/util/hkStructureLayout.h>
class hkStreamReader;
class hkStreamWriter;
class hkClass;

// Type location src: FNV PDB.
class hkObjectSerialize
{
public:
    // Type location src: inferred.
    struct GlobalFixup
    {
        int fromOffset;  // Name src: FNV PDB
        hkUint64 toID;  // Name src: FNV PDB
        hkUint64 toClassID;  // Name src: FNV PDB
    };
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009582E0 XB1.2.1 0x82886740 PC1.2 0x007B0640 PC1.1 0x0084B2A0 PC1.0 0x0084B190 XB1.0 ?.
    static int HK_CALL writeObject(hkStreamWriter* s, const hkStructureLayout& destLayout, hkUint64 dataID, const void* data, const hkClass& klass, hkArray<GlobalFixup>& globalFixups);
protected:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkObjectSerialize() {}
};

#endif

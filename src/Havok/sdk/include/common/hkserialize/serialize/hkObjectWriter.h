// File src: inferred.
// Abstract object sink. Slots 2/3 follow hkReferencedObject.
#ifndef HK_SDK_COMMON_HKSERIALIZE_SERIALIZE_HKOBJECTWRITER_H
#define HK_SDK_COMMON_HKSERIALIZE_SERIALIZE_HKOBJECTWRITER_H
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkStreamWriter.h>

class hkClass;
class hkRelocationInfo;

// Type location src: FNV PDB.
class hkObjectWriter : public hkReferencedObject
{
public:
    virtual hkResult writeObject(hkStreamWriter* writer, const void* data, const hkClass& klass, hkRelocationInfo& reloc) = 0;
    virtual hkResult writeRaw(hkStreamWriter* writer, const void* data, int dataLen) = 0;
};


#endif

// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkserialize/hkXmlObjectWriter.obj).
// Writes objects as XML. 1. Vtable 0xAA22B8: ~dtor 0x942930, calcStatistics, writeObject 0x9428A0, writeRaw 0x941B00,
// nameFromAddress 0x941DD0 (virtual in 3.1. Name src: Havok 5.
#ifndef HK_SDK_COMMON_HKSERIALIZE_SERIALIZE_XML_HKXMLOBJECTWRITER_H
#define HK_SDK_COMMON_HKSERIALIZE_SERIALIZE_XML_HKXMLOBJECTWRITER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/htl/hkPointerMapBase.h>
#include <hkbase/string/hkString.h>
#include <hkserialize/serialize/hkObjectWriter.h>

class hkStreamWriter;
class hkClass;
class hkRelocationInfo;

// FUNCTION PC1.2.1 0x0090D480 XB1.2.1 0x8282F740 PC1.2 0x00765700 PC1.1 0x007FF3C0 PC1.0 0x007FF270 XB1.0 ?.
// Type location src: TDU PDB.
class hkXmlObjectWriter : public hkObjectWriter
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SERIALIZE)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00941EC0 XB1.2.1 0x8286C478 PC1.2 0x0079A230 PC1.1 0x00834E20 PC1.0 0x00834D60 XB1.0 ?.
    hkXmlObjectWriter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00941B70 XB1.2.1 0x8286C0C8 PC1.2 0x00799EE0 PC1.1 0x00834AD0 PC1.0 0x00834A10 XB1.0 ?.
    void ignoreObject(const void* address);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00941DD0 XB1.2.1 0x8286C3A8 PC1.2 0x0079A140 PC1.1 0x00834D30 PC1.0 0x00834C70 XB1.0 ?.
    virtual hkString addressToName(const void* address);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00941DB0 XB1.2.1 0x8286C338 PC1.2 0x0079A120 PC1.1 0x00834D10 PC1.0 0x00834C50 XB1.0 ?.
    void adjustIndent(int delta);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00941BF0 XB1.2.1 0x8286C178 PC1.2 0x00799F60 PC1.1 0x00834B50 PC1.0 0x00834A90 XB1.0 ?.
    void beginObject(hkStreamWriter* writer, const char* name, const char* className);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00941C90 XB1.2.1 0x8286C218 PC1.2 0x0079A000 PC1.1 0x00834BF0 PC1.0 0x00834B30 XB1.0 ?.
    void endObject(hkStreamWriter* writer);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009428A0 XB1.2.1 0x8286CF98 PC1.2 0x0079AC10 PC1.1 0x00835800 PC1.0 0x00835740 XB1.0 ?.
    virtual hkResult writeObject(hkStreamWriter* writer, const void* data, const hkClass& klass, hkRelocationInfo& reloc);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00941B00 XB1.2.1 0x8286C050 PC1.2 0x00799E70 PC1.1 0x00834A60 PC1.0 0x008349A0 XB1.0 ?.
    virtual hkResult writeRaw(hkStreamWriter* writer, const void* data, int size);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009414C0 XB1.2.1 0x8286B7C0 PC1.2 0x00799830 PC1.1 0x00834420 PC1.0 0x00834360 XB1.0 ?.
    static hkResult base64write(hkStreamWriter* writer, const void* buffer, int len);

    hkInplaceArray<char, 16> m_indent;               // +0x08. Name src: inferred
    hkPointerMapBase<unsigned long> m_nameFromAddress; // +0x24. Name src: inferred
};

#endif

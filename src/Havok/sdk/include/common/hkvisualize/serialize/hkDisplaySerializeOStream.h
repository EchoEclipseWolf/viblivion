// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkDisplaySerializeOStream.obj).
// hkOArchive with display-geometry writers; no members, size 0x10.
#ifndef HK_SDK_COMMON_HKVISUALIZE_SERIALIZE_HKDISPLAYSERIALIZEOSTREAM_H
#define HK_SDK_COMMON_HKVISUALIZE_SERIALIZE_HKDISPLAYSERIALIZEOSTREAM_H
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkOArchive.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>

// Type location src: FNV PDB.
class hkDisplaySerializeOStream : public hkOArchive
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STREAM)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948770 XB1.2.1 0x82874CB0 PC1.2 0x007A0B20 PC1.1 0x0083B7C0 PC1.0 0x0083B6B0 XB1.0 ?.
    hkDisplaySerializeOStream(hkStreamWriter* sw);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00948750 XB1.2.1 0x82874C08 PC1.2 0x007A0B00 PC1.1 0x0083B7A0 PC1.0 0x0083B690 XB1.0 ?.
    hkDisplaySerializeOStream(hkArray<char>& buf);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948800 XB1.2.1 0x82874DE8 PC1.2 0x007A0BB0 PC1.1 0x0083B850 PC1.0 0x0083B740 XB1.0 ?.
    void writeQuadVector4(const hkVector4& v);
    // Name src: TDU PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948810 XB1.2.1 0x82874DF0 PC1.2 0x007A0BC0 PC1.1 0x0083B860 PC1.0 0x0083B750 XB1.0 ?.
    void writeTransform(const hkTransform& t);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82874C58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HK_FORCE_INLINE void writeTriangle(const hkGeometry::Triangle& ti)
    {
        write32(ti.m_a);
        write32(ti.m_b);
        write32(ti.m_c);
    }
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948880 XB1.2.1 0x82874E80 PC1.2 0x007A0C30 PC1.1 0x0083B8D0 PC1.0 0x0083B7C0 XB1.0 ?.
    void writeGeometry(const hkGeometry& g);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948910 XB1.2.1 0x82874F10 PC1.2 0x007A0CC0 PC1.1 0x0083B960 PC1.0 0x0083B850 XB1.0 ?.
    void writeDisplayGeometry(hkDisplayGeometry* dg);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00948BC0 XB1.2.1 ? PC1.2 0x007A0F70 PC1.1 0x0083BC10 PC1.0 0x0083BB00 XB1.0 ?.
    static int computeBytesRequired(hkDisplayGeometry* dg);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE int computeBytesRequired(const hkGeometry& g)
    {
        const int vertexBytes = 4 + 3 * 4 * g.m_vertices.getSize();
        const int triangleBytes = 4 + 3 * 4 * g.m_triangles.getSize();
        return vertexBytes + triangleBytes;
    }
};


#endif

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/basetypes/hkGeometry.h).
#ifndef HK_SDK_HKMATH_BASETYPES_HKGEOMETRY_H
#define HK_SDK_HKMATH_BASETYPES_HKGEOMETRY_H
#include <hkbase/hkBase.h>
#include <hkbase/htl/hkArray.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>

// Type location src: FNV PDB.
struct hkGeometry
{
    // Type location src: FNV PDB.
    struct Triangle
    {
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE void set(int a, int b, int c) { m_a = a; m_b = b; m_c = c; }
        int m_a;  // x64 +0x0. Name src: OR PDB
        int m_b;  // x64 +0x4. Name src: OR PDB
        int m_c;  // x64 +0x8. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO, hkGeometry)
    hkGeometry() {}  // HK_FORCE_INLINE could never be called.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B44C0 XB1.2.1 0x827C3900 PC1.2 0x0070C8E0 PC1.1 0x0075BD10 PC1.0 0x0075BD50 XB1.0 ?.
    ~hkGeometry();
    hkArray<hkVector4> m_vertices;  // x64 +0x0. Name src: OR PDB
    hkArray<hkGeometry::Triangle> m_triangles;  // x64 +0x10. Name src: OR PDB
};

#endif

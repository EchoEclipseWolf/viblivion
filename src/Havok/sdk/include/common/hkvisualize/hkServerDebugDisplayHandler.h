// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkServerDebugDisplayHandler.obj).
/* Havok 3.1 hkServerDebugDisplayHandler (hkvisualize/hkServerDebugDisplayHandler.h): packet writer for the visual debugger.
   Bases: hkReferencedObject (+0, 8 bytes), hkDebugDisplayHandler (+8); m_outStream +0xC; size 0x10. */
#ifndef HK_SDK_COMMON_HKVISUALIZE_HKSERVERDEBUGDISPLAYHANDLER_H
#define HK_SDK_COMMON_HKVISUALIZE_HKSERVERDEBUGDISPLAYHANDLER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
class hkDisplaySerializeOStream;
class hkDisplayGeometry;

// Type location src: FNV PDB.
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkDebugDisplayHandler
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009484E0 XB1.2.1 ? PC1.2 0x007A0890 PC1.1 0x0083B530 PC1.0 0x0083B420 XB1.0 ?.
    hkServerDebugDisplayHandler(hkDisplaySerializeOStream* stream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkServerDebugDisplayHandler() {}
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009485C0 XB1.2.1 0x82874948 PC1.2 0x007A0970 PC1.1 0x0083B610 PC1.0 0x0083B500 XB1.0 ?.
    virtual hkResult addGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransform& transform, hkUlong id, int tag);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009480A0 XB1.2.1 0x82874200 PC1.2 0x007A0450 PC1.1 0x0083B0F0 PC1.0 0x0083AFE0 XB1.0 ?.
    virtual hkResult setGeometryColor(int color, hkUlong id, int tag);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948110 XB1.2.1 0x828742A0 PC1.2 0x007A04C0 PC1.1 0x0083B160 PC1.0 0x0083B050 XB1.0 ?.
    virtual hkResult updateGeometry(const hkTransform& transform, hkUlong id, int tag);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948180 XB1.2.1 0x82874340 PC1.2 0x007A0530 PC1.1 0x0083B1D0 PC1.0 0x0083B0C0 XB1.0 ?.
    virtual hkResult removeGeometry(hkUlong id, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009481E0 XB1.2.1 0x828743D0 PC1.2 0x007A0590 PC1.1 0x0083B230 PC1.0 0x0083B120 XB1.0 ?.
    virtual hkResult updateCamera(const hkVector4& from, const hkVector4& to, const hkVector4& up, hkReal nearPlane, hkReal farPlane, hkReal fov, const char* name);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009482A0 XB1.2.1 0x828744E8 PC1.2 0x007A0650 PC1.1 0x0083B2F0 PC1.0 0x0083B1E0 XB1.0 ?.
    virtual hkResult displayPoint(const hkVector4& position, int colour, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948310 XB1.2.1 0x82874588 PC1.2 0x007A06C0 PC1.1 0x0083B360 PC1.0 0x0083B250 XB1.0 ?.
    virtual hkResult displayLine(const hkVector4& start, const hkVector4& end, int color, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948390 XB1.2.1 0x82874638 PC1.2 0x007A0740 PC1.1 0x0083B3E0 PC1.0 0x0083B2D0 XB1.0 ?.
    virtual hkResult displayText(const char* text, int color, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948650 XB1.2.1 0x82874A38 PC1.2 0x007A0A00 PC1.1 0x0083B6A0 PC1.0 0x0083B590 XB1.0 ?.
    virtual hkResult displayGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransform& transform, int color, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009486D0 XB1.2.1 0x82874B28 PC1.2 0x007A0A80 PC1.1 0x0083B720 PC1.0 0x0083B610 XB1.0 ?.
    virtual hkResult displayGeometry(const hkArray<hkDisplayGeometry*>& geometries, int color, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948430 XB1.2.1 0x82874710 PC1.2 0x007A07E0 PC1.1 0x0083B480 PC1.0 0x0083B370 XB1.0 ?.
    virtual hkResult sendMemStatsDump(const char* data, int length);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00948490 XB1.2.1 0x828747A8 PC1.2 0x007A0840 PC1.1 0x0083B4E0 PC1.0 0x0083B3D0 XB1.0 ?.
    virtual hkResult holdImmediate();
protected:
    hkDisplaySerializeOStream* m_outStream;  // Name src: FNV PDB
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948580 XB1.2.1 0x828748E8 PC1.2 0x007A0930 PC1.1 0x0083B5D0 PC1.0 0x0083B4C0 XB1.0 ?.
    void sendGeometryData(const hkArray<hkDisplayGeometry*>& geometries);
};


#endif

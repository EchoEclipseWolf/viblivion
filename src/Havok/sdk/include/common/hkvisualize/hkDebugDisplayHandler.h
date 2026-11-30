// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkvisualize/hkDebugDisplayHandler.h).
#ifndef HK_SDK_COMMON_HKVISUALIZE_HKDEBUGDISPLAYHANDLER_H
#define HK_SDK_COMMON_HKVISUALIZE_HKDEBUGDISPLAYHANDLER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkDisplayGeometry;

// Type location src: FNV PDB.
// CLASS hkDebugDisplayHandler. Name src: TDU PDB
class hkDebugDisplayHandler
{
public:
    // Type location src: inferred.
    enum Command 
    {
        HK_STEP = 0, HK_ADD_GEOMETRY = 1, HK_UPDATE_GEOMETRY = 2, HK_SET_COLOR_GEOMETRY = 3, HK_REMOVE_GEOMETRY = 4, HK_DISPLAY_GEOMETRY_WITH_TRANSFORM = 5, HK_DISPLAY_GEOMETRY = 6, HK_DISPLAY_POINT = 7, HK_DISPLAY_LINE = 8, HK_DISPLAY_TEXT = 9, HK_SEND_STATISTICS_DUMP_DEPRICATED = 10, HK_HOLD_IMMEDIATE = 11, HK_ADD_CAMERA = 12, HK_UPDATE_CAMERA = 13, HK_REMOVE_CAMERA = 14, HK_SEND_MEMSTATS_DUMP = 15
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkDebugDisplayHandler() {}
    virtual hkResult addGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransform& transform, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryColor(int color, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkTransform& transform, hkUlong id, int tag) = 0;
    virtual hkResult removeGeometry(hkUlong id, int tag) = 0;
    virtual hkResult updateCamera(const hkVector4&, const hkVector4&, const hkVector4&, float, float, float, const char*) = 0;
    virtual hkResult displayPoint(const hkVector4&, int, int) = 0;
    virtual hkResult displayLine(const hkVector4&, const hkVector4&, int, int) = 0;
    virtual hkResult displayText(const char*, int, int) = 0;
    virtual hkResult displayGeometry(const hkArray<hkDisplayGeometry*>&, const hkTransform&, int, int) = 0;
    virtual hkResult displayGeometry(const hkArray<hkDisplayGeometry*>&, int, int) = 0;
    virtual hkResult sendMemStatsDump(const char*, int) = 0;
    virtual hkResult holdImmediate() = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkDebugDisplayHandler() {}
};


#endif

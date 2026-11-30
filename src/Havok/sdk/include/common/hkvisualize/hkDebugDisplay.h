// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkvisualize/hkDebugDisplay.h).
#ifndef HK_SDK_COMMON_HKVISUALIZE_HKDEBUGDISPLAY_H
#define HK_SDK_COMMON_HKVISUALIZE_HKDEBUGDISPLAY_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/singleton/hkSingleton.h>
class hkCriticalSection;
class hkDebugDisplayHandler;
class hkDisplayGeometry;

// Type location src: FNV PDB.
// CLASS hkDebugDisplay. Name src: TDU PDB
class hkDebugDisplay : public hkSingleton<hkDebugDisplay>
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // FUNCTION PC1.2.1 0x008A79B0 XB1.2.1 0x827B34D8 PC1.2 0x006FFD40 PC1.1 0x0074BB10 PC1.0 0x0074BBB0 XB1.0 ?.
    hkDebugDisplay();
    // FUNCTION PC1.2.1 0x008A7A10 XB1.2.1 0x827B3560 PC1.2 0x006FFDA0 PC1.1 0x0074BB70 PC1.0 0x0074BC10 XB1.0 ?.
    virtual ~hkDebugDisplay();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008A7A80 XB1.2.1 0x827B3610 PC1.2 0x006FFE10 PC1.1 0x0074BBE0 PC1.0 0x0074BC80 XB1.0 ?.
    void addDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008A77D0 XB1.2.1 0x827B31C8 PC1.2 0x006FFB60 PC1.1 0x0074B930 PC1.0 0x0074B9D0 XB1.0 ?.
    void removeDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay);
    void setGeometryColor(int color, hkUlong id, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008A7880 XB1.2.1 0x827B32F0 PC1.2 0x006FFC10 PC1.1 0x0074B9E0 PC1.0 0x0074BA80 XB1.0 ?.
    void updateCamera(const hkVector4&, const hkVector4&, const hkVector4&, float, float, float, const char*);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008A78E0 XB1.2.1 0x827B33A8 PC1.2 0x006FFC70 PC1.1 0x0074BA40 PC1.0 0x0074BAE0 XB1.0 ?.
    void displayLine(const hkVector4&, const hkVector4&, int, int);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008A7930 XB1.2.1 0x827B3430 PC1.2 0x006FFCC0 PC1.1 0x0074BA90 PC1.0 0x0074BB30 XB1.0 ?.
    void displayStar(const hkVector4&, float, int, int);
protected:
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;  // +0x8. Name src: OR PDB
    hkCriticalSection* m_arrayLock;  // +0x14. Name src: OR PDB
};


#endif

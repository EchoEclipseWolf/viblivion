// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkvisualize/hkdebugdisplay.h).

#include <hkbase/singleton/hkSingleton.h>
#include <hkbase/multithreaded/hkCriticalSection.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/hkDebugDisplayHandler.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008A7930 XB1.2.1 0x827B3430 PC1.2 0x006FFCC0 PC1.1 0x0074BA90 PC1.0 0x0074BB30 XB1.0 ?.
void hkDebugDisplay::displayStar(
    const hkVector4& position, float scale, int color, int tag)
{
    for (int k = 0; k < 3; ++k)
    {
        hkVector4 star;
        hkVector4 point1;
        hkVector4 point2;
        star.setZero4();
        star(k) = scale;
        point1.setAdd4(position, star);
        point2.setSub4(position, star);
        displayLine(point1, point2, color, tag);
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008A77D0 XB1.2.1 0x827B31C8 PC1.2 0x006FFB60 PC1.1 0x0074B930 PC1.0 0x0074B9D0 XB1.0 ?.
void hkDebugDisplay::removeDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay)
{
    m_arrayLock->enter();
    int index = m_debugDisplayHandlers.indexOf(debugDisplay);
    if (index >= 0)
        m_debugDisplayHandlers.removeAt(index);
    m_arrayLock->leave();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008A78E0 XB1.2.1 0x827B33A8 PC1.2 0x006FFC70 PC1.1 0x0074BA40 PC1.0 0x0074BAE0 XB1.0 ?.
void hkDebugDisplay::displayLine(
    const hkVector4& start, const hkVector4& end, int color, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.m_size; ++i)
        m_debugDisplayHandlers.m_data[i]->displayLine(start, end, color, tag);
    m_arrayLock->leave();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008A7A80 XB1.2.1 0x827B3610 PC1.2 0x006FFE10 PC1.1 0x0074BBE0 PC1.0 0x0074BC80 XB1.0 ?.
void hkDebugDisplay::addDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay)
{
    m_arrayLock->enter();
    m_debugDisplayHandlers.pushBack(debugDisplay);
    m_arrayLock->leave();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008A7830 XB1.2.1 0x827B3270 PC1.2 0x006FFBC0 PC1.1 0x0074B990 PC1.0 0x0074BA30 XB1.0 ?.
/* handler slot 2 (setGeometryColor) with three forwarded arguments; the staged name removeGeometry was a misattribution */
void hkDebugDisplay::setGeometryColor(int color, unsigned long id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); ++i)
        m_debugDisplayHandlers[i]->setGeometryColor(color, id, tag);
    m_arrayLock->leave();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008A7880 XB1.2.1 0x827B32F0 PC1.2 0x006FFC10 PC1.1 0x0074B9E0 PC1.0 0x0074BA80 XB1.0 ?.
void hkDebugDisplay::updateCamera(const hkVector4& from, const hkVector4& to,
    const hkVector4& up, float nearPlane, float farPlane, float fov,
    const char* name)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.m_size; ++i)
    {
        m_debugDisplayHandlers.m_data[i]->updateCamera(
            from, to, up, nearPlane, farPlane, fov, name);
    }
    m_arrayLock->leave();
}

// FUNCTION PC1.2.1 0x008A79B0 XB1.2.1 0x827B34D8 PC1.2 0x006FFD40 PC1.1 0x0074BB10 PC1.0 0x0074BBB0 XB1.0 ?.
hkDebugDisplay::hkDebugDisplay()
{
    m_arrayLock = new hkCriticalSection(1000);
}

// Name src: Havok 5.1.
// FUNCTION PC1.2.1 0x008A7AD0 XB1.2.1 0x827B3680 PC1.2 0x006FFE60 PC1.1 0x0074BC30 PC1.0 0x0074BCD0 XB1.0 ?.
extern "C" hkDebugDisplay* HK_CALL hkDebugDisplaycreate()
{
    return new hkDebugDisplay();
}

// GLOBAL PC1.2.1 0x00BA7DA0 XB1.2.1 0x82AEC3C0 PC1.2 0x00B9C7A0 PC1.1 0x00B63408 PC1.0 0x00B49788 XB1.0 ? hkSingleton<hkDebugDisplay>::s_instance. Name src: OR PDB
template<> hkDebugDisplay* hkSingleton<hkDebugDisplay>::s_instance = HK_NULL;

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A12340 XB1.2.1 ? PC1.2 0x00A03B20 PC1.1 F0x009ED8E0 PC1.0 F0x009DC290 XB1.0 ?.
static hkSingletonInitNode hkSingletonRegisterhkDebugDisplay((hkSingletonInitNode::SingletonCreationFunction)&hkDebugDisplaycreate,
    (void**)&hkSingleton<hkDebugDisplay>::s_instance);

// Name src: inferred.
// FUNCTION PC1.2.1 0x008A7AF0 XB1.2.1 0x827B36C8 PC1.2 0x006FFE80 PC1.1 0x0074BC50 PC1.0 0x0074BCF0 XB1.0 ?.

// FUNCTION PC1.2.1 0x008A7A10 XB1.2.1 0x827B3560 PC1.2 0x006FFDA0 PC1.1 0x0074BB70 PC1.0 0x0074BC10 XB1.0 ?.
hkDebugDisplay::~hkDebugDisplay()
{
    delete m_arrayLock;
}

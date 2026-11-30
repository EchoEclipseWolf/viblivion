// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPrimitiveDrawer.obj).

#include <hkutilities/visualdebugger/viewer/constraint/hkPrimitiveDrawer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009585F0 XB1.2.1 ? PC1.2 0x007B0980 PC1.1 0x0084B5C0 PC1.0 0x0084B4A0 XB1.0 ?.
hkPrimitiveDrawer::hkPrimitiveDrawer()
    : m_displayHandler(HK_NULL)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00958600 XB1.2.1 0x829A9FD8 PC1.2 0x007B0990 PC1.1 F0x00429C10 PC1.0 0x0084B4B0 XB1.0 ?.
void hkPrimitiveDrawer::setDisplayHandler(hkDebugDisplayHandler* displayHandler)
{
    m_displayHandler = displayHandler;
}

// Name src: TDU PDB. Draws a cross of the rotation's three axes through the position.
// FUNCTION PC1.2.1 0x00958610 XB1.2.1 0x82886AF0 PC1.2 0x007B09A0 PC1.1 0x0084B5D0 PC1.0 0x0084B4C0 XB1.0 ?.
// Draws a cross of the rotation's three axes through the position.
void hkPrimitiveDrawer::displayOrientedPoint(const hkVector4& position, const hkRotation& rotation, hkReal size, hkUint32 color, int tag)
{
    hkVector4 p1;
    hkVector4 p2;
    hkReal minusSize = -size;
    hkVector4 c0 = rotation.getColumn(0);
    hkVector4 c1 = rotation.getColumn(1);
    hkVector4 c2 = rotation.getColumn(2);
    p1 = position;
    p1.subMul4(size, c0);
    p2 = position;
    p2.subMul4(minusSize, c0);
    m_displayHandler->displayLine(p1, p2, color, tag);
    p1 = position;
    p1.subMul4(size, c1);
    p2 = position;
    p2.subMul4(minusSize, c1);
    m_displayHandler->displayLine(p1, p2, color, tag);
    p1 = position;
    p1.subMul4(size, c2);
    p2 = position;
    p2.subMul4(minusSize, c2);
    m_displayHandler->displayLine(p1, p2, color, tag);
}

// Name src: TDU PDB. Shaft from startPos along arrowDirection*scale, plus two head strokes rotated.
// FUNCTION PC1.2.1 0x00958750 XB1.2.1 0x82886C90 PC1.2 0x007B0AE0 PC1.1 0x0084B710 PC1.0 0x0084B600 XB1.0 ?.
// Shaft from startPos along arrowDirection*scale, plus two head strokes rotated
// about perpDirection.
void hkPrimitiveDrawer::displayArrow(const hkVector4& startPos, const hkVector4& arrowDirection, const hkVector4& perpDirection, hkUint32 color, hkReal scale, int tag)
{
    hkVector4 endPos;
    endPos.setAddMul4(startPos, arrowDirection, scale);
    m_displayHandler->displayLine(startPos, endPos, color, tag);
    hkQuaternion q1;
    q1.setAxisAngle(perpDirection, 0.78539819f);
    hkQuaternion q2;
    q2.setAxisAngle(perpDirection, -1.5707964f);
    hkVector4 dir;
    dir.setRotatedDir(q1, arrowDirection);
    hkReal headScale = scale * -0.333f;
    hkVector4 p;
    p.setAddMul4(endPos, dir, headScale);
    m_displayHandler->displayLine(endPos, p, color, tag);
    hkVector4 dir2;
    dir2.setRotatedDir(q2, dir);
    p.setAddMul4(endPos, dir2, headScale);
    m_displayHandler->displayLine(endPos, p, color, tag);
}

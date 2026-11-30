// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkServerDebugDisplayHandler.obj).

#include <hkbase/string/hkString.h>
#include <hkvisualize/hkServerDebugDisplayHandler.h>
#include <hkvisualize/serialize/hkDisplaySerializeOStream.h>

// Name src: EXE.
// FUNCTION PC1.2.1 0x00948550 XB1.2.1 0x828751D8 PC1.2 0x007A0900 PC1.1 0x0083B5A0 PC1.0 0x0083B490 XB1.0 ?.
static hkUint32 _getGeometryByteSize(const hkArray<hkDisplayGeometry*>& geometries)
{
    hkUint32 bytes = 4;
    for (int i = 0; i < geometries.getSize(); ++i)
    {
        bytes += hkDisplaySerializeOStream::computeBytesRequired(geometries[i]);
    }
    return bytes;
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009480A0 XB1.2.1 0x82874200 PC1.2 0x007A0450 PC1.1 0x0083B0F0 PC1.0 0x0083AFE0 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::setGeometryColor(
    int color, hkUlong id, int tag)
{
    if (m_outStream)
    {
        const unsigned __int64 longId = (unsigned __int64)id;
        m_outStream->write32(1 + 4 + 8 + 4);
        m_outStream->write8u(3);
        m_outStream->write32(color);
        m_outStream->write64u(longId);
        m_outStream->write32(tag);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948110 XB1.2.1 0x828742A0 PC1.2 0x007A04C0 PC1.1 0x0083B160 PC1.0 0x0083B050 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::updateGeometry(
    const hkTransform& transform, hkUlong id, int tag)
{
    if (m_outStream)
    {
        const unsigned __int64 longId = (unsigned __int64)id;
        m_outStream->write32(1 + 7 * 4 + 8 + 4);
        m_outStream->write8u(2);
        m_outStream->writeTransform(transform);
        m_outStream->write64u(longId);
        m_outStream->write32(tag);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948180 XB1.2.1 0x82874340 PC1.2 0x007A0530 PC1.1 0x0083B1D0 PC1.0 0x0083B0C0 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::removeGeometry(hkUlong id, int tag)
{
    if (m_outStream)
    {
        const unsigned __int64 longId = (unsigned __int64)id;
        m_outStream->write32(1 + 8 + 4);
        m_outStream->write8u(4);
        m_outStream->write64u(longId);
        m_outStream->write32(tag);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009481E0 XB1.2.1 0x828743D0 PC1.2 0x007A0590 PC1.1 0x0083B230 PC1.0 0x0083B120 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::updateCamera(
    const hkVector4& from, const hkVector4& to, const hkVector4& up,
    hkReal nearPlane, hkReal farPlane, hkReal fov, const char* name)
{
    if (m_outStream)
    {
        const int length = hkString::strLen(name);
        const int packetSize = 1 + 3 * 3 * 4 + 3 * 4 + 2 + length;

        m_outStream->write32(packetSize);
        m_outStream->write8u(13);
        m_outStream->writeQuadVector4(from);
        m_outStream->writeQuadVector4(to);
        m_outStream->writeQuadVector4(up);
        m_outStream->writeFloat32(nearPlane);
        m_outStream->writeFloat32(farPlane);
        m_outStream->writeFloat32(fov);
        m_outStream->write16u((hkUint16)length);
        m_outStream->writeRaw(name, length);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009482A0 XB1.2.1 0x828744E8 PC1.2 0x007A0650 PC1.1 0x0083B2F0 PC1.0 0x0083B1E0 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::displayPoint(
    const hkVector4& position, int color, int tag)
{
    if (m_outStream)
    {
        m_outStream->write32(1 + 3 * 4 + 4 + 4);
        m_outStream->write8u(7);
        m_outStream->writeQuadVector4(position);
        m_outStream->write32(color);
        m_outStream->write32(tag);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948310 XB1.2.1 0x82874588 PC1.2 0x007A06C0 PC1.1 0x0083B360 PC1.0 0x0083B250 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::displayLine(
    const hkVector4& start, const hkVector4& end, int color, int tag)
{
    if (m_outStream)
    {
        m_outStream->write32(1 + 2 * 3 * 4 + 4 + 4);
        m_outStream->write8u(8);
        m_outStream->writeQuadVector4(start);
        m_outStream->writeQuadVector4(end);
        m_outStream->write32(color);
        m_outStream->write32(tag);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948390 XB1.2.1 0x82874638 PC1.2 0x007A0740 PC1.1 0x0083B3E0 PC1.0 0x0083B2D0 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::displayText(
    const char* text, int color, int tag)
{
    if (m_outStream)
    {
        int length = hkString::strLen(text);
        if (length > 65535)
        {
            length = 65535;
        }
        const int packetSize = 1 + 2 + length + 4 + 4;

        m_outStream->write32(packetSize);
        m_outStream->write8u(9);
        m_outStream->write16u((hkUint16)length);
        m_outStream->writeRaw(text, length);
        m_outStream->write32(color);
        m_outStream->write32(tag);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948430 XB1.2.1 0x82874710 PC1.2 0x007A07E0 PC1.1 0x0083B480 PC1.0 0x0083B370 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::sendMemStatsDump(
    const char* data, int length)
{
    if (m_outStream)
    {
        m_outStream->write32(1 + 4 + length);
        m_outStream->write8u(15);
        m_outStream->write32(length);
        m_outStream->writeRaw(data, length);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00948490 XB1.2.1 0x828747A8 PC1.2 0x007A0840 PC1.1 0x0083B4E0 PC1.0 0x0083B3D0 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::holdImmediate()
{
    if (m_outStream)
    {
        m_outStream->write32(1);
        m_outStream->write8u(11);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009484E0 XB1.2.1 ? PC1.2 0x007A0890 PC1.1 0x0083B530 PC1.0 0x0083B420 XB1.0 ?.
hkServerDebugDisplayHandler::hkServerDebugDisplayHandler(
    hkDisplaySerializeOStream* stream)
    : m_outStream(stream)
{
}

// FUNCTION PC1.2.1 0x00948510 XB1.2.1 0x82874868 PC1.2 0x007A08C0 PC1.1 0x0083B560 PC1.0 0x0083B450 XB1.0 ?.
// FUNCTION PC1.2.1 0x009484D0 XB1.2.1 0x82874828 PC1.2 0x007A0880 PC1.1 0x0083B520 PC1.0 0x0083B410 XB1.0 ?.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948580 XB1.2.1 0x828748E8 PC1.2 0x007A0930 PC1.1 0x0083B5D0 PC1.0 0x0083B4C0 XB1.0 ?.
void hkServerDebugDisplayHandler::sendGeometryData(
    const hkArray<hkDisplayGeometry*>& geometries)
{
    m_outStream->write32(geometries.getSize());
    for (int i = 0; i < geometries.getSize(); ++i)
    {
        m_outStream->writeDisplayGeometry(geometries[i]);
    }
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009485C0 XB1.2.1 0x82874948 PC1.2 0x007A0970 PC1.1 0x0083B610 PC1.0 0x0083B500 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::addGeometry(
    const hkArray<hkDisplayGeometry*>& geometries,
    const hkTransform& transform, hkUlong id, int tag)
{
    if (m_outStream)
    {
        const int packetSize = 1 + _getGeometryByteSize(geometries)
                             + 7 * 4 + 8 + 4;
        const unsigned __int64 longId = (unsigned __int64)id;

        m_outStream->write32(packetSize);
        m_outStream->write8u(1);
        sendGeometryData(geometries);
        m_outStream->writeTransform(transform);
        m_outStream->write64u(longId);
        m_outStream->write32(tag);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948650 XB1.2.1 0x82874A38 PC1.2 0x007A0A00 PC1.1 0x0083B6A0 PC1.0 0x0083B590 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::displayGeometry(
    const hkArray<hkDisplayGeometry*>& geometries,
    const hkTransform& transform, int color, int tag)
{
    if (m_outStream)
    {
        const int packetSize = 1 + _getGeometryByteSize(geometries)
                             + 7 * 4 + 4 + 4;
        m_outStream->write32(packetSize);
        m_outStream->write8u(5);
        sendGeometryData(geometries);
        m_outStream->writeTransform(transform);
        m_outStream->write32(color);
        m_outStream->write32(tag);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009486D0 XB1.2.1 0x82874B28 PC1.2 0x007A0A80 PC1.1 0x0083B720 PC1.0 0x0083B610 XB1.0 ?.
hkResult hkServerDebugDisplayHandler::displayGeometry(
    const hkArray<hkDisplayGeometry*>& geometries, int color, int tag)
{
    if (m_outStream)
    {
        const int packetSize = 1 + _getGeometryByteSize(geometries) + 4 + 4;

        m_outStream->write32(packetSize);
        m_outStream->write8u(6);
        sendGeometryData(geometries);
        m_outStream->write32(color);
        m_outStream->write32(tag);
    }
    return (m_outStream && m_outStream->isOk()) ? HK_SUCCESS : HK_FAILURE;
}

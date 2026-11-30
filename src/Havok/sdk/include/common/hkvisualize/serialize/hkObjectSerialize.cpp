// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkObjectSerialize.obj).

#include <hkbase/stream/impl/hkArrayStreamWriter.h>
#include <hkbase/stream/hkOArchive.h>
#include <hkserialize/serialize/hkRelocationInfo.h>
#include <hkserialize/serialize/platform/hkPlatformObjectWriter.h>
#include <hkvisualize/serialize/hkObjectSerialize.h>

// Name src: EXE.
// FUNCTION PC1.2.1 0x00958130 XB1.2.1 0x82886498 PC1.2 0x007B0490 PC1.1 0x0084B0F0 PC1.0 0x0084AFE0 XB1.0 ?.
static int _writeData(hkStreamWriter* stream, hkUint64 dataId, hkUint64 classId, void* data, hkUint32 dataSize, const hkRelocationInfo& relocations, hkBool endianSwap)
{
    hkOArchive archive(stream, endianSwap);
    int bytesWritten = 0;

    archive.write64u(dataId);
    if (!stream->isOk()) return -1;
    bytesWritten += 8;

    archive.write64u(classId);
    if (!stream->isOk()) return -1;
    bytesWritten += 8;

    hkUint32 numLocal = relocations.m_local.getSize();
    archive.write32u(numLocal);
    bytesWritten += 4;
    for (hkUint32 index = 0; index < numLocal; ++index)
    {
        archive.write32(relocations.m_local[index].m_fromOffset);
        archive.write32(relocations.m_local[index].m_toOffset);
        if (!stream->isOk()) return -1;
        bytesWritten += 8;
    }

    hkUint32 numGlobal = relocations.m_global.getSize();
    archive.write32u(numGlobal);
    bytesWritten += 4;
    for (hkUint32 index = 0; index < numGlobal; ++index)
    {
        archive.write32(relocations.m_global[index].m_fromOffset);
        archive.write64u(reinterpret_cast<unsigned long>(relocations.m_global[index].m_toAddress));
        archive.write64u(reinterpret_cast<unsigned long>(relocations.m_global[index].m_toClass));
        if (!stream->isOk()) return -1;
        bytesWritten += 20;
    }

    archive.write32u(dataSize);
    if (!stream->isOk()) return -1;
    bytesWritten += 4;

    stream->write(data, dataSize);
    if (!stream->isOk()) return -1;
    bytesWritten += dataSize;
    return bytesWritten;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009582E0 XB1.2.1 0x82886740 PC1.2 0x007B0640 PC1.1 0x0084B2A0 PC1.0 0x0084B190 XB1.0 ?.
int HK_CALL hkObjectSerialize::writeObject(hkStreamWriter* s, const hkStructureLayout& destLayout, hkUint64 dataID, const void* data, const hkClass& klass, hkArray<GlobalFixup>& globalFixups)
{
    hkPlatformObjectWriter pw(destLayout);
    hkArray<char> buffer;
    hkArrayStreamWriter asw(&buffer, hkArrayStreamWriter::ARRAY_BORROW);
    hkRelocationInfo reloc;
    pw.writeObject(&asw, data, klass, reloc);

    {
        // reserve with the 3.1 growth policy: max(2 * capacity, requested)
        const int needed = globalFixups.getSize() + reloc.m_global.getSize();
        if (globalFixups.getCapacity() < needed)
        {
            int grown = globalFixups.getCapacity() * 2;
            hkArrayUtil::_reserve(&globalFixups, needed < grown ? grown : needed, sizeof(GlobalFixup));
        }
    }
    for (int index = 0; index < reloc.m_global.getSize(); ++index)
    {
        GlobalFixup& fixup = globalFixups.expandOne();
        fixup.fromOffset = reloc.m_global[index].m_fromOffset;
        fixup.toID = reinterpret_cast<unsigned long>(reloc.m_global[index].m_toAddress);
        fixup.toClassID = reinterpret_cast<unsigned long>(reloc.m_global[index].m_toClass);
    }

    return _writeData(s, dataID, reinterpret_cast<unsigned long>(&klass), buffer.begin(), buffer.getSize(), reloc,
        destLayout.getRules().m_littleEndian != hkStructureLayout::HostLayoutRules.m_littleEndian);
}

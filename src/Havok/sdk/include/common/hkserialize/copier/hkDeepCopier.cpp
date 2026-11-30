// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkserialize/hkDeepCopier.obj).

#include <hkbase/types/hkBaseTypes.h>
#include <hkbase/htl/hkPointerMap.h>
#include <hkbase/stream/hkOstream.h>
#include <hkbase/stream/impl/hkArrayStreamWriter.h>
#include <hkbase/string/hkString.h>
#include <hkserialize/copier/hkObjectCopier.h>
#include <hkserialize/serialize/hkRelocationInfo.h>

namespace hkDeepCopier
{
    void* deepCopy(const void* dataIn, const hkClass& klassIn);
}

// Name src: OR PDB; caller hkPlatformObjectWriter::Cache::getClass 0x00942CB0. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009531A0 XB1.2.1 0x82880A98 PC1.2 0x007AB4F0 PC1.1 0x00846190 PC1.0 0x00846080 XB1.0 ?.
void* hkDeepCopier::deepCopy(const void* dataIn, const hkClass& klassIn)
{
    hkArray<char> buffer;
    hkOstream out(buffer);
    hkRelocationInfo relocations;
    hkArray<hkVariant> todo;

    hkVariant first = { const_cast<void*>(dataIn), &klassIn };
    todo.pushBack(first);
    hkPointerMap<const void*, int> offsetFromOriginal;

    hkObjectCopier copier(hkStructureLayout::HostLayoutRules, hkStructureLayout::HostLayoutRules);

    for (int i = 0; i < todo.getSize(); ++i)
    {
        offsetFromOriginal.insert(todo[i].m_object, buffer.getSize());
        int firstGlobal = relocations.m_global.getSize();
        copier.copyObject(todo[i].m_object, *todo[i].m_class, out.getStreamWriter(), *todo[i].m_class, relocations);
        for (int g = firstGlobal; g < relocations.m_global.getSize(); ++g)
        {
            const hkRelocationInfo::Global& gl = relocations.m_global[g];
            const void* toAddress = gl.m_toAddress;
            const hkClass* toClass = gl.m_toClass;
            if (!offsetFromOriginal.isValid(offsetFromOriginal.findKey(toAddress)))
            {
                hkVariant p = { const_cast<void*>(toAddress), toClass };
                todo.pushBack(p);
            }
        }
    }

    if (buffer.getSize() != 0)
    {
        char* block = (char*)hkMemory::getInstance().allocate(buffer.getSize(), HK_MEMORY_CLASS_EXPORT);
        hkString::memCpy(block, buffer.begin(), buffer.getSize());
        for (int l = 0; l < relocations.m_local.getSize(); ++l)
        {
            *(char**)(block + relocations.m_local[l].m_fromOffset) = block + relocations.m_local[l].m_toOffset;
        }
        for (int g = 0; g < relocations.m_global.getSize(); ++g)
        {
            char* target = (char*)relocations.m_global[g].m_toAddress;
            int off = offsetFromOriginal.getWithDefault(target, -1);
            if (off != -1)
            {
                target = block + off;
            }
            *(char**)(block + relocations.m_global[g].m_fromOffset) = target;
        }
        return block;
    }
    return HK_NULL;
}

// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/class/hkclass.h).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassEnum.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/stream/hkStreamWriter.h>
#include <hkbase/string/hkString.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/shape/storagemesh/hkStorageMeshShape.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D200 XB1.2.1 0x8282F430 PC1.2 0x007654B0 PC1.1 0x007FF190 PC1.0 0x007FF010 XB1.0 ?.
int hkClass::getInheritanceDepth() const
{
    int depth = 0;
    const hkClass* current = this;
    while (current)
    {
        ++depth;
        current = current->m_parent;
    }
    return depth;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D210 XB1.2.1 0x8282F458 PC1.2 0x007654C0 PC1.1 0x007FF1A0 PC1.0 0x007FF020 XB1.0 ?.
hkBool hkClass::isSuperClass(const hkClass& k) const
{
    const hkClass* current = &k;
    while (current)
    {
        if (current == this)
        {
            return true;
        }
        current = current->m_parent;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D240 XB1.2.1 ? PC1.2 0x007654F0 PC1.1 0x007FF1D0 PC1.0 0x007FF060 XB1.0 ?.
int hkClass::getNumMembers() const
{
    const hkClass* current = m_parent;
    int count = m_numDeclaredMembers;
    while (current)
    {
        count += current->m_numDeclaredMembers;
        current = current->m_parent;
    }
    return count;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D260 XB1.2.1 ? PC1.2 0x00765510 PC1.1 0x007FF1F0 PC1.0 0x007FF080 XB1.0 ?.
const hkClassMember& hkClass::getMember(int memberIndex) const
{
    const int numMembers = getNumMembers();
    const hkClass* current = this;
    int localIndex = memberIndex - numMembers;
    while (current)
    {
        localIndex += current->m_numDeclaredMembers;
        if (localIndex >= 0)
        {
            return current->m_declaredMembers[localIndex];
        }
        current = current->m_parent;
    }
    return m_declaredMembers[0];
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D2B0 XB1.2.1 ? PC1.2 0x00765560 PC1.1 0x007FF240 PC1.0 0x007FF0D0 XB1.0 ?.
hkClassMember& hkClass::getMember(int memberIndex)
{
    const hkClass* constThis = this;
    return const_cast<hkClassMember&>(constThis->getMember(memberIndex));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D2D0 XB1.2.1 ? PC1.2 0x00765580 PC1.1 0x007FF250 PC1.0 0x007FF0F0 XB1.0 ?.
const hkClassMember& hkClass::getDeclaredMember(int i) const
{
    return m_declaredMembers[i];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D380 XB1.2.1 0x8282F5A0 PC1.2 0x00765630 PC1.1 0x007FF2F0 PC1.0 0x007FF1A0 XB1.0 ?.
hkBool hkClass::hasVtable() const
{
    const hkClass* current = this;
    while (current->m_parent)
    {
        current = current->m_parent;
    }
    return current->m_numImplementedInterfaces != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D190 XB1.2.1 0x8282F3E8 PC1.2 0x00765440 PC1.1 0x007FF130 PC1.0 0x007FEFB0 XB1.0 ?.
hkClass::hkClass(const char* className, const hkClass* parentClass, int objectSizeInBytes,
    const hkClass** implementedInterfaces, int numImplementedInterfaces,
    const hkClassEnum* declaredEnums, int numDeclaredEnums,
    const hkClassMember* declaredMembers, int numDeclaredMembers, const void* defaults)
    : m_name(const_cast<char*>(className)),
      m_parent(parentClass),
      m_objectSize(objectSizeInBytes),
      m_numImplementedInterfaces(numImplementedInterfaces),
      m_declaredEnums(declaredEnums),
      m_numDeclaredEnums(numDeclaredEnums),
      m_declaredMembers(declaredMembers),
      m_numDeclaredMembers(numDeclaredMembers),
      m_defaults(const_cast<void*>(defaults))
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D2E0 XB1.2.1 0x8282F520 PC1.2 0x00765590 PC1.1 0x007FF260 PC1.0 0x007FF100 XB1.0 ?.
const hkClassMember* hkClass::getMemberByName(const char* name) const
{
    for (int i = 0; i < getNumMembers(); ++i)
    {
        const hkClassMember& member = getMember(i);
        if (hkString::strCmp(member.getName(), name) == 0)
        {
            return &member;
        }
    }
    return HK_NULL;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D3B0 XB1.2.1 0x8282F5D0 PC1.2 0x00765660 PC1.1 0x007FF320 PC1.0 0x007FF1D0 XB1.0 ?.
// The defaults block starts with the per-member offset table; the 3.1 body reads the
// table of the class that declares the member but the data and member descriptions of this class.
hkResult hkClass::getDefault(int memberIndex, hkStreamWriter* writer) const
{
    int totalMembers = m_numDeclaredMembers;
    for (const hkClass* p = m_parent; p; p = p->m_parent)
    {
        totalMembers += p->m_numDeclaredMembers;
    }
    const hkClass* c = this;
    int localIndex = memberIndex - totalMembers;
    do
    {
        localIndex += c->m_numDeclaredMembers;
        if (localIndex >= 0)
        {
            if (c->m_defaults == HK_NULL)
            {
                return HK_FAILURE;
            }
            int offset = (*static_cast<const int* const*>(c->m_defaults))[localIndex];
            if (offset < 0)
            {
                return HK_FAILURE;
            }
            writer->write(static_cast<const char*>(m_defaults) + offset, m_declaredMembers[localIndex].getSizeInBytes());
            return HK_SUCCESS;
        }
        c = c->m_parent;
    }
    while (c);
    return HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D1E0 XB1.2.1 ? PC1.2 0x0042B220 PC1.1 0x007FF180 PC1.0 F0x006756B0 XB1.0 ?.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D370 XB1.2.1 ? PC1.2 0x00765620 PC1.1 F0x00461E50 PC1.0 F0x00668B30 XB1.0 ?.
void hkClass::setObjectSize(int size)
{
    m_objectSize = size;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D2C0 XB1.2.1 ? PC1.2 0x00765570 PC1.1 F0x00771F00 PC1.0 0x007FF0E0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0090D2C0 XB1.2.1 ? PC1.2 F0x00765570 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
int hkClass::getNumDeclaredMembers() const
{
    return m_numDeclaredMembers;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090C8D0 XB1.2.1 0x8282E7C0 PC1.2 0x00764B80 PC1.1 0x007FE870 PC1.0 0x007FE6F0 XB1.0 ?.
/* re-point the subparts at the loaded storage arrays */
hkStorageMeshShape::hkStorageMeshShape(hkFinishLoadedObjectFlag f) : hkMeshShape(f), m_storage(f)
{
	if (f.m_finishing)
	{
		for (int i = 0; i < m_subparts.getSize(); ++i)
		{
			Subpart& part = m_subparts[i];
			SubpartStorage* storage = m_storage[i];
			part.m_vertexBase = storage->m_vertices.begin();
			if (part.m_stridingType == INDICES_INT16) part.m_indexBase = storage->m_indices16.begin();
			else part.m_indexBase = storage->m_indices32.begin();
			if (part.m_materialIndexStridingType == MATERIAL_INDICES_INT8) part.m_materialIndexBase = storage->m_materialIndices.begin();
			else part.m_materialIndexBase = storage->m_materialIndices16.begin();
			part.m_materialBase = reinterpret_cast<const hkMeshMaterial*>(storage->m_materials.begin());
		}
	}
}

// FUNCTION PC1.2.1 0x0090D160 XB1.2.1 0x8282F380 PC1.2 0x00765410 PC1.1 0x007FF100 PC1.0 0x007FEF80 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0090D1E0 XB1.2.1 ? PC1.2 F0x0042B220 PC1.1 F0x007FF180 PC1.0 INLINEE XB1.0 ?.
const char* hkClass::getName() const
{
    return m_name;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0088D370 XB1.2.1 ? PC1.2 F0x00714430 PC1.1 F0x0078D6C0 PC1.0 0x007FF050 XB1.0 ?.
int hkClass::getNumInterfaces() const
{
    return m_numImplementedInterfaces;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D1F0 XB1.2.1 ? PC1.2 0x007654A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkClass* hkClass::getParent()
{
    return const_cast<hkClass*>(m_parent);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00953130 XB1.2.1 ? PC1.2 F0x00798EB0 PC1.1 F0x0077DFD0 PC1.0 0x007FF190 XB1.0 ?.
int hkClass::getObjectSize() const
{
    return m_objectSize;
}

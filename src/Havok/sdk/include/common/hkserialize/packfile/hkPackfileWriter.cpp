// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkserialize/packfile/hkpackfilewriter.h).

#include <hkbase/class/hkClass.h>
#include <hkserialize/util/hkVtableClassRegistry.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/stream/impl/hkOffsetOnlyStreamWriter.h>
#include <hkbase/string/hkString.h>
#include <hkserialize/packfile/hkPackfileWriter.h>
#include <hkserialize/serialize/hkRelocationInfo.h>
#include <hkserialize/serialize/platform/hkPlatformObjectWriter.h>
#include <hkserialize/util/hkBuiltinTypeRegistry.h>

extern const hkClass hkClassClass;
extern const hkClass hkClassMemberClass;
extern const hkClass hkClassEnumClass;

/* the section names were allocated with hkString::strDup */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00940E30 XB1.2.1 0x8286AF08 PC1.2 0x00799170 PC1.1 0x00833D60 PC1.0 0x00833CA0 XB1.0 ?.
hkPackfileWriter::~hkPackfileWriter()
{
	for (int i = 0; i < m_knownSections.getSize(); i++)
	{
		hkMemory::getInstance().deallocate(m_knownSections[i]);
	}
}

/* the three built-in meta classes are pre-registered so they are never written (INDEX_IGNORE) */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00940D90 XB1.2.1 0x8286AE38 PC1.2 0x007990D0 PC1.1 0x00833CC0 PC1.0 0x00833C00 XB1.0 ?.
hkPackfileWriter::hkPackfileWriter()
    : m_contentsPtrPWIndex(-1), m_contentsClassPWIndex(-1), m_numDataInstances(0), m_numClassInstances(0)
{
    m_knownObjects.insert((void*)&hkClassEnumClass, INDEX_IGNORE);
    m_knownObjects.insert((void*)&hkClassMemberClass, INDEX_IGNORE);
    m_knownObjects.insert((void*)&hkClassClass, INDEX_IGNORE);
}

// Name src: TDU PDB. Uses the builtin vtable class registry. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00940D60 XB1.2.1 0x8286ADD8 PC1.2 0x007990A0 PC1.1 0x00833C90 PC1.0 0x00833BD0 XB1.0 ?.
// Uses the builtin vtable class registry.
void hkPackfileWriter::setContents(void* object, const hkClass& klass, hkPackfileWriter::AddObjectListener* addListen)
{
	setContentsWithRegistry(object, klass, hkSingleton<hkBuiltinTypeRegistry>::s_instance->getVtableClassRegistry(), addListen);
}

// Name src: OR PDB. Unknown tags become new sections (the name is duplicated). Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00940EF0 XB1.2.1 0x8286B028 PC1.2 0x00799230 PC1.1 0x00833E20 PC1.0 0x00833D60 XB1.0 ?.
// Unknown tags become new sections (the name is duplicated).
unsigned int hkPackfileWriter::sectionTagToIndex(const char* sectionTag)
{
	int index;
	if (m_sectionTagToIndex.get(sectionTag, &index) != HK_SUCCESS)
	{
		char* name = hkString::strDup(sectionTag);
		index = m_knownSections.getSize();
		m_sectionTagToIndex.insert(name, index);
		m_knownSections.pushBack(name);
	}
	return index;
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00940F60 XB1.2.1 0x8286B0C0 PC1.2 0x007992A0 PC1.1 0x00833E90 PC1.0 0x00833DD0 XB1.0 ?.
unsigned int hkPackfileWriter::findSectionFor(void* pointer, const hkClass& klass, char* sectionTag)
{
	// pointer override
	unsigned int sectionIndex = m_sectionOverrideByPointer.getWithDefault(pointer, unsigned(-1));
	if (sectionIndex != unsigned(-1))
	{
		return sectionIndex;
	}

	// class override
	hkClass* k = const_cast<hkClass*>(&klass);
	sectionIndex = m_sectionOverrideByType.getWithDefault(k, sectionIndex);
	if (sectionIndex != unsigned(-1))
	{
		return sectionIndex;
	}
	do
	{
		k = k->getParent();
		if (k == HK_NULL)
		{
			break;
		}
		sectionIndex = m_sectionOverrideByType.getWithDefault(k, unsigned(-1));
	}
	while (sectionIndex == unsigned(-1));
	if (k != HK_NULL)
	{
		return sectionIndex;
	}

	// type information goes into the types section
	if (hkString::strCmp(klass.getName(), hkClassClass.getName()) == 0)
	{
		sectionIndex = sectionTagToIndex(SECTION_TAG_TYPES);
	}
	if (hkString::strCmp(klass.getName(), hkClassEnumClass.getName()) == 0)
	{
		sectionIndex = sectionTagToIndex(SECTION_TAG_TYPES);
	}
	if (hkString::strCmp(klass.getName(), hkClassMemberClass.getName()) == 0)
	{
		return sectionTagToIndex(SECTION_TAG_TYPES);
	}
	return sectionTagToIndex(sectionTag);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00941140 XB1.2.1 0x8286B2F0 PC1.2 0x00799480 PC1.1 0x00834070 PC1.0 0x00833FB0 XB1.0 ?.
// Vtable slot +0x14.
void hkPackfileWriter::addSection(const char* sectionTag)
{
	sectionTagToIndex(sectionTag);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00941150 XB1.2.1 0x8286B2F8 PC1.2 0x00799490 PC1.1 0x00834080 PC1.0 0x00833FC0 XB1.0 ?.
// Vtable slot +0x18.
void hkPackfileWriter::setSectionForPointer(const void* ptr, const char* sectionTag)
{
	m_sectionOverrideByPointer.insert(ptr, sectionTagToIndex(sectionTag));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00941170 XB1.2.1 0x8286B348 PC1.2 0x007994B0 PC1.1 0x008340A0 PC1.0 0x00833FE0 XB1.0 ?.
// Vtable slot +0x1C.
void hkPackfileWriter::setSectionForClass(const hkClass& k, const char* sectionTag)
{
	m_sectionOverrideByType.insert(&k, sectionTagToIndex(sectionTag));
}

// GLOBAL PC1.2.1 0x00B30590 XB1.2.1 0x82A51EF8 PC1.2 0x00B263A0 PC1.1 0x00AE7480 PC1.0 0x00AD1E70 XB1.0 ?. Name src: OR PDB
const char* hkPackfileWriter::SECTION_TAG_DATA = "__data__";
// GLOBAL PC1.2.1 0x00B30594 XB1.2.1 0x82A51EFC PC1.2 0x00B263A4 PC1.1 0x00AE7484 PC1.0 0x00AD1E74 XB1.0 ?. Name src: OR PDB
const char* hkPackfileWriter::SECTION_TAG_TYPES = "__types__";

// Name src: TDU PDB. Adds the object graph into the data section and. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00941190 XB1.2.1 0x8286B398 PC1.2 0x00799500 PC1.1 0x008340F0 PC1.0 0x00834030 XB1.0 ?.
// Vtable slot +0x8. Adds the object graph into the data section and
// remembers the pending-write indices of the root object and its class.
void hkPackfileWriter::setContentsWithRegistry(void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, hkPackfileWriter::AddObjectListener* addListener)
{
	addObject(pointer, klass, classRegistry, addListener, const_cast<char*>(SECTION_TAG_DATA));
	m_contentsPtrPWIndex = m_knownObjects.getWithDefault(pointer, -1);
	m_contentsClassPWIndex = m_knownObjects.getWithDefault(const_cast<hkClass*>(&klass), -1);
}

// Name src: TDU PDB. Queues one pending write (after the listener may replace the object),.
// FUNCTION PC1.2.1 0x009411E0 XB1.2.1 0x8286B3F8 PC1.2 0x00799550 PC1.1 0x00834140 PC1.0 0x00834080 XB1.0 ?.
// Queues one pending write (after the listener may replace the object),
// then sizes it with a platform writer into an offset-only stream and adds every object its global relocations point to.
const hkClass* hkPackfileWriter::addObjectRecursive(void* pointer, const hkClass& klassIn, const hkVtableClassRegistry* registry, hkPackfileWriter::AddObjectListener* listener, char* sectionTag)
{
	const void* object = pointer;
	const hkClass* klass = &klassIn;
	if (listener)
	{
		listener->addObjectCallback(object, reinterpret_cast<const void*&>(klass));
	}
	if (object != HK_NULL)
	{
		{
			PendingWrite pending;
			pending.m_pointer = const_cast<void*>(object);
			pending.m_klass = klass;
			pending.m_origPointer = pointer;
			pending.m_origClass = &klassIn;
			pending.m_sectionIndex = findSectionFor(pointer, klassIn, sectionTag);
			pending.m_dataSize = -1;
			m_knownObjects.insert(pointer, m_pendingWrites.getSize());
			m_pendingWrites.pushBack(pending);
		}
		m_numClassInstances += (klass == &hkClassClass);
		m_numDataInstances += (klass != &hkClassClass);

		{
			hkStructureLayout layout;
			hkPlatformObjectWriter writer(layout);
			hkRelocationInfo reloc;
			hkOffsetOnlyStreamWriter sizer;
			writer.writeObject(&sizer, object, *klass, reloc);

			for (int i = 0; i < reloc.m_global.getSize(); i++)
			{
				const hkClass* toClass = reloc.m_global[i].m_toClass;
				if (toClass)
				{
					addObject(reloc.m_global[i].m_toAddress, *toClass, registry, listener, sectionTag);
				}
			}
			for (int j = 0; j < reloc.m_finish.getSize(); j++)
			{
				m_finishObjectNames.insert(const_cast<char*>(reloc.m_finish[j].m_className), -1);
			}
		}
		return klass;
	}
	m_knownObjects.insert(pointer, INDEX_IGNORE);
	return klass;
}

// Name src: TDU PDB. Adds an unknown object (resolving virtual classes through the registry) and.
// FUNCTION PC1.2.1 0x00941070 XB1.2.1 0x8286B1E0 PC1.2 0x007993B0 PC1.1 0x00833FA0 PC1.0 0x00833EE0 XB1.0 ?.
// Adds an unknown object (resolving virtual classes through the registry) and
// then the class objects describing it into the types section; unresolvable objects are marked -1.
void hkPackfileWriter::addObject(void* pointer, const hkClass& klassIn, const hkVtableClassRegistry* classRegistry, hkPackfileWriter::AddObjectListener* addListener, char* sectionTag)
{
	if (m_knownObjects.isValid(m_knownObjects.findKey(pointer)))
	{
		return;
	}
	char* tag = sectionTag;
	const hkClass* klass = &klassIn;
	do
	{
		if (klass->hasVtable())
		{
			if (classRegistry == HK_NULL)
			{
				goto unknown;
			}
			klass = classRegistry->getClassFromVirtualInstance(pointer);
		}
		if (klass == HK_NULL)
		{
			goto unknown;
		}
		{
			const hkClass* written = addObjectRecursive(pointer, *klass, classRegistry, addListener, tag);
			if (written == HK_NULL)
			{
				return;
			}
			tag = const_cast<char*>(SECTION_TAG_TYPES);

			klass = &hkClassClass;
			pointer = const_cast<hkClass*>(written);
		}
	} while (!m_knownObjects.isValid(m_knownObjects.findKey(pointer)));
	return;

unknown:
	m_knownObjects.insert(pointer, -1);
}

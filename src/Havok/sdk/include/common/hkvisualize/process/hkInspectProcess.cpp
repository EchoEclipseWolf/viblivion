// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkInspectProcess.obj).

#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkserialize/util/hkVtableClassRegistry.h>
#include <hkbase/stream/impl/hkArrayStreamWriter.h>
#include <hkbase/string/hkString.h>
#include <hkserialize/util/hkStructureLayout.h>
#include <hkvisualize/process/hkInspectProcess.h>
#include <hkvisualize/hkProcessFactory.h>
#include <hkvisualize/hkVisualDebugger.h>
#include <hkvisualize/serialize/hkDisplaySerializeIStream.h>
#include <hkvisualize/serialize/hkDisplaySerializeOStream.h>
#include <hkvisualize/serialize/hkObjectSerialize.h>

extern const hkClass hkClassClass;

static hkUint8 hkInspectProcess_commands[] = { 0x21, 0x22, 0x23, 0x24, 0x25 };

// Name src: TDU PDB. The five inspection commands (0x21..0x25) at 0x00B305B0. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00946110 XB1.2.1 0x828718F8 PC1.2 0x0079E4C0 PC1.1 0x008390D0 PC1.0 0x00838FD0 XB1.0 ?.
void hkInspectProcess::getConsumableCommands(hkUint8*& commands, int& numCommands)
{
	commands = hkInspectProcess_commands;
	numCommands = 5;
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00946130 XB1.2.1 0x82871910 PC1.2 0x0079E4E0 PC1.1 0x008390F0 PC1.0 0x00838FF0 XB1.0 ?.
// Sends the object id with its most derived class (looked up in the
// visual debugger's vtable registry for virtual classes); returns the packet size.
int hkInspectProcess::addTopLevelObject(void* ptr, const hkClass& klass)
{
	const int packetSize = 1 + 8 + 8;
	m_outStream->write32(packetSize);
	const hkClass* actualClass = &klass;
	if (m_vdb->m_classReg && klass.hasVtable())
	{
		actualClass = m_vdb->m_classReg->getClassFromVirtualInstance(ptr);
		if (!actualClass)
		{
			actualClass = &klass;
		}
	}
	m_outStream->write8u(0x21);
	m_outStream->write64u((hkUlong)ptr);
	m_outStream->write64u((hkUlong)actualClass);
	return packetSize;
}

// Name src: TDU PDB. Announces the hkClass class id and the host layout rules, then every object the.
// FUNCTION PC1.2.1 0x009461B0 XB1.2.1 0x828719C8 PC1.2 0x0079E560 PC1.1 0x00839170 PC1.0 0x00839070 XB1.0 ?.
// Announces the hkClass class id and the host layout rules, then every object the
// visual debugger already tracks.
void hkInspectProcess::init()
{
	m_outStream->write32(1 + 8 + 4);
	m_outStream->write8u(0x20);
	m_outStream->write64u((hkUlong)&hkClassClass);
	m_outStream->write8u(hkStructureLayout::HostLayoutRules.m_bytesInPointer);
	m_outStream->write8u(hkStructureLayout::HostLayoutRules.m_littleEndian);
	m_outStream->write8u(hkStructureLayout::HostLayoutRules.m_reusePaddingOptimization);
	m_outStream->write8u(hkStructureLayout::HostLayoutRules.m_emptyBaseClassOptimization);
	const hkArray<hkVisualDebuggerTrackedObject>& objects = m_vdb->getTrackedObjects();
	for (int i = 0; i < objects.getSize(); i++)
	{
		addTopLevelObject(objects[i].m_ptr, *objects[i].m_class);
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00946340 XB1.2.1 0x82871BB0 PC1.2 0x0079E6F0 PC1.1 0x00839300 PC1.0 0x00839200 XB1.0 ?.
int hkInspectProcess::removeTopLevelObject(void* ptr)
{
	const int packetSize = 1 + 8;
	m_outStream->write32(packetSize);
	m_outStream->write8u(0x22);
	m_outStream->write64u((hkUlong)ptr);
	for (int i = 0; i < m_addedObjects.getSize(); i++)
	{
		if (m_addedObjects[i].m_object == ptr)
		{
			m_addedObjects.removeAt(i);
			break;
		}
	}
	return packetSize;
}

// Name src: TH1 PDB; the user handle is the process.
// FUNCTION PC1.2.1 0x009463B0 XB1.2.1 ? PC1.2 0x0079E760 PC1.1 0x00839370 PC1.0 0x00839270 XB1.0 ?.
static void HK_CALL myTrackedObjectCallback(void* ptr, const hkClass* klass, hkBool wasAdded, void* userCallbackHandle)
{
	hkInspectProcess* process = static_cast<hkInspectProcess*>(userCallbackHandle);
	if (wasAdded)
	{
		process->addTopLevelObject(ptr, *klass);
	}
	else
	{
		process->removeTopLevelObject(ptr);
	}
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009463E0 XB1.2.1 0x82871CB0 PC1.2 0x0079E790 PC1.1 0x008393A0 PC1.0 0x008392A0 XB1.0 ?.
hkInspectProcess::hkInspectProcess(const hkArray<hkProcessContext*>& contexts)
	: hkProcess(true)
{
	m_vdb = contexts.getSize() > 0 ? contexts[0]->m_owner : HK_NULL;
	if (m_vdb)
	{
		m_vdb->addReference();
		m_vdb->addTrackedObjectCallback(myTrackedObjectCallback, this);
	}
}

// GLOBAL PC1.2.1 0x00BA9500 XB1.2.1 0x82AED9A8 PC1.2 0x00B9DF00 PC1.1 0x00B68768 PC1.0 0x00B4EAE8 XB1.0 ?. Name src: OR PDB
int hkInspectProcess::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00946450 XB1.2.1 0x82871D70 PC1.2 0x0079E800 PC1.1 0x00839410 PC1.0 0x00839310 XB1.0 ?.
int hkInspectProcess::getProcessTag()
{
	return m_tag;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00946470 XB1.2.1 0x82871D88 PC1.2 0x0079E820 PC1.1 0x00839430 PC1.0 0x00839330 XB1.0 ?.
hkInspectProcess::~hkInspectProcess()
{
	if (m_vdb)
	{
		const hkArray<hkVisualDebuggerTrackedObject>& objects = m_vdb->getTrackedObjects();
		for (int i = 0; i < objects.getSize(); i++)
		{
			removeTopLevelObject(objects[i].m_ptr);
		}
		m_vdb->removeTrackedObjectCallback(myTrackedObjectCallback);
		m_vdb->removeReference();
	}
}

// FUNCTION PC1.2.1 0x00946570 XB1.2.1 0x82871F48 PC1.2 0x0079E920 PC1.1 0x00839530 PC1.0 0x00839430 XB1.0 ?.
// FUNCTION PC1.2.1 0x00946460 XB1.2.1 0x82871D80 PC1.2 0x0079E810 PC1.1 0x00839420 PC1.0 0x00839320 XB1.0 ?.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00946520 XB1.2.1 0x82871EA0 PC1.2 0x0079E8D0 PC1.1 0x008394E0 PC1.0 0x008393E0 XB1.0 ?.
hkProcess* hkInspectProcess::create(const hkArray<hkProcessContext*>& contexts)
{
	return new hkInspectProcess(contexts);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00946550 XB1.2.1 0x82871F08 PC1.2 0x0079E900 PC1.1 0x00839510 PC1.0 0x00839410 XB1.0 ?.
void hkInspectProcess::registerProcess()
{
	m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}

// Name src: TDU PDB; body after the 5.1 donor hkInspectProcess::writeObject. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009465A0 XB1.2.1 0x82871FB0 PC1.2 0x0079E950 PC1.1 0x00839560 PC1.0 0x00839460 XB1.0 ?.
// Serialises one object in the PC layout as an ADD_OBJECT (0x24) packet and recurses through its global fix-ups.
int hkInspectProcess::writeObject(const void* ptr, const hkClass& klass, hkBool recurse, hkArray<ObjectPair>& recursionStack)
{
	hkStructureLayout pcLayout(hkStructureLayout::MsvcWin32LayoutRules);
	hkArray<hkObjectSerialize::GlobalFixup> refs;

	const hkClass* derivedClass = &klass;
	if (m_vdb->m_classReg && klass.hasVtable())
	{
		derivedClass = m_vdb->m_classReg->getClassFromVirtualInstance(ptr);
		if (!derivedClass)
		{
			derivedClass = &klass;
		}
	}

	if (recurse)
	{
		int curP = 0;
		while (curP < recursionStack.getSize() && recursionStack[curP].m_object != ptr)
		{
			curP++;
		}
		if (curP < recursionStack.getSize())
		{
			return 0;
		}
		ObjectPair& op = recursionStack.expandOne();
		op.m_object = ptr;
		op.m_class = derivedClass;
	}

	hkArray<char> buffer;
	hkArrayStreamWriter asw(&buffer, hkArrayStreamWriter::ARRAY_BORROW);
	const int numBytesInObject = hkObjectSerialize::writeObject(&asw, pcLayout, (hkUlong)ptr, ptr, *derivedClass, refs);
	if (numBytesInObject != buffer.getSize() || numBytesInObject < 1)
	{
		return -1;
	}

	int packetSize = 1 + numBytesInObject;
	m_outStream->write32(packetSize);
	m_outStream->write8u(0x24);
	m_outStream->writeRaw(buffer.begin(), buffer.getSize());

	if (recurse)
	{
		for (int ri = 0; ri < refs.getSize(); ri++)
		{
			const hkObjectSerialize::GlobalFixup& gf = refs[ri];
			void* ptr = reinterpret_cast<void*>((hkUlong)gf.toID);
			hkClass* k = reinterpret_cast<hkClass*>((hkUlong)gf.toClassID);
			packetSize += writeObject(ptr, *k, true, recursionStack);
		}
	}
	return packetSize;
}

// Walks the member path down from a top level member; the game passes member, pointer and type in registers.
// Name src: TDU PDB; layout of an hkClassMember SIMPLEARRAY
// Type location src: inferred.
struct _DummySimpleArray
{
	char* p;  // Name src: EXE
	int s;  // Name src: EXE
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00946250 XB1.2.1 0x82871A90 PC1.2 0x0079E600 PC1.1 0x00839210 PC1.0 0x00839110 XB1.0 ?.
static void* _FindMemberItem(void* memberPtr, const hkArray<hkUint16>& memberPath, int curMemberIndex, hkClassMember::Type t, hkClassMember::Type subType, const hkClassMember* member)
{
	switch (t)
	{
	case hkClassMember::TYPE_BOOL:
	case hkClassMember::TYPE_CHAR:
	case hkClassMember::TYPE_INT8:
	case hkClassMember::TYPE_UINT8:
	case hkClassMember::TYPE_INT16:
	case hkClassMember::TYPE_UINT16:
	case hkClassMember::TYPE_INT32:
	case hkClassMember::TYPE_UINT32:
	case hkClassMember::TYPE_INT64:
	case hkClassMember::TYPE_UINT64:
	case hkClassMember::TYPE_REAL:
	case hkClassMember::TYPE_VECTOR4:
	case hkClassMember::TYPE_QUATERNION:
	case hkClassMember::TYPE_ENUM:
		return memberPtr;

	case hkClassMember::TYPE_MATRIX3:
	case hkClassMember::TYPE_ROTATION:
	case hkClassMember::TYPE_QSTRANSFORM:
	case hkClassMember::TYPE_MATRIX4:
	case hkClassMember::TYPE_TRANSFORM:
		{
			int childIndex = memberPath[curMemberIndex + 1];
			char* childPtr = (char*)(((float*)memberPtr) + (childIndex * 4));
			return _FindMemberItem(childPtr, memberPath, curMemberIndex + 1, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, member);
		}

	case hkClassMember::TYPE_POINTER:
		return HK_NULL;

	case hkClassMember::TYPE_ARRAY:
	case hkClassMember::TYPE_SIMPLEARRAY:
		{
			int childIndex = memberPath[curMemberIndex + 1];
			_DummySimpleArray* array = (_DummySimpleArray*)(memberPtr);
			char* childPtr = array->p + (member->getArrayMemberSize() * childIndex);
			return _FindMemberItem(childPtr, memberPath, curMemberIndex + 1, member->getSubType(), hkClassMember::TYPE_VOID, member);
		}

	case hkClassMember::TYPE_STRUCT:
		{
			const hkClass* ptrClass = (member && member->hasClass()) ? &(member->getStructClass()) : HK_NULL;
			if (ptrClass)
			{
				int childIndex = memberPath[curMemberIndex + 1];
				const hkClassMember& mem = ptrClass->getMember(childIndex);
				return _FindMemberItem((((char*)memberPtr) + mem.getOffset()), memberPath, curMemberIndex + 1, mem.getType(), mem.getSubType(), &mem);
			}
			break;
		}

	default:
		{
			break;
		}
	}

	return HK_NULL;
}

// Name src: TDU PDB; body after the 5.1 donor (3.1 command codes: 0x23 request object, 0x25 update member). Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00946940 XB1.2.1 0x82872400 PC1.2 0x0079ECF0 PC1.1 0x00839900 PC1.0 0x00839800 XB1.0 ?.
// 3.1 command codes: 0x23 request object, 0x25 update member.
void hkInspectProcess::consumeCommand(hkUint8 command)
{
	switch (command)
	{
	case 0x22:
	case 0x21:
	case 0x24:
		break;
	case 0x25:
		{
			hkUint64 objectID = m_inStream->read64u();
			hkUint64 classID = m_inStream->read64u();
			hkUint16 sizeOfMemberPath = m_inStream->read16u();
			hkArray<hkUint16> memberPath(sizeOfMemberPath);
			memberPath.setSize(sizeOfMemberPath);
			for (int mp = 0; mp < sizeOfMemberPath; ++mp)
			{
				memberPath[mp] = m_inStream->read16u();
			}
			hkUint32 sizeOfData = m_inStream->read32u();
			hkArray<hkUint8> data(sizeOfData);
			data.setSize(sizeOfData);
			m_inStream->readRaw(data.begin(), sizeOfData);
			if ((objectID > 0) && (classID > 0) && (memberPath.getSize() > 0) && (sizeOfData > 0))
			{
				void* object = reinterpret_cast<void*>((hkUlong)objectID);
				hkClass* klass = reinterpret_cast<hkClass*>((hkUlong)classID);
				const hkClassMember& mem = klass->getMember(memberPath[0]);
				void* destinationPtr = _FindMemberItem(((char*)object) + mem.getOffset(), memberPath, 0, mem.getType(), mem.getSubType(), &mem);
				if (destinationPtr)
				{
					hkString::memCpy(destinationPtr, data.begin(), sizeOfData);
				}
			}
		}
		break;
	default:
		break;
	case 0x23:
		{
			hkUint64 objectID = m_inStream->read64u();
			hkUint64 classID = m_inStream->read64u();
			hkUint8 updateFlags = m_inStream->read8u();
			if ((objectID > 0) && (classID > 0))
			{
				void* object = reinterpret_cast<void*>((hkUlong)objectID);
				hkClass* klass = reinterpret_cast<hkClass*>((hkUlong)classID);
				hkArray<ObjectPair> recursionStack;
				bool recurse = (klass == &hkClassClass) || (updateFlags & 2);
				writeObject(object, *klass, recurse, recursionStack);
				int na = m_addedObjects.getSize();
				int a = 0;
				for (; a < na; ++a)
				{
					if (m_addedObjects[a].m_object == object)
						break;
				}
				bool inAutoList = a != na;
				if (updateFlags & 1)
				{
					if (!inAutoList)
					{
						ObjectPair& op = m_addedObjects.expandOne();
						op.m_class = klass;
						op.m_object = object;
					}
				}
				else if (inAutoList)
				{
					m_addedObjects.removeAt(a);
				}
			}
		}
		break;
	}
}

/* the 3.1 hkArray::reserve (grow select n < 2 * cap ? 2 * cap : n), with a reserve(0) the source kept before clear() */
// Name src: TDU PDB. Re-sends every added object (non-recursively) each frame. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00946880 XB1.2.1 0x82872318 PC1.2 0x0079EC30 PC1.1 0x00839840 PC1.0 0x00839740 XB1.0 ?.
// Re-sends every added object (non-recursively) each frame.
void hkInspectProcess::step(float frameTimeInMs)
{
	hkArray<ObjectPair> recursionStack;
	for (int i = 0; i < m_addedObjects.getSize(); i++)
	{
		recursionStack.reserve(0);
		recursionStack.clear();
		writeObject(m_addedObjects[i].m_object, *m_addedObjects[i].m_class, false, recursionStack);
	}
}

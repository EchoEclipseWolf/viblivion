// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkStreamStatisticsCollector.obj).

#include <hkbase/debugutil/hkStreamStatisticsCollector.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/string/hkString.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948CB0 XB1.2.1 0x828752F0 PC1.2 0x007A1050 PC1.1 0x0083BCF0 PC1.0 0x0083BBE0 XB1.0 ?.
void hkStreamStatisticsCollector::beginSnapshot(int statisticClasses)
{
	m_objectsWritten.clear();
	m_enabledStatisticClasses = statisticClasses;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00948CD0 XB1.2.1 ? PC1.2 0x007A1070 PC1.1 0x0083BD10 PC1.0 0x0083BC00 XB1.0 ?.
void hkStreamStatisticsCollector::endSnapshot()
{
	m_objectsWritten.clear();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00948CE0 XB1.2.1 0x82875338 PC1.2 0x007A1080 PC1.1 0x0083BD20 PC1.0 0x0083BC10 XB1.0 ?.
void hkStreamStatisticsCollector::reset()
{
	m_objectsWritten.clear();
	m_stream.clear();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00948D00 XB1.2.1 0x82875370 PC1.2 0x007A10A0 PC1.1 0x0083BD40 PC1.0 0x0083BC30 XB1.0 ?.
hkStreamStatisticsCollector::hkStreamStatisticsCollector(int memSize)
	: m_stream(memSize)
{
	m_stream.setSize(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00948D90 XB1.2.1 0x82875430 PC1.2 0x007A1130 PC1.1 0x0083BDD0 PC1.0 0x0083BCC0 XB1.0 ?.
hkStreamStatisticsCollector::~hkStreamStatisticsCollector()
{
}

// Reserves a record (Command header plus nameLen bytes) in the stream and returns its start. An empty stream is first
// grown by one byte and emptied again (so the buffer exists). A file static with a register calling convention
// (stream in esi); the other record writers call it as well.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00948DF0 XB1.2.1 0x828754C0 PC1.2 0x007A1190 PC1.1 0x0083BE30 PC1.0 0x0083BD20 XB1.0 ?.
static hkStreamStatisticsCollector::Command* _newCommand(hkArray<char>& stream, int nameLen)
{
	char* record;
	if (stream.getSize() > 0)
	{
		record = stream.begin() + stream.getSize();
	}
	else
	{
		record = &stream.expandOne();
		stream.setSize(0);
	}
	stream.setSize(stream.getSize() + nameLen + sizeof(hkStreamStatisticsCollector::Command));
	return reinterpret_cast<hkStreamStatisticsCollector::Command*>(record);
}

// Name src: OR PDB. Writes a 'p' record while the stream has room.
// FUNCTION PC1.2.1 0x00949110 XB1.2.1 0x82875928 PC1.2 0x007A14B0 PC1.1 0x0083C150 PC1.0 0x0083C040 XB1.0 ?.
// Vtable slot 4. Writes a 'p' record while the stream has room.
void hkStreamStatisticsCollector::popDir()
{
	if (hasSpace())
	{
		Command* command = _newCommand(m_stream, 0);
		command->cmd = 'p';
		command->slen = 0;
		command->memSize = 0;
		command->allocSize = 0;
	}
}

/* Name src: Havok 5.1. */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00948E80 XB1.2.1 0x82875598 PC1.2 0x007A1220 PC1.1 0x0083BEC0 PC1.0 0x0083BDB0 XB1.0 ?.
void hkStreamStatisticsCollector::addChunk(const char* name, StatisticClass statisticClass, const void* chunkAddress, int usedSize, int allocatedSize)
{
	if (hasSpace())
	{
		if (!(statisticClass & m_enabledStatisticClasses))
		{
			return;
		}
		if (usedSize == 0 && allocatedSize == 0)
		{
			return;
		}
		int nameLen = 0;
		int extraLen = 0;
		if (name)
		{
			nameLen = hkString::strLen(name) + 1;
			extraLen = nameLen % 2;
		}
		Command* command = _newCommand(m_stream, nameLen + extraLen);
		command->cmd = 'C';
		command->slen = static_cast<hkUint8>(nameLen + extraLen);
		command->memSize = static_cast<hkUint16>(usedSize);
		command->allocSize = static_cast<hkUint16>((allocatedSize == 0) ? 0 : hkMemory::getInstance().getAllocatedSize(allocatedSize));
		if (nameLen > 0)
		{
			hkString::memCpy(reinterpret_cast<char*>(command + 1), name, nameLen);
			if (extraLen)
			{
				reinterpret_cast<char*>(command + 1)[nameLen] = '\0';
			}
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00948F60 XB1.2.1 0x828756C0 PC1.2 0x007A1300 PC1.1 0x0083BFA0 PC1.0 0x0083BE90 XB1.0 ?.
void hkStreamStatisticsCollector::addChildObject(const char* name, StatisticClass statisticClass, const hkReferencedObject* object)
{
	if (hasSpace())
	{
		if (!object)
		{
			return;
		}
		int isKnown = m_objectsWritten.getWithDefault(reinterpret_cast<hkUlong>(object), 0);
		if (isKnown != 0)
		{
			return;
		}
		m_objectsWritten.insert(reinterpret_cast<hkUlong>(object), 1);
		int size = object->m_memSizeAndFlags & 0x7fff;
		if (!(statisticClass & m_enabledStatisticClasses))
		{
			size = 0;
		}
		int nameLen = 0;
		int extraLen = 0;
		if (name)
		{
			nameLen = hkString::strLen(name) + 1;
			extraLen = nameLen % 2;
		}
		Command* command = _newCommand(m_stream, nameLen + extraLen);
		command->cmd = 'P';
		command->slen = static_cast<hkUint8>(nameLen + extraLen);
		command->memSize = static_cast<hkUint16>(size);
		command->allocSize = static_cast<hkUint16>((size == 0) ? 0 : hkMemory::getInstance().getAllocatedSize(size));
		if (nameLen > 0)
		{
			hkString::memCpy(reinterpret_cast<char*>(command + 1), name, nameLen);
			if (extraLen)
			{
				reinterpret_cast<char*>(command + 1)[nameLen] = '\0';
			}
		}
		object->calcStatistics(this);
		popDir();
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00949070 XB1.2.1 0x82875850 PC1.2 0x007A1410 PC1.1 0x0083C0B0 PC1.0 0x0083BFA0 XB1.0 ?.
void hkStreamStatisticsCollector::pushDir(const char* dirName)
{
	if (hasSpace())
	{
		int nameLen = 0;
		int extraLen = 0;
		if (dirName)
		{
			nameLen = hkString::strLen(dirName) + 1;
			extraLen = nameLen % 2;
		}
		Command* command = _newCommand(m_stream, nameLen + extraLen);
		command->cmd = 'P';
		command->slen = static_cast<hkUint8>(nameLen + extraLen);
		command->memSize = 0;
		command->allocSize = 0;
		if (nameLen > 0)
		{
			hkString::memCpy(reinterpret_cast<char*>(command + 1), dirName, nameLen);
			if (extraLen)
			{
				reinterpret_cast<char*>(command + 1)[nameLen] = '\0';
			}
		}
	}
}

// FUNCTION PC1.2.1 0x00949150 XB1.2.1 0x828759A8 PC1.2 0x007A14F0 PC1.1 0x0083C190 PC1.0 0x0083C080 XB1.0 ?.

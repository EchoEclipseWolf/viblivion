// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkCommandRouter.obj).

#include <hkbase/string/hkString.h>
#include <hkvisualize/hkCommandRouter.h>
#include <hkvisualize/hkProcess.h>
#include <hkvisualize/serialize/hkDisplaySerializeIStream.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947EE0 XB1.2.1 0x82873FB0 PC1.2 0x007A0290 PC1.1 0x0083AF30 PC1.0 0x0083AE20 XB1.0 ?.
void hkCommandRouter::registerProcess(hkProcess* handler)
{
    hkUint8* commands = 0;
    int numCommands = 0;
    handler->getConsumableCommands(commands, numCommands);
    for (int index = 0; index < numCommands; ++index)
    {
        hkUint8 command = commands[index];
        m_commandMap.insert(command, reinterpret_cast<unsigned long>(handler));
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947F40 XB1.2.1 0x82874028 PC1.2 0x007A02F0 PC1.1 0x0083AF90 PC1.0 0x0083AE80 XB1.0 ?.
void hkCommandRouter::unregisterProcess(hkProcess* handler)
{
    hkUint8* commands = 0;
    int numCommands = 0;
    handler->getConsumableCommands(commands, numCommands);
    for (int index = 0; index < numCommands; ++index)
    {
        hkUint8 command = commands[index];
        m_commandMap.remove(command);
    }
}

// Name src: OR PDB. Reads command bytes until the end-of-commands byte 0xF0 and hands each to. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00947FA0 XB1.2.1 0x828740B0 PC1.2 0x007A0350 PC1.1 0x0083AFF0 PC1.0 0x0083AEE0 XB1.0 ?.
// Reads command bytes until the end-of-commands byte 0xF0 and hands each to
// its registered process; unhandled step/geometry commands (0xB0 / 0xB1) have their payload skipped and the warning text is formatted.
hkBool hkCommandRouter::consumeCommands(hkDisplaySerializeIStream* stream)
{
	hkUint8 command;
	do
	{
		command = stream->read8u();
		if ((hkUint8)command != 0xF0)
		{
			const int commandValue = (hkUint8)command;
			hkProcess* process;
			if ((m_commandMap.get(commandValue, reinterpret_cast<unsigned long*>(&process)) == HK_SUCCESS) && process)
			{
				process->consumeCommand((hkUint8)command);
			}
			else
			{
				hkVector4 t;
				if ((hkUint8)command == 0xB0)
				{
					stream->readQuadVector4(t);
					hkUint64 id;
					stream->readArrayGeneric(&id, 8, 1);
				}
				else if ((hkUint8)command == 0xB1)
				{
					stream->readQuadVector4(t);
				}
				hkString warning(static_cast<const char*>(HK_NULL));
				warning.printf("VDB: Found a command (%x) with no handler. Could corrupt the stream.", commandValue);
			}
		}
	} while (stream->isOk() && ((hkUint8)command != 0xF0));
	return true;
}

// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkServerProcessHandler.obj).
#include <hkbase/string/hkString.h>
#include <hkvisualize/hkProcessFactory.h>
#include <hkvisualize/hkServerDebugDisplayHandler.h>
#include <hkvisualize/hkServerProcessHandler.h>
#include <hkvisualize/serialize/hkDisplaySerializeIStream.h>
#include <hkvisualize/serialize/hkDisplaySerializeOStream.h>

// GLOBAL PC1.2.1 0x00BA840C XB1.2.1 0x82AEC8B4 PC1.2 0x00B9CE0C PC1.1 0x00B6748C PC1.0 0x00B4D80C XB1.0 ?. Name src: OR PDB
int hkServerProcessHandler::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918950 XB1.2.1 0x8283D7A0 PC1.2 0x00770C70 PC1.1 0x0080A680 PC1.0 0x0080A580 XB1.0 ?.
int hkServerProcessHandler::getProcessTag()
{
    return m_tag;
}

// FUNCTION PC1.2.1 0x00918500 XB1.2.1 ? PC1.2 0x00770820 PC1.1 0x0080A230 PC1.0 0x0080A130 XB1.0 ?.
// FUNCTION PC1.2.1 0x00918520 XB1.2.1 ? PC1.2 0x00770840 PC1.1 0x0080A250 PC1.0 0x0080A150 XB1.0 ?.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918000 XB1.2.1 ? PC1.2 0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918CD0 XB1.2.1 ? PC1.2 0x00770800 PC1.1 F0x0079E670 PC1.0 F0x0079E8E0 XB1.0 ?.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918540 XB1.2.1 ? PC1.2 0x00770860 PC1.1 0x0080A270 PC1.0 0x0080A170 XB1.0 ?.
void hkServerProcessHandler::getConsumableCommands(hkUint8*& commands, int& numCommands)
{
    static hkUint8 s_commands[] = { 0xC2, 0xC3 };
    commands = s_commands;
    numCommands = 2;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918560 XB1.2.1 0x8283D1B8 PC1.2 0x00770880 PC1.1 0x0080A290 PC1.0 0x0080A190 XB1.0 ?.
void hkServerProcessHandler::consumeCommand(hkUint8 command)
{
    switch (command)
    {
    case 0xC2:
        {
            int tag = m_inStream->read32();
            if (m_inStream->isOk())
            {
                createProcess(tag);
            }
            break;
        }
    case 0xC3:
        {
            int tag = m_inStream->read32();
            if (m_inStream->isOk())
            {
                deleteProcess(tag);
            }
            break;
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009185F0 XB1.2.1 0x8283D298 PC1.2 0x00770910 PC1.1 0x0080A320 PC1.0 0x0080A220 XB1.0 ?.
hkResult hkServerProcessHandler::registerProcess(const char* name, int id)
{
    int len = hkString::strLen(name);
    if (len > 0xFFFF)
    {
        len = 0xFFFF;
    }
    m_outStream->write32(len + 7);
    m_outStream->write8u(0xC0);
    m_outStream->write32(id);
    m_outStream->write16u(hkUint16(len));
    m_outStream->writeRaw(name, len);
    return HK_SUCCESS;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918660 XB1.2.1 0x8283D320 PC1.2 0x00770980 PC1.1 0x0080A390 PC1.0 0x0080A290 XB1.0 ?.
hkResult hkServerProcessHandler::selectProcess(int id)
{
    m_outStream->write32(5);
    m_outStream->write8u(0xC1);
    m_outStream->write32(id);
    return HK_SUCCESS;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918980 XB1.2.1 0x8283D7C0 PC1.2 0x00770CA0 PC1.1 0x0080A6B0 PC1.0 0x0080A5B0 XB1.0 ?.
int hkServerProcessHandler::getProcessId(const char* name)
{
    return hkProcessFactory::getInstance().getProcessId(name);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918990 XB1.2.1 0x8283D7D0 PC1.2 0x00770CB0 PC1.1 0x0080A6C0 PC1.0 0x0080A5C0 XB1.0 ?.
const char* hkServerProcessHandler::getProcessName(int tag)
{
    return hkProcessFactory::getInstance().getProcessName(tag);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009186D0 XB1.2.1 0x8283D3F8 PC1.2 0x007709F0 PC1.1 0x0080A400 PC1.0 0x0080A300 XB1.0 ?.
int hkServerProcessHandler::findProcessByTag(int tag)
{
    int n = m_processList.getSize();
    for (int i = 0; i < n; i++)
    {
        if (m_processList[i]->getProcessTag() == tag)
        {
            return i;
        }
    }
    return -1;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918710 XB1.2.1 0x8283D468 PC1.2 0x00770A30 PC1.1 0x0080A440 PC1.0 0x0080A340 XB1.0 ?.
hkResult hkServerProcessHandler::deleteProcess(int id)
{
    int index = findProcessByTag(id);
    if (index >= 0)
    {
        hkProcess* process = m_processList[index];
        m_processList.removeAt(index);
        m_commandRouter.unregisterProcess(process);
        delete process;
    }
    return HK_SUCCESS;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918AA0 XB1.2.1 0x8283D978 PC1.2 0x00770DC0 PC1.1 0x0080A7D0 PC1.0 0x0080A6D0 XB1.0 ?.
hkResult hkServerProcessHandler::createProcess(int id)
{
    if (findProcessByTag(id) >= 0)
    {
        return HK_SUCCESS;
    }

    hkProcess* process = hkProcessFactory::getInstance().createProcess(id, m_contexts);
    if (process)
    {
        process->m_inStream = m_inStream;
        process->m_outStream = m_outStream;
        process->m_processHandler = this;
        process->m_displayHandler = m_displayHandler;
        process->init();
        m_processList.pushBack(process);
        m_commandRouter.registerProcess(process);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00918760 XB1.2.1 0x8283D4F8 PC1.2 0x00770A80 PC1.1 0x0080A490 PC1.0 0x0080A390 XB1.0 ?.
void hkServerProcessHandler::step(float frameTimeInMs)
{
    int n = m_processList.getSize();
    for (int i = 0; i < n; i++)
    {
        m_processList[i]->step(frameTimeInMs);
    }
    m_commandRouter.consumeCommands(m_inStream);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009187A0 XB1.2.1 0x8283D568 PC1.2 0x00770AC0 PC1.1 0x0080A4D0 PC1.0 0x0080A3D0 XB1.0 ?.
hkServerProcessHandler::hkServerProcessHandler(hkArray<hkProcessContext*>& contexts, hkStreamReader* inStream, hkStreamWriter* outStream)
    : hkProcess(false)
{
    m_commandRouter.registerProcess(this);
    m_contexts = contexts;
    m_inStream = inStream ? new hkDisplaySerializeIStream(inStream) : HK_NULL;
    m_outStream = outStream ? new hkDisplaySerializeOStream(outStream) : HK_NULL;
    m_displayHandler = new hkServerDebugDisplayHandler(m_outStream);
    m_processHandler = this;
}

// FUNCTION PC1.2.1 0x009189A0 XB1.2.1 0x8283D7E0 PC1.2 0x00770CC0 PC1.1 0x0080A6D0 PC1.0 0x0080A5D0 XB1.0 ?.
hkServerProcessHandler::~hkServerProcessHandler()
{
    for (int i = 0; i < m_processList.getSize(); i++)
    {
        delete m_processList[i];
    }
    delete m_inStream;
    delete m_outStream;
    delete m_displayHandler;
}

// FUNCTION PC1.2.1 0x00918B90 XB1.2.1 0x8283DAD0 PC1.2 0x00770EB0 PC1.1 0x0080A8C0 PC1.0 0x0080A7C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00918960 XB1.2.1 0x8283D7B0 PC1.2 0x00770C80 PC1.1 0x0080A690 PC1.0 0x0080A590 XB1.0 ?.
// FUNCTION PC1.2.1 0x00918970 XB1.2.1 0x8283D7B8 PC1.2 0x00770C90 PC1.1 0x0080A6A0 PC1.0 0x0080A5A0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918B40 XB1.2.1 0x8283DA60 PC1.2 0x00770E60 PC1.1 0x0080A870 PC1.0 0x0080A770 XB1.0 ?.
hkResult hkServerProcessHandler::registerAllAvailableProcesss()
{
	const hkObjectArray<hkProcessFactory::ProcessIdPair>& processes = hkProcessFactory::getInstance().m_name2creationFunction;
	for (int i = 0; i < processes.getSize(); ++i)
	{
		registerProcess(processes[i].m_name.m_string, i);
	}
	return HK_SUCCESS;
}

// FUNCTION PC1.2.1 0x00918690 XB1.2.1 0x8283D380 PC1.2 0x007709B0 PC1.1 0x0080A3C0 PC1.0 0x0080A2C0 XB1.0 ?.

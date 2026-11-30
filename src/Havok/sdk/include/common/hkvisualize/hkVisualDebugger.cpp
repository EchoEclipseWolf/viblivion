// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkvisualize/hkvisualdebugger.h).

#include <hkserialize/util/hkVtableClassRegistry.h>
#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkbase/stream/hkSocket.h>
#include <hkbase/string/hkString.h>
#include <hkdynamics/action/hkActionListener.h>
#include <hkdynamics/world/listener/hkWorldDeletionListener.h>
#include <hkvisualize/hkProcessContext.h>
#include <hkvisualize/hkProcessRegisterUtil.h>
#include <hkvisualize/hkServerProcessHandler.h>
#include <hkvisualize/hkVersionReporter.h>
#include <hkvisualize/hkVisualDebugger.h>
#include <hkvisualize/serialize/hkDisplaySerializeOStream.h>
#include <new>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008C9E20 XB1.2.1 0x827DE018 PC1.2 0x00722100 PC1.1 0x0079AA90 PC1.0 0x0079AD00 XB1.0 ?.
void hkVisualDebugger::serve(int listenPort)
{
	if (m_server == 0)
	{
		m_server = hkSocket::s_create();
		if (m_server)
		{
			m_server->listen(listenPort);
			{
				char reportBuffer[512];
				hkOstream stream(reportBuffer, sizeof(reportBuffer), true);
				stream << "Server created and will poll for new client(s) on port " << listenPort << " every frame";
				hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\hkVisualDebugger.cpp", 0x6a);
			}
		}
		else
		{
			{
				char reportBuffer[512];
				hkOstream stream(reportBuffer, sizeof(reportBuffer), true);
				stream << "Server could not be created, please check that you platform supports sockets with the hkBase library";
				hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\hkVisualDebugger.cpp", 0x6e);
			}
		}
	}
	else
	{
		{
			char reportBuffer[512];
			hkOstream stream(reportBuffer, sizeof(reportBuffer), true);
			stream << "Server has already been created, only one server allowed per visual debugger instance";
			hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\hkVisualDebugger.cpp", 0x73);
		}
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008C9F30 XB1.2.1 0x827DE178 PC1.2 0x00722210 PC1.1 0x0079ABA0 PC1.0 0x0079AE10 XB1.0 ?.
void hkVisualDebugger::deleteClient(int i)
{
	hkVisualDebuggerClient& client = m_clients.m_data[i];
	if (client.m_processHandler)
	{
		reinterpret_cast<hkReferencedObject*>(client.m_processHandler)->removeReference();
	}
	if (client.m_socket)
	{
		client.m_socket->removeReference();
	}
	m_clients.m_size--;
	m_clients.m_data[i] = m_clients.m_data[m_clients.m_size];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CA2A0 XB1.2.1 0x827DE6D0 PC1.2 0x00722580 PC1.1 0x0079AF10 PC1.0 0x0079B180 XB1.0 ?.
void hkVisualDebugger::shutdown()
{
	hkError::getInstance().sectionBegin(0x1293adef, "Shuting down Visual Debugger..");
	for (int i = m_clients.m_size - 1; i >= 0; i--)
	{
		hkVisualDebuggerClient& client = m_clients.m_data[i];
		client.m_processHandler->step(0.0166f);
		deleteClient(i);
		{
			char reportBuffer[512];
			hkOstream stream(reportBuffer, sizeof(reportBuffer), true);
			stream << "Client deleted.";
			hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\hkVisualDebugger.cpp", 0x56);
		}
	}
	if (m_server)
	{
		delete m_server;
		m_server = 0;
		{
			char reportBuffer[512];
			hkOstream stream(reportBuffer, sizeof(reportBuffer), true);
			stream << "Server deleted.";
			hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\hkVisualDebugger.cpp", 0x5d);
		}
	}
	hkError::getInstance().sectionEnd();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008CA250 XB1.2.1 ? PC1.2 0x00722530 PC1.1 0x0079AEC0 PC1.0 0x0079B130 XB1.0 ?.
void hkVisualDebugger::removeTrackedObjectCallback(TrackedObjectCallback callback)
{
	int index = m_trackCallbacks.indexOf(callback);
	if (index >= 0)
	{
		m_trackCallbacks.removeAt(index);
		m_trackCallbackHandles.removeAt(index);
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008CA3C0 XB1.2.1 0x827DE870 PC1.2 0x007226A0 PC1.1 0x0079B030 PC1.0 0x0079B2A0 XB1.0 ?.
void hkVisualDebugger::addDefaultProcess(const char* viewerName)
{
	m_defaultProcesses.pushBack(new hkString(static_cast<const char*>(viewerName)));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008CA4D0 XB1.2.1 0x827DEA08 PC1.2 0x007227B0 PC1.1 0x0079B140 PC1.0 0x0079B3B0 XB1.0 ?.
void hkVisualDebugger::addTrackedObjectCallback(TrackedObjectCallback callback, void* userHandle)
{
	m_trackCallbacks.pushBack(callback);
	m_trackCallbackHandles.pushBack(userHandle);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CA770 XB1.2.1 0x827DED50 PC1.2 0x00722A50 PC1.1 0x0079B3E0 PC1.0 0x0079B650 XB1.0 ?.
hkVisualDebugger::~hkVisualDebugger()
{
	shutdown();
	for (int i = 0; i < m_contexts.getSize(); ++i)
	{
		m_contexts[i]->setOwner(HK_NULL);
	}
	for (int j = 0; j < m_defaultProcesses.getSize(); ++j)
	{
		delete m_defaultProcesses[j];
	}
	m_defaultProcesses.clear();
	if (m_classReg)
	{
		m_classReg->removeReference();
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008CA940 XB1.2.1 0x827DEFC0 PC1.2 0x00722C20 PC1.1 0x0079B5B0 PC1.0 0x0079B820 XB1.0 ?.
void hkVisualDebugger::createClient(hkSocket* socket, hkStreamReader* reader, hkStreamWriter* writer)
{
	if (writer)
	{
		hkVersionReporter::sendVersionInformation(writer);
	}
	hkVisualDebuggerClient* client = m_clients.expandBy(1);
	client->m_socket = socket;
	client->m_processHandler = new hkServerProcessHandler(m_contexts, reader, writer);
	client->m_processHandler->registerAllAvailableProcesss();
	for (int i = 0; i < m_defaultProcesses.getSize(); ++i)
	{
		hkString* name = m_defaultProcesses[i];
		int tag = client->m_processHandler->getProcessId(name->m_string);
		if (tag >= 0)
		{
			client->m_processHandler->selectProcess(tag);
		}
	}
	hkVisualDebuggerClient& last = m_clients[m_clients.getSize() - 1];
	if (last.m_socket && last.m_socket->isOk())
	{
		hkDisplaySerializeOStream* os = last.m_processHandler->m_outStream;
		os->write32(5);
		os->write8(0);
		os->write32(0);
		os->getStreamWriter()->flush();
	}
}

// FUNCTION PC1.2.1 0x008CAB80 XB1.2.1 0x827DF270 PC1.2 0x00722E60 PC1.1 0x0079B7F0 PC1.0 0x0079BA60 XB1.0 ?.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008CA540 XB1.2.1 0x827DEAA8 PC1.2 0x00722820 PC1.1 0x0079B1B0 PC1.0 0x0079B420 XB1.0 ?.
hkVisualDebugger::hkVisualDebugger(const hkArray<hkProcessContext*>& contexts, hkVtableClassRegistry* reg)
	: m_server(HK_NULL), m_classReg(reg), m_amTimingFrame(false), m_frameTimer("Frame Timer")
{
	m_contexts = contexts;
	for (int i = 0; i < m_contexts.getSize(); ++i)
	{
		m_contexts[i]->setOwner(this);
	}
	hkError::getInstance().sectionBegin(0x1293adef, "Visual Debugger");
	{
		char reportBuffer[512];
		hkOstream stream(reportBuffer, sizeof(reportBuffer), true);
		stream << "VDB Server instance has been created";
		hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\hkVisualDebugger.cpp", 0x26);
	}
	hkProcessRegisterUtil::registerAllCommonProcesses();
	addDefaultProcess("DebugDisplay");
	addDefaultProcess("Shapes");
	addDefaultProcess("MousePicking");
	if (m_classReg)
	{
		m_classReg->addReference();
	}
	hkError::getInstance().sectionEnd();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008C9FA0 XB1.2.1 0x827DE308 PC1.2 0x00722280 PC1.1 0x0079AC10 PC1.0 0x0079AE80 XB1.0 ?.
// send the step command, drop dead clients) with the frame timer stopped/restarted around it.
void hkVisualDebugger::step(float frameTimeInMs)
{
	if (m_amTimingFrame)
	{
		m_frameTimer.getElapsedSeconds();
		m_frameTimer.stop();
	}
	m_amTimingFrame = true;
	pollForNewClients();
	for (int i = m_clients.getSize() - 1; i >= 0; i--)
	{
		hkVisualDebuggerClient& client = m_clients[i];
		if (client.m_socket && client.m_socket->isOk())
		{
			client.m_processHandler->step(frameTimeInMs);
			hkVisualDebuggerClient& again = m_clients[i];
			if (again.m_socket && again.m_socket->isOk())
			{
				hkDisplaySerializeOStream* os = again.m_processHandler->m_outStream;
				os->write32(5);
				os->write8(0);
				os->write32(*reinterpret_cast<int*>(&frameTimeInMs));
				os->getStreamWriter()->flush();
			}
		}
		if (!(client.m_socket && client.m_socket->isOk()))
		{
			{
				char reportBuffer[512];
				hkOstream stream(reportBuffer, sizeof(reportBuffer), true);
				stream << "Client has died, cleaning up (host name not available at present)";
				hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\hkVisualDebugger.cpp", 0xf6);
			}
			deleteClient(i);
		}
	}
	if (m_amTimingFrame)
	{
		m_frameTimer.reset();
		m_frameTimer.start();
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CAA60 XB1.2.1 0x827DF108 PC1.2 0x00722D40 PC1.1 0x0079B6D0 PC1.0 0x0079B940 XB1.0 ?.
void hkVisualDebugger::pollForNewClients()
{
	if (m_amTimingFrame && m_frameTimer.isRunning())
	{
		m_frameTimer.stop();
	}
	if (m_server)
	{
		hkSocket* socket = m_server->pollForNewClient();
		if (socket)
		{
			{
				char reportBuffer[512];
				hkOstream stream(reportBuffer, sizeof(reportBuffer), true);
				stream << "A new network client has been received (host name not availibe at present)";
				hkError::getInstance().message(hkError::MESSAGE_REPORT, -1, reportBuffer, ".\\hkVisualDebugger.cpp", 0xbf);
			}
			hkStreamWriter* writer = &socket->getWriter();
			hkStreamReader* reader = &socket->getReader();
			createClient(socket, reader, writer);
		}
	}
	if (m_amTimingFrame)
	{
		m_frameTimer.start();
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008CA450 XB1.2.1 0x827DE948 PC1.2 0x00722730 PC1.1 0x0079B0C0 PC1.0 0x0079B330 XB1.0 ?.
void hkVisualDebugger::addTrackedObject(void* obj, const hkClass& klass, const char* group)
{
	hkVisualDebuggerTrackedObject& tracked = m_trackedObjects.expandOne();
	tracked.m_ptr = obj;
	tracked.m_class = &klass;
	for (int i = 0; i < m_trackCallbacks.getSize(); i++)
	{
		m_trackCallbacks[i](obj, &klass, true, m_trackCallbackHandles[i]);
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008CA1D0 XB1.2.1 0x827DE570 PC1.2 0x007224B0 PC1.1 0x0079AE40 PC1.0 0x0079B0B0 XB1.0 ?.
void hkVisualDebugger::removeTrackedObject(void* obj)
{
	for (int i = 0; i < m_trackedObjects.getSize(); i++)
	{
		if (m_trackedObjects[i].m_ptr == obj)
		{
			m_trackedObjects.removeAt(i);
			for (int c = 0; c < m_trackCallbacks.getSize(); c++)
			{
				m_trackCallbacks[c](obj, HK_NULL, false, m_trackCallbackHandles[c]);
			}
			return;
		}
	}
}

// FUNCTION PC1.2.1 0x008CABD0 XB1.2.1 ? PC1.2 0x00722E90 PC1.1 0x0079B860 PC1.0 0x0079BAD0 XB1.0 ?.

// FUNCTION PC1.2.1 0x008CABB0 XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0079B840 PC1.0 0x0079BAB0 XB1.0 ?.

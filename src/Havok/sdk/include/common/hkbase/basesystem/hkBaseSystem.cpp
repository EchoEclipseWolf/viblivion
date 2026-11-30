// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/basesystem/hkbasesystem.h).

#include <hkbase/singleton/hkSingleton.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/error/hkDefaultError.h>
#include <hkbase/error/hkError.h>
#include <hkbase/basesystem/hkbaseSystem.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/stream/hkDefaultStreambufFactory.h>
#include <hkbase/stream/hkStreambufFactory.h>
#include <hkbase/memory/hkStackTracer.h>
#include <hkbase/stream/hkOstream.h>
#include <hkbase/stream/impl/hkDebugConsoleStreamWriter.cxx>
#include <hkbase/string/hkString.h>
#include <hkbase/stream/impl/hkBufferedStreamWriter.h>
#include <hkbase/stream/impl/hkStdioStreamReader.cxx>
#include <hkbase/stream/impl/hkStdioStreamWriter.cxx>
#include <hkbase/stream/impl/hkBufferedStreamReader.h>
#include <hkbase/stream/impl/hkSeekableStreamReader.h>

hkBool hkBaseSystemIsInitialized;      // 0xBA8040
// An empty singleton whose virtual forceLinkage() init calls so the singleton machinery is linked in. ; s_instance
// 0xBA803C, vtable 0xA98234 (??_G, calcStatistics, forceLinkage). Name src: TDU PDB.
// Type location src: FNV PDB.
class hkDummySingleton : public hkSingleton<hkDummySingleton>
{
public:
	// Name src: FNV PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON)
	virtual void forceLinkage() {}
};

// Singleton create function registered by HK_SINGLETON_IMPLEMENTATION(hkDummySingleton) (hkSingletonInitNode::m_func at 0xB2F1B4).
// Name src: TDU map.
// FUNCTION PC1.2.1 0x008BB530 XB1.2.1 0x827CBB50 PC1.2 0x007138D0 PC1.1 0x0078CB60 PC1.0 0x0078CDC0 XB1.0 ?.
hkReferencedObject* HK_CALL hkDummySingletoncreate()
{
	return new hkDummySingleton();
}

// GLOBAL PC1.2.1 0x00BA803C XB1.2.1 ? PC1.2 0x00B9CA3C PC1.1 0x00B65668 PC1.0 0x00B4B9F0 XB1.0 ? hkSingleton<hkDummySingleton>::s_instance. Name src: OR PDB
template<> hkDummySingleton* hkSingleton<hkDummySingleton>::s_instance = HK_NULL;

// Name src: Havok.
// FUNCTION PC1.2.1 0x00A126E0 XB1.2.1 ? PC1.2 0x00A03FF0 PC1.1 0x009D9360 PC1.0 0x009C7D10 XB1.0 ?.
static hkSingletonInitNode hkSingletonRegisterhkDummySingleton(&hkDummySingletoncreate, (void**)&hkSingleton<hkDummySingleton>::s_instance);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BBA80 XB1.2.1 0x827CC280 PC1.2 0x00713E20 PC1.1 0x0078D0B0 PC1.0 0x0078D310 XB1.0 ?.
hkResult HK_CALL hkBaseSystem::init(hkMemory* memory, hkThreadMemory* threadMemory, void (HK_CALL *errorFunction)(const char*, void*), void* errorObject)
{
	if (!hkBaseSystemIsInitialized)
	{
		hkMonitorStream::init();
		if (memory)
		{
			hkMemory::replaceInstance(memory);
			hkThreadMemory::replaceInstance(threadMemory ? threadMemory : new hkThreadMemory(memory, 0));
			hkMonitorStream::init();
			hkThreadMemory::s_generalInstance = new hkThreadMemory(memory, 0);
			hkStreambufFactory::replaceInstance(new hkDefaultStreambufFactory());
			hkError::replaceInstance(new hkDefaultError(errorFunction, errorObject));
			initSingletons();
			hkSingleton<hkDummySingleton>::s_instance->forceLinkage();
			hkBaseSystemIsInitialized = true;
		}
		else
		{
			/* HK_BREAKPOINT: a memory manager is required */
			__debugbreak();
			return HK_FAILURE;
		}
	}
	return HK_SUCCESS;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BB000 XB1.2.1 0x827CB2E0 PC1.2 0x00713390 PC1.1 0x0078C660 PC1.0 0x0078C8C0 XB1.0 ?.
hkResult HK_CALL hkBaseSystem::initThread(hkThreadMemory* memoryRouter)
{
	hkThreadMemory::replaceInstance(memoryRouter);
	hkMonitorStream::init();
	return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB020 XB1.2.1 0x827CB308 PC1.2 0x007133B0 PC1.1 0x0078C680 PC1.0 0x0078C8E0 XB1.0 ?.
hkResult HK_CALL hkBaseSystem::clearThreadResources()
{
	hkMonitorStream::quit();
	hkThreadMemory::getInstance().releaseCachedMemory();
	hkThreadMemory::replaceInstance(0);
	return HK_SUCCESS;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008BB420 XB1.2.1 0x827CB9D8 PC1.2 0x007137C0 PC1.1 0x0078CA50 PC1.0 0x0078CCB0 XB1.0 ?.
void HK_CALL hkBaseSystem::initSingletons()
{
	hkSingletonInitNode* cur = hkSingletonInitList;
	hkSingletonInitNode** prev = &hkSingletonInitList;
	hkArray<hkSingletonInitNode*> again;
	if (cur)
	{
		do
		{
			if (*cur->m_value == 0)
			{
				void* p = cur->m_func();
				if (p)
				{
					*cur->m_value = p;
				}
				else
				{
					again.pushBack(cur);
					hkSingletonInitNode* n = *prev;
					cur = cur->m_next;
					n->m_next = 0;
					*prev = cur;
					continue;
				}
			}
			prev = &cur->m_next;
			cur = *prev;
		} while (cur);
	}
	while (again.getSize())
	{
		for (int i = again.getSize() - 1; i >= 0; i--)
		{
			hkSingletonInitNode* n = again[i];
			void* p = n->m_func();
			if (p)
			{
				*n->m_value = p;
				*prev = n;
				prev = &n->m_next;
				again.removeAt(i);
			}
		}
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008BB990 XB1.2.1 0x827CC138 PC1.2 0x00713D30 PC1.1 0x0078CFC0 PC1.0 0x0078D220 XB1.0 ?.
void HK_CALL hkBaseSystem::quitSingletons()
{
	hkInplaceArray<hkSingletonInitNode*, 128> nodes;
	for (hkSingletonInitNode* n = hkSingletonInitList; n; n = n->m_next)
	{
		nodes.pushBack(n);
	}
	for (int i = nodes.getSize() - 1; i >= 0; --i)
	{
		((hkReferencedObject*)*nodes[i]->m_value)->removeReference();
		*nodes[i]->m_value = 0;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BBB90 XB1.2.1 0x827CC400 PC1.2 0x00713F30 PC1.1 0x0078D1C0 PC1.0 0x0078D420 XB1.0 ?.
hkResult HK_CALL hkBaseSystem::quit()
{
	if (hkBaseSystemIsInitialized == true)
	{
		quitSingletons();
		if (hkSingleton<hkError>::s_instance) hkError::getInstance().removeReference();
		hkSingleton<hkError>::s_instance = HK_NULL;
		hkStreambufFactory::replaceInstance(HK_NULL);
		hkMonitorStream::quit();
		hkThreadMemory::getInstance().releaseCachedMemory();
		hkThreadMemory::replaceInstance(0);
		if (hkThreadMemory::s_generalInstance)
		{
			hkThreadMemory::s_generalInstance->releaseCachedMemory();
			hkThreadMemory::s_generalInstance->removeReference();
		}
		hkMemory::replaceInstance(0);
		hkBaseSystemIsInitialized = false;
	}
	return HK_SUCCESS;
}

/* ---- formerly hkDefaultError.cpp (inferred file; its functions sit inside hkBaseSystem.obj) ---- */
/* Havok 3.1 hkDefaultError (hkbase/error/hkDefaultError.h): assert-id enable/disable map at +0x8. */


// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BB5A0 XB1.2.1 ? PC1.2 0x00713940 PC1.1 0x0078CBD0 PC1.0 0x0078CE30 XB1.0 ?.
void hkDefaultError::setEnabled(int id, hkBool enabled)
{
	if (enabled)
	{
		m_disabledAssertIds.m_map.remove(id);
	}
	else
	{
		m_disabledAssertIds.m_map.insert(id, 1);
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BB5D0 XB1.2.1 0x827CBC30 PC1.2 0x00713970 PC1.1 0x0078CC00 PC1.0 0x0078CE60 XB1.0 ?.
hkBool hkDefaultError::isEnabled(int id)
{
	return m_disabledAssertIds.m_map.getWithDefault(id, 0) == 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB5F0 XB1.2.1 0x827CBC80 PC1.2 0x00713990 PC1.1 0x0078CC20 PC1.0 0x0078CE80 XB1.0 ?.
void hkDefaultError::enableAll()
{
	m_disabledAssertIds.m_map.clear();
}

// FUNCTION PC1.2.1 0x008BB560 XB1.2.1 0x827CBBA8 PC1.2 0x00713900 PC1.1 0x0078CB90 PC1.0 0x0078CDF0 XB1.0 ?.
hkDefaultError::hkDefaultError(void (HK_CALL *errorFunction)(const char*, void*), void* errorObject)
{
	m_errorFunction = errorFunction;
	m_errorObject = errorObject;
}

// Compiler-generated destructor (emitted with the vtable below).
// FUNCTION PC1.2.1 0x008BB8A0 XB1.2.1 ? PC1.2 0x00713C40 PC1.1 0x0078CED0 PC1.0 0x0078D130 XB1.0 ?.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BB600 XB1.2.1 0x827CBE00 PC1.2 0x007139A0 PC1.1 0x0078CC30 PC1.0 0x0078CE90 XB1.0 ?.
// Asserts and errors also dump a stack trace and break.
void hkDefaultError::message(hkError::Message msg, int id, const char* description, const char* file, int line)
{
	if (!isEnabled(id))
	{
		return;
	}
	const char* what = "";
	hkBool stackTrace = false;
	switch (msg)
	{
		case MESSAGE_REPORT:
			what = "Report";
			break;
		case MESSAGE_WARNING:
			what = "Warning";
			break;
		case MESSAGE_ASSERT:
			what = "Assert";
			stackTrace = true;
			break;
		case MESSAGE_ERROR:
			what = "Error";
			stackTrace = true;
			break;
	}
	showMessage(what, id, description, file, line, stackTrace);
	if (msg == MESSAGE_ASSERT || msg == MESSAGE_ERROR)
	{
		__debugbreak();
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BB6A0 XB1.2.1 0x827CBC88 PC1.2 0x00713A40 PC1.1 0x0078CCD0 PC1.0 0x0078CF30 XB1.0 ?.
// Formats "file(line): [0xid] what : 'description'" into a stack buffer and hands it
// to the error function.
void hkDefaultError::showMessage(const char* what, int id, const char* desc, const char* file, int line, hkBool stackTrace)
{
	if (id == -1 && m_sectionIds.getSize())
	{
		id = m_sectionIds.back();
	}
	char idAsHex[12];
	hkString::sprintf(idAsHex, "0x%x", id);
	char buffer[512];
	hkOstream os(buffer, sizeof(buffer), true);
	os << file << '(' << line << "): [" << idAsHex << "] " << what << " : '" << desc << "'\n";
	m_errorFunction(buffer, m_errorObject);
	if (stackTrace)
	{
		hkStackTracer tracer;
		hkUlong trace[20];
		int ntrace = tracer.getStackTrace(trace, 20);
		if (ntrace > 2)
		{
			m_errorFunction("Stack trace is:\n",m_errorObject);
			tracer.dumpStackTrace(trace + 2, ntrace - 2, m_errorFunction, m_errorObject);
		}
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BB830 XB1.2.1 0x827CBF00 PC1.2 0x00713BD0 PC1.1 0x0078CE60 PC1.0 0x0078D0C0 XB1.0 ?.
void hkDefaultError::sectionBegin(int id, const char*)
{
	m_sectionIds.pushBack(id);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB820 XB1.2.1 ? PC1.2 0x00713BC0 PC1.1 0x0078CE50 PC1.0 0x0078D0B0 XB1.0 ?.
void hkDefaultError::sectionEnd()
{
	m_sectionIds.popBack();
}

// FUNCTION PC1.2.1 0x008BB870 XB1.2.1 0x827CBFF0 PC1.2 0x00713C10 PC1.1 0x0078CEA0 PC1.0 0x0078D100 XB1.0 ?.

// FUNCTION PC1.2.1 F0x009180D0 XB1.2.1 ? PC1.2 F0x00713420 PC1.1 F0x008340C0 PC1.0 F0x00809D10 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
/* ---- formerly hkDefaultStreambufFactory.cpp (inferred file; its functions sit inside hkBaseSystem.obj) ---- */
/* Havok 3.1 hkDefaultStreambufFactory (hkbase/stream/hkDefaultStreambufFactory.h). */


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB090 XB1.2.1 ? PC1.2 0x00713450 PC1.1 0x0078C6F0 PC1.0 0x0078C950 XB1.0 ?.
hkStreamReader* hkDefaultStreambufFactory::openReader(const char* name)
{
	hkStreamReader* stdioReader = new hkStdioStreamReader(name);
	if (!stdioReader->markSupported())
	{
		hkStreamReader* buffered = new hkBufferedStreamReader(stdioReader, 0x1000);
		stdioReader->removeReference();
		return buffered;
	}
	return stdioReader;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB240 XB1.2.1 0x827CB900 PC1.2 0x00713600 PC1.1 0x0078C8A0 PC1.0 0x0078CB00 XB1.0 ?.
hkStreamWriter* hkDefaultStreambufFactory::openWriter(const char* name)
{
	hkStreamWriter* stdioWriter = new hkStdioStreamWriter(name);
	hkStreamWriter* buffered = new hkBufferedStreamWriter(stdioWriter, 0x1000);
	stdioWriter->removeReference();
	return buffered;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB060 XB1.2.1 0x827CB360 PC1.2 0x007133F0 PC1.1 0x0078C6C0 PC1.0 0x0078C920 XB1.0 ?.
hkStreamWriter* hkDefaultStreambufFactory::openConsole(hkStreambufFactory::StdStream s)
{
	return new hkDebugConsoleStreamWriter(s);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkDefaultStreambufFactory::~hkDefaultStreambufFactory()
{
}

/* ---- formerly hkSeekableStreamReader.cpp (inferred file; its functions sit inside hkBaseSystem.obj) ---- */
/* Havok 3.1 hkSeekableStreamReader (hkbase/stream/impl/hkSeekableStreamReader.h). */


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB160 XB1.2.1 0x827CB3B8 PC1.2 0x00713520 PC1.1 0x0078C7C0 PC1.0 0x0078CA20 XB1.0 ?.
hkResult hkSeekableStreamReader::setMark(int)
{
    m_markPos = tell();
    return m_markPos == -1 ? HK_FAILURE : HK_SUCCESS;
}

/* slot adjacent to setMark; godfather loose single match ?rewindToMark@hkSeekableStreamReader; seek is vtable +0x24 */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BB180 XB1.2.1 ? PC1.2 0x00713540 PC1.1 0x0078C7E0 PC1.0 0x0078CA40 XB1.0 ?.
hkResult hkSeekableStreamReader::rewindToMark()
{
    return seek(m_markPos, STREAM_SET);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkSeekableStreamReader::seekTellSupported() const
{
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkSeekableStreamReader::markSupported() const
{
    return true;
}

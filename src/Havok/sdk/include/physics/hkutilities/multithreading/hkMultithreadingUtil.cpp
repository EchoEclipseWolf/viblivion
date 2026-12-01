// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/multithreading/hkMultithreadingUtil.h).

#include <hkbase/basesystem/hkbaseSystem.h>
#include <hkbase/monitor/hkMonitorStreamAnalyzer.h>
#include <hkbase/string/hkString.h>
#include <hkdynamics/Phantom/hkPhantomOverlapListener.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/simulation/hkSimulation.h>
#include <hkutilities/multithreading/hkMultithreadingUtil.h>
#include <new>

#if !defined(XENON) && defined(_WIN32)
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void*, unsigned long, unsigned long (__stdcall*)(void*), void*, unsigned long, unsigned long*);
#endif

/* thread-local "this is a worker thread" flag at TLS +0x1B4, set around the asynchronous step. Name src: inferred */
__declspec(thread) int hkThreadNumber;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BAB10 XB1.2.1 ? PC1.2 0x00712EA0 PC1.1 0x0078C1B0 PC1.0 0x0078C410 XB1.0 ?.
void hkMultithreadingUtil::startStepWorld(float frameDeltaTime, float physicsDeltaTime)
{
	m_state.m_physicsRunning = true;
	m_state.m_deltaTime = physicsDeltaTime;
	m_state.m_frameDeltaTime = frameDeltaTime;
	m_state.m_world->m_simulation->resetStepDeltaTime();
	for (int i = 0; i < m_state.m_numThreads; ++i)
	{
		m_state.m_workerThreads[i].m_semaphore.release(1);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BAB60 XB1.2.1 ? PC1.2 0x00712EF0 PC1.1 0x0078C200 PC1.0 0x0078C460 XB1.0 ?.
void hkMultithreadingUtil::waitForStepWorldFinished()
{
	if (m_state.m_physicsRunning)
	{
		for (int i = 0; i < m_state.m_numThreads; ++i)
		{
			m_state.m_workerThreadFinished.acquire();
		}
		m_state.m_physicsRunning = false;
	}
	for (int i = 0; i < m_state.m_numThreads; ++i)
	{
		WorkerThreadData& data = m_state.m_workerThreads[i];
		if (data.m_localMonitorStreamBegin)
		{
			int length = int(data.m_localMonitorStreamEnd - data.m_localMonitorStreamBegin);
			hkString::memCpy(data.m_monitorStreamBegin, data.m_localMonitorStreamBegin, length);
			data.m_monitorStreamEnd = data.m_monitorStreamBegin + length;
		}
		else
		{
			data.m_monitorStreamEnd = data.m_monitorStreamBegin;
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BABF0 XB1.2.1 ? PC1.2 0x00712F80 PC1.1 0x0078C290 PC1.0 0x0078C4F0 XB1.0 ?.
void hkMultithreadingUtil::quitMultithreading()
{
	waitForStepWorldFinished();
	for (int i = 0; i < m_state.m_numThreads; ++i)
	{
		m_state.m_workerThreads[i].m_killThread = true;
		m_state.m_workerThreads[i].m_semaphore.release(1);
	}
	for (int i = 0; i < m_state.m_numThreads; ++i)
	{
		m_state.m_workerThreadFinished.acquire();
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkMultithreadingUtil::WorkerThreadData::WorkerThreadData() : m_semaphore(0, 1)
{
	m_monitorStreamBegin = HK_NULL;
	m_monitorStreamEnd = HK_NULL;
	m_streamAnalyzer = HK_NULL;
	m_localMonitorStreamBegin = HK_NULL;
	m_localMonitorStreamEnd = HK_NULL;
	m_killThread = false;
	m_threadId = -1;
	m_handle = HK_NULL;
	m_state = HK_NULL;
}

// FUNCTION PC1.2.1 0x008BAC50 XB1.2.1 ? PC1.2 0x00712FE0 PC1.1 0x0078C2F0 PC1.0 0x0078C550 XB1.0 ?.
hkMultithreadingUtil::State::State() : m_workerThreadFinished(0, MAX_NUM_PHYSICS_THREADS)
{
	m_numThreads = 0;
	m_physicsRunning = false;
	m_world = HK_NULL;
	m_deltaTime = 1.0f / 60.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BACC0 XB1.2.1 ? PC1.2 0x00713050 PC1.1 0x0078C360 PC1.0 0x0078C5C0 XB1.0 ?.
hkMultithreadingUtil::~hkMultithreadingUtil()
{
	m_state.m_world->removeReference();
	quitMultithreading();
}

// FUNCTION PC1.2.1 0x008BAD50 XB1.2.1 0x827CAD30 PC1.2 0x007130E0 PC1.1 0x0078C3B0 PC1.0 0x0078C610 XB1.0 ?.
// body of one worker thread.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008BADF0 XB1.2.1 0x827CAE80 PC1.2 0x00713180 PC1.1 0x0078C450 PC1.0 0x0078C6B0 XB1.0 ?.
#ifdef _WIN32
static unsigned long __stdcall hkWorkerThreadFunc(void* arg)
#else
static DWORD hkWorkerThreadFunc(void* arg)   // LPTHREAD_START_ROUTINE: DWORD is 32-bit, unsigned long is not
#endif
{
	hkMultithreadingUtil::WorkerThreadData& data = *static_cast<hkMultithreadingUtil::WorkerThreadData*>(arg);
	hkMultithreadingUtil::State& state = *data.m_state;

#if defined(XENON)
	/* Xbox 360: pin the worker to a hardware thread (core m_threadId % 3, second thread from the fourth worker on) */
	{
		DWORD hardwareThread = (data.m_threadId % 3) * 2;
		if (data.m_threadId > 2)
		{
			hardwareThread += 1;
		}
		XSetThreadProcessor(GetCurrentThread(), hardwareThread);
	}
#endif
	HK_ALIGN16(hkThreadMemory threadMemory(&hkMemory::getInstance(), 16));
	hkBaseSystem::initThread(&threadMemory);
	char* stackBuffer = static_cast<char*>(hkMemory::getInstance().allocate(2000000, HK_MEMORY_CLASS_BASE));
	threadMemory.setStackArea(stackBuffer, 2000000);

	data.m_monitorStreamBegin = HK_NULL;
	data.m_monitorStreamEnd = HK_NULL;
	data.m_streamAnalyzer = HK_NULL;
	data.m_semaphore.acquire();
	while (!data.m_killThread)
	{
		hkMonitorStream::reset();
		hkThreadNumber = 1;
		state.m_world->stepAsynchronously(state.m_frameDeltaTime, state.m_deltaTime);
		hkThreadNumber = 0;
		data.m_localMonitorStreamBegin = hkMonitorStream::begin();
		data.m_localMonitorStreamEnd = hkMonitorStream::end();
		state.m_workerThreadFinished.release(1);
		data.m_semaphore.acquire();
	}

	hkMemory::getInstance().deallocate(data.m_monitorStreamBegin);
	data.m_monitorStreamBegin = HK_NULL;
	data.m_monitorStreamEnd = HK_NULL;
	data.m_localMonitorStreamBegin = HK_NULL;
	data.m_localMonitorStreamEnd = HK_NULL;
	delete data.m_streamAnalyzer;
	data.m_streamAnalyzer = HK_NULL;

	threadMemory.setStackArea(HK_NULL, 0);
	hkMemory::getInstance().deallocate(stackBuffer);
	hkBaseSystem::clearThreadResources();
	state.m_workerThreadFinished.release(1);
	return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BAF70 XB1.2.1 0x827CB030 PC1.2 0x00713300 PC1.1 0x0078C5D0 PC1.0 0x0078C830 XB1.0 ?.
void hkMultithreadingUtil::initMultithreading(hkWorld* world, int numThreads)
{
	m_state.m_world = world;
	if (numThreads > MAX_NUM_PHYSICS_THREADS)
	{
		numThreads = MAX_NUM_PHYSICS_THREADS;
	}
	for (int i = 0; i < numThreads; i++)
	{
		WorkerThreadData& data = m_state.m_workerThreads[m_state.m_numThreads++];
		data.m_state = &m_state;
		data.m_threadId = i;
		data.m_handle = CreateThread(HK_NULL, 0, hkWorkerThreadFunc, &data, 0, HK_NULL);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BAFD0 XB1.2.1 0x827CB0B8 PC1.2 0x00713360 PC1.1 0x0078C630 PC1.0 0x0078C890 XB1.0 ?.
hkMultithreadingUtil::hkMultithreadingUtil(hkWorld* world, int numThreads)
{
	world->addReference();
	initMultithreading(world, numThreads);
}

// FUNCTION PC1.2.1 0x008BAAF0 XB1.2.1 ? PC1.2 0x00712E80 PC1.1 0x0078C190 PC1.0 0x0078C3F0 XB1.0 ?.

// FUNCTION PC1.2.1 0x008BAD10 XB1.2.1 ? PC1.2 0x007130A0 PC1.1 F0x007A2680 PC1.0 F0x007058B0 XB1.0 ?.
